"""Compare the two XP2 DLLs independently of the C++ and of function order."""
from bisect import bisect_left
from collections import defaultdict, Counter
import hashlib
from pathlib import Path
import pickle
import re
import shutil
import sqlite3
import struct
import subprocess
import tempfile

import winevidence as we

I32 = struct.Struct('<i')
BASE = 0x180000000


def disassemble(path, image):
    """Use LLVM to locate direct branches and RIP operands. Check the raw field."""
    tool = shutil.which('llvm-objdump-18') or 'llvm-objdump'
    rip = re.compile(rb'\[rip [+-] [^]]+\].*# 0x([0-9a-fA-F]+)')
    branch = re.compile(rb'\t(call|jmp)\s+0x([0-9a-fA-F]+)')
    fields = {}
    with subprocess.Popen([tool,'-d','-M','intel',str(path)],stdout=subprocess.PIPE) as proc:
        for line in proc.stdout:
            if b'[rip' in line:
                m = rip.search(line)
                if not m:
                    continue
                dest = int(m[1],16)-BASE
                op = 'rip'
            elif b'\tcall' in line or b'\tjmp' in line:
                m = branch.search(line)
                if not m:
                    continue
                dest = int(m[2],16)-BASE
                op = m[1].decode()
            else:
                continue
            prefix,_,_ = line.partition(b'\t')
            start,raw = prefix.split(b':',1)
            a = int(start,16)-BASE
            code = bytes.fromhex(raw.decode())
            if not image.startswith(code,a):
                raise ValueError(f'invalid instruction at {a:#x}')
            if op=='rip':
                disp = I32.pack(dest-a-len(code))
                pos = code.find(disp,2)
                if pos<2 or code.find(disp,pos+1)>=0:
                    continue
            else:
                if len(code)!=5 or code[0] != (0xe8 if op=='call' else 0xe9):
                    continue
                pos = 1
            if a+len(code)+I32.unpack_from(code,pos)[0]!=dest:
                raise ValueError(f'incorrect target at {a:#x}')
            fields[a] = (a+pos,a+len(code),op,dest)
    if proc.returncode or not fields:
        raise RuntimeError('LLVM disassembly failed')
    return fields


def decoded(path, image, digest):
    cache = Path('matches') / (digest+'.branches')
    if cache.is_file():
        raw = cache.read_bytes()
    else:
        fields = disassemble(path,image)
        raw = b''.join(struct.pack('<IBBBi',a,b-a,c-a,('rip','call','jmp').index(op),d)
                       for a,(b,c,op,d) in sorted(fields.items()))
        with tempfile.TemporaryDirectory(dir=cache.parent) as directory:
            temp = Path(directory)/cache.name
            temp.write_bytes(raw)
            temp.replace(cache)
    refs = {}
    for a,x,y,k,d in struct.iter_unpack('<IBBBi',raw):
        if (a+y+I32.unpack_from(image,a+x)[0]!=d or
            (k and image[a]!=(0xe8 if k==1 else 0xe9))):
            raise ValueError('stale disassembly')
        refs[a] = (a+x,a+y,('rip','call','jmp')[k],d)
    return refs


class Binary:
    def __init__(self,key,starts):
        self.path = Path(we.cmp.DLL[key])
        self.digest = hashlib.sha256(self.path.read_bytes()).hexdigest()
        self.image, fn, sections = we.reg.pd.load(self.path)
        fixed,base,_,lo,hi = we.ws.pe_symbols(self.path,self.image)
        if base != BASE:
            raise ValueError('unexpected image base')
        self.starts = starts
        self.index = {a:i for i,a in enumerate(starts)}
        self.imports = {a:n for n,(a,how) in fixed.items() if how in ('import','import jump')}
        self.sections = {n:(s,s+size) for n,s,size,*_ in sections}
        self.refs = decoded(self.path,self.image,self.digest)
        self.by_addr = sorted(self.refs)
        self.bodies = {}
        self.by_pattern = defaultdict(list)
        self.unwind = dict(fn)
        for a,b in zip(starts,starts[1:]):
            if a in self.imports or not lo<=a<b<=hi or b-a<8:
                continue
            body = self.body(a,b)
            if body is not None:
                self.bodies[a] = body
                self.by_pattern[body[0]].append(a)

    def target_kind(self,d):
        if d in self.imports:
            return self.imports[d]
        lo,hi = self.sections[b'.rdata']
        if lo<=d<hi:
            match = re.match(rb'[\x20-\x7e]{8,512}\0',self.image[d:d+513])
            if match:
                return match[0]
        return next((n for n,(lo,hi) in self.sections.items() if lo<=d<hi),None)

    def body(self,a,b):
        buf = bytearray(self.image[a:b].rstrip(b'\xcc'))
        if len(buf)<8:
            return
        edges = []
        shape = []
        ids = {}
        for site in self.by_addr[bisect_left(self.by_addr,a):bisect_left(self.by_addr,b)]:
            off,end,op,d = self.refs[site]
            if end>b:
                return
            if a<=d<b:
                continue
            if end-a>len(buf):
                buf = bytearray(buf+self.image[a+len(buf):end])
            buf[off-a:off-a+4] = bytes(4)
            shape.append((site-a,off-a,end-a,op,self.target_kind(d),ids.setdefault(d,len(ids))))
            edges.append((site-a,op,d))
        return (bytes(buf),tuple(shape)), tuple(edges), len(buf)-4*len(edges)



def distinctive_pairs(old,new):
    pairs = {}
    for pattern,src in old.by_pattern.items():
        dst = new.by_pattern.get(pattern,())
        if len(src)!=1 or len(dst)!=1:
            continue
        a,b = src[0],dst[0]
        if old.bodies[a][2]>=16 and compatible(old,new,a,b):
            pairs[a] = b
    return pairs


def compatible(old,new,a,b):
    # Compare the entire interval. Reject boundaries that cut an unwind record.
    if a not in old.bodies or b not in new.bodies or old.bodies[a][0]!=new.bodies[b][0]:
        return False
    span = old.starts[old.index[a]+1]-a
    if new.starts[new.index[b]+1]-b != span:
        return False
    return (old.unwind.get(a,a)-a == new.unwind.get(b,b)-b <= span)


def successors(old,new,a,b):
    for (off,op,t),(_,_,u) in zip(old.bodies[a][1],new.bodies[b][1]):
        if (op in ('call','jmp') and t in old.index and u in new.index
                and t not in old.imports and u not in new.imports):
            yield off,op,t,u


def follow(old,new):
    """Follow matching calls, including through non-unique callee bodies.

    Retain all conflicting observations. After detecting a split or a merger,
    remove every derived pair that no longer has a path from an original pair.
    """
    anchors = distinctive_pairs(old,new)
    inverse = {b:a for a,b in anchors.items()}
    blocked = set()
    conflicts = set()
    while True:
        levels = {(a,b):0 for a,b in anchors.items()}
        queue = list(levels)
        forward = defaultdict(set)
        reverse = defaultdict(set)
        edges = []
        for a,b in queue:
            for offset,op,t,u in successors(old,new,a,b):
                edges.append((a,b,offset,op,t,u))
                forward[t].add(u)
                reverse[u].add(t)
                if ((t,u) in levels or (t,u) in blocked or t in anchors or u in inverse
                        or not compatible(old,new,t,u) or old.bodies[t][2]<8):
                    continue
                levels[t,u] = levels[a,b]+1
                queue.append((t,u))
        bad = {(t,u) for t,choices in forward.items() for u in choices
               if len(choices)>1 or len(reverse[u])>1
               or anchors.get(t,u)!=u or inverse.get(u,t)!=t}
        conflicts.update(bad)
        if not bad-blocked:
            break
        blocked.update(bad)
    pairs = {(a,b):('body' if depth==0 else 'call and body',depth)
             for (a,b),depth in levels.items()}
    for a,b,off,op,t,u in edges:
        if (t,u) in blocked:
            continue
        depth = levels[a,b]+1
        if (t,u) not in pairs or (pairs[t,u][0]=='call' and depth<pairs[t,u][1]):
            pairs[t,u] = 'call',depth
    return pairs,edges,conflicts


SCHEMA = """
CREATE TABLE metadata(key TEXT PRIMARY KEY,value TEXT);
CREATE TABLE pairs(old INTEGER PRIMARY KEY,current INTEGER UNIQUE,method TEXT,depth INTEGER,
                   fixed_bytes INTEGER);
CREATE TABLE branches(old INTEGER,current INTEGER,offset INTEGER,kind TEXT,old_target INTEGER,
                      current_target INTEGER,conflict INTEGER,PRIMARY KEY(old,offset));
CREATE INDEX incoming ON branches(old_target,current_target);
CREATE TABLE supported(current INTEGER PRIMARY KEY);
CREATE TABLE conflicts(old INTEGER,current INTEGER,PRIMARY KEY(old,current));
CREATE TABLE mapped(map_rva INTEGER,old INTEGER,current INTEGER,method TEXT,owner TEXT,
                    symbol TEXT,decision TEXT,PRIMARY KEY(map_rva,symbol,owner));
CREATE TABLE validation(method TEXT,reference TEXT,old INTEGER,actual INTEGER,predicted INTEGER,
                        PRIMARY KEY(method,reference,old,actual,predicted));
CREATE VIEW accuracy AS SELECT method,reference,count(*) tests,sum(actual=predicted) correct
                         FROM validation GROUP BY method,reference;
CREATE VIEW additions AS SELECT * FROM mapped WHERE decision='new';
"""


def eligible(n,obj,excluded,omit):
    import wininterpolate as wi
    return (wi.active(omit,n) and obj not in excluded and 'WorldBuilder' not in obj
            and not any(s in n for s in ('@AI@','@UI@','ForUI@','<lambda_')))


def validate_old(db,old,pairs):
    """Check the address correspondence without involving the historical map."""
    import winnames as wn
    dll = old.path
    catalog = we.reg.collect(dll,Path('obj6/_unit_all.cpp.obj'))
    current = dict(db.execute('SELECT DISTINCT symbol,rva FROM e.roots'))
    section = {n:(a,b-a) for n,(a,b) in old.sections.items()}
    fixups = set(wn.winstartup.base_relocations(old.image,*section[b'.reloc']))
    tables = defaultdict(list)
    for p,key,d,m,slots in wn.lambda_tables(old.image,section,BASE,fixups):
        tables[key].append(slots)
    refs = defaultdict(set)
    for n,a in catalog.bindings().items():
        if n in current:
            refs[a].add(current[n])
    for n,a,_,_ in we.exports(dll,old.image,*old.sections[b'.text']):
        if n in current:
            refs[a].add(current[n])
    for key,slot,addr in db.execute("""SELECT t.type,s.slot,s.target FROM n.lambda_tables t
         JOIN n.slots s USING(vtable) WHERE t.type IN
         (SELECT type FROM n.lambda_tables GROUP BY type HAVING count(*)=1)"""):
        if len(tables[key])==1:
            refs[tables[key][0][slot]].add(addr)
    for (a,b),(method,_) in pairs.items():
        if len(refs[a])==1:
            db.execute('INSERT INTO validation VALUES(?,?,?,?,?)',
                       (method,'both DLLs',a,next(iter(refs[a])),b))


def name_pairs(db,mapped,old,new,R,pairs,conflicts):
    import winnames as wn
    _,_,info = we.cmp.loadmap()
    if sorted(info)!=mapped:
        raise ValueError('map and alignment disagree')
    omitted = {r.split('\t')[1] for r in Path('windows-exclusions.tsv').read_text().splitlines()[1:]}
    excluded = wn.exclusions()
    reverse = defaultdict(set)
    for r,a in R['old'][1].items():
        reverse[a].add(r)
    pos = {r:i for i,r in enumerate(mapped)}
    direct = dict(db.execute('SELECT symbol,rva FROM e.roots'))
    compiled = dict(db.execute("""SELECT symbol,rva FROM p.proposals WHERE reason IN
                    ('byte fit','one pattern','call and code')"""))
    compiled.update(db.execute("SELECT name,rva FROM n.labels WHERE method!='callback'"))
    prior = dict(db.execute('SELECT symbol,rva FROM p.proposals'))
    prior.update(direct)
    prior.update(db.execute("SELECT name,rva FROM n.labels WHERE method!='callback'"))
    previous = {a for a, in db.execute("""SELECT rva FROM n.addresses WHERE previously_named
                  OR rva IN (SELECT rva FROM n.labels)""")}
    incoming = Counter(a for a,b in conflicts)
    outgoing = Counter(b for a,b in conflicts)
    counts = Counter(n for names in info.values() for n,obj in names)
    for (a,b),(method,depth) in pairs.items():
        if len(reverse[a])!=1 or incoming[a] or outgoing[b]:
            continue
        r, = reverse[a]
        if R['old'][0].get(r)!=a or R['new'][1].get(r)!=b:
            continue
        i,j = pos[r],old.index[a]
        if i+1==len(mapped) or j+1==len(old.starts) or mapped[i+1]-r!=old.starts[j+1]-a:
            continue
        # The target of a matched call may itself have changed. Require a
        # second layout check or distinct callers in that case.
        if method=='call' and R['new'][0].get(r)!=b:
            num, = db.execute('SELECT count(distinct old) FROM branches WHERE old_target=? AND current_target=?',
                              (a,b)).fetchone()
            if num<2:
                continue
        aliases = {(n,o) for n,o in info[r] if eligible(n,o,excluded,omitted) and counts[n]==1}
        if not aliases:
            continue
        for ref,locations in [('direct',direct),('compiled',compiled)]:
            actual = {locations[n] for n,o in aliases if n in locations}
            if len(actual)==1:
                db.execute('INSERT OR IGNORE INTO validation VALUES(?,?,?,?,?)',
                           (method,ref,a,next(iter(actual)),b))
        # Preserve the full alias list, but do not guess which member of a
        # formerly folded group moved when we have evidence of a split.
        disagree = any(n in prior and prior[n]!=b for n,o in aliases)
        for n,o in sorted(aliases):
            decision = 'disagrees' if disagree else 'known' if b in previous else 'new'
            db.execute('INSERT INTO mapped VALUES(?,?,?,?,?,?,?)',(r,a,b,method,o,n,decision))



def screen(db):
    """Recheck every chain after removing contradicted callers and destinations."""
    rejected = {b for b, in db.execute("""
        SELECT predicted FROM validation WHERE actual!=predicted
        UNION SELECT current FROM mapped WHERE decision='disagrees'
        UNION SELECT current FROM conflicts""")}
    alive = {b for b, in db.execute("SELECT current FROM pairs WHERE method='body'")} - rejected
    edges = defaultdict(set)
    for a,b in db.execute('SELECT current,current_target FROM branches WHERE NOT conflict'):
        edges[a].add(b)
    queue = list(alive)
    for a in queue:
        for b in edges[a]:
            if b not in rejected and b not in alive:
                alive.add(b)
                queue.append(b)
    db.executemany('INSERT INTO supported VALUES(?)',((a,) for a in sorted(alive)))
    db.execute("""UPDATE mapped SET decision='withdrawn'
                  WHERE decision='new' AND current NOT IN (SELECT current FROM supported)""")


DB = Path('matches/windows-cross.sqlite')


def build():
    import wininterpolate as wi
    import winnames as wn
    alignment = Path(we.cmp.S)/'al2.pkl'
    _,M,O,B,R = pickle.loads(alignment.read_bytes())
    old,new = Binary('old',O),Binary('new',B)
    pairs,edges,conflicts = follow(old,new)
    with tempfile.TemporaryDirectory(dir=DB.parent) as folder:
        temp = Path(folder)/DB.name
        db = sqlite3.connect(temp.resolve().as_uri(),uri=True)
        try:
            db.executescript(SCHEMA)
            meta = dict(old=old.digest,new=new.digest)
            for schema,p in [('n',wn.DB),('e',we.DB),('p',wi.DB)]:
                db.execute('ATTACH ? AS '+schema,(p.resolve().as_uri()+'?mode=ro',))
                meta[schema] = hashlib.sha256(p.read_bytes()).hexdigest()
            previous = dict(db.execute('SELECT * FROM n.metadata'))
            match = dict(db.execute('SELECT * FROM p.metadata'))
            if (previous['sha256']!=new.digest or previous['e']!=meta['e'] or previous['p']!=meta['p']
                    or match['map']!=hashlib.sha256(Path(we.cmp.MP).read_bytes()).hexdigest()
                    or match['alignment']!=hashlib.sha256(alignment.read_bytes()).hexdigest()):
                raise ValueError('previous naming pass is out of date')
            db.executemany('INSERT INTO metadata VALUES(?,?)',meta.items())
            db.executemany('INSERT INTO pairs VALUES(?,?,?,?,?)',
                ((a,b,m,d,old.bodies[a][2] if m!='call' else None) for (a,b),(m,d) in pairs.items()))
            db.executemany('INSERT INTO branches VALUES(?,?,?,?,?,?,?)',
                ((*row,row[-2:] in conflicts) for row in edges))
            db.executemany('INSERT INTO conflicts VALUES(?,?)',sorted(conflicts))
            validate_old(db,old,pairs)
            name_pairs(db,M,old,new,R,pairs,conflicts)
            screen(db)
            db.commit()
        finally:
            db.close()
        temp.replace(DB)


def report(db):
    for q in ['SELECT method,count(*) FROM pairs GROUP BY method','SELECT * FROM accuracy',
              'SELECT method,count(distinct current) FROM additions GROUP BY method']:
        print(q)
        for row in db.execute(q):
            print(*row)
    print('Additional addresses',db.execute('SELECT count(distinct current) FROM additions').fetchone()[0])


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',action='store_true')
    if parser.parse_args().build:
        build()
    with sqlite3.connect(DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        report(db)
