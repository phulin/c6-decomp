"""Compare Clang x86-64 ET_REL functions at their pinned XP2 ELF addresses."""
from collections import defaultdict
from dataclasses import dataclass
import hashlib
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
        self.local_files = {}
        filename = None
        self.vtables = defaultdict(list)
        table = ".dynsym" if kind == 2 else ".symtab"
        for sym in self.symbols(self.named[table]):
            if sym.info == 4:  # STB_LOCAL, STT_FILE
                filename = sym.name.rsplit("/", 1)[-1]
            if not sym.size or not 0 < sym.section < count:
                continue
            if sym.info & 15 == 2:
                self.functions[sym.name].append(sym)
            elif sym.info & 15 == 1 and sym.name.startswith("_ZTV"):
                self.vtables[sym.name].append(sym)
            elif sym.info == 1 and sym.name and self.sections[sym.section].kind == 8:
                self.bss[sym.name].append(sym)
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

    def bss_target(self, image, sym):
        # Accept a section reference only for a uniquely named whole object.
        if sym.info != 3 or sym.value or not 0 < sym.section < len(self.sections):
            return None
        sec = self.sections[sym.section]
        if sec.kind != 8 or not sec.name.startswith(".bss."):
            return None
        name = sec.name[5:]
        local = self.bss.get(name, ())
        original = image.bss.get(name, ())
        if len(local) != 1 or len(original) != 1:
            return None
        obj, target = local[0], original[0]
        if (obj.section != sym.section or obj.value or obj.size != sec.size or
                target.size != obj.size or image.sections[target.section].name != ".bss"):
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
        if sec.flags & 32 and sec.stride == 1:
            end = self.data.find(b"\0", pos, sec.offset + sec.size)
            return self.data[pos:end + 1] if end >= pos else None
        if not sec.flags & 32 and 0 < sec.stride <= sec.size - sym.value:
            return self.data[pos:pos + sec.stride]
        return None


class Image(Elf):
    def __init__(self, path, digest):
        with path.open("rb") as f:
            data = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
        if hashlib.sha256(data).hexdigest() != digest:
            data.close()
            raise ValueError("wrong XP2 image SHA-256")
        super().__init__(data, 3)
        self.path = path
        self.units = {}
        # Resolve through the actual GOT slots, including the short .plt.got stubs.
        dyn = list(self.symbols(self.named[".dynsym"]))
        self.imports = {sym.name for sym in dyn if not sym.section}
        slots = {}
        self.got = {}
        self.plt = {}
        self.labels = {}
        for table in (".rela.dyn", ".rela.plt"):
            for address, info, _ in self.entries(self.named[table], RELA):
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

    def unit_file(self, address):
        """Use the caller's original compilation unit, independent of its operands."""
        if address not in self.units:
            try:
                listing = subprocess.check_output(
                    ["llvm-dwarfdump-18", f"--lookup={address:#x}", self.path], text=True)
            except (OSError, subprocess.CalledProcessError):
                listing = ""
            unit = listing.split("DW_TAG_subprogram", 1)[0]
            match = re.search(r'DW_TAG_compile_unit.*?DW_AT_name\s+\("([^"]+)"\)', unit, re.S)
            self.units[address] = match[1].rsplit("/", 1)[-1] if match else None
        return self.units[address]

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


def local_target(image, obj, rel, aliases, depth, caller):
    """Resolve one local function, constant or vtable using symbol evidence."""
    sym = rel.symbol
    if sym.info == 3 and sym.value == 0:  # STT_SECTION, local binding
        members = obj.locals.get(sym.section, ())
        if len(members) != 1 or members[0].value != 0:
            return None
        sym = members[0]
    if sym.info == 2 and rel.addend == -4 and depth < 8:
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
    owner = None
    if kind == "constant" and len(targets) > 1:
        owner = image.unit_file(caller)
        if not owner:
            return None
        targets = [t for t in targets if image.local_files.get(t) == owner]
    if len(candidates) != 1 or candidates[0] != sym or not sym.size:
        return None
    if kind == "function":
        # File-local helpers can share a name across compilation units. Only
        # use the helper body to disambiguate, never the caller displacement.
        matches = []
        for target in targets:
            if target.info != sym.info or target.size != sym.size:
                continue
            nested = compare(image, target, obj, sym, aliases, depth + 1)
            if nested.status in ("exact", "relocated"):
                matches.append((target, nested))
                if len(matches) > 1:
                    return None
        if not matches:
            return None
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
    if owner:
        proof["unit"] = owner
    if kind == "function":
        proof["references"] = nested.evidence
    return target.value, proof


def compare(image, original, obj, candidate, aliases=None, depth=0):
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
            elif rel.symbol.info == 3 and obj.sections[rel.symbol.section].kind == 8:
                target = obj.bss_target(image, rel.symbol)
            elif name and rel.symbol.info >> 4 and len(image.functions.get(name, ())) == 1:
                target = image.functions[name][0].value
            elif not rel.symbol.info >> 4:
                resolved = local_target(image, obj, rel, aliases, depth, original.value)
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
