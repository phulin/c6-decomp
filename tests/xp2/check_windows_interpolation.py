"""Check every exact fit and every selected estimate against the pinned XP2 inputs."""
from collections import defaultdict
import hashlib
from pathlib import Path
import sqlite3
import struct
import sys

import wininterpolate as wi
from winreplay import Inputs, we


def verify(db, inp):
    meta = dict(db.execute('SELECT * FROM metadata'))
    assert db.execute('PRAGMA integrity_check').fetchall() == [('ok',)]
    for key,p in [('map',Path(we.cmp.MP)), ('alignment',Path(we.cmp.S)/'al2.pkl'), ('input',we.DB)]:
        assert meta[key] == hashlib.sha256(p.read_bytes()).hexdigest()
    assert meta.items() >= inp.meta.items()
    predicted = defaultdict(dict)
    for n,off,k,t,a,add in db.execute('SELECT * FROM predicted'):
        predicted[n][off] = k,t,a,add
    fits = 0
    for n,a,obj,size,count,distinctive in db.execute('SELECT * FROM byte_fits'):
        assert n not in inp.direct
        (code,rs), = inp.funcs[n].keys()
        assert size == len(code) and count == len(rs) == len(predicted[n])
        assert inp.funcs[n][code,rs] == obj
        out = bytearray(code)
        for off,k,t,v,same in rs:
            kind,target,dest,add = predicted[n][off]
            assert (kind,target,add) == (k,t,struct.unpack_from('<i',code,off)[0])
            literal = we.ws.literal(t,inp.literals[obj])
            if same and (t.startswith('$') or t == n):
                assert dest == (a+v if t.startswith('$') else a)
            elif literal:
                assert inp.image.startswith(literal,dest)
            else:
                assert inp.fixed[t] == dest
            base = 0 if k == 3 else inp.tls if k == 11 else a+off+k
            struct.pack_into('<i',out,off,dest+add-base)
        assert inp.image.startswith(out,a), (n,a)
        fits += 1
    extra = 0
    for n,a,site,t,b,op in db.execute('SELECT * FROM extra_calls'):
        assert inp.image[site] == (0xe8 if op == 'call' else 0xe9)
        assert site+5+struct.unpack_from('<i',inp.image,site+1)[0] == b
        code,rs = next(iter(inp.funcs[n]))
        assert code[site+1-a:site+5-a] == bytes(4)
        assert any(r[:3] == (site+1-a,4,t) for r in rs)
        extra += 1
    assert not db.execute('SELECT 1 FROM proposals JOIN withheld USING(symbol)').fetchone()
    assert not db.execute("""SELECT 1 FROM guesses WHERE method IN
        ('within object','compiled order','across objects') AND old_span<>new_span""").fetchone()
    assert not db.execute("""SELECT 1 FROM proposals p JOIN tentative_replay t USING(symbol)
        WHERE t.wrong>0""").fetchone()
    selected = dict(db.execute('SELECT symbol,rva FROM proposals'))
    assert not selected.keys() & inp.direct.keys()
    refs = defaultdict(dict)
    for n,a,off,k,t,add,observed,expected,source in db.execute('SELECT * FROM tentative_operands'):
        if n not in selected:
            continue
        if source == 'estimate' and t not in selected:
            expected = None
        if expected is not None:
            assert expected == observed and (source != 'estimate' or selected[t] == expected)
        refs[n][off] = k,t,add,observed,expected
    replayed = set()
    for n,a,body,count,known in db.execute('SELECT symbol,rva,body,fields,predicted FROM proposals'):
        if body != 'same instructions':
            assert count is None and known is None
            continue
        assert len(refs[n]) == count and sum(x[-1] is not None for x in refs[n].values()) == known
        for code,rs in inp.funcs[n]:
            if len(rs)!=count:
                continue
            out = bytearray(code)
            for off,k,t,*_ in rs:
                add, = struct.unpack_from('<i',code,off)
                if off not in refs[n] or refs[n][off][:3] != (k,t,add):
                    break
                _,_,_,observed,expected = refs[n][off]
                dest = observed if expected is None else expected
                base = 0 if k == 3 else inp.tls if k == 11 else a+off+k
                struct.pack_into('<i',out,off,dest+add-base)
            else:
                if inp.image.startswith(out,a):
                    break
        else:
            raise AssertionError((n,hex(a)))
        if count == known:
            replayed.add(a)
    print(f'Checked {fits} byte fits, {extra} extra branches and {len(selected)} proposals.')
    print(f'{len(replayed-set(inp.direct.values()))} new addresses reproduced using estimated or direct inputs.')


if __name__ == '__main__':
    with sqlite3.connect(wi.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        verify(db,Inputs())
