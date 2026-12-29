"""Cross-check the registration map against actual XP2 pointers and COFF table slots."""
import sqlite3
from pathlib import Path
import struct
import sys
from unittest.mock import patch

import cmp
import cmp2
import winregistrations as wr
import winsymbols


def check(db):
    obj = Path('obj6/_unit_all.cpp.obj')
    dll = Path(cmp.DLL['new'])
    with patch.object(cmp, 'loadmap', side_effect=AssertionError), \
            patch.object(cmp, 'locate', side_effect=AssertionError):
        catalog = wr.collect(dll, obj)
    data, _, _ = wr.pd.load(dll)
    base = int(dict(db.execute('SELECT * FROM metadata'))['image_base'], 0)
    tables = cmp2.vtabs(obj)
    assert len(catalog.entries) == 1158
    assert all(r.instance for r in catalog.entries.values())
    assert len(catalog.tables) == 2 * len(catalog.entries)
    assert len(catalog.bindings()) == len({m.symbol for m in catalog.methods})
    assert all(r.source != 'no compiled class' for r in catalog.entries.values())
    earlier = Path(cmp.DLL['old']).read_bytes()
    for label in ('EFFECT_ADJUST_UNIT_NO_BARB_XP_LIMIT', 'REQUIREMENT_PLAYER_HAS_GREAT_PERSON_CLASS'):
        literal = label.encode() + bytes(1)
        assert literal not in earlier and data.count(literal) == 1
        assert catalog.entries[label].source == 'Create'
    saved = {row[0]: row[1:] for row in db.execute('SELECT * FROM registrations')}
    for r in catalog.entries.values():
        assert saved[r.label] == (r.initializer, r.register, r.factory, r.create, r.instance, r.source)
        assert data[r.initializer] == 0xe9
        assert r.initializer + 5 + struct.unpack_from('<i', data, r.initializer+1)[0] == r.register
        assert r.register + 35 + struct.unpack_from('<i', data, r.register+31)[0] == r.factory
    slots = {(name, role, slot): (symbol, addr) for name, role, slot, symbol, addr in db.execute(
        'SELECT label, role, slot, decorated, target FROM registered_methods')}
    assert len(slots) == len(catalog.methods)
    assert not db.execute("""SELECT 1 FROM bodies b JOIN locations l ON b.symbol=l.symbol
                             WHERE l.evidence='registered method' AND l.rva!=b.rva""").fetchone()
    for m in catalog.methods:
        assert slots[m.label, m.role, m.slot] == (m.symbol, m.target)
        assert (8*m.slot, m.symbol) in tables[m.table]
        assert struct.unpack_from('<Q', data, m.address + 8*m.slot)[0] == base + m.target
    functions = {n: (c, r) for n, c, r, _ in cmp.objfuncs(obj)[1] if n.startswith('?Test@CollectionCount')}
    for name in ['REQUIREMENT_COLLECTION_COUNT_EQUALS', 'REQUIREMENT_COLLECTION_COUNT_GREATERTHAN']:
        symbol, a = slots[name, 'instance', 22]
        c, relocs = functions[symbol]
        assert not relocs and len(c) == 194 and data.count(c) == 1 and data.startswith(c, a)
    catalog.report()
    print(len(slots), 'slots checked against COFF and the current XP2 DLL')


if __name__ == '__main__':
    with sqlite3.connect(winsymbols.DATABASE.resolve().as_uri() + '?mode=ro', uri=True) as db:
        check(db)
