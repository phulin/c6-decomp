"""Trace Windows XP2 function identities from the current DLL and compiled objects.

No linker map, previous matches, object order, or nearest-function guesses.
Run with --build after compiling Windows, then query a name or a DLL offset.
"""
import argparse
from bisect import bisect_right
from collections import defaultdict, deque
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass
import hashlib
from pathlib import Path
import re
import shutil
import sqlite3
import struct
import subprocess
import tempfile

import build_windows
import cmp
import cmp2
import winregistrations as reg
import winsymbols as ws
import winunits
import winstartup

DB = Path('matches/windows-evidence.sqlite')
PUSH = '?hks_pushnamedcclosure@@YAXPEAUlua_State@@P6AH0@ZHPEBDH@Z'


def objects():
    paths = build_windows.objects(winunits.regular_units())
    paths += [build_windows.BUILD / (n + '.obj') for n in build_windows.EASTL_UNITS]
    return sorted(paths) + [Path('_pch0.obj')]


def digest(paths):
    h = hashlib.sha256()
    for p in paths:
        with p.open('rb') as f:
            h.update(p.name.encode() + b'\0' + hashlib.file_digest(f, 'sha256').digest())
    return h.hexdigest()


def read_object(path):
    return path.name, cmp.objfuncs(path)[1], cmp2.lits(path)


def definitions(paths, copies=None):
    # Never choose a body by the order in which objects happen to be read.
    funcs = defaultdict(dict)
    literals = {}
    with ProcessPoolExecutor(6) as pool:
        for obj, rows, pool_data in pool.map(read_object, paths, chunksize=4):
            literals[obj] = pool_data
            for n, c, r, _ in rows:
                if c:
                    key = c, tuple(r)
                    first = funcs[n].setdefault(key, obj)
                    if copies is not None and first != obj:
                        copies[n, key].add(obj)
    return funcs, literals


def exports(dll, image, begin, end):
    with dll.open('rb') as f:
        h = f.read(4096)
    optional = struct.unpack_from('<I', h, 60)[0] + 24
    directory, length = struct.unpack_from('<II', h, optional + 112)
    if not directory:
        return
    ordinal, count, named, funcs, names, ords = struct.unpack_from('<6I', image, directory + 16)
    for i in range(named):
        offset = struct.unpack_from('<I', image, names + i*4)[0]
        name = image[offset:image.index(b'\0', offset)].decode('ascii')
        index = struct.unpack_from('<H', image, ords + i*2)[0]
        if index >= count:
            raise ValueError(f'invalid export ordinal for {name}')
        site = funcs + index*4
        target = struct.unpack_from('<I', image, site)[0]
        if begin <= target < end and not directory <= target < directory + length:
            yield name, target, ordinal + index, site


def branches(dll, base):
    """Only consider real instructions. A byte E8 inside a constant isn't a call."""
    tool = shutil.which('llvm-objdump-18') or shutil.which('llvm-objdump')
    if not tool:
        raise RuntimeError('llvm-objdump is required for a Windows evidence build')
    result = {}
    rx = re.compile(rb'^\s*([0-9a-f]+):\s+(call|jmp)\s+0x([0-9a-f]+)\b')
    with subprocess.Popen([tool, '-d', '-M', 'intel', '--no-show-raw-insn', str(dll)],
                          stdout=subprocess.PIPE) as proc:
        for line in proc.stdout:
            if b'call' in line or b'jmp' in line:
                m = rx.match(line)
                if m:
                    result[int(m[1], 16)-base] = (m[2].decode(), int(m[3], 16)-base)
    if proc.returncode or not result:
        raise RuntimeError('could not read XP2 instructions')
    return result


@dataclass(frozen=True)
class Root:
    name: str
    rva: int
    source: str
    label: str
    site: int


@dataclass(frozen=True)
class Reference:
    offset: int
    target: str
    rva: int
    kind: str
    check: str
    coff: int = 4
    addend: int = 0
    expected: int | None = None


@dataclass
class Body:
    status: str
    obj: str = ''
    size: int = 0
    refs: tuple = ()

    @property
    def usable(self):
        return self.status in ('identical', 'instructions match') and not any(
            r.check == 'conflict' for r in self.refs)


class Evidence:
    def __init__(self, dll, paths):
        self.image, fn, sections = reg.pd.load(dll)
        self.ends = dict(fn)
        self.sections = sections
        self.unit = next(p for p in paths if p.name == '_unit_all.cpp.obj')
        self.literal_locations = {}
        self.rdata = next((a,a+size) for n,a,size,*_ in sections if n == b'.rdata')
        self.fixed, self.base, self.tls, self.begin, self.end = ws.pe_symbols(dll, self.image)
        self.calls = branches(dll, self.base)
        self.funcs, self.literals = definitions(paths)
        self.roots = [Root(n, a, 'export', f'ordinal {o}', p)
                      for n, a, o, p in exports(dll, self.image, self.begin, self.end)]
        self.catalog = reg.collect(dll, self.unit)
        self.registered()
        # Do not use pointers from a registrar to check that registrar's own operands.
        self.independent = {r.name for r in self.roots if r.source in
                            ('export', 'factory slot', 'instance slot')}
        self.creators = {e.create for e in self.catalog.entries.values()}
        self.lua = self.lua_roots()
        self.roots = sorted(set(self.roots), key=lambda r: (r.name, r.rva, r.source, r.label, r.site))
        self.direct = defaultdict(set)
        for root in self.roots:
            self.direct[root.name].add(root.rva)
        for name, values in self.direct.items():
            if len(values) == 1:
                self.fixed[name] = next(iter(values)), 'direct'
        self.fixed.update({n: (a, 'registered table') for n, a in self.catalog.tables.items()})

    def registered(self):
        # Retain every slot even if several derived classes inherit the same method.
        factories = {}
        for m in self.catalog.methods:
            self.roots.append(Root(m.symbol, m.target, m.role + ' slot', m.label,
                                   m.address + 8*m.slot))
            if m.role == 'factory':
                factories[m.table] = m.label
        # Follow the other way from the same factory name to the registration
        # code and the startup jump. Check the object operands at both steps.
        handlers = {}
        for name, variants in self.funcs.items():
            if not name.startswith('??$Register@') or len(variants) != 1:
                continue
            code, relocs = next(iter(variants))
            for off, kind, target, *_ in relocs:
                if target not in factories or kind != 4 or code[off:off+4] != bytes(4):
                    continue
                entry = self.catalog.entries[factories[target]]
                a = entry.register
                if self.same(a, code, relocs) and self.relative(a+off) == entry.factory:
                    self.roots.append(Root(name, a, 'type registration', entry.label, entry.initializer))
                    handlers[name] = entry
        for name, variants in self.funcs.items():
            if not name.startswith('??__E') or len(variants) != 1:
                continue
            code, relocs = next(iter(variants))
            if code != b'\xe9\0\0\0\0' or len(relocs) != 1 or relocs[0][:2] != (1, 4):
                continue
            entry = handlers.get(relocs[0][2])
            if entry and self.calls.get(entry.initializer) == ('jmp', entry.register):
                self.roots.append(Root(name, entry.initializer, 'startup jump', entry.label, entry.initializer))

    def relative(self, off):
        return off + 4 + ws.I32.unpack_from(self.image, off)[0]

    def same(self, a, code, relocs):
        end = a + len(code)
        return (bool(code) and self.begin <= a and end <= self.end
                and (end == self.ends.get(a) or end % 16 == 0 or self.image[end] == 0xcc)
                and cmp.mask(self.image[a:end], relocs) == cmp.mask(code, relocs))

    def lua_roots(self):
        # Pair the function pointer in RDX with the debug name in R9 at calls to
        # the imported Lua routine. Only assign a C++ name after matching the
        # entire registration function and all its object string references.
        push = self.fixed[PUSH][0]
        starts = sorted(self.ends)
        groups = defaultdict(list)
        for site, (op, dest) in self.calls.items():
            if op != 'call' or dest != push:
                continue
            j = bisect_right(starts, site)
            if not j or self.ends[starts[j-1]] <= site:
                continue
            start = starts[j-1]
            lo = max(start, site-45)
            r9 = self.image.rfind(b'\x4c\x8d\x0d', lo, site)
            dx = self.image.rfind(b'\x48\x8d\x15', lo, site)
            if min(r9, dx) < lo:
                continue
            address, string = self.relative(dx+3), self.relative(r9+3)
            if not self.begin <= address < self.end or not self.end <= string < len(self.image):
                continue
            label = self.image[string:string+192].split(b'\0')[0]
            if not re.fullmatch(rb'[\w:]+', label):
                continue
            groups[start].append((site, dx+3, r9+3, address, label.decode()))
        index = defaultdict(list)
        for a, rows in groups.items():
            index[tuple(s+1-a for s, *_ in rows)].append(a)
        candidates = defaultdict(set)
        by_name = defaultdict(set)
        for name, variants in self.funcs.items():
            for (code, relocs), obj in variants.items():
                offsets = tuple(p for p, k, n, *_ in relocs if n == PUSH and k == 4)
                if not offsets or offsets not in index:
                    continue
                fields = {p:n for p,k,n,*_ in relocs if k == 4 and code[p:p+4] == bytes(4)}
                strings = self.literals[obj]
                for a in index[offsets]:
                    if not self.same(a, code, relocs):
                        continue
                    if any(ws.literal_status(self.image, self.relative(a+p), n, strings[n]) != 'literal'
                           for p, n in fields.items() if n.startswith('??_C') and n in strings):
                        continue
                    names = []
                    for site, dx, r9, addr, label in groups[a]:
                        target = fields.get(dx-a)
                        if not target or strings.get(fields.get(r9-a)) != label.encode() + b'\0':
                            break
                        names.append(target)
                    else:
                        candidates[a].add((name, tuple(names)))
                        by_name[name].add(a)
        results = []
        for a, group in groups.items():
            matched = None
            if len(candidates[a]) == 1:
                caller, members = next(iter(candidates[a]))
                if len(by_name[caller]) == 1:
                    matched = members
                    self.roots.append(Root(caller, a, 'Lua registration', caller, group[0][0]))
            for i, (site, dx, r9, target, label) in enumerate(group):
                name = matched[i] if matched else None
                if name:
                    self.roots.append(Root(name, target, 'Lua callback', label, site))
                results.append((a, site, dx, r9, label, target, name))
        return results

    def predict(self, caller, a, op, value):
        """An intentionally small first set of addresses available without this field."""
        if op.local is not None:
            return op.local
        if op.same_section and op.name == caller:
            return a
        if value:
            # Do not infer type descriptor bases from a substring of a record.
            if op.name.startswith('??_R0'):
                return None
            if value not in self.literal_locations:
                start, end = self.rdata
                pos = self.image.find(value, start, end)
                unique = pos >= 0 and self.image.find(value, pos+1, end) < 0
                self.literal_locations[value] = pos if unique else None
            return self.literal_locations[value]
        address, why = self.fixed.get(op.name, (None, None))
        if why == 'direct':
            if op.name not in self.independent or a in self.creators:
                return None
        elif why == 'registered table':
            return None
        return address

    def compare(self, name, a):
        variants = self.funcs.get(name)
        if not variants:
            return Body('no definition')
        matches = [(c,r,obj) for (c,r),obj in variants.items() if self.same(a,c,r)]
        if not matches:
            return Body('different')
        if len(matches) != 1:
            return Body('ambiguous')
        code, relocs, obj = matches[0]
        refs = []
        for relocation in relocs:
            op = ws.decode(self.image, a, code, relocation, self.tls)
            site = a + op.offset - 1
            branch = self.calls.get(site)
            kind = 'address'
            if (op.kind == 4 and op.addend == 0 and op.local is None and branch
                    and self.begin <= op.address < self.end and branch[1] == op.address
                    and code[op.offset-1:op.offset] in (b'\xe8', b'\xe9')):
                kind = branch[0]
            value = ws.literal(op.name, self.literals[obj])
            if op.local is not None:
                check = 'local' if op.address == op.local else 'conflict'
            elif op.same_section and op.name == name:
                check = 'self' if op.address == a else 'conflict'
            elif value is not None:
                check = ws.literal_status(self.image, op.address, op.name, value)
                if check == 'different literal':
                    check = 'conflict'
            elif op.name in self.fixed:
                target, why = self.fixed[op.name]
                check = why if op.address == target else 'conflict'
            else:
                check = 'observed'
            expected = self.predict(name, a, op, value)
            refs.append(Reference(op.offset, op.name, op.address, kind, check,
                                  op.kind, op.addend, expected))
        return Body('identical' if not relocs else 'instructions match', obj, len(code), tuple(refs))


def walk(evidence):
    """Walk matched callers breadth first, retaining the shortest path and every edge.

    A direct DLL fact takes precedence over any inferred address. If different
    callers disagree, block the name and recompute reachability so descendants
    cannot survive just because they were visited first.
    """
    cache = {}
    blocked = set()
    while True:
        queue = deque()
        paths = {}
        discovered = defaultdict(set)
        for n, addresses in sorted(evidence.direct.items()):
            for a in sorted(addresses):
                paths[n, a] = (0, None, None, None)
                queue.append((n, a))
        while queue:
            key = name, a = queue.popleft()
            if key not in cache:
                cache[key] = evidence.compare(name, a)
            body = cache[key]
            if not body.usable:
                continue
            for r in body.refs:
                if r.kind not in ('call', 'jmp') or r.check != 'observed' or r.target in blocked:
                    continue
                discovered[r.target].add(r.rva)
                target = r.target, r.rva
                if target not in paths:
                    paths[target] = (paths[key][0]+1, name, a, a+r.offset-1)
                    queue.append(target)
        conflicts = {n for n, addresses in discovered.items() if len(addresses) > 1}
        if not conflicts:
            break
        blocked.update(conflicts)
    return paths, {k: cache[k] for k in paths}, blocked


def disputed_targets(ev, bodies, blocked):
    """Test disputed calls against the compiled callee and its overloads.

    This is a diagnostic only. A matching alternative never seeds the walk.
    """
    groups = defaultdict(list)
    for name in blocked:
        if name.startswith('?') and not name.startswith('??') and '@@' in name:
            groups[name.partition('@@')[0]].append(name)
    others = defaultdict(set)
    for name in ev.funcs:
        for original in groups.get(name.partition('@@')[0], ()):
            if name != original:
                others[original].add(name)
    cases = {(r.target, r.rva) for b in bodies.values() if b.usable for r in b.refs
             if r.kind in ('call', 'jmp') and r.target in blocked}
    for name, a in sorted(cases):
        yield name, a, name, ev.compare(name, a).status
        for candidate in sorted(others[name]):
            result = ev.compare(candidate, a)
            if result.usable:
                yield name, a, candidate, result.status


def other_copy(image, begin, end, a, size, offsets):
    """Look for a second copy anywhere in .text, even at unaligned offsets.

    Search for the longest fixed run first. Compare every other fixed byte
    before accepting a hit. No function boundaries or address hints are used.
    """
    pieces = []
    pos = 0
    for off in (*sorted(offsets), size):
        if not pos <= off <= size:
            raise ValueError(f'invalid relocation at {a:#x}+{off}')
        if pos < off:
            pieces.append((pos, image[a+pos:a+off]))
        pos = off + 4
    pieces.sort(key=lambda p: len(p[1]), reverse=True)
    shift, pattern = pieces[0] if pieces else (0, b'')
    cursor = begin + shift
    stop = end - size + shift + len(pattern)
    while cursor <= stop:
        hit = image.find(pattern, cursor, stop)
        if hit < 0:
            break
        b = hit - shift
        if b != a and all(image.startswith(part, b+p) for p, part in pieces[1:]):
            return b
        cursor = hit + 1
    return None


def check_uniqueness(ev, bodies):
    results = {}
    for (name, a), body in bodies.items():
        if not body.size:
            continue
        key = (a, body.size, tuple(r.offset for r in body.refs))
        if key not in results:
            results[key] = other_copy(ev.image, ev.begin, ev.end, *key)
        yield name, a, results[key]


SCHEMA = """
CREATE TABLE metadata(key TEXT PRIMARY KEY, value TEXT);
CREATE TABLE roots(symbol TEXT, rva INTEGER, source TEXT, label TEXT, site INTEGER);
CREATE INDEX origin ON roots(symbol,rva);
CREATE TABLE functions(symbol TEXT, rva INTEGER, cpp TEXT, depth INTEGER, status TEXT,
                       object TEXT, size INTEGER, parent TEXT, parent_rva INTEGER,
                       via INTEGER, PRIMARY KEY(symbol,rva));
CREATE INDEX by_address ON functions(rva);
CREATE TABLE patterns(symbol TEXT, rva INTEGER, other_rva INTEGER, PRIMARY KEY(symbol,rva),
                      FOREIGN KEY(symbol,rva) REFERENCES functions(symbol,rva));
CREATE TABLE operands(caller TEXT, caller_rva INTEGER, offset INTEGER, kind TEXT,
                      target TEXT, target_rva INTEGER, evidence TEXT,
                      coff_kind INTEGER, addend INTEGER, expected_rva INTEGER,
                      PRIMARY KEY(caller,caller_rva,offset),
                      FOREIGN KEY(caller,caller_rva) REFERENCES functions(symbol,rva));
CREATE INDEX by_target ON operands(target,target_rva);
CREATE TABLE lua_bindings(registrar INTEGER, site INTEGER PRIMARY KEY, pointer_operand INTEGER,
                          string_operand INTEGER, label TEXT, target_rva INTEGER, symbol TEXT);
CREATE TABLE disputed(target TEXT, rva INTEGER, tested TEXT, status TEXT, PRIMARY KEY(target,rva,tested));
CREATE TABLE fixed(symbol TEXT PRIMARY KEY, rva INTEGER, evidence TEXT);
CREATE TABLE registrations(label TEXT PRIMARY KEY, initializer INTEGER, register_rva INTEGER,
                           factory INTEGER, create_rva INTEGER, instance INTEGER, source TEXT);
CREATE VIEW calls AS
 SELECT o.caller, o.caller_rva, o.caller_rva+o.offset-1 AS site, o.kind, o.target,
        o.target_rva, o.evidence, f.status AS target_status
 FROM operands o LEFT JOIN functions f ON f.symbol=o.target AND f.rva=o.target_rva
 WHERE o.kind IN ('call','jmp');
CREATE VIEW addresses AS
 SELECT rva, min(depth) AS depth, count(*) AS names,
        max(status IN ('identical','instructions match')) AS matching_instructions
 FROM functions GROUP BY rva;
CREATE VIEW replay AS
 SELECT f.symbol, f.rva, f.depth, count(o.offset) AS fields,
        count(o.expected_rva) AS predicted,
        count(CASE WHEN o.expected_rva!=o.target_rva THEN 1 END) AS wrong
 FROM functions f LEFT JOIN operands o ON (o.caller,o.caller_rva)=(f.symbol,f.rva)
 WHERE f.size>0 GROUP BY f.symbol,f.rva;
CREATE VIEW evidence AS
 SELECT f.*, CASE WHEN f.size>0 THEN p.other_rva IS NULL END AS unique_code, p.other_rva,
        (SELECT count(DISTINCT c.caller_rva) FROM calls c
           WHERE c.target=f.symbol AND c.target_rva=f.rva AND c.evidence='followed') AS supporting_callers,
        (SELECT count(*) FROM operands o WHERE o.caller=f.symbol AND o.caller_rva=f.rva
           AND o.evidence IN ('conflict','ambiguous target')) AS disagreements
 FROM functions f LEFT JOIN patterns p USING(symbol,rva);
"""


def save(path, ev, paths, bodies, blocked, meta):
    cpp = ws.demangle({n for n, a in paths})
    path.parent.mkdir(exist_ok=True, parents=True)
    with tempfile.TemporaryDirectory(dir=path.parent) as tmp:
        out = Path(tmp) / path.name
        db = sqlite3.connect(out)
        try:
            db.executescript(SCHEMA + winstartup.SCHEMA)
            db.executemany('INSERT INTO metadata VALUES(?,?)', meta.items())
            db.executemany('INSERT INTO roots VALUES(?,?,?,?,?)',
                           ((r.name, r.rva, r.source, r.label, r.site) for r in ev.roots))
            db.executemany('INSERT INTO disputed VALUES(?,?,?,?)', disputed_targets(ev, bodies, blocked))
            db.executemany('INSERT INTO fixed VALUES(?,?,?)',
                           ((n,a,how) for n,(a,how) in ev.fixed.items()))
            db.executemany('INSERT INTO lua_bindings VALUES(?,?,?,?,?,?,?)', ev.lua)
            db.executemany('INSERT INTO registrations VALUES(?,?,?,?,?,?,?)',
                           ((e.label, e.initializer, e.register, e.factory, e.create, e.instance, e.source)
                            for e in ev.catalog.entries.values()))
            winstartup.record(db, ev, ev.unit)
            for (name, a), (depth, parent, source, site) in paths.items():
                b = bodies[name,a]
                db.execute('INSERT INTO functions VALUES(?,?,?,?,?,?,?,?,?,?)',
                           (name, a, cpp.get(name, name), depth, b.status, b.obj, b.size,
                            parent, source, site))
                for r in b.refs:
                    why = r.check
                    if why == 'observed' and r.kind in ('call', 'jmp'):
                        if not b.usable:
                            why = 'blocked caller'
                        elif r.target in blocked:
                            why = 'ambiguous target'
                        elif (r.target,r.rva) in paths:
                            why = 'followed'
                    db.execute('INSERT INTO operands VALUES(?,?,?,?,?,?,?,?,?,?)',
                               (name, a, r.offset, r.kind, r.target, r.rva, why, r.coff, r.addend, r.expected))
            db.executemany('INSERT INTO patterns VALUES(?,?,?)', check_uniqueness(ev, bodies))
            if db.execute('PRAGMA foreign_key_check').fetchone():
                raise ValueError('invalid caller in evidence database')
            db.commit()
        finally:
            db.close()
        out.replace(path)


def build():
    dll = Path(cmp.DLL['new'])
    objs = objects()
    inputs = digest(objs)
    image = hashlib.sha256(dll.read_bytes()).hexdigest()
    ev = Evidence(dll, objs)
    paths, bodies, blocked = walk(ev)
    if not ev.lua or not ev.roots:
        raise ValueError('expected XP2 exports and named Lua bindings')
    if inputs != digest(objs) or image != hashlib.sha256(dll.read_bytes()).hexdigest():
        raise RuntimeError('Windows inputs changed during the scan')
    save(DB, ev, paths, bodies, blocked, dict(dll=dll.name, sha256=image,
                                              objects=inputs, image_base=hex(ev.base)))


def report(db):
    print('Evidence from the current Windows DLL')
    for src, names, addresses in db.execute(
            'SELECT source,count(distinct symbol),count(distinct rva) FROM roots GROUP BY source'):
        print(f'  {src:20}  {names:6,} names  {addresses:6,} addresses')
    print('Distinct addresses by shortest distance from a direct identification')
    print('  Steps    Located    Matching instructions')
    for depth, found, same in db.execute(
            'SELECT depth,count(*),sum(matching_instructions) FROM addresses GROUP BY depth ORDER BY depth'):
        print(f'  {depth:5}  {found:9,}  {same:9,}')
    total, same = db.execute('SELECT count(*),sum(matching_instructions) FROM addresses').fetchone()
    print(f'  Total  {total:9,}  {same:9,}')
    print('Matching addresses with a unique instruction sequence anywhere in the DLL code')
    for direct, count in db.execute(
            'SELECT a.depth=0,count(DISTINCT a.rva) FROM addresses a JOIN patterns p USING(rva) '
            'WHERE p.other_rva IS NULL GROUP BY 1 ORDER BY 1 DESC'):
        print(f'  {"Direct" if direct else "Via calls or jumps"}  {count:,}')
    print('Direct addresses reproducible from independent targets', db.execute(
        'SELECT count(distinct rva) FROM replay WHERE depth=0 AND fields=predicted AND wrong=0').fetchone()[0])
    print('Startup registrations and named slots', db.execute(
        'SELECT (SELECT count(*) FROM startup),count(*) FROM vtables').fetchone()[:])
    print('Names by instruction comparison', dict(db.execute('SELECT status,count(*) FROM functions GROUP BY status')))
    print('Direct call and jump sites', dict(db.execute('SELECT evidence,count(DISTINCT site) FROM calls GROUP BY evidence')))
    print('Conflicting callee names withheld', db.execute('SELECT count(distinct target) FROM disputed').fetchone()[0])


def trace(db, query, limit):
    if re.fullmatch('0[xX][0-9a-fA-F]+', query):
        a = int(query, 16)
        base = int(db.execute("SELECT value FROM metadata WHERE key='image_base'").fetchone()[0], 0)
        where, args = 'rva=?', (a - base if a >= base else a,)
    else:
        where, args = 'instr(lower(cpp), lower(?)) OR symbol=?', (query, query)
    results = db.execute('SELECT * FROM functions WHERE ' + where + ' ORDER BY depth,rva LIMIT ?', (*args,limit))
    for row in results:
        chain = [row]
        while row['depth']:
            row = db.execute('SELECT * FROM functions WHERE symbol=? AND rva=?',
                             (row['parent'],row['parent_rva'])).fetchone()
            chain.append(row)
        root = db.execute('SELECT * FROM roots WHERE symbol=? AND rva=? ORDER BY source,label LIMIT 1',
                          (row['symbol'],row['rva'])).fetchone()
        print(f"{root['source']}  {root['label']}  at {root['site']:#x}")
        for r in reversed(chain):
            via = ''
            if r['depth']:
                edge = db.execute('SELECT kind FROM calls WHERE caller=? AND caller_rva=? AND site=?',
                                  (r['parent'], r['parent_rva'], r['via'])).fetchone()
                via = f"  via {edge[0]} at {r['via']:#x}"
            print(f"  {r['rva']:#010x}  {r['cpp']}  [{r['status']}]{via}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--startup', metavar='TYPE', help='trace one registered type and its vtables')
    parser.add_argument('--build', action='store_true')
    parser.add_argument('query', nargs='?', help='trace a C++ name or 0x address')
    parser.add_argument('--limit', type=int, default=5)
    args = parser.parse_args()
    if args.build:
        build()
    if not DB.is_file():
        parser.error('run with --build first')
    db = sqlite3.connect(DB.resolve().as_uri() + '?mode=ro', uri=True)
    try:
        db.row_factory = sqlite3.Row
        if args.startup:
            winstartup.trace(db, args.startup)
        elif args.query:
            trace(db, args.query, args.limit)
        else:
            report(db)
    finally:
        db.close()


if __name__ == '__main__':
    main()
