"""Estimate 2024 function locations by aligning an entire run between known names."""
import argparse
from bisect import bisect_left, bisect_right
import hashlib
import struct
import winstartup
from collections import Counter, defaultdict
from pathlib import Path
import pickle
import sqlite3

import cmp
import wincross as cross
import wininterpolate as wi
import winnames as wn
import winevidence as we


def increasing(rows):
    """Return a longest ordered subset of positions. Never extrapolate at the ends."""
    ends, trail, back = [], [], {}
    for x,y in rows:
        i = bisect_left(ends,y)
        back[x] = (y,trail[i-1] if i else None)
        ends[i:i+1] = [y]
        trail[i:i+1] = [x]
    path = []
    k = trail[-1] if trail else None
    while k is not None:
        y,next_k = back[k]
        path.append((k,y))
        k = next_k
    return path[::-1]


def costs(a,b,flex):
    if a==b:
        return 0
    if not flex:
        return 8
    diff = abs(a-b)
    if diff*8<=max(a,b):
        return 2
    if diff*4<=max(a,b):
        return 4
    if diff*2<=max(a,b):
        return 7
    return 10


def align(xs,ys,flex):
    """Compute the cost of the best alternative to pairing each x with its y.

    Check every alignment, including those that delete x entirely. A tie at
    one position need not rule out a forced match elsewhere in the same gap.
    """
    gap = 6 if flex else 5
    m,n = len(xs),len(ys)
    def matrix(left,right):
        grid = [list(range(0,(n+1)*gap,gap))]
        for i,a in enumerate(left):
            row = [(i+1)*gap]
            prev = grid[-1]
            for j,b in enumerate(right):
                row.append(min(prev[j]+costs(a,b,flex),prev[j+1]+gap,row[-1]+gap))
            grid.append(row)
        return grid
    f = matrix(xs,ys)
    r = matrix(xs[::-1],ys[::-1])
    best = f[-1][-1]
    for i,a in enumerate(xs):
        skip = min(f[i][j]+gap+r[m-i-1][n-j] for j in range(n+1))
        if skip==best:
            continue
        options = [f[i][j]+costs(a,b,flex)+r[m-i-1][n-j-1] for j,b in enumerate(ys)]
        j = options.index(best)
        options[j] = skip
        margin = min(options)-best
        if margin:
            yield i,j,margin


def spans(starts):
    return [b-a for a,b in zip(starts,starts[1:])]


def regional(ms,bs,anchors):
    """Run both models on every bounded region, regardless of object boundaries."""
    chain = increasing(sorted(anchors.items()))
    for (l,p),(h,q) in zip(chain,chain[1:]):
        if h-l<=1 or q-p<=1 or (h-l)*(q-p)>100000 or max(h-l,q-p)>512:
            continue
        xs,ys = ms[l+1:h],bs[p+1:q]
        strict = {(i,j):v for i,j,v in align(xs,ys,False)}
        for i,j,v in align(xs,ys,True):
            if (i,j) in strict:
                yield l+i+1,p+j+1,l,h,p,q,strict[i,j],v


def interior_starts(starts):
    """Reject padding-only guesses inside a primary Windows unwind range.

    Preserve every runtime function entry, direct branch destination, and
    absolute code pointer even where unwind records overlap.
    """
    path = Path(cmp.DLL['new'])
    image,functions,sections = we.reg.pd.load(path)
    bounds = {n:(s,size) for n,s,size,*_ in sections}
    pd,size = bounds[b'.pdata']
    protected = {a for a,b,u in struct.iter_unpack('<III',image[pd:pd+size])}
    fields = cross.decoded(path,image,hashlib.sha256(path.read_bytes()).hexdigest())
    protected.update(t for _,_,op,t in fields.values() if op!='rip')
    protected.update(struct.unpack_from('<Q',image,p)[0]-cross.BASE
                     for p in winstartup.base_relocations(image,*bounds[b'.reloc']))
    ordered = sorted(functions)
    removed = {}
    for a in starts:
        if a in protected or image[a-1]!=0xcc:
            continue
        j = bisect_right(ordered,(a,len(image)))-1
        if j>=0:
            x,y = ordered[j]
            if x<a<y:
                removed[a] = (x,y)
    return removed


class Study:
    def __init__(self):
        self.db = db = sqlite3.connect(cross.DB.resolve().as_uri()+'?mode=ro',uri=True)
        for s,path in [('e',we.DB),('p',wi.DB),('n',wn.DB)]:
            db.execute('ATTACH ? AS '+s,(path.resolve().as_uri()+'?mode=ro',))
        with open(Path(cmp.S)/'al2.pkl','rb') as stream:
            _,self.M,_,self.B,self.R = pickle.load(stream)
        self.removed = interior_starts(self.B)
        self.B = [a for a in self.B if a not in self.removed]
        self.ms,self.bs = spans(self.M),spans(self.B)
        _,_,info = cmp.loadmap()
        if sorted(info)!=self.M:
            raise ValueError('map and alignment differ')
        self.info = [info[a] for a in self.M]
        self.rank = {b:i for i,b in enumerate(self.B)}
        self.excluded = excluded = wn.exclusions()
        omit = {r.split('\t')[1] for r in Path('windows-exclusions.tsv').read_text().splitlines()[1:]}
        count = Counter(n for entries in self.info for n,o in entries)
        self.scope = [[(n,o) for n,o in entries if count[n]==1 and cross.eligible(n,o,excluded,omit)]
                      for entries in self.info]
        self.named = {r for r, in db.execute("""SELECT rva FROM n.addresses WHERE previously_named
              UNION SELECT rva FROM n.labels UNION SELECT current FROM additions""")}
        self.prior = dict(db.execute("""SELECT symbol,rva FROM p.proposals
                    UNION SELECT symbol,current FROM additions"""))
        self.prior.update(db.execute("SELECT name,rva FROM n.labels WHERE method!='callback'"))
        self.prior.update(db.execute("SELECT symbol,rva FROM e.roots"))
        direct = dict(db.execute("SELECT symbol,rva FROM e.roots"))
        direct.update(db.execute('SELECT DISTINCT symbol,rva FROM n.strings'))
        direct.update(db.execute("""SELECT historical_symbol,target FROM n.slots
                WHERE historical_symbol IS NOT NULL GROUP BY historical_symbol
                HAVING count(distinct target)=1"""))
        code = dict(db.execute("SELECT symbol,rva FROM p.proposals WHERE reason IN ('one pattern','byte fit')"))
        anchors = {}
        self.kind = {}
        for i,entries in enumerate(self.info):
            hard = {direct[n] for n,o in entries if count[n]==1 and n in direct}
            soft = {code[n] for n,o in entries if count[n]==1 and n in code}
            if len(hard|soft)!=1:
                continue
            a, = hard|soft
            if a in self.rank:
                anchors[i] = self.rank[a]
                self.kind[i] = 'direct' if hard else 'code'
        mult = Counter(anchors.values())
        self.anchors = {i:j for i,j in anchors.items() if mult[j]==1}

    def features(self,row):
        i,j,l,h,p,q,s,f = row
        left = 0
        while left<min(32,i,j) and self.ms[i-left-1]==self.bs[j-left-1]:
            left+=1
        right = 0
        while right<min(32,len(self.ms)-i-1,len(self.bs)-j-1) and self.ms[i+right+1]==self.bs[j+right+1]:
            right+=1
        same = self.ms[i]==self.bs[j]
        mapped = self.R['new'][1].get(self.M[i])==self.B[j]
        run = self.ms[max(0,i-left):i+right+1]
        return (same,mapped,left,right,len(set(run)),h-l==q-p)

    def evaluate(self,width=16):
        for fold in range(5):
            visible = {x:y for x,y in self.anchors.items() if x//width%5!=fold}
            for row in regional(self.ms,self.bs,visible):
                x,y = row[:2]
                if x//width%5==fold and x in self.anchors:
                    yield row,self.anchors[x]

    def candidates(self):
        for row in regional(self.ms,self.bs,self.anchors):
            x,y = row[:2]
            if (self.B[y] not in self.named and x not in self.anchors and self.scope[x]
                 and not any(n in self.prior for n,o in self.info[x])):
                yield row



    def owner_rows(self):
        owners = {}
        for i,j in self.anchors.items():
            source = {o for n,o in self.info[i]}
            if len(source)==1:
                owners[j] = next(iter(source))
        return owners

    def classify(self,row):
        i,j,l,h,p,q,strict,flex = row
        same,mp,left,right,variety,equal = self.features(row)
        if len(self.info[i])!=1:
            return 'shared map address'
        if not same:
            return 'different size'
        if left+right<4 or variety<3:
            return 'repeated or short run'
        return 'varied sizes'

    def blockers(self):
        db = self.db
        blocked = {n for n, in db.execute("""SELECT symbol FROM p.withheld UNION
            SELECT name FROM n.conflicts UNION SELECT symbol FROM p.results
            WHERE reason IN ('contradiction','order disagrees','call disagrees with code')
            UNION SELECT symbol FROM mapped
            WHERE decision IN ('disagrees','withdrawn') UNION SELECT target FROM e.disputed""")}
        refs = defaultdict(set)
        for n,a in db.execute("""SELECT target,observed FROM p.tentative_operands
             UNION SELECT target,target_rva FROM e.operands UNION SELECT target,target_rva FROM p.extra_calls"""):
            refs[n].add(a)
        pairs = dict(db.execute('SELECT old,current FROM pairs'))
        return blocked,refs,pairs

    def proposals(self,db):
        blocked,refs,pairs = self.blockers()
        disputed = {a for a, in self.db.execute("""SELECT current FROM conflicts
            UNION SELECT rva FROM e.disputed UNION SELECT rva FROM e.fixed
            UNION SELECT rva FROM n.conflicts UNION SELECT predicted FROM validation WHERE predicted!=actual""")}
        for row in self.candidates():
            i,j,l,h,p,q,strict,flex = row
            a,b = self.M[i],self.B[j]
            same,mp,left,right,variety,equal = self.features(row)
            method = self.classify(row)
            n,o = self.scope[i][0]
            other = pairs.get(self.R['old'][0].get(a))
            target = None if n not in refs else int(refs[n]=={b})
            if b in disputed or self.bs[j]<16:
                decision = 'short, reserved or disputed address'
            elif n in blocked:
                decision = 'prior dispute'
            elif target==0:
                decision = 'reference conflict'
            elif other is not None and other!=b:
                decision = 'cross-build conflict'
            elif method=='varied sizes':
                decision = 'proposed'
            else:
                decision = 'review'
            db.execute('INSERT INTO candidates VALUES('+','.join(['?']*22)+')',
                (b,a,n,o,self.M[l],self.M[h],self.B[p],self.B[q],h-l-1,q-p-1,
                 self.ms[i],self.bs[j],strict,flex,left,right,variety,mp,target,other,method,decision))

    def validation(self,db,width):
        for row,actual in self.evaluate(width):
            i,j,l,h,p,q,s,f = row
            if not self.scope[i]:
                continue
            method = self.classify(row)
            db.execute('INSERT INTO checks VALUES(?,?,?,?,?,?,?,?,?)',
                       (width,self.M[i],self.B[j],self.B[actual],self.kind[i],method,
                        h-l!=q-p,self.info[l][0][1]!=self.info[h][0][1],h-l-1))

    def regions(self,db):
        owners = self.owner_rows()
        for width in (0,16,64):
            for fold in range(5 if width else 1):
                src = sorted((k,v) for k,v in owners.items() if not width or k//width%5!=fold)
                places = [i for i,o in src]
                for i in (owners if width else range(len(self.B))):
                    if (width and i//width%5!=fold) or (not width and self.B[i] in self.named):
                        continue
                    result = owner(i,src,places)
                    if result:
                        obj,lo,hi = result
                        if obj in self.excluded:
                            continue
                        db.execute('INSERT INTO regions VALUES(?,?,?,?,?,?)',
                            (width,self.B[i],obj,self.B[lo],self.B[hi],owners.get(i)))


def owner(i,rows,places):
    """Bracket a location with two matching object names on either side."""
    j = bisect_left(places,i)
    if j<2 or j+1>=len(rows) or places[j+1]-places[j-2]>256:
        return
    local = rows[j-2:j+2]
    if len({o for k,o in local})==1:
        return local[0][1],local[0][0],local[-1][0]


SCHEMA = """
CREATE TABLE metadata(key TEXT PRIMARY KEY,value TEXT);
CREATE TABLE interior(rva INTEGER PRIMARY KEY, start INTEGER, end INTEGER, previously_named INTEGER);
CREATE TABLE candidates(rva INTEGER PRIMARY KEY, map_rva INTEGER UNIQUE, symbol TEXT, object TEXT,
  map_left INTEGER, map_right INTEGER, left_rva INTEGER, right_rva INTEGER,
  map_count INTEGER, dll_count INTEGER, map_size INTEGER, dll_size INTEGER,
  strict_margin INTEGER, flexible_margin INTEGER, same_before INTEGER, same_after INTEGER,
  distinct_sizes INTEGER, earlier_layout_agrees INTEGER, reference_agrees INTEGER,
  other_prediction INTEGER, method TEXT, decision TEXT);
CREATE VIEW additions AS SELECT * FROM candidates WHERE decision='proposed';
CREATE TABLE checks(width INTEGER,map_rva INTEGER,prediction INTEGER,actual INTEGER,
  source TEXT,method TEXT,unequal INTEGER,across_objects INTEGER,gap INTEGER,
  PRIMARY KEY(width,map_rva));
CREATE TABLE regions(width INTEGER,rva INTEGER,object TEXT,left_rva INTEGER,right_rva INTEGER,
  actual TEXT,PRIMARY KEY(width,rva));
CREATE VIEW object_only AS SELECT * FROM regions WHERE width=0 AND rva NOT IN (SELECT rva FROM additions);
"""


def fingerprint(db):
    from hashlib import sha256
    inputs = dict(db.execute('SELECT * FROM metadata'))
    expected = dict(db.execute('SELECT * FROM p.metadata'))
    files = {'e':we.DB,'p':wi.DB,'n':wn.DB,'map':Path(cmp.MP),'alignment':Path(cmp.S)/'al2.pkl'}
    for k,path in files.items():
        if sha256(path.read_bytes()).hexdigest() != (expected if k in ('map','alignment') else inputs)[k]:
            raise ValueError('earlier report changed, rebuild the Windows comparisons first')
    return sha256(cross.DB.read_bytes()).hexdigest()


DB = Path('matches/windows-regions.sqlite')


def build():
    import tempfile
    s = Study()
    digest = fingerprint(s.db)
    with tempfile.TemporaryDirectory(dir=DB.parent) as folder:
        temp = Path(folder)/DB.name
        db = sqlite3.connect(temp)
        try:
            db.executescript(SCHEMA)
            db.execute('INSERT INTO metadata VALUES(?,?)',('cross',digest))
            db.execute('INSERT INTO metadata VALUES(?,?)',('previous_count',len(s.named)))
            db.executemany('INSERT INTO interior VALUES(?,?,?,?)',
                           ((a,x,y,a in s.named) for a,(x,y) in s.removed.items()))
            s.proposals(db)
            for width in (16,64):
                s.validation(db,width)
            s.regions(db)
            if fingerprint(s.db)!=digest:
                raise ValueError('Windows inputs changed during alignment')
            db.commit()
        finally:
            db.close()
        temp.replace(DB)


def report(db):
    for w,n,good,changed,across in db.execute("""SELECT width,count(*),sum(prediction=actual),
       sum(unequal),sum(across_objects) FROM checks WHERE method='varied sizes' GROUP BY width"""):
        print(f'{w}-entry blocks: {good}/{n} correct, {changed} unequal gaps, {across} across objects')
    print('Candidates',dict(db.execute('SELECT decision,count(*) FROM candidates GROUP BY decision')))
    print('Additional names and unequal gaps',db.execute(
        'SELECT count(*),sum(map_count!=dll_count) FROM additions').fetchone())
    previous = int(db.execute("SELECT value FROM metadata WHERE key='previous_count'").fetchone()[0])
    cut,named = db.execute('SELECT count(*),coalesce(sum(previously_named),0) FROM interior').fetchone()
    print('Interior positions removed',cut,'including',named,'previous estimates')
    print('Total if included',previous-named+db.execute('SELECT count(*) FROM additions').fetchone()[0])
    print('Additional object assignments only',db.execute('SELECT count(*) FROM object_only').fetchone()[0])
    for w,n,good in db.execute('SELECT width,count(*),sum(object=actual) FROM regions WHERE width>0 GROUP BY 1'):
        print(f'Object names only, {w}-entry blocks: {good}/{n} correct')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',action='store_true')
    if parser.parse_args().build:
        build()
    with sqlite3.connect(DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        report(db)
