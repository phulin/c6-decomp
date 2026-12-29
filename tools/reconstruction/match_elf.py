"""Compare Clang x86-64 ET_REL functions at their pinned XP2 ELF addresses."""
from collections import defaultdict
from dataclasses import dataclass
import hashlib
import json
import mmap
import re
import subprocess
from struct import Struct
from typing import NamedTuple


class Section(NamedTuple):
    name: str
    kind: int
    flags: int
    address: int
    offset: int
    size: int
    link: int
    info: int
    alignment: int
    stride: int


class Symbol(NamedTuple):
    name: str
    info: int
    section: int
    value: int
    size: int


class Relocation(NamedTuple):
    offset: int
    kind: int
    symbol: Symbol
    addend: int


SECTION = Struct("<IIQQQQIIQQ")
SYMBOL = Struct("<IBBHQQ")
RELA = Struct("<QQq")
DISP = Struct("<i")
PC32, PLT32, GLOB_DAT, JUMP_SLOT, GOTPCREL = 2, 4, 6, 7, 9


class Elf:
    """Only the little-endian ELF64 sections needed for the XP2 image and Clang objects."""

    def __init__(self, data, kind):
        self.data = data
        if data[:6] != b"\x7fELF\x02\x01" or Struct("<HH").unpack_from(data, 16) != (kind, 62):
            raise ValueError("expected x86-64 ELF64 " + ("object" if kind == 1 else "shared library"))
        offset, = Struct("<Q").unpack_from(data, 40)
        stride, count, strings = Struct("<HHH").unpack_from(data, 58)
        if stride != SECTION.size or not 0 < strings < count:
            raise ValueError("unsupported ELF section table")
        headers = list(SECTION.iter_unpack(data[offset:offset + count * stride]))
        names = headers[strings][4]
        self.sections = [Section(self.string(names + name), *rest) for name, *rest in headers]
        self.named = {s.name: s for s in self.sections}
        self.functions = defaultdict(list)
        self.bss = defaultdict(list)
        self.constants = defaultdict(list)
        self.relro_objects = defaultdict(list)
        self.local_files = {}
        self.initialized = defaultdict(list)
        self.dso_handles = []
        filename = None
        self.vtables = defaultdict(list)
        table = ".dynsym" if kind == 2 else ".symtab"
        for sym in self.symbols(self.named[table]):
            if sym.info == 4:  # STB_LOCAL, STT_FILE
                filename = sym.name.rsplit("/", 1)[-1]
            if (sym.name == "__dso_handle" and sym.info == 1 and 0 < sym.section < count
                    and self.sections[sym.section].name == ".data"):
                self.dso_handles.append(sym.value)
            if not sym.size or not 0 < sym.section < count:
                continue
            if sym.info & 15 == 2:
                self.functions[sym.name].append(sym)
                if sym.info == 2:
                    self.local_files[sym] = filename
            elif sym.info & 15 == 1 and sym.name.startswith("_ZTV"):
                self.vtables[sym.name].append(sym)
            elif sym.info == 1 and sym.name and self.sections[sym.section].kind == 8:
                self.bss[sym.name].append(sym)
                self.local_files[sym] = filename
            elif sym.info == 1 and sym.name and self.sections[sym.section].name in (".data", ".data." + sym.name):
                self.initialized[sym.name].append(sym)
            elif (sym.info == 1 and sym.name and self.sections[sym.section].name
                  in (".data.rel.ro", ".data.rel.ro." + sym.name)):
                self.relro_objects[sym.name].append(sym)
                self.local_files[sym] = filename
            elif sym.info == 1 and sym.name and self.sections[sym.section].name.startswith(".rodata"):
                self.constants[sym.name].append(sym)
                self.local_files[sym] = filename

    def string(self, offset):
        end = self.data.find(b"\0", offset)
        if end < 0:
            raise ValueError("unterminated ELF string")
        return self.data[offset:end].decode("utf-8", errors="surrogateescape")

    def entries(self, section, fmt):
        if section.stride != fmt.size:
            raise ValueError("unexpected entry size in " + section.name)
        return fmt.iter_unpack(self.data[section.offset:section.offset + section.size])

    def symbols(self, section):
        names = self.sections[section.link].offset
        for name, info, _, index, value, size in self.entries(section, SYMBOL):
            yield Symbol(self.string(names + name), info, index, value, size)

    def code(self, sym):
        sec = self.sections[sym.section]
        start = sym.value - sec.address
        if not sec.flags & 4 or not 0 <= start < start + sym.size <= sec.size:
            raise ValueError("function outside executable section: " + sym.name)
        pos = sec.offset + start
        return self.data[pos:pos + sym.size]


class Object(Elf):
    def __init__(self, path):
        super().__init__(path.read_bytes(), 1)
        self.relocations = defaultdict(list)
        symbols = list(self.symbols(self.named[".symtab"]))
        self.locals = defaultdict(list)
        for sym in symbols:
            if sym.info in (1, 2) and sym.size and sym.name and 0 < sym.section < len(self.sections):
                self.locals[sym.section].append(sym)
        for sec in self.sections:
            if sec.kind == 9:
                raise ValueError("REL without explicit addends is unsupported")
            if sec.kind == 4:
                if self.sections[sec.link].name != ".symtab":
                    raise ValueError("unexpected relocation symbol table")
                for offset, info, addend in self.entries(sec, RELA):
                    self.relocations[sec.info].append(
                        Relocation(offset, info & 0xffffffff, symbols[info >> 32], addend))

    def bss_target(self, image, sym, caller=None):
        # Accept a section reference only for a uniquely named whole object.
        if sym.info != 3 or sym.value or not 0 < sym.section < len(self.sections):
            return None
        sec = self.sections[sym.section]
        if sec.kind != 8 or not sec.name.startswith(".bss."):
            return None
        name = sec.name[5:]
        local = self.bss.get(name, ())
        original = image.bss.get(name, ())
        if len(original) > 1 and caller is not None:
            # Static objects with the same name occur in distinct units.
            # Use only DWARF and STT_FILE to choose between them.
            owner = image.unit_file(caller)
            if not owner:
                return None
            original = [t for t in original if image.local_files.get(t) == owner]
        if len(local) != 1 or len(original) != 1:
            return None
        obj, target = local[0], original[0]
        if (obj.section != sym.section or obj.value or obj.size != sec.size or
                target.size != obj.size or image.sections[target.section].name != ".bss"):
            return None
        return target.value

    def matching_weak_vtable(self, image, table, address):
        """Prove a defined weak table, including its RTTI and every virtual slot."""
        if table.info != 33:
            return False
        peer = image.weak_data_vptrs.get(address)
        if (table.value or not 0 < table.section < len(self.sections) or table.size < 24
                or table.size % 8 or not peer or peer.name != table.name
                or peer.size != table.size or peer.info != 33 or self.vtables.get(table.name) != [table]
                or image.vtables.get(table.name) != [peer]):
            return False
        sec = self.sections[table.section]
        data = image.sections[peer.section]
        start = peer.value - data.address
        if (sec.name != ".data.rel.ro." + table.name or sec.kind != 1 or sec.size != table.size
                or data.name != ".data.rel.ro" or not 0 <= start <= data.size - table.size
                or self.data[sec.offset:sec.offset + sec.size] != bytes(table.size)
                or image.data[data.offset + start:data.offset + start + table.size] != bytes(table.size)):
            return False
        refs = sorted(self.relocations.get(table.section, ()), key=lambda r: r.offset)
        if [r.offset for r in refs] != list(range(8, table.size, 8)):
            return False
        if refs[0].symbol.name != "_ZTI" + table.name[4:]:
            return False
        if any(r.kind != 1 or r.addend or not r.symbol.section or not r.symbol.name
               or r.symbol.info != (33 if r.offset == 8 else 34) for r in refs):
            return False
        linked = image.table_relocations(peer)
        return len(refs) == len(linked) and all(
            a.offset == b.offset and a.kind == b.kind and a.addend == b.addend
            and a.symbol.name == b.symbol.name and a.symbol.info == b.symbol.info
            and a.symbol.size == b.symbol.size and b.symbol.section
            for a, b in zip(refs, linked))

    def data_target(self, image, sym):
        """Verify a named scalar or an object with one leading vptr and literal fields."""
        sec = self.sections[sym.section]
        if sym.info != 3 or sym.value or sec.kind != 1 or not sec.name.startswith(".data."):
            return None
        name = sec.name[6:]
        local = self.initialized.get(name, ())
        original = image.initialized.get(name, ())
        if len(local) != 1 or len(original) != 1:
            return None
        obj, target = local[0], original[0]
        data = image.sections[target.section]
        offset = target.value - data.address
        if (obj.section != sym.section or obj.value or obj.size != sec.size or target.size != obj.size
                or data.name != ".data" or not 0 <= offset <= data.size - obj.size):
            return None
        relocations = self.relocations.get(sym.section, ())
        fixups = {i for i in range(target.value - 7, target.value + obj.size) if i in image.data_fixups}
        if relocations:
            # City::ms_empty has a vptr followed by packed plot attributes.
            # Both ELF files must use the same absolute vtable relocation.
            # Compare the entire initializer below, including padding.
            if len(relocations) != 1 or obj.size < 8 or fixups != {target.value}:
                return None
            rel, = relocations
            if (rel.offset or rel.kind != 1 or rel.symbol.value
                    or not rel.symbol.name.startswith("_ZTV") or rel.addend != 16):
                return None
            if rel.symbol.info == 16 and not rel.symbol.section:
                if image.data_vptrs.get(target.value) != (rel.symbol.name, rel.addend):
                    return None
            elif not self.matching_weak_vtable(image, rel.symbol, target.value):
                return None
        elif obj.size not in (1, 2, 4, 8) or fixups:
            return None
        pos = data.offset + offset
        if self.data[sec.offset:sec.offset + sec.size] != image.data[pos:pos + obj.size]:
            return None
        return target.value

    def literal(self, sym):
        """Only self-contained mergeable strings and fixed-size constant pool entries."""
        if not 0 < sym.section < len(self.sections):
            return None
        sec = self.sections[sym.section]
        if not sec.name.startswith(".rodata.") or not sec.flags & 16 or self.relocations[sym.section]:
            return None
        pos = sec.offset + sym.value
        if sec.flags & 32 and sec.stride in (1, 2, 4):
            width = sec.stride
            if sym.value % width:
                return None
            limit = sec.offset + sec.size
            if width == 1:
                end = self.data.find(b"\0", pos, limit)
                return self.data[pos:end + 1] if end >= pos else None
            # Wide strings may contain zero bytes within any nonzero code unit.
            terminator = bytes(width)
            for end in range(pos + width, limit + 1, width):
                if self.data[end - width:end] == terminator:
                    return self.data[pos:end]
            return None
        if not sec.flags & 32 and 0 < sec.stride <= sec.size - sym.value:
            return self.data[pos:pos + sec.stride]
        return None


class Image(Elf):
    def __init__(self, path, digest, unit_cache=None):
        with path.open("rb") as f:
            data = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
        if hashlib.sha256(data).hexdigest() != digest:
            data.close()
            raise ValueError("wrong XP2 image SHA-256")
        super().__init__(data, 3)
        self.path = path
        self.units = {}
        self.unit_cache = unit_cache / digest if unit_cache else None
        # Resolve through the actual GOT slots, including the short .plt.got stubs.
        dyn = list(self.symbols(self.named[".dynsym"]))
        self.imports = {sym.name for sym in dyn if not sym.section}
        slots = {}
        self.got = {}
        self.plt = {}
        self.labels = {}
        self.data_fixups = set()
        self.data_vptrs = {}
        self.weak_data_vptrs = {}
        self.string_pointers = {}
        relro = self.named[".data.rel.ro"]
        strings = self.named[".rodata"]
        data_section = self.named[".data"]
        self.dso_handle = None
        for table in (".rela.dyn", ".rela.plt"):
            for address, info, addend in self.entries(self.named[table], RELA):
                if (info == 8 and relro.address <= address <= relro.address + relro.size - 8
                        and strings.address <= addend < strings.address + strings.size):
                    self.string_pointers[address] = addend
                if data_section.address <= address < data_section.address + data_section.size:
                    if address in self.data_fixups:
                        self.data_vptrs.pop(address, None)
                        self.weak_data_vptrs.pop(address, None)
                    elif info & 0xffffffff == 1:  # R_X86_64_64
                        symbol = dyn[info >> 32]
                        if (symbol.name.startswith("_ZTV") and symbol.info == 17
                                and symbol.section and 0 <= addend < symbol.size):
                            self.data_vptrs[address] = (symbol.name, addend)
                        elif (symbol.name.startswith("_ZTV") and symbol.info == 33
                              and symbol.section and addend == 16 and symbol.size > addend):
                            self.weak_data_vptrs[address] = symbol
                    self.data_fixups.add(address)
                    # R_X86_64_RELATIVE with the address itself as the addend.
                    if info == 8 and addend == address and self.dso_handles == [address]:
                        self.dso_handle = address
                kind = info & 0xffffffff
                if kind in (GLOB_DAT, JUMP_SLOT):
                    name = dyn[info >> 32].name
                    slots[address] = name
                    if kind == GLOB_DAT:
                        self.got[name] = address
                        self.labels[address] = name + "@got"
        # The pinned .plt.got has no sh_entsize and uses eight-byte jmp stubs.
        for table in (".plt", ".plt.got"):
            sec = self.named[table]
            for i in range(0, sec.size, sec.stride or 8):
                pos = sec.offset + i
                if data[pos:pos + 2] == b"\xff\x25":
                    addr = sec.address + i
                    slot = addr + 6 + DISP.unpack_from(data, pos + 2)[0]
                    if slot in slots:
                        name = slots[slot]
                        self.plt[name] = addr
                        self.labels[addr] = name + "@plt"

    def table_relocations(self, table):
        # Only needed for locally defined weak tables (e.g. ms_outMsgAlloc).
        # Compare symbols independently of their link-time values and sections.
        dyn = list(self.symbols(self.named[".dynsym"]))
        refs = []
        for section in (".rela.dyn", ".rela.plt"):
            for address, info, addend in self.entries(self.named[section], RELA):
                if table.value - 7 <= address < table.value + table.size:
                    refs.append(Relocation(address - table.value, info & 0xffffffff, dyn[info >> 32], addend))
        return sorted(refs, key=lambda r: r.offset)

    def unit_file(self, address):
        """Use the caller's original compilation unit, independent of its operands."""
        if address not in self.units:
            # These lookups cost much more than comparing a warm object.
            # Cache only successful lookups for the exact verified image.
            cached = self.unit_cache / f"{address:x}" if self.unit_cache else None
            if cached is not None and cached.is_file():
                value = cached.read_text()
                if value.endswith("\n") and value.count("\n") == 1 and value.strip():
                    self.units[address] = value.rstrip("\n")
                    return self.units[address]
            try:
                listing = subprocess.check_output(
                    ["llvm-dwarfdump-18", f"--lookup={address:#x}", self.path], text=True)
            except (OSError, subprocess.CalledProcessError):
                listing = ""
            unit = listing.split("DW_TAG_subprogram", 1)[0]
            match = re.search(r'DW_TAG_compile_unit.*?DW_AT_name\s+\("([^"]+)"\)', unit, re.S)
            self.units[address] = match[1].rsplit("/", 1)[-1] if match else None
            if cached is not None and self.units[address]:
                cached.parent.mkdir(parents=True, exist_ok=True)
                cached.write_text(self.units[address] + "\n")
        return self.units[address]

    def rodata_text(self, address):
        """Display a bounded C string at the exact LEA target, including empty strings."""
        sec = self.named[".rodata"]
        offset = address - sec.address
        if not 0 <= offset < sec.size:
            return None
        pos = sec.offset + offset
        end = self.data.find(b"\0", pos, min(pos + 512, sec.offset + sec.size))
        if end < pos:
            return None
        text = self.data[pos:end]
        if re.fullmatch(rb"[\x20-\x7e\t\r\n]*", text):
            return text.decode("ascii")
        return None

    def literal_matches(self, address, literal):
        sec = self.named[".rodata"]
        start = address - sec.address
        if not 0 <= start < start + len(literal) <= sec.size:
            return False
        pos = sec.offset + start
        return self.data[pos:pos + len(literal)] == literal


@dataclass
class Comparison:
    status: str
    original: bytes
    candidate: bytes
    relocations: int
    unresolved: dict
    evidence: dict
    unverified_variants: dict


def abi_peer(name):
    """Only propose a peer. A name substitution alone never validates an alias."""
    if name.startswith("_ZN") and len(re.findall(r"[CD][12]E", name)) == 1:
        return re.sub(r"([CD])([12])E", lambda m: m[1] + ("2" if m[2] == "1" else "1") + "E", name)


def shared_span(functions, name, peer):
    left, right = functions.get(name, ()), functions.get(peer, ())
    if len(left) != 1 or len(right) != 1:
        return False
    a, b = left[0], right[0]
    return (a.section > 0 and a.size > 0 and a.info >> 4 != 0 and b.info >> 4 != 0 and
            (a.section, a.value, a.size) == (b.section, b.value, b.size))


def linked_aliases(image, host_functions=None):
    """Only allow the PLT spelling present in XP2, with proof from one binary."""
    aliases = {}
    for peer in image.plt:
        name = abi_peer(peer)
        if not name or name in image.plt:
            continue
        if shared_span(image.functions, name, peer):
            aliases[name] = (peer, "XP2")
        elif (host_functions and peer in image.imports and not image.functions.get(name)
              and not image.functions.get(peer) and shared_span(host_functions, name, peer)):
            aliases[name] = (peer, "host")
    return aliases


def host_symbols(path, digest):
    """Only use the dynamic exports of the pinned, stripped Civ6 executable."""
    with path.open("rb") as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as data:
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError("wrong Civ6 host SHA-256")
        return Elf(data, 2).functions


def verified_peer(image, obj, name, peer, aliases):
    """The defining object must alias both names and reproduce the XP2 callee."""
    if (abi_peer(name) != peer or name in image.functions or name in image.imports
            or name in image.plt or peer not in image.plt
            or not shared_span(obj.functions, name, peer)):
        return False
    targets = image.functions.get(peer, ())
    if len(targets) != 1 or not targets[0].info >> 4:
        return False
    result = compare(image, targets[0], obj, obj.functions[peer][0], aliases)
    return result.status in ("exact", "relocated")


# Clang numbers internal lambdas across an entire translation unit. The
# per-file build renumbers them. Keep all enclosing names and argument types.
def closure_key(name):
    if not name.startswith("_Z") or name.count("$_") != 1:
        return None
    token = re.search(r"(\d+)\$_(\d+)", name)
    if not token or int(token[1]) != 2 + len(token[2]):
        return None
    return name[:token.start()] + "$_" + name[token.end():]


def names_lambda(name):
    """Whether a name mentions a lambda in either Clang spelling, $_0 or UlvE_."""
    return bool(closure_key(name) or re.search(r"EUl\w*?E\d*_", name))


def closure_candidates(image, name):
    if not hasattr(image, "closures"):
        image.closures = defaultdict(list)
        for table in (image.functions, image.vtables):
            for key, entries in table.items():
                if "$_" in key and (normalized := closure_key(key)):
                    image.closures[normalized].extend(entries)
    return image.closures.get(closure_key(name), ())


def closure_callback(image, obj, peer, func, aliases, depth):
    """Follow libc++'s forwarding thunks to the lambda's actual call operator.

    The XP2 assembler can encode the final jump as rel8 in the shared text
    section. Separate function sections require a rel32 relocation. This
    traversal only identifies the table, never scores either thunk as matched.
    """
    for _ in range(3):
        if (not closure_key(func.name) or closure_key(func.name) != closure_key(peer.name)
                or func.info != 2 or peer.info != 2):
            return None
        if func.name.startswith("_ZZ"):
            result = compare(image, peer, obj, func, aliases, depth + 1)
            if result.status in ("exact", "relocated"):
                return dict(symbol=func.name, peer=peer.name, address=hex(peer.value),
                            references=result.evidence)
            return None
        if not func.name.startswith(("_ZNSt3__110__function6__funcI", "_ZNSt3__128__invoke_void_return_wrapper")):
            return None
        actual, expected = obj.code(func), image.code(peer)
        rels = obj.relocations[func.section]
        # Empty list initializers have no surviving lambda operator. The
        # vtable call slot itself is the entire callback (e.g. 0x20fb810).
        # closure_table still requires a verified group for duplicate bodies.
        is_slot = func.name.startswith("_ZNSt3__110__function6__funcI")
        if is_slot and not rels and actual == expected == b"\xc3":
            return dict(symbol=func.name, peer=peer.name, address=hex(peer.value),
                        references={}, empty=True)
        # CityBuild::DoFoundCity's completion callback (0x1fe1250)
        # folds to mov eax, imm32 followed by ret. Prove the entire slot,
        # including the returned value. No operand may need relocation.
        if (is_slot and not rels and actual == expected and len(actual) == 6
                and actual[0] == 0xb8 and actual[-1] == 0xc3):
            return dict(symbol=func.name, peer=peer.name, address=hex(peer.value),
                        references={}, result_eax=int.from_bytes(actual[1:5], "little"))
        # In 0x214d530 the wrapper calls a short-jump thunk, then returns
        # true itself. The lambda body alone cannot establish that result.
        # Follow the call only after checking every other byte of the slot.
        if (is_slot and len(rels) == 1 and len(expected) == len(actual)
                and actual.endswith(b"\xc3")):
            rel, = rels
            off = rel.offset - func.value
            if (rel.kind != PC32 or rel.addend != -4 or not 0 < off < len(actual) - 4
                    or actual[off - 1] != 0xe8 or actual[:off] != expected[:off]
                    or actual[off:off + 4] != bytes(4) or actual[off + 4:] != expected[off + 4:]):
                return None
            target = rel.symbol
            if target.info == 3 and not target.value:
                members = obj.locals.get(target.section, ())
                if len(members) != 1 or members[0].value:
                    return None
                target = members[0]
            if not target.name.startswith("_ZNSt3__128__invoke_void_return_wrapper"):
                return None
            address = peer.value + off + 4 + DISP.unpack_from(expected, off)[0]
            peers = [t for t in closure_candidates(image, target.name) if t.value == address]
            if (len(peers) != 1 or not closure_key(target.name)
                    or re.search(r"\$_\d+", target.name)[0] != re.search(r"\$_\d+", func.name)[0]
                    or re.search(r"\$_\d+", peers[0].name)[0] != re.search(r"\$_\d+", peer.name)[0]):
                return None
            func, peer = target, peers[0]
            continue
        # Reference returns can prevent tail calls in both libc++ wrappers.
        # Verify the whole chain, including moves of by-value arguments.
        # The by-value std::function at 0x2189390 has a cleanup landing
        # pad after the return. Verify the destructor and unwind calls too.
        cleanup = (actual.endswith(b"\xe8\0\0\0\0") and any(
            r.offset == func.value + len(actual) - 4 and r.kind == PLT32
            and r.addend == -4 and r.symbol.name == "_Unwind_Resume" for r in rels))
        if depth < 7 and len(actual) == len(expected) and (actual.endswith(b"\xc3") or cleanup):
            result = compare(image, peer, obj, func, aliases, depth + 1)
            if result.status != "relocated":
                return None

            def ordinal(name):
                return re.search(r"\$_\d+", name)[0]

            def callee(references, prefix):
                calls = [p for p in references.values()
                         if p["kind"] == "function" and p["symbol"].startswith(prefix)
                         and closure_key(p["symbol"])]
                if len(calls) != 1:
                    return None
                call, = calls
                if (ordinal(call["symbol"]) != ordinal(func.name)
                        or ordinal(call.get("peer", call["symbol"])) != ordinal(peer.name)):
                    return None
                return call

            refs = result.evidence
            if is_slot:
                wrapper = callee(refs, "_ZNSt3__128__invoke_void_return_wrapper")
                if not wrapper:
                    return None
                refs = wrapper["references"]
            callback = callee(refs, "_ZZ")
            if not callback:
                return None
            return dict(callback, wrapper=wrapper["address"] if is_slot else hex(peer.value),
                        wrapper_references=refs)
        if (len(rels) != 1 or rels[0].kind != PC32 or rels[0].addend != -4
                or rels[0].offset != func.value + len(actual) - 4 or actual[-5:] != b"\xe9\0\0\0\0"):
            return None
        prefix = actual[:-5]
        if not expected.startswith(prefix):
            return None
        jump = expected[len(prefix):]
        if not ((len(jump) == 2 and jump[0] == 0xeb) or (len(jump) == 5 and jump[0] == 0xe9)):
            return None
        destination = peer.value + len(expected) + int.from_bytes(jump[1:], "little", signed=True)
        func = rels[0].symbol
        if func.info == 3 and not func.value:
            local = obj.locals.get(func.section, ())
            if len(local) != 1 or local[0].value:
                return None
            func = local[0]
        peers = [t for t in closure_candidates(image, func.name) if t.value == destination]
        if len(peers) != 1:
            return None
        peer = peers[0]
    return None


def closure_table_matches(image, obj, sym, targets, aliases, depth):
    """Identify libc++ 6 __func by the actual call operator in both tables."""
    if depth >= 8 or not sym.name.startswith("_ZTVNSt3__110__function6__funcI") or sym.size != 88:
        return []
    # Two ABI prefix words, two destructor entries, both clone overloads,
    # destroy, destroy_deallocate, operator(), target and target_type.
    slots = [r for r in obj.relocations[sym.section] if r.offset == sym.value + 64]
    if len(slots) != 1 or slots[0].kind != 1 or slots[0].addend:
        return []
    func = slots[0].symbol
    if func.info == 3 and not func.value:
        local = obj.locals.get(func.section, ())
        if len(local) != 1 or local[0].value:
            return []
        func = local[0]
    if func.info != 2 or not func.name.startswith("_Z" + sym.name[4:-1] + "clE"):
        return []
    matches = []
    for target in targets:
        if target.info != sym.info or target.size != sym.size:
            continue
        sec = image.sections[target.section]
        start = target.value - sec.address
        if sec.name != ".data.rel.ro" or not 0 <= start <= sec.size - target.size:
            continue
        address, = Struct("<Q").unpack_from(image.data, sec.offset + start + 64)
        for peer in closure_candidates(image, func.name):
            if (peer.info != 2 or peer.value != address
                    or not peer.name.startswith("_Z" + target.name[4:-1] + "clE")):
                continue
            callback = closure_callback(image, obj, peer, func, aliases, depth)
            if callback:
                matches.append((target, dict(kind="vtable", symbol=sym.name, peer=target.name,
                                             address=hex(target.value), call=hex(address),
                                             callback=callback)))
    return matches


def closure_table(image, obj, sym, targets, aliases, depth):
    """Verify identical callbacks as a group when separate compilation renumbers them."""
    matches = closure_table_matches(image, obj, sym, targets, aliases, depth)
    if not matches:
        return None
    if len(matches) == 1:
        target, proof = matches[0]
        return target.value, proof

    pairs = closure_pairs(obj.vtables, sym, targets)
    if not pairs:
        return None
    chosen = None
    for table, peer in pairs:
        group = closure_table_matches(image, obj, table, [peer], aliases, depth)
        if len(group) != 1:
            return None
        if table == sym:
            chosen = group[0]
    target, proof = chosen
    proof["closure_group_size"] = len(pairs)
    return target.value, proof


def closure_pairs(symbols, sym, targets, key_for=closure_key, *, catalog_operators=False):
    """Require a complete group, identical scope and signature and preserved order.

    Callers independently verify each pair, including all relocations, before
    using this correspondence. Never select a peer by caller displacement.
    """
    key = key_for(sym.name)
    if not key or any(key_for(t.name) != key for t in targets):
        return None
    siblings = [v for name, entries in symbols.items() if key_for(name) == key for v in entries]
    if len(siblings) != len(targets) or sym not in siblings:
        return None

    def ordinal(symbol):
        return int(re.search(r"\$_(\d+?)(?=8__invokeE|\D|$)", symbol.name)[1])

    local = sorted(siblings, key=ordinal)
    peers = sorted(targets, key=ordinal)
    if (len(set(map(ordinal, local))) != len(local)
            or len(set(map(ordinal, peers))) != len(peers)
            or len({p.value for p in peers}) != len(peers)):
        return None
    if len({ordinal(b) - ordinal(a) for a, b in zip(local, peers)}) != 1:
        # Clang numbered QueueNextTech's predicate between two operators
        # in DoTurnActivate. Only the catalog can use this independent
        # pairing. It verifies every body before accepting any sibling.
        if (not catalog_operators or not key.startswith("_ZZ") or "$_clE" not in key
                or key.count("$_") != 1 or any(s.info != 2 or not s.size for s in local)
                or len({s.size for s in local}) != len(local)
                or any(a.size != b.size for a, b in zip(local, peers))):
            return None
    return list(zip(local, peers))


def invoke_target(image, obj, thunk, target, aliases, depth):
    """Verify a relocation to a local lambda thunk through its exact destination.

    A split section forces a long jump. Only identify the callee here, never
    count the thunk itself as matching when its jump encoding differs.
    """
    conversion = thunk.name.startswith("_ZZ") and re.search(r"EN\d+\$_\d+8__invokeE", thunk.name)
    if (thunk.size != 5 or target.size != 2 or target.info != 2 or target.name != thunk.name
            or not (conversion or names_lambda(thunk.name))):
        return None
    code = image.code(target)
    rels = obj.relocations[thunk.section]
    if (code[0] != 0xeb or obj.code(thunk) != b"\xe9\0\0\0\0" or len(rels) != 1
            or rels[0].offset != thunk.value + 1 or rels[0].kind != PC32 or rels[0].addend != -4):
        return None
    op = rels[0].symbol
    if op.info == 3 and not op.value:
        members = obj.locals.get(op.section, ())
        if len(members) != 1 or members[0].value:
            return None
        op = members[0]
    if conversion:
        expected = re.sub(r"EN(\d+\$_\d+)8__invokeE", r"ENK\1clE", thunk.name)
    else:
        # Template wrappers such as ASL::lower_bound at 0x2d53730
        # tail-call a second local instantiation with the same lambda.
        # Require exact names on both sides and a unique local body.
        expected = op.name
        if (not names_lambda(expected) or expected == thunk.name
                or obj.functions.get(expected, ()) != [op]
                or image.functions.get(thunk.name, ()) != [target]):
            return None
    peers = image.functions.get(expected, ())
    if (op.info != 2 or op.name != expected or len(peers) != 1 or peers[0].info != 2
            or target.value + 2 + int.from_bytes(code[1:], "little", signed=True) != peers[0].value):
        return None
    body = compare(image, peers[0], obj, op, aliases, depth + 1)
    if body.status not in ("exact", "relocated"):
        return None
    return target.value, dict(kind="lambda-thunk", symbol=thunk.name, address=hex(target.value),
                              callback=dict(symbol=op.name, address=hex(peers[0].value),
                                            references=body.evidence))


def short_jump_offset(result):
    """Find a single proven tail branch, possibly before a return block."""
    old, new = result.original, result.candidate
    if len(old) < 2 or len(new) != len(old) + 3 or result.unresolved:
        return None
    for off, proof in result.evidence.items():
        if (proof.get("kind") != "function" or not 0 < off < len(old)
                or old[off - 1] != 0xeb or new[off - 1] != 0xe9
                or old[off + 1:] != new[off + 4:]):
            continue
        if off == len(old) - 1:
            return off if old[:off - 1] == new[:off - 1] else None
        # In RemovePortalAtPlot (0x2bd06c0) the null and empty paths
        # branch over the tail call. Verify both destinations explicitly.
        from match_diff import instructions
        prefix = bytearray(old[:off - 1])
        for pos, size, _ in instructions(old, 0):
            if pos >= off - 1:
                break
            if (size == 2 and 0x70 <= old[pos] <= 0x7f
                    and off + 1 <= pos + 2 + old[pos + 1] < len(old) and old[pos + 1] < 125):
                prefix[pos + 1] += 3
        if pos == off - 1 and prefix == new[:off - 1]:
            return off
    return None


def short_tail_jump(result):
    return short_jump_offset(result) is not None


def verify_short_tail(image, common, xp2, result, aliases):
    """Require actual unsplit XP2 bytes and the same independently verified local destination."""
    off = short_jump_offset(result)
    if off is None:
        return None
    members = common.functions.get(xp2.name, ())
    if len(members) != 1:
        return None
    caller, = members
    if (caller.info != xp2.info or caller.size != xp2.size
            or common.sections[caller.section].name != ".text"):
        return None
    # All direct local calls in the same section lose their relocation
    # records as well. Require both compilers' layouts and every target
    # body to agree, independent of the branch displacement.
    local = {}
    for pos, proof in result.evidence.items():
        if proof.get("kind") != "function":
            continue
        width = 1 if pos == off else 4
        if (pos != off and not (0 < pos <= off - 5 and result.original[pos - 1] == 0xe8)):
            return None
        delta = pos + width + int.from_bytes(result.original[pos:pos + width], "little", signed=True)
        siblings = common.functions.get(proof["symbol"], ())
        if (len(siblings) != 1 or siblings[0].info != 2 or siblings[0].section != caller.section
                or siblings[0].value != caller.value + delta or int(proof["address"], 16) != xp2.value + delta):
            return None
        peers = [s for s in image.functions.get(proof["symbol"], ()) if s.value == xp2.value + delta]
        if (len(peers) != 1 or peers[0].info != 2 or peers[0].size != siblings[0].size
                or compare(image, peers[0], common, siblings[0], aliases).status not in ("exact", "relocated")):
            return None
        local[pos] = dict(proof, common_text=True)
    body = compare(image, xp2, common, caller, aliases)
    if (body.status not in ("exact", "relocated") or body.relocations != result.relocations - len(local)
            or local.keys() & body.evidence.keys()):
        return None
    body.evidence.update(local)
    return body


def shared_text_callee(image, obj, sym, peer, aliases, depth, memo=None):
    """Verify a local callee whose tail jump shrinks in the unsplit build.

    For example, adjust_heap at 0x2a558a0 jumps to promote_heap with rel8.
    Require the complete unsplit body to equal XP2. Independently prove every
    split relocation, its original destination and the unsplit symbol there.
    """
    common = getattr(obj, "common_text", None)
    if sym.size != peer.size + 3 or peer.info != 2:
        return None
    # A named local type keeps its mangled name across translation units.
    # Only lambda ordinals can differ between the two symbols.
    if sym.name != peer.name and not (closure_key(sym.name)
                                     and closure_key(sym.name) == closure_key(peer.name)):
        return None
    if common is None:
        # The enclosing method can differ even though a nested call matches
        # once the assembler can encode a short jump (0x2d1b5e0).
        if peer.size >= 2 and obj.code(sym)[-5] == 0xe9 and image.code(peer)[-2] == 0xeb:
            obj.needs_common_text = True
        return None
    entries = common.functions.get(sym.name, ())
    if len(entries) != 1:
        return None
    local, = entries
    if local.info != 2 or local.size != peer.size or common.sections[local.section].name != ".text":
        return None
    # A local helper may also call an exported function before its tail
    # jump (e.g. ASL _Pop_heap_0 calls _Dist_type at 0x240a970). Require
    # the same named PLT calls in both builds, at the same offsets.
    code = bytearray(common.code(local))
    imports, literals = {}, {}
    for r in common.relocations[local.section]:
        off = r.offset - local.value
        if not 0 <= off < local.size:
            continue
        # ListBase's constructor (0x2d66b90) names its allocator before
        # jumping to DoInit. Accept the string only by its full contents.
        if (r.kind == PC32 and r.addend == -4 and 0 < off <= local.size - 4
                and off not in literals and (literal := common.literal(r.symbol))):
            place = peer.value + off + 4
            address = place + DISP.unpack_from(image.code(peer), off)[0]
            if not image.literal_matches(address, literal):
                return None
            literals[off] = literal
            DISP.pack_into(code, off, address - place)
            continue
        if (r.kind != PLT32 or r.addend != -4 or not 0 < off <= local.size - 4
                or code[off - 1] != 0xe8 or off in imports or r.symbol.name not in image.plt):
            return None
        imports[off] = r.symbol.name
        DISP.pack_into(code, off, image.plt[r.symbol.name] - (peer.value + off + 4))
    if code != image.code(peer):
        return None
    split = obj.code(sym)
    references = {}
    shortened = False
    for rel in sorted(obj.relocations[sym.section], key=lambda r: r.offset):
        off = rel.offset - sym.value
        if off in literals:
            if (shortened or rel.kind != PC32 or rel.addend != -4
                    or obj.literal(rel.symbol) != literals.pop(off)):
                return None
            references[off] = dict(kind="literal", symbol=rel.symbol.name)
            continue
        if off in imports:
            if (shortened or rel.kind != PLT32 or rel.addend != -4 or split[off - 1] != 0xe8
                    or imports.pop(off) != rel.symbol.name):
                return None
            references[off] = dict(kind="plt", symbol=rel.symbol.name,
                                   address=hex(image.plt[rel.symbol.name]))
            continue
        if (shortened or rel.kind != PC32 or rel.addend != -4
                or not 0 < off < len(code) or off + 4 > len(split)):
            return None
        if split[off - 1] == 0xe9 and code[off - 1] == 0xeb:
            size = 1
            shortened = True
        elif split[off - 1] == code[off - 1] == 0xe8 and off + 4 <= len(code):
            size = 4
        else:
            return None
        resolved = local_target(image, obj, rel, aliases, depth + 1, peer.value, memo,
                                (sym.name, peer.name))
        if not resolved or resolved[1]["kind"] != "function":
            return None
        target, proof = resolved
        siblings = common.functions.get(proof["symbol"], ())
        delta = off + size + int.from_bytes(code[off:off + size], "little", signed=True)
        if (len(siblings) != 1 or siblings[0].section != local.section or siblings[0].info != 2
                or siblings[0].value != local.value + delta or target != peer.value + delta):
            return None
        references[off] = proof
    if not shortened or imports or literals:
        return None
    return peer.value, dict(kind="function", symbol=sym.name, peer=peer.name,
                            address=hex(peer.value), common_text=True, references=references)


def stable_sort_target(image, obj, sym, targets, aliases, depth):
    """Prove libc++'s mutually recursive sort and sort_move as one pair.

    The comparator and every other dependency must resolve independently.
    Try each possible specialization without consulting the caller, requiring
    the exact displacements of the reciprocal calls in both complete bodies.
    """
    prefix = "_ZNSt3__113__stable_sortI"
    other = "_ZNSt3__118__stable_sort_moveI"

    def companion(table, function):
        if not function.name.endswith("l"):
            return None
        entries = table.get(other + function.name[len(prefix):-1], ())
        if len(entries) == 1 and entries[0].info == 2 and entries[0].size:
            return entries[0]
        return None

    move = companion(obj.functions, sym)
    if not move:
        return None
    proofs = []
    for target in targets:
        peer = companion(image.functions, target)
        if not peer or target.info != 2 or sym.size != target.size or move.size != peer.size:
            continue
        sort_body = compare(image, target, obj, sym, aliases, depth + 1, partner=(move, peer))
        if sort_body.status != "relocated":
            continue
        move_body = compare(image, peer, obj, move, aliases, depth + 1, partner=(sym, target))
        if move_body.status != "relocated":
            continue
        calls = [p for p in sort_body.evidence.values() if p.get("reciprocal")]
        if not calls or not any(p.get("reciprocal") for p in move_body.evidence.values()):
            continue

        def predicates(body):
            return {(p["symbol"], p["address"]) for p in body.evidence.values()
                    if p["kind"] == "function" and p["symbol"].startswith("_ZZ")
                    and "$_clE" in (closure_key(p["symbol"]) or "")}

        if not predicates(sort_body).intersection(predicates(move_body)):
            continue
        for call in calls:
            call["references"] = move_body.evidence
        proofs.append((target.value, dict(kind="function", symbol=sym.name, peer=target.name,
                                          address=hex(target.value), references=sort_body.evidence)))
    return proofs[0] if len(proofs) == 1 else None


def local_algorithm(image, obj, sym, aliases, caller, memo, enclosing):
    """Identify a renamed file-local algorithm by its verified predicate.

    An in-place merge can have the same code as a library algorithm whose
    public interface forbids overlapping ranges (ChooseForRecruiting). The
    two local templates have different names. Require an unambiguous owner
    and the same lambda in the template arguments and the calls in its body.
    Never use the displacement in the caller to find or select a candidate.
    """
    if (not enclosing or enclosing[0] != enclosing[1] or not enclosing[0].startswith("_Z")
            or not sym.name.startswith("_ZN") or not closure_key(sym.name)):
        return None
    owner = enclosing[0]
    originals = image.functions.get(owner, ())
    if (len(originals) != 1 or originals[0].value != caller
            or len(obj.functions.get(owner, ())) != 1):
        return None
    unit = image.unit_file(caller)
    if not unit:
        return None
    # Template substitution indices vary with the enclosing namespace.
    # The separately compiled lambda retains the complete owner signature.
    prefix = "_ZZ" + owner[2:] + "ENK"

    def predicate(name):
        token = re.search(r"\d+\$_\d+", name)
        return prefix + token.group() + "clE"

    local = predicate(sym.name)
    if not any(name.startswith(local) for name in obj.functions):
        return None
    matches = []
    for peer, filename in image.local_files.items():
        if (peer.info != 2 or peer.size != sym.size or filename != unit
                or not peer.name.startswith("_ZN") or not closure_key(peer.name)
                or peer.name in obj.functions or len(image.functions[peer.name]) != 1):
            continue
        target = predicate(peer.name)
        body = compare(image, peer, obj, sym, aliases, 1, memo)
        if body.status != "relocated":
            continue
        refs = [(offset, ref) for offset, ref in body.evidence.items() if ref["kind"] == "function"]
        if not refs or not all(
                offset and body.original[offset - 1] == 0xe8
                and ref["symbol"].startswith(local)
                and ref.get("peer", ref["symbol"]).startswith(target)
                and closure_key(ref["symbol"]) == closure_key(ref.get("peer", ref["symbol"]))
                for offset, ref in refs):
            continue
        matches.append((peer, body))
    if len(matches) != 1:
        return None
    peer, body = matches[0]
    return peer.value, dict(kind="function", symbol=sym.name, peer=peer.name, unit=unit,
                            address=hex(peer.value), references=body.evidence)


def local_target(image, obj, rel, aliases, depth, caller, memo=None, enclosing=None, partner=None):
    """Resolve one local function, constant or vtable using symbol evidence."""
    sym = rel.symbol
    if sym.info == 3 and sym.value == 0:  # STT_SECTION, local binding
        members = obj.locals.get(sym.section, ())
        if len(members) != 1 or members[0].value != 0:
            return None
        sym = members[0]
    if sym.info == 2 and rel.addend == -4 and depth < 12:
        kind = "function"
        ours, theirs = obj.functions, image.functions
    elif sym.info == 1 and sym.name.startswith("_ZTV") and 0 <= rel.addend + 4 < sym.size:
        kind = "vtable"
        ours, theirs = obj.vtables, image.vtables
    elif sym.info == 1 and rel.addend == -4 and sym.name:
        kind = "constant"
        ours, theirs = obj.constants, image.constants
    else:
        return None
    candidates, targets = ours.get(sym.name, ()), theirs.get(sym.name, ())
    if kind == "constant" and enclosing and "$_" in sym.name:
        # A static local in a lambda-specialized template carries the
        # enclosing function's ordinal. Derive its exact XP2 spelling from
        # the pair being compared, never from the displacement or contents.
        local, peer = enclosing
        prefix = "_ZZ" + local[2:] + "E"
        if (local != peer and sym.name.startswith(prefix) and closure_key(local)
                and closure_key(local) == closure_key(peer)):
            targets = theirs.get("_ZZ" + peer[2:] + "E" + sym.name[len(prefix):], ())
    owner = None
    if kind == "constant" and not targets and sym.size == 4 and "CurrentVersion_" in sym.name:
        # Grouped sources use a suffix to avoid clashes between file-local
        # save versions. Recover the original name only in the same namespace
        # and the caller's original DWARF unit, even for a unique spelling.
        version = re.fullmatch(r"(_ZN\w+)L(\d+)(CurrentVersion_\w+)E", sym.name)
        if version and int(version[2]) == len(version[3]):
            owner = image.unit_file(caller)
            if owner:
                peers = theirs.get(version[1] + "L14CurrentVersionE", ())
                targets = [t for t in peers if image.local_files.get(t) == owner]
    if (kind == "function" and len(targets) > 1 and not closure_key(sym.name)
            and all(image.local_files.get(t) for t in targets)):
        owner = image.unit_file(caller)
        if owner:
            targets = [t for t in targets if image.local_files[t] == owner]
    if kind == "constant" and len(targets) > 1:
        owner = image.unit_file(caller)
        if not owner:
            return None
        targets = [t for t in targets if image.local_files.get(t) == owner]
    if len(candidates) != 1 or candidates[0] != sym or not sym.size:
        return None
    if kind == "function" and partner and sym == partner[0]:
        peer = partner[1]
        return peer.value, dict(kind=kind, symbol=sym.name, peer=peer.name,
                                address=hex(peer.value), reciprocal=True)
    if kind in ("function", "vtable") and closure_key(sym.name):
        # Splitting a translation unit can give a later lambda the exact
        # ordinal of an earlier XP2 sibling. Identify the peer from its
        # body or call slot, independently of the caller displacement.
        peers = closure_candidates(image, sym.name)
        if kind == "vtable" and (not targets or len(peers) > 1):
            return closure_table(image, obj, sym, peers, aliases, depth)
        targets = peers
        if kind == "function" and not targets and depth == 0:
            return local_algorithm(image, obj, sym, aliases, caller, memo, enclosing)
    if kind == "function":
        if len(targets) == 1 and targets[0].size != sym.size:
            # A template thunk can itself be the destination of a short
            # jump (e.g. 0x2870c90 to 0x2870ca0). Its caller needs the full
            # common-text proof, including the next jump's destination.
            if getattr(obj, "common_text", None) is not None:
                proof = shared_text_callee(image, obj, sym, targets[0], aliases, depth, memo)
                return proof or invoke_target(image, obj, sym, targets[0], aliases, depth)
            return (invoke_target(image, obj, sym, targets[0], aliases, depth)
                    or shared_text_callee(image, obj, sym, targets[0], aliases, depth, memo))
        # EASTL sort specializes adjust_heap for several comparators in
        # ApplyWarWeariness. The short jump to promote_heap is identical
        # across siblings. Only one may have the proven comparator and
        # promote_heap at the required relative positions in both builds.
        if len(targets) > 1 and closure_key(sym.name) and all(
                t.size + 3 == sym.size for t in targets):
            proofs = [proof for t in targets
                      if (proof := shared_text_callee(image, obj, sym, t, aliases, depth, memo))]
            return proofs[0] if len(proofs) == 1 else None
        if sym.name.startswith("_ZNSt3__113__stable_sortI") and closure_key(sym.name):
            proof = stable_sort_target(image, obj, sym, targets, aliases, depth)
            if proof:
                return proof
        # Require one matching body even after filtering by compilation unit.
        # Never use the caller displacement to disambiguate.
        matches = []
        for target in targets:
            if target.info != sym.info or target.size != sym.size:
                continue
            nested = compare(image, target, obj, sym, aliases, depth + 1, memo)
            if nested.status in ("exact", "relocated"):
                matches.append((target, nested))
        if not matches:
            return None
        if len(matches) > 1:
            # Distinct lambdas can have identical predicates, copy constructors,
            # or cleanup for the same captured weak_ptr (e.g. 0x23c7550).
            # Require the full group of each ABI entry, including D2 destructors.
            key = closure_key(sym.name)
            if not key or not key.startswith("_ZZ") or not (
                    "C2E" in key or "$_clE" in key or key.endswith("$_D2Ev")):
                return None
            pairs = closure_pairs(obj.functions, sym, targets)
            if not pairs:
                return None
            for local, peer in pairs:
                if local.info != 2 or peer.info != 2 or not local.size or local.size != peer.size:
                    return None
                check = compare(image, peer, obj, local, aliases, depth + 1, memo)
                if check.status not in ("exact", "relocated"):
                    return None
                if local == sym:
                    target, nested = peer, check
        else:
            target, nested = matches[0]
    else:
        if len(targets) != 1 or targets[0].info != sym.info or targets[0].size != sym.size:
            return None
        target = targets[0]
        if kind == "constant":
            sec = obj.sections[sym.section]
            if (sec.kind != 1 or sec.name != ".rodata." + sym.name or sym.value or
                    sec.size != sym.size or obj.relocations.get(sym.section) or
                    image.sections[target.section].name != ".rodata" or
                    not image.literal_matches(target.value, obj.data[sec.offset:sec.offset + sec.size])):
                return None
    proof = dict(kind=kind, symbol=sym.name, address=hex(target.value))
    if target.name != sym.name:
        proof["peer"] = target.name
    if owner:
        proof["unit"] = owner
    if kind == "function":
        proof["references"] = nested.evidence
    return target.value, proof


def string_table(image, obj, candidate, rel, address, caller):
    """Verify each absolute string relocation against a linked RELATIVE entry."""
    index = rel.symbol.section
    table = obj.sections[index]
    if table.name.startswith(".data.rel.ro._ZN"):
        # A namespace-scope array (e.g. AI::Control::progressNames) has
        # its own internal symbol. Verify its identity, span and contents.
        name = table.name.removeprefix(".data.rel.ro.")
        original = image.relro_objects.get(name, ())
        rebuilt = obj.relro_objects.get(name, ())
        if len(original) > 1:
            # Each unit has its own copy of a static array in a header, such as
            # ACTION_STATE_NAMES. Only accept the one in the caller's unit.
            owner = image.unit_file(caller)
            original = [t for t in original if owner and image.local_files.get(t) == owner]
        if (len(original) != 1 or len(rebuilt) != 1
                or original[0].value != address or original[0].size != table.size
                or rebuilt[0].section != index or rebuilt[0].value or rebuilt[0].size != table.size):
            return None
    elif table.name != ".data.rel.ro..Lswitch.table." + candidate.name:
        # Itanium local name _ZZ<enclosing encoding>E<source name>.
        prefix = ".data.rel.ro._ZZ" + candidate.name[2:] + "E"
        if not candidate.name.startswith("_Z") or not table.name.startswith(prefix):
            return None
        name = re.fullmatch(r"([1-9][0-9]*)([a-zA-Z_][a-zA-Z0-9_]*)", table.name[len(prefix):])
        if not name or int(name[1]) != len(name[2]):
            return None
    entries = obj.relocations.get(index, ())
    if (table.kind != 1 or not table.size or table.size != len(entries) * 8
            or address % 8 or rel.addend != -4 or rel.symbol.value):
        return None
    for i, entry in enumerate(sorted(entries, key=lambda r: r.offset)):
        sym = entry.symbol
        if (entry.kind != 1 or entry.offset != 8 * i or sym.info != 3 or sym.value
                or not 0 < sym.section < len(obj.sections)):
            return None
        sec = obj.sections[sym.section]
        if (sec.kind != 1 or not sec.flags & 32 or sec.stride != 1
                or not 0 <= entry.addend < sec.size):
            return None
        string = obj.literal(sym._replace(value=entry.addend))
        target = image.string_pointers.get(address + entry.offset)
        if not string or target is None or not image.literal_matches(target, string):
            return None
    return dict(kind="switch-strings", symbol=table.name, address=hex(address), entries=len(entries))


def jump_table(image, original, obj, candidate, rel, address):
    """Check all PC-relative case destinations against the linked read-only section.

    A function's switches share one section, so a reference may start at a later
    table. ADDRESS is always the start of the section."""
    sym = rel.symbol
    sec = obj.sections[sym.section]
    start = rel.addend + 4
    if (sym.info != 3 or sym.value or start % 4 or not 0 <= start < sec.size or sec.kind != 1
            or sec.name != ".rodata." + candidate.name or not sec.size or sec.size % 4
            or address % 4 or candidate.size != original.size):
        return None
    entries = obj.relocations.get(sym.section, ())
    if len(entries) * 4 != sec.size:
        return None
    # Each entry is S + A - P where P is the address of the entry, not
    # the table base. Clang folds the entry's byte offset into the addend.
    linked = bytearray()
    for entry in sorted(entries, key=lambda item: item.offset):
        if (entry.kind != PC32 or entry.offset != len(linked) or entry.symbol.info != 3
                or entry.symbol.section != candidate.section or entry.symbol.value):
            return None
        offset = entry.addend - entry.offset - candidate.value
        if not 0 <= offset < candidate.size:
            return None
        displacement = original.value + offset - address
        if not -(1 << 31) <= displacement < (1 << 31):
            return None
        linked.extend(DISP.pack(displacement))
    if image.literal_matches(address, linked):
        return dict(kind="jump-table", symbol=sec.name, address=hex(address), entries=len(entries))
    return None


def compare(image, original, obj, candidate, aliases=None, depth=0, memo=None, partner=None):
    """Relocate candidate bytes at the original RVA. Never wildcard unknown fixups."""
    expected = image.code(original)
    actual = bytearray(obj.code(candidate))
    unknown = {}
    evidence = {}
    variants = {}
    count = 0
    for rel in obj.relocations[candidate.section]:
        off = rel.offset - candidate.value
        if not 0 <= off < len(actual):
            continue
        count += 1
        name = rel.symbol.name
        place = original.value + off
        target = None
        if rel.kind == PLT32:
            target = image.plt.get(name)
            if target is None and aliases and name in aliases:
                peer, source = aliases[name]
                if source != "candidate" or not rel.symbol.section or shared_span(obj.functions, name, peer):
                    target = image.plt[peer]
                    evidence[off] = dict(kind="alias", symbol=name, peer=peer, source=source)
        elif rel.kind in (GOTPCREL, 41, 42):  # Also GOTPCRELX and REX_GOTPCRELX
            target = image.got.get(name)
        elif rel.kind == PC32:
            if rel.addend == -4 and off + 4 <= len(expected) and (literal := obj.literal(rel.symbol)):
                addr = place - rel.addend + DISP.unpack_from(expected, off)[0]
                if image.literal_matches(addr, literal):
                    target = addr
            elif (rel.symbol.info == 3 and off + 4 <= len(expected)
                  and 0 < rel.symbol.section < len(obj.sections)
                  and obj.sections[rel.symbol.section].name.startswith((".data.rel.ro..Lswitch.table.", ".data.rel.ro._ZZ", ".data.rel.ro._ZN"))):
                addr = place + 4 + DISP.unpack_from(expected, off)[0]
                proof = string_table(image, obj, candidate, rel, addr, original.value)
                if proof:
                    target, evidence[off] = addr, proof
            elif (rel.symbol.info == 3 and not rel.symbol.value and rel.addend == -4
                  and off + 4 <= len(expected) and 0 < rel.symbol.section < len(obj.sections)
                  and (sec := obj.sections[rel.symbol.section]).name == ".rodata..Lswitch.table." + candidate.name):
                # A switch returning constants indexes a value table. Check the
                # entire immutable section, including default entries between cases.
                addr = place + 4 + DISP.unpack_from(expected, off)[0]
                if (sec.kind == 1 and sec.flags == 2 and sec.size > 0
                        and sec.offset + sec.size <= len(obj.data)
                        and not obj.relocations.get(rel.symbol.section)
                        and image.literal_matches(addr, obj.data[sec.offset:sec.offset + sec.size])):
                    target = addr
                    evidence[off] = dict(kind="switch-values", symbol=sec.name, address=hex(addr), size=sec.size)
            elif (rel.symbol.info == 3 and off + 4 <= len(expected)
                  and obj.sections[rel.symbol.section].name == ".rodata." + candidate.name):
                addr = place - rel.addend + DISP.unpack_from(expected, off)[0]
                proof = jump_table(image, original, obj, candidate, rel, addr)
                if proof:
                    target, evidence[off] = addr, proof
            elif rel.symbol.info == 3 and obj.sections[rel.symbol.section].kind == 8:
                target = obj.bss_target(image, rel.symbol, original.value)
            elif (rel.symbol.info == 3 and obj.sections[rel.symbol.section].name.startswith(".data.")
                  and not obj.sections[rel.symbol.section].name.startswith(".data.rel.")):
                target = obj.data_target(image, rel.symbol)
            elif (name == "__dso_handle" and rel.symbol.info == 16 and not rel.symbol.section
                  and rel.addend == -4):
                target = image.dso_handle
            elif name and rel.symbol.info >> 4 and len(image.functions.get(name, ())) == 1:
                target = image.functions[name][0].value
            elif not rel.symbol.info >> 4:
                # Recursive sorts can reference the same local helper many
                # times. Only reuse completed proofs in this comparison tree.
                # Caller selects the DWARF unit and depth bounds recursion.
                # The displacement is still checked separately at every site.
                if memo is None:
                    memo = {}
                enclosing = (candidate.name, original.name)
                key = (original.value, depth, rel.symbol, rel.addend, enclosing, partner)
                if key not in memo:
                    memo[key] = local_target(image, obj, rel, aliases, depth, original.value,
                                             memo, enclosing, partner)
                resolved = memo[key]
                if resolved:
                    target, evidence[off] = resolved
        if target is None or off + 4 > len(actual):
            # Demangling hides C1/C2 and D1/D2. Report a suspected peer only
            # when XP2 actually calls its stub at this offset.
            if rel.kind == PLT32 and off + 4 <= len(expected):
                peer = abi_peer(name)
                dest = place - rel.addend + DISP.unpack_from(expected, off)[0]
                if peer and image.plt.get(peer) == dest:
                    variants[off] = dict(symbol=name, peer=peer)
            label = name
            if not label and rel.symbol.section < len(obj.sections):
                label = obj.sections[rel.symbol.section].name
            unknown[off] = f"reloc {rel.kind} {label} {rel.addend:+d}"
            # A moved LEA cannot prove its target at the original offset. Show
            # the candidate string without accepting the relocation.
            if (rel.kind == PC32 and rel.addend == -4 and name.startswith(".L.str")
                    and (literal := obj.literal(rel.symbol)) and len(literal) <= 512
                    and re.fullmatch(rb"[\x20-\x7e\t\r\n]*\0", literal)):
                unknown[off] += " " + json.dumps(literal[:-1].decode("ascii"))
        else:
            DISP.pack_into(actual, off, target + rel.addend - place)
    status = "different"
    if actual == expected and not unknown:
        status = "relocated" if count else "exact"
    elif unknown and len(expected) == len(actual):
        # A known difference is conclusive even if other references are unresolved.
        if all(a == b or any(i - j in unknown for j in range(4))
               for i, (a, b) in enumerate(zip(expected, actual))):
            status = "unresolved"
    return Comparison(status, expected, bytes(actual), count, unknown, evidence, variants)
