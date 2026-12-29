"""Verify the accepted C++ graph evidence and wrapper bytes against XP2."""
from pathlib import Path
import sqlite3
import struct
import sys

import wingraph as g
import winname_report as report
import winobjectgraph as objects


def check(db):
    obj,dll,inp,known,owners,seeds,unknown=objects.prepare()
    assert db.execute('PRAGMA integrity_check').fetchall()==[('ok',)]
    assert seeds==dict(db.execute('SELECT * FROM anchors'))
    left=g.Graph.profile(obj,seeds)
    right=dll.profile({a:a for a in seeds.values()})
    accepted={}
    count=0
    for n,a,owner,method,score,margin,neighbors,context,alt,other,same,decision in db.execute(
            'SELECT * FROM additions'):
        assert a in unknown and n not in known and a not in accepted
        accepted[a]=n
        (code,rs),=inp.funcs[n]
        evidence=list(db.execute('SELECT direction,neighbor,adjacent FROM evidence WHERE symbol=?',(n,)))
        assert len({b for direction,b,c in evidence if not c})==neighbors
        assert sum(bool(c) for direction,b,c in evidence)==context
        for key in evidence:
            assert n in left[key] and a in right[key]
            op,b,c=key
            src,dest=(a,b) if op=='out' else (b,a)
            assert dll.sites[src,dest]
            for site,kind in dll.sites[src,dest]:
                assert inp.image[site]==(0xe8 if kind=='call' else 0xe9)
                assert site+5+struct.unpack_from('<i',inp.image,site+1)[0]==dest
            count+=1
        if method=='adjustment and jump':
            assert same and len(code)==9 and code[:3]==b'\x48\x83\xc1'
            assert inp.image[a:a+5]==code[:5] and rs[0][:2]==(5,4)
            assert a+9+struct.unpack_from('<i',inp.image,a+5)[0]==seeds[rs[0][2]]
        else:
            assert score>=0.8 and margin>=0.18 and (same or neighbors>=3)
    with sqlite3.connect(g.cross.DB.resolve().as_uri()+'?mode=ro',uri=True) as original:
        data=list(report.rows(original,objects=True))
        assert {a for a,category,t in data if category=='unnamed'}==unknown-accepted.keys()
    print('Checked',len(accepted),'proposals and',count,'graph features.')


if __name__=='__main__':
    with sqlite3.connect(objects.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        check(db)
