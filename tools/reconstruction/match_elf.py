"""Compare Clang x86-64 ET_REL functions at their pinned XP2 ELF addresses."""
from collections import defaultdict
from dataclasses import dataclass
import hashlib
import mmap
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
        for sym in self.symbols(self.named[".symtab"]):
            if sym.info & 15 == 2 and sym.size and 0 < sym.section < count:
                self.functions[sym.name].append(sym)
            elif (sym.info == 1 and sym.name and sym.size and 0 < sym.section < count
                  and self.sections[sym.section].kind == 8):  # local STT_OBJECT, SHT_NOBITS
                self.bss[sym.name].append(sym)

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
        # Resolve through the actual GOT slots, including the short .plt.got stubs.
        dyn = list(self.symbols(self.named[".dynsym"]))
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


def compare(image, original, obj, candidate):
    """Relocate candidate bytes at the original RVA. Never wildcard unknown fixups."""
    expected = image.code(original)
    actual = bytearray(obj.code(candidate))
    unknown = {}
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
        elif rel.kind in (GOTPCREL, 41, 42):  # Also GOTPCRELX and REX_GOTPCRELX
            target = image.got.get(name)
        elif rel.kind == PC32:
            if rel.addend == -4 and off + 4 <= len(expected) and (literal := obj.literal(rel.symbol)):
                addr = place - rel.addend + DISP.unpack_from(expected, off)[0]
                if image.literal_matches(addr, literal):
                    target = addr
            elif rel.symbol.info == 3:
                target = obj.bss_target(image, rel.symbol)
            elif name and rel.symbol.info >> 4 and len(image.functions.get(name, ())) == 1:
                target = image.functions[name][0].value
        if target is None or off + 4 > len(actual):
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
    return Comparison(status, expected, bytes(actual), count, unknown)
