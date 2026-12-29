"""Read large Clang 6 objects with ELF extended section numbering."""
from collections import defaultdict
from struct import unpack_from

from match_elf import Object, RELA, SECTION, Section, Relocation


class ExtendedObject(Object):
    """Provide the same indexes used by the ordinary XP2 relocation checker."""

    def __init__(self, path):
        self.data = data = path.read_bytes()
        if data[:6] != b'\x7fELF\x02\x01' or unpack_from('<HH', data, 16) != (1, 62):
            raise ValueError('expected little endian ELF64 x86-64 object')
        offset, = unpack_from('<Q', data, 40)
        stride, count, strings = unpack_from('<HHH', data, 58)
        zero = SECTION.unpack_from(data, offset)
        count = count or zero[5]
        if strings == 0xffff:
            strings = zero[6]
        if stride != SECTION.size or not 0 < strings < count:
            raise ValueError('invalid section table')
        names = SECTION.unpack_from(data, offset + stride * strings)[4]
        headers = SECTION.iter_unpack(data[offset:offset + stride * count])
        self.sections = [Section(self.string(names + h[0]), *h[1:]) for h in headers]
        self.named = {s.name: s for s in self.sections}
        self.functions, self.vtables, self.bss = (defaultdict(list) for _ in range(3))
        self.initialized, self.constants, self.relro_objects = (defaultdict(list) for _ in range(3))
        self.locals, self.relocations = defaultdict(list), defaultdict(list)
        symbols = list(self.symbols(self.named['.symtab']))
        for sym in symbols:
            if not sym.section or not sym.size:
                continue
            sec = self.sections[sym.section]
            if sym.info in (1, 2) and sym.name:
                self.locals[sym.section].append(sym)
            if sym.info & 15 == 2:
                self.functions[sym.name].append(sym)
            elif sym.info & 15 == 1 and sym.name.startswith('_ZTV'):
                self.vtables[sym.name].append(sym)
            elif sym.info == 1 and sym.name:
                if sec.kind == 8:
                    self.bss[sym.name].append(sym)
                elif sec.name in ('.data', '.data.' + sym.name):
                    self.initialized[sym.name].append(sym)
                elif sec.name in ('.data.rel.ro', '.data.rel.ro.' + sym.name):
                    self.relro_objects[sym.name].append(sym)
                elif sec.name.startswith('.rodata'):
                    self.constants[sym.name].append(sym)
        for sec in self.sections:
            if sec.kind == 9 or (sec.kind == 4 and self.sections[sec.link].name != '.symtab'):
                raise ValueError('unsupported relocation table')
            if sec.kind == 4:
                self.relocations[sec.info].extend(
                    Relocation(pos, info & 0xffffffff, symbols[info >> 32], addend)
                    for pos, info, addend in self.entries(sec, RELA))

    def symbols(self, section):
        indices = self.named.get('.symtab_shndx')
        for i, sym in enumerate(super().symbols(section)):
            if sym.section == 0xffff:
                if not indices or indices.kind != 18 or i * 4 >= indices.size:
                    raise ValueError('missing extended section index')
                index, = unpack_from('<I', self.data, indices.offset + 4 * i)
                sym = sym._replace(section=index)
            elif sym.section >= 0xff00:
                # Reserved indexes such as SHN_ABS do not designate sections.
                sym = sym._replace(section=0)
            yield sym
