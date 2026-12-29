"""Check the combined XP2 inventory against the DLL and the earlier passes."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re
import sys

from winreview import Review, read, check_estimates, type_ids, SHARED_REFERENCES, SHARED_SORT
import winnames as wn
import winreplay
import winevidence as we


def check(folder, out):
    r = Review(folder)
    r.separate_areas()
    # A function can have users outside the object that contributed its code.
    assert len(SHARED_REFERENCES) == len(list(read(Path('.'), 'windows-shared.tsv')))
    assert not r.scope.keys() & (set(SHARED_REFERENCES) | SHARED_SORT | {0x60d810})
    for a in (0x1744a0,0x2546a0,0x2553b0,0x93c430):
        assert any(op=='call' and t==0x449a40 for _,op,t in r.events[a])
    for a in (0x72c660,0x72e480,0x72e600,0x7307d0):
        assert any(op=='call' and t==0x60d810 for _,op,t in r.events[a])
    import struct
    offsets = (0,1,1,0,-1,-1,1,0,-1,-1,0,1)
    assert r.img[0xb61670:0xb616a0] == struct.pack('<12i', *offsets)
    for table in (0xb61670,0xb61688):
        assert struct.pack('<I',table) in r.code[0x60d810]
    assert r.incoming[0x72d1d0]=={0x60e020} and r.scope[0x60e020]=='World Builder'
    assert 0x72d1d0 not in r.ptr.values()
    rows = list(read(out, 'mapping.csv'))
    r.influence_map_cleanup()
    assert [int(a, 16) for a, *_ in rows] == r.starts
    names = {int(a, 16): n for a, n, *_ in rows if n}
    assert 'IInfluenceMap' in names[0x9b59a0] and 'IInfluenceMap' in names[0x4390]
    assert 'IGame' in names[0x9b5970] and 'IGame' in names[0x4380]
    r.export_tables()
    r.signal_names()
    changed=check_estimates(r)
    assert list(read(out,'estimate-changes.csv'))==[list(x) for x in changed]
    for a,t,n in type_ids(r.img):
        assert 'GameEffects::Objects::'+n+'::GetTypeId' in names[a]
    signals=list(read(out,'signals.csv'))
    assert signals==[list(map(str,row)) for row in r.signal_changes]
    for a,h,p,b,hook,old,new in signals:
        a,h,p,b=map(lambda x:int(x,16),(a,h,p,b))
        assert any(t==h for _,_,t in r.events[a])
        assert any(t==b for _,_,t in r.events[r.ptr[p+16]])
        assert any(r.img.startswith(hook.encode()+bytes(1),t) for _,_,t in r.events[b])
        assert new!=old and ('g_'+new.split('g_',1)[1].split('@')[0]) in Path('src/Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.cpp').read_text()
    revised=we.ws.demangle(set(r.revised.values()))
    recorded=list(read(out,'corrections.csv'))
    assert recorded == [list(map(str,row)) for row in r.corrections]
    for addr, table, slot, before, symbol in recorded:
        a, p, i = int(addr,16),int(table,16),int(slot)
        assert r.ptr[p+i*8] == a and r.original[a][0] == 'estimate'
        assert set(before.split(' | ')) == r.prior[a]
        assert any((i*8,symbol) in slots for slots in r.tables.values())
    for addr, name, how, area, length in rows:
        a = int(addr, 16)
        assert area == r.scope.get(a, '')
        assert int(length) == len(r.code[a])
        assert bool(name) == (how != 'unnamed')
        if a in r.revised:
            assert how == ('corrected from source' if any(int(row[0],16)==a for row in changed) else
                           'corrected from Lua hook' if any(int(row[0],16)==a for row in signals)
                           else 'corrected from export table')
            assert name==revised.get(r.revised[a],r.revised[a])
        elif a not in r.unresolved:
            assert (how, name) == (r.original[a][0], r.original[a][2])
    pending = []
    for row in read(out, 'inspect.csv'):
        pending.append(int(row[0],16))
        cpp, old = int(row[8]), int(row[15])
        assert bool(cpp)==bool(row[17]) and bool(old)==bool(row[16])
        assert row[14] == ('both' if old and cpp else '2020 only' if old else 'C++ only' if cpp else 'neither')
    assert pending == sorted(r.unknown - names.keys())
    fixes = list(read(out, 'boundaries.csv'))
    assert {int(a, 16) for a, op, *_ in fixes if op == 'add'} == r.extra
    assert {int(a, 16): tuple(int(v, 16) for v in row[:3])
            for a, op, *row in fixes if op == 'merge'} == r.interior
    for a in (0x2ce95, 0x58ff93, 0x9908f1, 0x9914a1, 0x9b051d):
        assert a not in r.end and r.img[a-1:a+2] == b'\x48\xff\x25'
    assert r.code[0x9908f0][:3] == b'\x48\xff\x25'
    assert r.interior[0x2aacf0][0]==0x2aace0
    assert r.code[0x2aace0][7:19]==bytes.fromhex('41 b9 81 fa 9a 20 41 b8 cc 84 bf 8b')
    assert wn.relative(r.img,0x2aace0+27)==0x4366a0
    assert not (r.interior.keys() & set(r.ptr.values()))
    assert all(root in names or root in r.unresolved for root, _, _ in r.interior.values())
    checked = Counter()
    evidence = defaultdict(set)
    for addr, name, how, witness, owner, symbol in read(out, 'evidence.csv'):
        a = int(addr, 16)
        assert a in names and a in r.unknown
        assert name and witness
        evidence[a].add((name, how))
        checked[how] += 1
        if how == 'import jump':
            assert r.imports[a] == symbol
            assert r.img[a:a+2] == b'\xff\x25'
            assert wn.relative(r.img, a+2) == int(witness, 16)
        if how == 'callback type':
            table, desc, i = re.fullmatch(r'table (0x\w+), type (0x\w+), slot (\d+)', witness).groups()
            p, d = int(table, 16), int(desc, 16)
            assert r.ptr[p+int(i)*8] == a and symbol.endswith('::'+wn.METHODS[int(i)])
            getter = r.ptr[p+24]
            assert wn.relative(r.img, getter+3) == d
            key = r.img[d+16:d+1040].split(b'\0')[0].decode()
            assert key in symbol or (key.startswith('.?AV<lambda_') and key[4:-2] in symbol)
        if how == 'shared object destruction':
            create, table, delta = re.fullmatch(r'Create at (0x\w+), table (0x\w+), adjustment (\d+)', witness).groups()
            p = int(table, 16)
            assert r.ptr[p] == a and p not in r.instances
            assert int(create, 16) in r.incoming[p]
            assert r.code[a][:5] == bytes.fromhex('48 83 c1 10 e9') and int(delta) == 16
            assert wn.relative(r.img, a+5) in r.end
        if how in ('all fields resolved', 'unique linked method'):
            targets = [int(t, 16) for t in witness.split(', ')]
            def reproduces(c, rs):
                keys = list(dict.fromkeys(t for _, _, t, *_ in rs))
                if how == 'all fields resolved':
                    actual = {}
                    for field in rs:
                        op = we.ws.decode(r.img, a, c, field, r.tls)
                        actual[op.name] = op.address
                    if sorted(actual.values()) != targets:
                        return False
                else:
                    actual = dict(zip(keys, targets))
                return winreplay.bind(c, rs, a, r.tls, actual) == r.code[a]
            assert any(reproduces(c, rs) for (c, rs), obj in r.funcs[symbol].items()
                       if obj == owner and len(c) == len(r.code[a])), (addr, symbol)
        if how=='reviewed archive field':
            table,i=re.match(r'table (0x\w+), slot (\d+)',witness).groups()
            assert r.ptr[int(table,16)+8*int(i)]==a
            assert int(i) in (0,1,3,4,7,8,14)
        if how=='folded property resolver':
            assert symbol.startswith('??$ResolveProperties@')
            assert r.img[0xa6b610:].startswith(b'SELECT Name, Value FROM TypeProperties')
            def resolves(c,rs):
                values={n:0xa6b610 if n.startswith('??_C@') else 0x625350 for _,_,n,*_ in rs}
                return winreplay.bind(c,rs,a,r.tls,values)==r.code[a]
            assert any(resolves(c,rs) for (c,rs),obj in r.funcs[symbol].items() if obj==owner)
        if how == 'reviewed export table':
            t, p, i = re.match(r'(\S+) at (0x\w+), slot (\d+)',witness).groups()
            assert r.ptr[int(p,16)+8*int(i)] == a
            assert dict(r.tables[t])[8*int(i)] == symbol
    assert evidence.keys() == names.keys() & r.unresolved
    for addr, name, how, *_ in rows:
        if int(addr, 16) in evidence:
            assert (name, how) in evidence[int(addr, 16)]
    for addr, label, path, why in read(Path('.'), 'windows-reviewed.tsv'):
        assert int(addr, 16) in names and why and (Path('src')/path).is_file()
    for addr, label, why in read(Path('.'),'windows-helpers.tsv'):
        a = int(addr, 16)
        assert why and a in names, addr
        if a in r.unresolved:
            assert (label,'reviewed helper') in evidence[a], addr
        else:
            # An automatic pass now identifies this helper independently.
            assert label == names[a] and label in r.prior[a], addr
    print('Checked', len(rows), 'entries,', len(fixes), 'boundary changes,',
          sum(checked.values()), 'pieces of evidence and', len(pending), 'remaining addresses.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--input', type=Path, default=Path('matches/updated-report'))
    parser.add_argument('--out', type=Path, default=Path('matches/current-report'))
    args = parser.parse_args()
    check(args.input, args.out)
