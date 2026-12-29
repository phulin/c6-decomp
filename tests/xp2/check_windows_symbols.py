"""Rebuild each mapped instruction stream from its actual object and recorded targets.

This checks the address arithmetic and stored names separately from the
evidence for the identity of the destination.
"""
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
import hashlib
from pathlib import Path
import sqlite3
import struct
import sys

import cmp
import winsymbols
import pd


def check_object(item):
    path, bodies = item
    functions = defaultdict(list)
    for name, code, relocs, _ in cmp.objfuncs(path)[1]:
        if name in bodies:
            functions[name].append((code, relocs))
    for name, entries in bodies.items():
        for a, linked, operands in entries:
            for code, relocs in functions[name]:
                if len(code) != len(linked) or len(relocs) != len(operands):
                    continue
                if any((off, kind, target) != expected[:3]
                       for (off, kind, target, _, _), expected in
                       zip(sorted(relocs), operands)):
                    continue
                actual = bytearray(code)
                for off, kind, target, value, addend in operands:
                    if struct.unpack_from('<i', code, off)[0] != addend:
                        break
                    struct.pack_into('<i', actual, off, value + addend)
                else:
                    if actual == linked:
                        break
            else:
                raise AssertionError(f'{path} {name} at {a:#x} differs after applying recorded addresses')


def check(db):
    assert db.execute('PRAGMA integrity_check').fetchall() == [('ok',)]
    assert not db.execute('PRAGMA foreign_key_check').fetchall()
    dll = Path(cmp.DLL['new'])
    meta = dict(db.execute('SELECT key,value FROM metadata'))
    assert hashlib.sha256(dll.read_bytes()).hexdigest() == meta['sha256']
    image, _, sections = pd.load(dll)
    tls, = [a for name, a, *_ in sections if name == b'.tls']
    operands = defaultdict(list)
    sites = {}
    query = '''SELECT o.body, b.rva, o.offset, o.kind, s.decorated, o.rva, o.addend,
                      o.status, o.expected, b.status
               FROM operands o JOIN symbols s ON o.symbol=s.id JOIN bodies b ON o.body=b.id
               ORDER BY o.body, o.offset'''
    for body, a, off, kind, name, target, addend, status, expected, body_status in db.execute(query):
        assert 0 <= target < len(image)
        assert status == 'verified' or body_status not in ('anchored', 'uncertain')
        if status == 'different target':
            assert expected is not None and target != expected
        pos = a + off
        if kind == 3:
            base = 0
        elif kind == 11:
            base = tls
        else:
            assert 4 <= kind <= 9
            base = pos + 4 + (kind - 4)
        value = target - base
        assert sites.setdefault(pos, value + addend) == value + addend
        operands[body].append((off, kind, name, value, addend))
    files = {}
    bodies = 0
    query = '''SELECT b.id, b.rva, b.bytes, s.decorated, b.object
               FROM bodies b JOIN symbols s ON b.symbol=s.id'''
    for key, a, size, name, path in db.execute(query):
        names = files.setdefault(path, {})
        names.setdefault(name, []).append((a, image[a:a+size], operands[key]))
        bodies += 1
    with ProcessPoolExecutor(6) as pool:
        for _ in pool.map(check_object, files.items(), chunksize=4):
            pass
    print(f'{bodies:,} bodies reproduced from objects using {sum(map(len, operands.values())):,} '
          f'recorded references at {len(sites):,} distinct locations')


if __name__ == '__main__':
    with sqlite3.connect(winsymbols.DATABASE.resolve().as_uri() + '?mode=ro', uri=True) as db:
        check(db)
