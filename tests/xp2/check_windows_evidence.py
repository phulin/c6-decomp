"""Check the XP2 evidence database against the DLL and the current Windows objects."""
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
import hashlib
from pathlib import Path
import re
import shutil
import sqlite3
import struct
import subprocess
import sys

import winevidence as we


def check_object(item):
    path, tls, bodies = item
    for name, code, relocs, _ in we.cmp.objfuncs(path)[1]:
        if name not in bodies:
            continue
        for a, (linked, refs) in list(bodies[name].items()):
            if len(code) != len(linked) or len(relocs) != len(refs):
                continue
            actual = bytearray(code)
            predicted = bytearray(code)
            complete = True
            for off, kind, target, *_ in relocs:
                if off not in refs or target != refs[off][0]:
                    break
                addend, = struct.unpack_from('<i', code, off)
                if (kind, addend) != refs[off][3:5]:
                    break
                if refs[off][2] in ('call', 'jmp'):
                    assert kind == 4 and addend == 0
                if 4 <= kind <= 9:
                    base = a + off + kind
                elif kind == 3:
                    base = 0
                else:
                    assert kind == 11
                    base = tls
                struct.pack_into('<i', actual, off, refs[off][1] + addend - base)
                expected = refs[off][5]
                if expected is None or expected != refs[off][1]:
                    complete = False
                else:
                    struct.pack_into('<i', predicted, off, expected + addend - base)
            else:
                if actual == linked:
                    if complete:
                        assert predicted == linked
                    del bodies[name][a]
    for name, missing in bodies.items():
        if missing:
            raise AssertionError(f'{path} {name} differs at {hex(next(iter(missing)))}')


def check_patterns(db, image, begin, end, refs):
    checked = set()
    query = """SELECT f.symbol,f.rva,f.size,p.other_rva FROM functions f
               JOIN patterns p USING(symbol,rva)"""
    for n, a, size, other in db.execute(query):
        assert size
        offsets = sorted(refs[n, a])
        key = a, size, tuple(offsets), other
        if key in checked:
            continue
        checked.add(key)
        code = image[a:a+size]
        parts = [re.escape(code[i:j]) for i, j in zip([0]+[p+4 for p in offsets], offsets+[size])]
        pattern = re.compile(b'.{4}'.join(parts), re.DOTALL)
        if other is None:
            # Start again one byte after the first hit to catch overlapping copies.
            assert pattern.search(image, begin, end).start() == a
            assert not pattern.search(image, a+1, end), (n, hex(a))
        else:
            assert begin <= other != a and other+size <= end and pattern.match(image, other)
    assert db.execute('SELECT count(*) FROM patterns').fetchone() == db.execute(
        'SELECT count(*) FROM functions WHERE size>0').fetchone()
    print(f'Checked {len(checked)} distinct patterns against DLL code.')


def check(db):
    assert db.execute('PRAGMA integrity_check').fetchall() == [('ok',)]
    assert not db.execute('PRAGMA foreign_key_check').fetchall()
    meta = dict(db.execute('SELECT * FROM metadata'))
    dll = Path(we.cmp.DLL['new'])
    objects = we.objects()
    assert hashlib.sha256(dll.read_bytes()).hexdigest() == meta['sha256']
    assert we.digest(objects) == meta['objects']
    image, _, sections = we.reg.pd.load(dll)
    tls, = [a for name, a, *_ in sections if name == b'.tls']
    start, end = we.ws.pe_symbols(dll, image)[-2:]
    base = int(meta['image_base'], 0)

    def relative(p):
        return p + 4 + struct.unpack_from('<i', image, p)[0]

    tool = shutil.which('llvm-readobj-18') or 'llvm-readobj'
    out = subprocess.check_output([tool, '--coff-exports', dll], text=True)
    exports = {(n, int(a, 16)) for n, a in re.findall(r'Name: (\S+)\s+RVA: (0x\w+)', out)
               if start <= int(a, 16) < end}
    assert exports and exports == set(db.execute("SELECT symbol,rva FROM roots WHERE source='export'"))
    roots = set()
    slots = set()
    for name, a, source, label, site in db.execute('SELECT * FROM roots'):
        roots.add((name, a))
        if source.endswith(' slot'):
            assert struct.unpack_from('<Q', image, site)[0] == base + a
            slots.add((label, source, site, name, a))
        elif source == 'type registration':
            assert image[site] == 0xe9 and relative(site+1) == a
        elif source == 'startup jump':
            assert a == site and image[a] == 0xe9
        elif source == 'export':
            assert struct.unpack_from('<I', image, site)[0] == a
        else:
            assert source in ('Lua callback', 'Lua registration')
    catalog = we.reg.collect(dll, next(p for p in objects if p.name == '_unit_all.cpp.obj'))
    assert slots == {(m.label, m.role+' slot', m.address+8*m.slot, m.symbol, m.target)
                     for m in catalog.methods}
    assert slots == {(label, role+' slot', site, sym, dest) for label, role, site, sym, dest in
                     db.execute('SELECT label,role,site,symbol,rva FROM vtables')}
    initializers = set()
    for label, site, sym, _, _, addend, getter_slot, getter, string, create_slot in db.execute(
            'SELECT * FROM startup'):
        e = catalog.entries[label]
        initializers.add(e.initializer)
        assert struct.unpack_from('<Q', image, site)[0] == base+e.initializer
        if sym:
            assert addend == 0 and (sym, e.initializer) in roots
        assert struct.unpack_from('<Q', image, e.factory+8*getter_slot)[0] == base+getter
        assert struct.unpack_from('<Q', image, e.factory+8*create_slot)[0] == base+e.create
        assert relative(getter+3) == string and image.startswith(label.encode()+b'\0', string)
    assert len(initializers) == len(catalog.entries)
    push, = db.execute('SELECT rva FROM fixed WHERE symbol=?', (we.PUSH,)).fetchone()
    named = set()
    for reg, site, ptr, string, label, a, name in db.execute('SELECT * FROM lua_bindings'):
        assert reg <= site and image[site] == 0xe8 and relative(site+1) == push
        assert image[ptr-3:ptr] == b'\x48\x8d\x15' and relative(ptr) == a
        assert image[string-3:string] == b'\x4c\x8d\x0d'
        assert image.startswith(label.encode()+b'\0', relative(string))
        if name:
            named.add((name, a, label, site))
    assert named and named == set(db.execute(
        "SELECT symbol,rva,label,site FROM roots WHERE source='Lua callback'"))

    paths = {}
    files = defaultdict(dict)
    refs = defaultdict(dict)
    bad = set()
    for n, a, off, kind, t, dest, why, coff, addend, expected in db.execute('SELECT * FROM operands'):
        refs[n, a][off] = t, dest, kind, coff, addend, expected
        if why in ('followed', 'observed', 'ambiguous target'):
            assert expected is None
        if why == 'conflict':
            bad.add((n, a))
    for n, a, _, depth, status, obj, size, parent, src, via in db.execute('SELECT * FROM functions'):
        paths[n, a] = depth, parent, src, via
        if status in ('identical', 'instructions match'):
            assert size and bool(refs[n, a]) == (status == 'instructions match')
            files[obj].setdefault(n, {})[a] = image[a:a+size], refs[n, a]
        else:
            assert not size and (n, a) not in refs
    assert roots == {k for k, row in paths.items() if row[0] == 0}
    followed = set()
    blocked = {n for n, in db.execute('SELECT DISTINCT target FROM disputed')}
    for n, a, site, op, t, dest, why, status in db.execute('SELECT * FROM calls'):
        assert image[site] == {'call': 0xe8, 'jmp': 0xe9}[op]
        assert relative(site+1) == dest
        if why == 'followed':
            assert (n, a) not in bad and t not in blocked and status
            followed.add((n, a, site, t, dest))
        if why == 'ambiguous target':
            assert t in blocked and (t, dest) not in paths
    for (n, a), (depth, parent, src, via) in paths.items():
        if depth:
            assert paths[parent, src][0]+1 == depth
            assert (parent, src, via, n, a) in followed
    check_patterns(db, image, start, end, refs)
    by_file = {p.name:p for p in objects}
    assert len(by_file) == len(objects)
    count = sum(len(rows) for file in files.values() for rows in file.values())
    with ProcessPoolExecutor(6) as pool:
        list(pool.map(check_object, ((by_file[p], tls, rows) for p, rows in files.items())))
    print(f'Checked {len(roots)} direct names, {len(paths)-len(roots)} inferred names, '
          f'{len(followed)} calls and jumps. Reproduced {count} function bodies from COFF.')


if __name__ == '__main__':
    with sqlite3.connect(we.DB.resolve().as_uri() + '?mode=ro', uri=True) as db:
        check(db)
