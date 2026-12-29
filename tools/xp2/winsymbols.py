"""Map MSVC names to addresses in the current XP2 image and audit individual operands.

All image locations are RVAs. Old map keys are identifiers only. Evidence from
a caller is counted once per actual DLL body, including across folded aliases.
"""
import argparse
import bisect
from collections import Counter, defaultdict
from dataclasses import dataclass
import hashlib
from pathlib import Path
import re
import shutil
import sqlite3
import struct
import subprocess
import tempfile

import cmp
import winrefs

DATABASE = Path('matches/windows-symbols.sqlite')
I32 = struct.Struct('<i')
U32 = struct.Struct('<I')
U64 = struct.Struct('<Q')


@dataclass(frozen=True, slots=True)
class Operand:
    offset: int
    kind: int
    name: str
    address: int
    addend: int
    local: int | None = None
    same_section: bool = False


def decode(image, start, code, reloc, tls):
    """Invert an AMD64 linker fixup. Return the symbol base, before the addend."""
    offset, kind, name, value, same = reloc
    if not (0 <= start <= len(image) - len(code) and 0 <= offset <= len(code) - 4):
        raise ValueError(f'out of range operand in {start:#x} at {offset}')
    addend, = I32.unpack_from(code, offset)
    pos = start + offset
    if 4 <= kind <= 9:  # REL32, REL32_1 through REL32_5
        address = pos + kind + I32.unpack_from(image, pos)[0] - addend
    elif kind == 3:  # ADDR32NB, including relative jump table entries
        address = U32.unpack_from(image, pos)[0] - addend
    elif kind == 11 and tls is not None and name == '_Init_thread_epoch':  # SECREL
        address = tls + U32.unpack_from(image, pos)[0] - addend
    else:
        return Operand(offset, kind, name, -1, addend)
    local = start + value if same and name.startswith('$') and value < len(code) else None
    return Operand(offset, kind, name, address, addend, local, same)


def literal(name, pool):
    if name in pool:
        return pool[name]
    if re.fullmatch('__xmm@[0-9a-fA-F]{32}', name):
        return bytes.fromhex(name[6:])[::-1]
    if name.startswith('??_R0') and name.endswith('@8'):
        # The name in an MSVC TypeDescriptor follows two pointers.
        return b'.' + name[5:-2].encode('latin1') + b'\0'
    return None


def literal_status(image, address, name, data):
    if name.startswith('??_R0'):
        address += 16
    if address < 0 or not data or address + len(data) > len(image):
        return 'different literal'
    if image[address:address+len(data)] == data:
        return 'literal'
    if name.startswith('??_R0') and b'lambda_' in data:
        return 'generated type name'
    if data.startswith(b'../'):
        end = image.find(b'\0', address, address + 1024)
        if end >= 0:
            actual = image[address:end].replace(b'\\', b'/').lower()
            relative = data.rstrip(b'\0').rsplit(b'../', 1)[-1].replace(b'\\', b'/').lower()
            if relative and actual.endswith(b'/' + relative):
                return 'source path differs'
    return 'different literal'


def pe_symbols(path, image):
    """Read imports, their executable jump stubs, and the PE thread-local directory."""
    with path.open('rb') as f:
        h = f.read(4096)
    pe = U32.unpack_from(h, 60)[0] + 24
    if struct.unpack_from('<H', h, pe)[0] != 0x20b:
        raise ValueError('expected PE32+')
    base = U64.unpack_from(h, pe + 24)[0]
    tlsdir = U32.unpack_from(h, pe + 112 + 8 * 9)[0]
    targets = winrefs.imports(path, image)
    fixed = {s: (next(iter(z)), 'import') for s, z in targets.items() if len(z) == 1}
    fixed['__ImageBase'] = 0, 'image base'
    slots = {a: s[6:] for s, (a, _) in fixed.items() if s.startswith('__imp_')}
    text = U32.unpack_from(h, pe + 20)[0]
    text_end = text + U32.unpack_from(h, pe + 4)[0]
    thunks = defaultdict(set)
    for m in re.finditer(b'\xff\x25', image[text:text_end]):
        pos = text + m.start()
        slot = pos + 6 + I32.unpack_from(image, pos + 2)[0]
        if slot in slots:
            thunks[slots[slot]].add(pos)
    for name, locations in thunks.items():
        if len(locations) == 1:
            fixed[name] = (next(iter(locations)), 'import jump')
    tls = None
    if tlsdir:
        begin, end, index = struct.unpack_from('<3Q', image, tlsdir)
        tls = begin - base
        fixed['_tls_index'] = (index - base, 'TLS index')
        # MSVC initializes the local static epoch to INT_MIN.
        if end - begin >= 8 and image[tls + 4:tls + 8] == I32.pack(-2**31):
            fixed['_Init_thread_epoch'] = (tls + 4, 'TLS initializer')
    return fixed, base, tls, text, text_end


def independent_agreement(sources):
    """A repeated operand or folded copy contributes only one witness."""
    if not sources:
        return None
    winner = max(sources, key=lambda address: len(sources[address]))
    support = sources[winner]
    others = set().union(*(v for k, v in sources.items() if k != winner))
    if len(support - others) >= 2 and len(support) >= 9 * len(others):
        return winner
    return None


class BodyIndex:
    """Search aligned DLL locations for the same code independent of the call site."""
    def __init__(self, image, begin, end):
        self.image = image
        self.end = end
        self.prefix = defaultdict(list)
        self.cache = {}
        self.buckets = {}
        for a in range(begin, end, 16):
            if image[a] != 0xcc:
                self.prefix[image[a:a+3]].append(a)

    def locations(self, code, relocs):
        # Only bytes unaffected by the linker can distinguish two locations.
        if len(code) < 3 or len(code) - 4 * len(relocs) < 3:
            return ()
        if any(t not in range(3, 10) and t != 11 or off < 3 for off, t, *_ in relocs):
            return ()
        pattern = cmp.mask(code, relocs)
        key = pattern, tuple(r[0] for r in relocs)
        if key not in self.cache:
            prefix = code[:min([x for x, *_ in relocs], default=len(code))]
            positions = []
            choices = self.prefix[code[:3]]
            if len(choices) > 64 and len(prefix) >= 8:
                if code[:3] not in self.buckets:
                    index = defaultdict(list)
                    for a in choices:
                        index[self.image[a:a+8]].append(a)
                    self.buckets[code[:3]] = index
                choices = self.buckets[code[:3]].get(prefix[:8], ())
            for a in choices:
                e = a + len(code)
                if e > self.end or e % 16 and self.image[e] != 0xcc:
                    continue
                if self.image.startswith(prefix, a) and cmp.mask(self.image[a:e], relocs) == pattern:
                    positions.append(a)
            self.cache[key] = tuple(positions)
        return self.cache[key]


def unique_slots(slots, positions, pointers, read):
    """Locate a table by intersecting possible starts from independent method bodies."""
    possible = None
    used = set()
    evidence = [(off, positions.get(name)) for off, name in slots if positions.get(name)]
    for off, candidates in sorted(evidence, key=lambda pair: len(pair[1])):
        if candidates in used:
            continue
        used.add(candidates)
        if possible is None:
            possible = {p - off for a in candidates for p in pointers.get(a, ())}
        else:
            possible = {t for t in possible if read(t + off) in candidates}
        if not possible:
            break
    if len(used) >= 2 and len(possible) == 1:
        return next(iter(possible))
    return None


class Resolver:
    def __init__(self, result, image, path, tables, literals, definitions, registrations=None):
        self.image = image
        self.found = result['found'].copy()
        self.original = result['found']
        self.tables = tables
        self.literals = literals
        self.definitions = definitions
        self.addresses, _, _ = cmp.loadmap()
        self.fixed, self.base, tls, self.begin, self.end = pe_symbols(path, image)
        self.registrations = registrations
        if registrations:
            self.fixed.update((n, (a, 'registered table')) for n, a in registrations.tables.items())
            self.fixed.update((n, (a, 'registered method')) for n, a in registrations.bindings().items())
        self.positions = {}
        self.index = BodyIndex(image, self.begin, self.end)
        counts = Counter(result['strong'].values())
        self.structural = {key: a for key, a in result['strong'].items() if counts[a] == 1}
        self.tls = tls
        self.refs = {}
        self.observed = defaultdict(lambda: defaultdict(set))
        self.values = {}
        self.pairs = defaultdict(set)
        self.known = dict(self.fixed)
        self.table_addresses = dict(registrations.tables) if registrations else {}
        self.sites = defaultdict(lambda: defaultdict(set))
        self.identified = {}
        self.issues = {}
        self.statuses = {}
        for start, name, *_ in self.found.values():
            self.pairs[name].add(start)

    def decode_bodies(self):
        for key, (start, name, code, relocs, obj, how) in self.found.items():
            self.refs[key] = []
            for reloc in relocs:
                op = decode(self.image, start, code, reloc, self.tls)
                self.refs[key].append(op)
                if op.local is not None or op.address < 0:
                    continue
                self.observed[op.name][op.address].add(start)
                b = literal(op.name, self.literals.get(obj, {}))
                if b is not None:
                    self.values[key, op.offset] = literal_status(self.image, op.address, op.name, b)

    def code_locations(self):
        # Include object definitions that had no entry under their name in the map.
        # Don't arbitrarily choose between different emitted versions.
        for name, variants in self.definitions.items():
            if len(variants) == 1:
                code, relocs = next(iter(variants))
                self.positions[name] = self.index.locations(code, relocs)
        self.short_literals()
        # Neighbouring function sizes are independent of operands, but an old
        # folded alias can now live at a different address.
        for name, rvas in self.addresses.items():
            if len(rvas) == 1 and name not in self.known:
                key, = rvas
                if key in self.structural:
                    self.known[name] = self.structural[key], 'layout'
        unique = defaultdict(set)
        for name, locations in self.positions.items():
            if len(locations) != 1:
                continue
            code, relocs = next(iter(self.definitions[name]))
            if len(code) - 4 * len(relocs) >= 16:
                unique[locations[0]].add(name)
        for start, name, code, relocs, _, _ in self.found.values():
            if len(code) - 4 * len(relocs) < 16:
                continue
            if self.index.locations(code, relocs) == (start,):
                unique[start].add(name)
        for start, names in unique.items():
            # The linker may fold identical template instantiations. Require
            # exact equality of the object bytes AND the symbols they reference.
            if len(names) > 1:
                if any(len(self.definitions.get(n, {})) != 1 for n in names):
                    continue
                if len({next(iter(self.definitions[n])) for n in names}) != 1:
                    continue
            for name in names:
                if len(self.pairs.get(name, ())) <= 1 and name not in self.fixed:
                    self.known[name] = start, 'unique code' if len(names) == 1 else 'folded code'

    def short_literals(self):
        # These accessors all look alike until the literal is checked. Index
        # once to avoid scanning every copy for each of the thousands of names.
        by_value = defaultdict(list)
        pattern = bytes.fromhex('488d0500000000c3')
        choices = self.index.locations(pattern, [(3, 4)])
        for a in choices:
            addr = a + 7 + I32.unpack_from(self.image, a + 3)[0]
            if not self.end <= addr < len(self.image) - 16:
                continue
            for extra in (0, 16):
                begin = addr + extra
                end = self.image.find(b'\0', begin, begin + 2048)
                if end > begin:
                    by_value[extra, self.image[begin:end+1]].append(a)
        for name, variants in self.definitions.items():
            if len(variants) != 1:
                continue
            (code, relocs), obj = next(iter(variants.items()))
            if code != pattern or len(relocs) != 1 or relocs[0][:2] != (3, 4):
                continue
            target = relocs[0][2]
            if not target.startswith(('??_C', '??_R0')):
                continue
            data = literal(target, self.literals.get(obj, {}))
            if not data or data.count(b'\0') != 1 or b'lambda_' in data:
                continue
            positions = tuple(by_value.get((16 if target.startswith('??_R0') else 0, data), ()))
            self.positions[name] = positions
            if len(positions) == 1 and name not in self.fixed:
                self.known[name] = positions[0], 'literal accessor'

    def linked_locations(self):
        # Compare all possible starts again, this time including literals,
        # imports and references with independently established addresses.
        # Use a frozen dictionary so two unplaced callees cannot confirm each other.
        extra = {}
        for name, variants in self.definitions.items():
            choices = self.positions.get(name)
            if not choices or len(choices) > 4096 or name in self.fixed:
                continue
            if name in self.known and self.known[name][1] != 'layout':
                continue
            (code, relocs), obj = next(iter(variants.items()))
            if len(code) < 12 or len(self.pairs.get(name, ())) > 1:
                continue
            remaining = list(choices)
            tested = False
            complete = True
            for relocation in relocs:
                symbol = relocation[2]
                expected, reason = self.known.get(symbol, (None, None))
                value = literal(symbol, self.literals.get(obj, {}))
                if symbol == name or (value is None and (reason is None or reason == 'layout')):
                    complete = False
                    continue
                tested = True
                good = []
                for a in remaining:
                    op = decode(self.image, a, code, relocation, self.tls)
                    if value is not None:
                        if literal_status(self.image, op.address, symbol, value) == 'literal':
                            good.append(a)
                    elif op.address == expected:
                        good.append(a)
                remaining = good
                if not remaining:
                    break
            if len(remaining) == 1 and (complete or len(choices) > 1 and tested):
                # A neighbouring layout hit must not be displaced merely
                # because one of several partial bodies happens to fit.
                if name in self.known and not complete:
                    continue
                extra[name] = remaining[0], 'linked code' if tested else 'identical code'
        for name, (a, how) in extra.items():
            self.known[name] = a, how
            self.positions[name] = (a,)
        return bool(extra)

    def summary_tables(self):
        """Recover the callbacks of the XP2 player summary initializer.

        A callback is usable only when all six methods match at the table
        slots and its copy and move methods point back to this same table.
        This distinguishes forwarding methods with identical instructions.
        """
        for start, owner, code, relocs, _, _ in self.original.values():
            if not owner.startswith('?Initialize@GeneralPlayerDataProvider@GameSummary@GameCore@@'):
                continue
            if self.index.locations(code, relocs) != (start,):
                continue
            refs = [r for r in relocs if r[2].startswith('??_7?$_Func_impl@V<lambda_')]
            if len(refs) != 15 or len({r[2] for r in refs}) != 15:
                continue
            for ref in refs:
                name = ref[2]
                address = decode(self.image, start, code, ref, self.tls).address
                if not self.end <= address <= len(self.image) - 48:
                    continue
                slots = dict(self.tables.get(name, ()))
                if set(slots) != set(range(0, 48, 8)):
                    continue
                methods = {}
                for offset, symbol in slots.items():
                    dest = U64.unpack_from(self.image, address + offset)[0] - self.base
                    if dest not in self.positions.get(symbol, ()):
                        break
                    if offset in (0, 8):
                        body, operands = next(iter(self.definitions[symbol]))
                        if len(operands) != 1 or operands[0][2] != name:
                            break
                        if decode(self.image, dest, body, operands[0], self.tls).address != address:
                            break
                    methods[symbol] = dest
                else:
                    self.table_addresses[name] = address
                    self.known[name] = address, 'virtual table'
                    for symbol, dest in methods.items():
                        self.known[symbol] = dest, 'virtual method'

    def vtables(self):
        image = self.image
        pointers = defaultdict(list)
        for i, (va,) in enumerate(struct.iter_unpack('<Q', image[self.end & ~7:len(image) & ~7])):
            if self.begin <= va - self.base < self.end:
                pointers[va - self.base].append((self.end & ~7) + i * 8)

        def read(pos):
            if self.end <= pos <= len(image) - 8:
                return U64.unpack_from(image, pos)[0] - self.base
            return None

        slots = defaultdict(set)
        for table, members in self.tables.items():
            if table in self.table_addresses:
                continue
            address = unique_slots(members, self.positions, pointers, read)
            if address is None:
                continue
            values = [(name, read(address + off)) for off, name in members]
            if any(a is None or not self.begin <= a < self.end for _, a in values):
                continue
            self.known[table] = address, 'virtual table'
            self.table_addresses[table] = address
            for name, a in values:
                slots[name].add(a)
        for name, values in slots.items():
            if len(values) == 1 and name not in self.fixed:
                a, = values
                if a in self.positions.get(name, ()):
                    self.known[name] = a, 'virtual method'

    def place_methods(self):
        # A table slot, callee or literal can distinguish identical wrappers.
        # Check the entire body at the new location before moving it.
        for key, (start, name, code, relocs, obj, how) in self.original.items():
            address, source = self.known.get(name, (None, None))
            if source not in ('virtual method', 'literal accessor', 'linked code') or start == address:
                continue
            if address not in self.index.locations(code, relocs):
                continue
            self.found[key] = address, name, code, relocs, obj, source

    def collect(self):
        # The set of sources is frozen before deriving any reference consensus.
        # Two guesses made by following each other cannot become two witnesses.
        for key, (start, name, *_) in self.found.items():
            if name in self.fixed and self.fixed[name][0] != start:
                continue
            placed = self.known.get(name, (None,))[0] == start
            for op in self.refs[key]:
                if op.local is not None or not self.begin <= op.address < len(self.image):
                    continue
                if (key, op.offset) in self.values or name == op.name:
                    continue
                if len(self.addresses.get(op.name, ())) > 1:
                    continue
                # Even for an unplaced caller we can compare the target's
                # instructions independently, at the actual call destination.
                if placed or op.address in self.positions.get(op.name, ()):
                    self.sites[op.name][op.address].add(start)
        for name, sources in self.sites.items():
            address = independent_agreement(sources)
            if address is None or name in self.fixed:
                continue
            if name in self.known and self.known[name][1] in ('virtual table', 'virtual method'):
                continue
            self.known[name] = address, 'independent callers'

    def referenced_archives(self):
        """Locate archive tables missed by intersecting common method shapes.

        A disagreement between two similar template instantiations can make
        that intersection empty. Require two independent references to the
        table, all 17 pointers in code and at least three nontrivial slot fits.
        """
        slots = defaultdict(set)
        for table, members in self.tables.items():
            if not table.startswith('??_7?$FAutoVariable@') or table in self.table_addresses:
                continue
            address, why = self.known.get(table, (None, None))
            if why != 'independent callers' or not self.end <= address <= len(self.image)-136:
                continue
            if sorted(off for off, _ in members) != list(range(0,136,8)):
                continue
            hits = {}
            strong = set()
            for off, symbol in members:
                dest = U64.unpack_from(self.image, address+off)[0] - self.base
                if not self.begin <= dest < self.end:
                    break
                if symbol in self.fixed and self.fixed[symbol][0] != dest:
                    break
                variants = self.definitions.get(symbol, {})
                if len(variants) != 1:
                    continue
                code, relocs = next(iter(variants))
                if dest in self.index.locations(code,relocs):
                    hits[symbol] = dest
                    if len(code)-4*len(relocs) >= 16:
                        strong.add(dest)
            else:
                if len(strong) >= 3:
                    for symbol, dest in hits.items():
                        slots[symbol].add(dest)
        return {n:next(iter(v)) for n,v in slots.items() if len(v)==1 and n not in self.fixed
                and self.known.get(n,(None,None))[1] not in ('virtual method','unique code')}

    def data_layout(self):
        # Consecutive globals often move together. Interpolate only between
        # independently corroborated neighbours, with identical displacement.
        anchors = []
        for name, (address, how) in self.known.items():
            if how != 'independent callers' or address < self.end:
                continue
            keys = self.addresses.get(name, ())
            if len(keys) == 1:
                key, = keys
                anchors.append((key, address - key))
        anchors.sort()
        for name, sites in self.observed.items():
            keys = self.addresses.get(name, ())
            if name in self.known or len(keys) != 1 or min(sites) < self.end:
                continue
            key, = keys
            i = bisect.bisect_left(anchors, (key,))
            if i < 1 or i >= len(anchors):
                continue
            left, x = anchors[i-1]
            right, y = anchors[i]
            if x == y and left < key < right and right - left <= 1024:
                self.known[name] = key + x, 'data layout'

    def resolve(self):
        self.code_locations()
        self.linked_locations()
        self.summary_tables()
        self.vtables()
        # Newly identified callees can distinguish otherwise identical wrappers.
        while self.linked_locations():
            pass
        self.place_methods()
        self.decode_bodies()
        independent = self.known.copy()
        self.collect()
        archives = self.referenced_archives()
        if archives:
            # A corrected slot can change a caller's destination. Discard the
            # first round of votes and recompute from the corrected addresses.
            self.known = independent
            self.known.update((n,(a,'virtual method')) for n,a in archives.items())
            self.place_methods()
            self.sites.clear()
            self.observed.clear()
            self.values.clear()
            self.decode_bodies()
            self.collect()
        self.data_layout()
        labels = Counter()
        for key, (start, name, code, relocs, obj, how) in self.found.items():
            known, evidence = self.known.get(name, (None, None))
            if known == start:
                self.identified[key] = evidence
            failed = set()
            for op in self.refs[key]:
                kind, evidence = self.check(key, start, name, op)
                labels[kind] += 1
                self.issues[key, op.offset] = kind, evidence
                if kind != 'verified':
                    failed.add(kind)
            if cmp.mask(code, relocs) != cmp.mask(self.image[start:start+len(code)], relocs):
                failed.add('different code')
            if failed - {'unconfirmed', 'unsupported'}:
                self.statuses[key] = 'discrepancy'
            elif failed:
                self.statuses[key] = 'unresolved'
            elif key in self.identified:
                self.statuses[key] = 'anchored'
            else:
                self.statuses[key] = 'uncertain'
        print('Windows references', sum(labels.values()), dict(labels), flush=True)
        print('Windows bodies', len(self.statuses), dict(Counter(self.statuses.values())), flush=True)
        return self.statuses

    def check(self, key, start, caller, op):
        target = op.address
        if target < 0:
            return 'unsupported', 'relocation'
        if op.local is not None:
            return ('verified' if target == op.local else 'different target'), 'local label'
        if op.same_section and op.name == caller:
            return ('verified' if target == start else 'different target'), 'recursive'
        value = self.values.get((key, op.offset))
        if value and value != 'generated type name':
            return ('verified' if value == 'literal' else value), 'literal'
        expected, evidence = self.known.get(op.name, (None, None))
        if expected is None:
            return 'unconfirmed', 'observed'
        if expected != target:
            return 'different target', evidence
        if evidence == 'independent callers' and not self.sites[op.name][target] - {start}:
            return 'unconfirmed', 'observed'
        return 'verified', evidence


def demangle(names):
    tool = shutil.which('llvm-undname') or shutil.which('llvm-undname-18')
    if not tool:
        return {}
    inputs = [s for s in names if s.startswith('?') and not s.startswith('??_C')]
    run = subprocess.run([tool], input='\n'.join(inputs) + '\n', text=True, errors='replace',
                         stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    # llvm-undname echoes the input even on failure. Keep the original name
    # if a compiler-generated symbol is not valid C++.
    result = {}
    for block in run.stdout.split('\n\n'):
        raw, sep, cpp = block.partition('\n')
        if sep and cpp.strip() and raw in names:
            result[raw] = cpp.strip()
    return result


SCHEMA = """
CREATE TABLE metadata (key TEXT PRIMARY KEY, value TEXT);
CREATE TABLE symbols (id INTEGER PRIMARY KEY, decorated TEXT UNIQUE, cpp TEXT);
CREATE TABLE locations (symbol INTEGER REFERENCES symbols, rva INTEGER, evidence TEXT,
                        callers INTEGER, PRIMARY KEY(symbol,rva));
CREATE TABLE bodies (id INTEGER PRIMARY KEY, rva INTEGER, symbol INTEGER REFERENCES symbols,
                     object TEXT, bytes INTEGER, status TEXT, identity TEXT);
CREATE TABLE operands (body INTEGER REFERENCES bodies, offset INTEGER, kind INTEGER,
                       symbol INTEGER REFERENCES symbols, rva INTEGER, addend INTEGER,
                       status TEXT, evidence TEXT, expected INTEGER, PRIMARY KEY(body,offset));
CREATE TABLE registrations (label TEXT PRIMARY KEY, initializer INTEGER, register_rva INTEGER,
                            factory INTEGER, create_rva INTEGER, instance INTEGER, source TEXT);
CREATE TABLE registered_slots (label TEXT REFERENCES registrations, role TEXT, slot INTEGER,
                               symbol INTEGER REFERENCES symbols, target INTEGER, code_match INTEGER,
                               PRIMARY KEY(label, role, slot));
CREATE VIEW registered_methods AS
    SELECT r.label, r.role, r.slot, s.cpp, s.decorated, r.target, r.code_match
    FROM registered_slots r JOIN symbols s ON s.id=r.symbol;
CREATE INDEX incoming ON operands(rva);
CREATE INDEX by_name ON operands(symbol);
CREATE INDEX by_address ON locations(rva);
CREATE INDEX by_start ON bodies(rva);
CREATE INDEX by_function ON bodies(symbol);
CREATE VIEW symbol_map AS
    SELECT l.rva, s.cpp, s.decorated, l.evidence, l.callers
    FROM locations l JOIN symbols s ON l.symbol=s.id;
CREATE VIEW refs AS
    SELECT b.rva AS caller_rva, c.cpp AS caller, b.rva+o.offset AS operand_rva,
           o.rva AS target_rva, t.cpp AS target, o.addend, o.status, o.evidence,
           o.expected, b.object, c.decorated AS caller_symbol, t.decorated AS target_symbol
    FROM operands o JOIN bodies b ON b.id=o.body
    JOIN symbols c ON c.id=b.symbol JOIN symbols t ON t.id=o.symbol;
"""


def populate(db, resolver, dll):
    q = resolver
    locations = {(name, a): 'observed' for name, sites in q.observed.items() for a in sites}
    names = set(q.known) | set(q.observed)
    for key, (a, name, *_) in q.found.items():
        names.add(name)
        locations[name, a] = q.identified.get(key, 'candidate')
        for op in q.refs[key]:
            names.add(op.name)
            if q.issues[key, op.offset] == ('verified', 'literal'):
                locations[op.name, op.address] = 'literal'
    for name, (a, reason) in q.known.items():
        locations[name, a] = reason
    catalog = getattr(q, 'registrations', None)
    if catalog:
        names.update(m.symbol for m in catalog.methods)
    ids = {name: i for i, name in enumerate(sorted(names), 1)}
    cpp = demangle(ids)
    db.executescript(SCHEMA)
    with dll.open('rb') as f:
        digest = hashlib.file_digest(f, 'sha256').hexdigest()
    db.executemany('INSERT INTO metadata VALUES(?,?)',
                   [('dll', dll.name), ('sha256', digest), ('image_base', hex(q.base))])
    db.executemany('INSERT INTO symbols VALUES(?,?,?)',
                   ((i, n, cpp.get(n, n)) for n, i in ids.items()))
    if catalog:
        db.executemany('INSERT INTO registrations VALUES(?,?,?,?,?,?,?)',
                       ((e.label, e.initializer, e.register, e.factory, e.create, e.instance, e.source)
                        for e in catalog.entries.values()))
        db.executemany('INSERT INTO registered_slots VALUES(?,?,?,?,?,?)',
                       ((m.label, m.role, m.slot, ids[m.symbol], m.target, m.code_match)
                        for m in catalog.methods))
    db.executemany('INSERT INTO locations VALUES(?,?,?,?)',
                   ((ids[n], a, reason, len(q.observed.get(n, {}).get(a, ())))
                    for (n, a), reason in locations.items()))
    for i, (key, (a, name, code, _, obj, _)) in enumerate(q.found.items(), 1):
        db.execute('INSERT INTO bodies VALUES(?,?,?,?,?,?,?)',
                   (i, a, ids[name], obj, len(code), q.statuses[key], q.identified.get(key)))
        for op in q.refs[key]:
            status, reason = q.issues[key, op.offset]
            expected = None
            if status == 'different target':
                expected = (op.local if reason == 'local label' else a if reason == 'recursive'
                            else q.known[op.name][0])
            db.execute('INSERT INTO operands VALUES(?,?,?,?,?,?,?,?,?)',
                       (i, op.offset, op.kind, ids[op.name], op.address if op.address >= 0 else None,
                        op.addend, status, reason, expected))


def save(resolver, dll, path=DATABASE):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=path.parent) as folder:
        tmp = Path(folder) / path.name
        db = sqlite3.connect(tmp)
        try:
            with db:
                populate(db, resolver, dll)
        finally:
            db.close()
        tmp.replace(path)


def lookup(db, query, direction=None, issues=False, limit=20):
    """Look up a C++ name, decorated name, RVA or preferred virtual address."""
    args = []
    if direction or issues:
        sql = 'SELECT * FROM refs WHERE '
        column = 'caller' if direction == 'from' else 'target'
        if issues:
            sql += "status != 'verified' AND "
    else:
        sql = 'SELECT * FROM symbol_map WHERE '
        column = None
    if re.fullmatch(r'0[xX][0-9a-fA-F]+', query):
        a = int(query, 16)
        base = int(db.execute("SELECT value FROM metadata WHERE key='image_base'").fetchone()[0], 0)
        args.append(a - base if a >= base else a)
        sql += (column + '_rva' if column else 'rva') + '=?'
    elif query:
        name, raw = (column, column + '_symbol') if column else ('cpp', 'decorated')
        sql += f'(instr(lower({name}),lower(?)) OR {raw}=?)'
        args.extend((query, query))
    else:
        sql += '1'
    sql += ' ORDER BY caller_rva,operand_rva' if column else ' ORDER BY callers DESC,rva'
    return db.execute(sql + ' LIMIT ?', (*args, limit))


def annotated(lines, references, end):
    """Associate each operand byte with its containing instruction."""
    instructions = []
    for line in lines:
        m = re.match(r'^\s*([0-9a-fA-F]+):\s+(.+)$', line)
        if m:
            # llvm-objdump appends the nearest export, even for distant code.
            instructions.append((int(m[1], 16), m[2].split(' <')[0].strip()))
    offsets = [a for a, _ in instructions] + [end]
    for (a, line), stop in zip(instructions, offsets[1:]):
        notes = [references[p] for p in range(a, stop) if p in references]
        yield f'{a:#x}  {line}' + ('  # ' + ', '.join(notes) if notes else '')


def assembly(db, rows, dll):
    tool = shutil.which('llvm-objdump') or shutil.which('llvm-objdump-18')
    if not tool:
        raise ValueError('llvm-objdump is required for --asm')
    meta = dict(db.execute('SELECT * FROM metadata'))
    with dll.open('rb') as f:
        if hashlib.file_digest(f, 'sha256').hexdigest() != meta['sha256']:
            raise ValueError('symbol map belongs to another DLL, rerun track.py')
    base = int(meta['image_base'], 0)
    for row in rows:
        a = row['rva']
        print(f"{a:#010x}  {row['cpp']}  [{row['evidence']}]")
        bodies = db.execute('''SELECT b.id, b.bytes, s.decorated FROM bodies b
                               JOIN symbols s ON s.id=b.symbol WHERE b.rva=?
                               ORDER BY s.decorated=? DESC, b.bytes DESC''', (a, row['decorated']))
        body = bodies.fetchone()
        if body is None:
            print('  No compiled function at this address in the comparison.')
            continue
        refs = {}
        if body['decorated'] == row['decorated']:
            for off, name, status in db.execute('''SELECT o.offset, s.cpp, o.status FROM operands o
                            JOIN symbols s ON s.id=o.symbol WHERE o.body=?''', (body['id'],)):
                refs[base+a+off] = f'{name} [{status}]'
        start = base + a
        stop = start + body['bytes']
        args = [tool, '-d', '-M', 'intel', '--no-show-raw-insn', f'--start-address={start:#x}',
                f'--stop-address={stop:#x}', str(dll)]
        result = subprocess.check_output(args, text=True)
        for line in annotated(result.splitlines(), refs, stop):
            print('  ' + line)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('query', nargs='?', default='', help='C++ name, MSVC symbol or 0x address')
    side = parser.add_mutually_exclusive_group()
    side.add_argument('--from', dest='direction', action='store_const', const='from',
                      help='references in the named function')
    side.add_argument('--to', dest='direction', action='store_const', const='to',
                      help='references to the named symbol or address')
    side.add_argument('--asm', action='store_true', help='show the actual DLL instructions and references')
    parser.add_argument('--issues', action='store_true', help='only references still needing work')
    parser.add_argument('--limit', type=int, default=20)
    parser.add_argument('--db', type=Path, default=DATABASE)
    args = parser.parse_args()
    if not args.db.is_file():
        parser.error('run python3 -B track.py --platform windows to create the symbol map')
    db = sqlite3.connect(args.db.resolve().as_uri() + '?mode=ro', uri=True)
    db.row_factory = sqlite3.Row
    try:
        rows = lookup(db, args.query, args.direction, args.issues, args.limit)
        if args.asm:
            if not args.query or args.issues:
                parser.error('--asm needs a name or address and cannot be combined with --issues')
            try:
                assembly(db, rows, Path(cmp.DLL['new']))
            except (ValueError, OSError) as error:
                parser.error(str(error))
            return
        for row in rows:
            if 'cpp' in row.keys():
                print(f"{row['rva']:#010x}  {row['cpp']}  [{row['evidence']}, {row['callers']} callers]")
            else:
                dest = hex(row['target_rva']) if row['target_rva'] is not None else '?'
                if row['addend']:
                    dest += f"{row['addend']:+#x}"
                if row['expected'] is not None:
                    dest += f" (expected {row['expected']:#x})"
                print(f"{row['caller_rva']:#010x}  {row['caller']}  operand {row['operand_rva']:#x}"
                      f" -> {dest}  {row['target']}  [{row['status']}, {row['evidence']}]")
    finally:
        db.close()


if __name__ == '__main__':
    main()
