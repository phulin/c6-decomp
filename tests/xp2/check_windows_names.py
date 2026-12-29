"""Verify the new rows against object data, runtime pointers and both original DLLs."""
import hashlib
from pathlib import Path
import pickle
import sqlite3
import struct
import sys

import wincross as cross
import winnames as names
from winreplay import Inputs, we


def check_names(db,inp,cur):
    image = inp.image
    tables = names.load_tables(inp.paths)
    for n,rows in tables.items():
        if n.startswith(names.FUNC):
            assert len(rows)==6
            for i,(off,target) in enumerate(rows):
                assert off==i*8 and target.startswith('?'+names.METHODS[i]+'@')
    def ptr(site):
        return struct.unpack_from('<Q',image,site)[0]-cross.BASE
    def rel(off):
        return off+4+struct.unpack_from('<i',image,off)[0]
    types = set()
    typed = {}
    for p,key,d,move,owner,scope in db.execute('SELECT * FROM n.lambda_tables'):
        types.add(ptr(d))
        assert image.startswith(b'.?AV'+key.encode('ascii')+b'@@\0',d+16)
        assert rel(move)==p and ptr(p+8)<=move<ptr(p+8)+128
        get = ptr(p+24)
        assert image[get:get+3]==b'\x48\x8d\x05' and image[get+7]==0xc3
        assert rel(get+3)==d and image.startswith(b'\x48\x8d\x41\x08\xc3',ptr(p+40))
        typed[p] = key
    assert len(types)==1
    count = 0
    for p,slot,a,method,_ in db.execute('SELECT * FROM n.slots'):
        assert ptr(p+8*slot)==a and names.METHODS[slot]==method
        count+=1
    assert count==6*len(typed)
    for p,t,i,s,a,f,obj in db.execute('SELECT * FROM n.methods'):
        assert ptr(p+8*i)==a and tables[t][i]==(8*i,s)
        assert names.check_code(inp,s,a)==(f,obj)
    for p,t,n,a,off in db.execute('SELECT * FROM n.table_refs'):
        assert rel(a+off)==p and any(
            any(r[:3]==(off,4,t) for r in rs) for code,rs in inp.funcs[n])
    start,end = inp.rdata
    for n,a,obj,off,t,d,size in db.execute('SELECT * FROM n.strings'):
        value = inp.literals[obj][t]
        assert len(value)==size and image.find(value,start,end)==d
        assert image.find(value,d+1,end)==-1
        (code,rs), = inp.funcs[n]
        r, = [r for r in rs if r[0]==off and r[2]==t]
        assert we.ws.decode(image,a,code,r,inp.tls).address==d
        assert we.cmp.mask(image[a:a+len(code)],rs)==we.cmp.mask(code,rs)
    for n,a,site,kind,t,b in db.execute('SELECT * FROM n.branches'):
        assert cur.refs[site][2:]==(kind,b)
        assert any(r[:3]==(site+1-a,4,t) for r in next(iter(inp.funcs[n]))[1])
        assert names.check_code(inp,t,b)
    assert not db.execute('SELECT 1 FROM n.labels JOIN n.conflicts USING(name,rva)').fetchone()
    print('Checked',len(typed),'callback tables and all stored names, pointers and strings.')


def check_pairs(db,old,cur):
    replayed = set()
    for a,b,method,depth,_ in db.execute('SELECT * FROM pairs'):
        if method=='call':
            continue
        span = old.starts[old.index[a]+1]-a
        assert span==cur.starts[cur.index[b]+1]-b
        code = bytearray(old.image[a:a+span])
        for off,op,t in old.bodies[a][1]:
            x,y,kind,dest = old.refs[a+off]
            u,v,newkind,target = cur.refs[b+off]
            assert x-a==u-b and y-a==v-b and op==kind==newkind
            assert struct.unpack_from('<i',code,x-a)[0]==dest-y
            struct.pack_into('<i',code,x-a,target-v)
        assert code==cur.image[b:b+span],(hex(a),hex(b))
        replayed.add((a,b))
    count = 0
    for a,b,off,op,t,dest,bad in db.execute('SELECT * FROM branches'):
        assert (a,b) in replayed
        for img,addr,target in [(old.image,a+off,t),(cur.image,b+off,dest)]:
            assert img[addr]==(0xe8 if op=='call' else 0xe9)
            assert addr+5+struct.unpack_from('<i',img,addr+1)[0]==target
        count+=1
    assert not db.execute("""SELECT 1 FROM additions WHERE current IN
         (SELECT predicted FROM validation WHERE predicted<>actual UNION SELECT current FROM conflicts)
         OR current NOT IN (SELECT current FROM supported)""").fetchone()
    assert not db.execute("""SELECT 1 FROM additions a WHERE a.method<>'body' AND NOT EXISTS
         (SELECT 1 FROM branches b JOIN supported s ON s.current=b.current
          WHERE b.current_target=a.current AND b.old_target=a.old AND NOT b.conflict)""").fetchone()
    print('Reproduced',len(replayed),'complete DLL intervals and checked',count,'paired branches.')


def main():
    inp = Inputs()
    _,_,o,b,_=pickle.load(open(Path(we.cmp.S)/'al2.pkl','rb'))
    old = cross.Binary('old',o)
    cur = cross.Binary('new',b)
    with sqlite3.connect(cross.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        meta = dict(db.execute('SELECT * FROM metadata'))
        for key,p in [('n',names.DB),('e',we.DB),('p',names.wi.DB),('old',old.path),('new',cur.path)]:
            assert hashlib.sha256(p.read_bytes()).hexdigest()==meta[key]
        db.execute('ATTACH ? AS n',(names.DB.resolve().as_uri()+'?mode=ro',))
        assert db.execute('PRAGMA integrity_check').fetchall()==[('ok',)]
        assert db.execute('PRAGMA n.integrity_check').fetchall()==[('ok',)]
        check_pairs(db,old,cur)
        check_names(db,inp,cur)


if __name__=='__main__':
    main()
