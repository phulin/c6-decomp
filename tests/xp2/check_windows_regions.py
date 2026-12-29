"""Audit candidate boundaries, held-out blocks and the combined address count."""
from pathlib import Path
import sqlite3
import sys

import winregions as wr
import winname_report as report


def check():
    s = wr.Study()
    with sqlite3.connect(wr.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        assert db.execute('PRAGMA integrity_check').fetchall()==[('ok',)]
        assert wr.fingerprint(s.db)==dict(db.execute('SELECT * FROM metadata'))['cross']
        assert set(db.execute('SELECT rva,start,end FROM interior'))=={
            (a,x,y) for a,(x,y) in s.removed.items()}
        assert not db.execute('SELECT 1 FROM additions JOIN object_only USING(rva)').fetchone()
        assert not db.execute('SELECT 1 FROM additions JOIN interior USING(rva)').fetchone()
        index = {a:i for i,a in enumerate(s.M)}
        for row in db.execute('SELECT * FROM additions'):
            a,r,n,o,left,right,lo,hi,m,k,size,actual,c,f,x,y,var,mp,ref,other,*_ = row
            i,j = index[r],s.rank[a]
            assert a not in s.named and n not in s.prior
            assert s.scope[i]==[(n,o)] and len(s.info[i])==1
            assert size==actual==s.ms[i]==s.bs[j]
            assert x+y>=4 and var>=3 and ref!=0 and other in (None,a)
            l,h = index[left],index[right]
            p,q = s.rank[lo],s.rank[hi]
            assert s.anchors[l]==p and s.anchors[h]==q
            assert h-l-1==m and q-p-1==k and l<i<h and p<j<q
            for flex,cost in [(False,c),(True,f)]:
                assert (i-l-1,j-p-1,cost) in wr.align(s.ms[l+1:h],s.bs[p+1:q],flex)
        for w in (16,64):
            seen = set()
            for fold in range(5):
                visible = {i:j for i,j in s.anchors.items() if i//w%5!=fold}
                held = {i:j for i,j in s.anchors.items() if i//w%5==fold}
                assert set(held.values()).isdisjoint(visible.values())
                for k,r,pred,actual in db.execute('SELECT width,map_rva,prediction,actual FROM checks WHERE width=?',(w,)):
                    if index[r] in held:
                        assert s.B[held[index[r]]]==actual and pred in s.rank
                        seen.add(r)
            assert len(seen)==db.execute('SELECT count(*) FROM checks WHERE width=?',(w,)).fetchone()[0]
        additions = {a for a, in db.execute('SELECT rva FROM additions')}
    with sqlite3.connect(wr.cross.DB.resolve().as_uri()+'?mode=ro',uri=True) as cross:
        data = list(report.rows(cross,True))
        assert {a for a,g,items in data if g!='unnamed'}==(s.named-set(s.removed)) | additions
        assert len(data)==len(set(s.B)|s.named)-len(set(s.removed)&s.named)
    print('Checked regional estimates, discarded starts, both holdouts and the combined report.')


if __name__=='__main__':
    check()
