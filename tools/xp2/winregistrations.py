"""Read XP2 registrations, factories and virtual methods without using a linker map."""
import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path
import re
import struct
import sys

import cmp
import cmp2

# Only the local PE reader is needed here, never the map or the alignment.
import pd

FACTORY = re.compile(r'\?\?_7\?\$(\w+)Factory@V(\w+@\w+)@GameEffects@@@Factories@GameEffects@@6B@$')
# The four factory interfaces have different GetTypeName and Create slots.
INTERFACES = {'EFFECT': (2, 5), 'COLLECTION': (2, 4),
              'REQUIREMENT': (1, 3), 'REQUIREMENTSET': (1, 3)}
I32 = struct.Struct('<i')
U64 = struct.Struct('<Q')


@dataclass(frozen=True)
class Registration:
    label: str
    initializer: int
    register: int
    factory: int
    create: int
    instance: int | None
    source: str


@dataclass(frozen=True)
class Method:
    label: str
    role: str
    table: str
    address: int
    slot: int
    symbol: str
    target: int
    code_match: bool | None


class Catalog:
    def __init__(self):
        self.entries = {}
        self.methods = []
        self.tables = {}

    def bindings(self):
        """Keep aliases, but never choose between conflicting addresses for one name."""
        targets = defaultdict(set)
        for m in self.methods:
            targets[m.symbol].add(m.target)
        return {n: next(iter(z)) for n, z in targets.items() if len(z) == 1}

    def report(self):
        print('XP2 registrations', len(self.entries), dict(Counter(e.source for e in self.entries.values())))
        for role in ('factory', 'instance'):
            ms = [m for m in self.methods if m.role == role]
            print(role, len({m.table for m in ms}), 'tables,', len({m.symbol for m in ms}),
                  'method names,', len({m.target for m in ms}), 'distinct addresses')


class Image:
    def __init__(self, image, base, sections, ends):
        self.image = image
        self.base = base
        self.ends = ends
        bounds = {name: (a, a + size) for name, a, size, *_ in sections}
        self.start, self.end = bounds[b'.text']
        self.data, self.limit = bounds[b'.rdata']

    def pointer(self, p):
        if self.data <= p <= self.limit - 8 and p % 8 == 0:
            return U64.unpack_from(self.image, p)[0] - self.base
        return -1

    def relative(self, p):
        return p + 4 + I32.unpack_from(self.image, p)[0]

    def table(self, p, count):
        return count > 0 and all(self.start <= self.pointer(p + 8*i) < self.end for i in range(count))

    def registrations(self):
        # The CRT initializer array is the longest run of pointers into the
        # startup code. No positions within the array are assigned to types.
        runs = []
        for p in range(self.data, self.limit, 8):
            if self.start <= self.pointer(p) < self.start + 0x14000:
                if not runs or runs[-1][-1] + 8 != p:
                    runs.append([])
                runs[-1].append(p)
        img = self.image
        for p in max(runs, key=len, default=[]):
            init = self.pointer(p)
            if img[init] != 0xe9:
                continue
            register = self.relative(init + 1)
            # Register<T> allocates a factory and stores its vptr in [rdi].
            if not self.start <= register <= self.end - 48:
                continue
            if (img[register+20:register+27] != b'\x48\x8b\xf8\x48\x85\xc0\x74'
                    or img[register+28:register+31] != b'\x48\x8d\x05'):
                continue
            factory = self.relative(register+31)
            for slot in (1, 2):
                getter = self.pointer(factory + slot*8)
                if not self.start <= getter <= self.end - 8:
                    continue
                if img[getter:getter+3] != b'\x48\x8d\x05' or img[getter+7] != 0xc3:
                    continue
                s = self.relative(getter+3)
                if not self.data <= s < self.limit:
                    continue
                match = re.match(rb'([A-Z]+)_[A-Z0-9_]+\x00', img[s:s+256])
                if not match:
                    continue
                kind = match[1].decode()
                if kind not in INTERFACES or INTERFACES[kind][0] != slot:
                    continue
                if slot == 2 and (img[register+35:register+38] != b'\x48\x8d\x0d'
                                  or self.relative(register+38) != s):
                    continue
                create_slot = INTERFACES[kind][1]
                if self.table(factory, create_slot+1):
                    yield match[0][:-1].decode(), init, register, factory, self.pointer(factory+8*create_slot)
                break

    def explicit_store(self, create):
        # Two forms of the final vptr store in XP2's inlined constructors.
        # The allocation header's separate vptr goes into [rbx], not [rax]/[rsi].
        body = self.image[create:self.ends.get(create, create)]
        candidates = set()
        for m in re.finditer(rb'\x48\x8d(?:\x0d....\x48\x89\x08|\x05....\x48\x8d\x8e....\x48\x89\x06)',
                             body, re.DOTALL):
            p = self.relative(create + m.start() + 3)
            if self.table(p, 8):
                candidates.add(p)
        if len(candidates) == 1:
            return next(iter(candidates))

    def matches(self, start, definition):
        if definition is None:
            return None
        code, relocs = definition
        return bool(code) and cmp.mask(code, relocs) == cmp.mask(self.image[start:start+len(code)], relocs)

    def instance_table(self, create, name, table, functions):
        # Use the object's actual named relocations only after checking its
        # instructions. Some Create implementations call an out-of-line constructor.
        def references(start, symbol, depth):
            definition = functions.get(symbol)
            if not self.matches(start, definition):
                return set()
            code, relocs = definition
            found = set()
            for off, kind, target, *_ in relocs:
                if kind != 4 or code[off:off+4] != bytes(4):
                    continue
                a = self.relative(start+off)
                if target == table and self.table(a, 1):
                    found.add((a, depth))
                elif (not depth and target.startswith(('??0', '??$?0')) and code[off-1] == 0xe8
                      and self.start <= a < self.end):
                    found.update(references(a, target, 1))
            return found

        options = references(create, name, 0)
        if len(options) == 1:
            address, depth = next(iter(options))
            return address, 'constructor' if depth else 'Create'
        if not options:
            address = self.explicit_store(create)
            if address is not None:
                return address, 'vptr store'
        return None, 'unresolved'


def factory_types(tables, functions, literals):
    types = {}
    for name, slots in tables.items():
        match = FACTORY.fullmatch(name)
        if not match:
            continue
        members = dict(slots)
        getter, create = INTERFACES[match[1].upper()]
        g = members[getter*8]
        c = members[create*8]
        if not g.startswith('?GetTypeName@') or not c.startswith('?Create@'):
            raise ValueError(f'changed factory interface {name}')
        code, relocs = functions[g]
        if len(relocs) != 1 or code != bytes.fromhex('488d0500000000c3'):
            continue
        label = literals[relocs[0][2]].rstrip(b'\0').decode('ascii')
        if label in types:
            raise ValueError(f'duplicate compiled factory {label}')
        types[label] = name, '??_7' + match[2] + "@GameEffects@@6B@", c
    return types


def collect(dll, obj):
    img, fn, sections = pd.load(dll)
    with Path(dll).open('rb') as f:
        header = f.read(4096)
    pe = struct.unpack_from('<I', header, 60)[0]
    view = Image(img, U64.unpack_from(header, pe+48)[0], sections, dict(fn))
    tables = cmp2.vtabs(obj)
    functions = {n: (c, r) for n, c, r, _ in cmp.objfuncs(obj)[1]}
    types = factory_types(tables, functions, cmp2.lits(obj))
    catalog = Catalog()

    def add(label, role, name, address):
        slots = tables[name]
        if sorted(o for o, _ in slots) != list(range(0, len(slots)*8, 8)) or not view.table(address, len(slots)):
            raise ValueError(f'invalid {role} table for {label}')
        if catalog.tables.setdefault(name, address) != address:
            raise ValueError(f'conflicting table {name}')
        for off, symbol in slots:
            target = view.pointer(address + off)
            catalog.methods.append(Method(label, role, name, address, off//8, symbol, target,
                                          view.matches(target, functions.get(symbol))))

    for label, init, register, factory, create in view.registrations():
        if label in catalog.entries:
            raise ValueError(f'duplicate registration {label}')
        if label in types:
            ft, it, ctor = types[label]
            add(label, 'factory', ft, factory)
            instance, source = view.instance_table(create, ctor, it, functions)
            if instance is not None:
                add(label, 'instance', it, instance)
        else:
            # Keep addresses even for types missing from the reconstruction.
            # Do not invent decorated names or a slot layout for them.
            instance = view.explicit_store(create)
            source = 'no compiled class'
        catalog.entries[label] = Registration(label, init, register, factory, create, instance, source)
    if not catalog.entries:
        raise ValueError('no XP2 factory registrations detected')
    return catalog


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('label', nargs='?', help='part of a registered type name')
    args = parser.parse_args()
    result = collect(cmp.DLL['new'], Path('obj6/_unit_all.cpp.obj'))
    result.report()
    if args.label:
        for label, entry in result.entries.items():
            if args.label.upper() not in label:
                continue
            instance = hex(entry.instance) if entry.instance is not None else '?'
            print(f'{label}  register {entry.register:#x}  factory {entry.factory:#x}'
                  f'  Create {entry.create:#x}  instance {instance}  [{entry.source}]')
            for m in result.methods:
                if m.label == label:
                    print(f'  {m.role:8} {m.slot:2}  {m.target:#010x}  {m.symbol}')
