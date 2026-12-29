"""Verify all graph estimates against the two sets of raw branches."""
from collections import defaultdict
from pathlib import Path
import sqlite3
import struct
import sys
import wingraph as g


def inspect(study,db):
    assert db.execute('PRAGMA integrity_check').fetchall()==[('ok',)]
    assert g.inputs(study)==dict(db.execute('SELECT * FROM metadata'))['regions']
    clean=dict(db.execute('SELECT * FROM clean_nodes'))
    actual=dict(db.execute('SELECT old,current FROM seeds'))
    assert study.seed==actual
    assert len(clean)==len(set(clean.values()))
    assert not db.execute('SELECT 1 FROM additions WHERE score<0.8 OR margin<0.18 OR (neighbors<2 AND context<2)').fetchone()
    checked=0
    for a,b,op,k,t,v,u,level,parent in db.execute("""SELECT a.old,a.rva,e.direction,e.neighbor,
            e.current_neighbor,e.adjacent,e.current_adjacent,a.round,e.neighbor_round FROM additions a
            JOIN evidence e ON e.rva=a.rva"""):
        assert parent<level and clean[k]==t and clean[a]==b
        for graph,x,y,z in [(study.old,a,k,v),(study.new,b,t,u)]:
            start,end = (x,y) if op=='out' else (y,x)
            locations=graph.sites[start,end]
            assert locations
            for site,kind in locations:
                data=graph.binary.image
                assert data[site]==(0xe8 if kind=='call' else 0xe9)
                assert site+5+struct.unpack_from('<i',data,site+1)[0]==end
            if op in ('before','after'):
                seq=[dest for site,kind,dest in graph.events[start]]
                assert any(pair==((x,z) if op=='before' else (z,x)) for pair in zip(seq,seq[1:]))
        checked+=1
    # Score each accepted pair independently from the saved profiles.
    rounds=dict(db.execute('SELECT old,round FROM correspondences'))
    for k in sorted(set(rounds.values())-{0}):
        seed={a:b for a,b in clean.items() if rounds[a]<k}
        left=study.old.profile({a:a for a in seed})
        right=study.new.profile({b:a for a,b in seed.items()})
        w={x:g.weight(x,max(len(left[x]),len(right[x]))) for x in left.keys()|right.keys()}
        ix=defaultdict(set)
        iy=defaultdict(set)
        for x in w:
            for a in left[x]:
                ix[a].add(x)
            for b in right[x]:
                iy[b].add(x)
        for a,b,score,margin in db.execute('SELECT old,rva,score,margin FROM additions WHERE round=?',(k,)):
            assert b in study.unknown
            def sim(i,j):
                return round(2*sum(w[x] for x in ix[i]&iy[j])/
                     (sum(w[x] for x in ix[i])+sum(w[x] for x in iy[j])),8)
            assert sim(a,b)==score
            other=[0]
            for x in ix[a]|iy[b]:
                if max(len(left[x]),len(right[x]))>40:
                    continue
                if x in ix[a]:
                    other.extend(sim(a,j) for j in right[x] if j!=b)
                if x in iy[b]:
                    other.extend(sim(i,b) for i in left[x] if i!=a)
            assert abs(score-max(other)-margin)<1e-7
    print('Verified',checked,'graph connections, scores and runner-up comparisons.')


if __name__=='__main__':
    with sqlite3.connect(g.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        inspect(g.Study(),db)
