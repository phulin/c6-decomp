"""Compare incoming and outgoing XP2 calls even where the caller's code changed."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
import hashlib
import math
from pathlib import Path
import pickle
import csv
import sqlite3
import struct
import tempfile

import cmp
import wincross as cross
import winregions as regions
import winstartup

DB = Path('matches/windows-graph.sqlite')


def clean_old(starts):
    path = Path(cmp.DLL['old'])
    image,fn,sections = cross.we.reg.pd.load(path)
    bounds = {n:(a,s) for n,a,s,*_ in sections}
    pd,length = bounds[b'.pdata']
    keep = {a for a,_,_ in struct.iter_unpack('<III',image[pd:pd+length])}
    refs = cross.decoded(path,image,hashlib.sha256(path.read_bytes()).hexdigest())
    keep.update(d for x,y,k,d in refs.values() if k!='rip')
    keep.update(struct.unpack_from('<Q',image,p)[0]-cross.BASE
                for p in winstartup.base_relocations(image,*bounds[b'.reloc']))
    ordered = sorted(fn)
    out = []
    for a in starts:
        i = bisect_right(ordered,(a,len(image)))-1
        if a in keep or image[a-1]!=0xcc or i<0 or ordered[i][1]<=a:
            out.append(a)
    return out


class Graph:
    def __init__(self,binary):
        self.binary = binary
        self.events = defaultdict(list)
        self.neighbors = defaultdict(set)
        self.sites = defaultdict(list)
        starts = binary.starts
        for site in binary.by_addr:
            off,end,op,t = binary.refs[site]
            if op=='rip' or t not in binary.index:
                continue
            i = bisect_right(starts,site)-1
            if i<0 or i+1>=len(starts) or end>starts[i+1]:
                continue
            a = starts[i]
            if a==t:
                continue
            self.events[a].append((site,op,t))
            self.neighbors[a].add(t)
            self.neighbors[t].add(a)
            self.sites[a,t].append((site,op))

    def profile(self,anchors):
        # Each feature represents one distinct neighbor or its immediate
        # call context. Repeated references to one target never count as
        # multiple callers. All keys are expressed in 2020 addresses.
        groups = defaultdict(set)
        for a,seq in self.events.items():
            parent = anchors.get(a)
            for i,(site,op,t) in enumerate(seq):
                target = anchors.get(t)
                if target is not None:
                    groups['out',target,0].add(a)
                if parent is None:
                    continue
                groups['in',parent,0].add(t)
                for step,tag in ((-1,'after'),(1,'before')):
                    j = i+step
                    if 0<=j<len(seq):
                        sibling = seq[j][2]
                        if sibling!=t and sibling in anchors:
                            groups[tag,parent,anchors[sibling]].add(t)
        return groups


@dataclass
class Fit:
    old: int
    new: int
    score: float
    margin: float
    shared: int
    context: int
    evidence: tuple
    alternate_new: int | None
    alternate_old: int | None


def weight(key,count):
    return (1.0 if key[0] in ('in','out') else 0.5)/math.log2(1+count)


def compare(left,right):
    """Weighted Dice score. All known neighbors enter the denominator.

    Very common features can add to a score but cannot nominate a pair.
    Both directions must select the same unique best match.
    """
    totals = (defaultdict(float),defaultdict(float))
    joint = defaultdict(float)
    common = left.keys() & right.keys()
    weights = {}
    for key in sorted(left.keys() | right.keys()):
        ll,rr = left.get(key,()),right.get(key,())
        w = weight(key,max(len(ll),len(rr)))
        weights[key] = w
        for a in ll:
            totals[0][a] += w
        for b in rr:
            totals[1][b] += w
        if key in common and max(len(ll),len(rr))<=40:
            for a in ll:
                for b in rr:
                    joint[a,b] += w
    # Include the popular neighbors for nominated pairs without forming
    # the Cartesian product of all callers of e.g. the allocator.
    large = defaultdict(list)
    keys = defaultdict(set)
    for key in sorted(common):
        for a in left[key]:
            keys[a].add(key)
            if max(len(left[key]),len(right[key]))>40:
                large[a].append(key)
    ranked = defaultdict(list)
    reverse = defaultdict(list)
    for (a,b),v in joint.items():
        v += sum(weights[k] for k in large.get(a,()) if b in right[k])
        score = round(2*v/(totals[0][a]+totals[1][b]),8)
        ranked[a].append((score,b))
        reverse[b].append((score,a))
    for a in sorted(ranked):
        top = sorted(ranked[a],reverse=True)
        s,b = top[0]
        if s<0.4:
            continue
        back = sorted(reverse[b],reverse=True)
        if back[0][1]!=a:
            continue
        second = max(top[1][0] if len(top)>1 else 0,back[1][0] if len(back)>1 else 0)
        if second==s:
            continue
        evidence = tuple((k,weights[k]) for k in sorted(keys[a]) if b in right[k])
        shared = len({k[1] for k,w in evidence if k[0] in ('in','out')})
        context = sum(k[0] in ('after','before') for k,w in evidence)
        yield Fit(a,b,s,round(s-second,8),shared,context,evidence,
                  top[1][1] if len(top)>1 else None,back[1][1] if len(back)>1 else None)


def score(old,new,anchors):
    assert len(set(anchors.values()))==len(anchors)
    return compare(old.profile({a:a for a in anchors}),
                   new.profile({b:a for a,b in anchors.items()}))


def accepted(fit):
    return fit.score>=0.8 and fit.margin>=0.18 and (fit.shared>=2 or fit.context>=2)


class Study:
    def __init__(self):
        self.reg = s = regions.Study()
        self.db = db = s.db
        db.execute('ATTACH ? AS r',(regions.DB.resolve().as_uri()+'?mode=ro',))
        with open(Path(cmp.S)/'al2.pkl','rb') as stream:
            _,_,O,_,_ = pickle.load(stream)
        self.old = Graph(cross.Binary('old',clean_old(O)))
        self.new = Graph(cross.Binary('new',sorted((s.named-set(s.removed))|set(s.B))))
        self.named = (s.named - set(s.removed)) | {a for a, in db.execute('SELECT rva FROM r.additions')}
        self.unknown = set(s.B)-self.named
        self.prior = dict(s.prior)
        self.prior.update(db.execute('SELECT symbol,rva FROM r.additions'))
        # The graph is seeded solely by unique instruction patterns. Neither
        # the map nor estimated 2024 names participate in computing scores.
        self.seed = cross.distinctive_pairs(self.old.binary,self.new.binary)
        self.matches = {}
        self.rounds = {}
        self.known = dict(db.execute('SELECT symbol,rva FROM e.roots'))
        self.known.update(db.execute("SELECT name,rva FROM n.labels WHERE method IN ('strings','virtual methods')"))
        self.known.update(db.execute("SELECT symbol,rva FROM p.proposals WHERE reason IN ('one pattern','byte fit')"))
        self.bridge = {}
        rev = defaultdict(set)
        for i,r in enumerate(s.M):
            a = s.R['old'][1].get(r)
            if a in self.old.binary.index:
                rev[a].add(i)
        for a,ii in rev.items():
            if len(ii)!=1:
                continue
            i, = ii
            j = self.old.binary.index[a]
            if i+1>=len(s.M) or j+1>=len(self.old.binary.starts) or not s.scope[i]:
                continue
            exact = self.old.binary.starts[j+1]-a==s.ms[i]
            self.bridge[a] = (i,exact and s.R['old'][0].get(s.M[i])==a)

    def fit(self,rounds=4):
        anchors = dict(self.seed)
        used = set(anchors.values())
        for k in range(1,rounds+1):
            add = {}
            for fit in score(self.old,self.new,anchors):
                a,b = fit.old,fit.new
                if a in anchors or b in used:
                    continue
                if accepted(fit):
                    add[a] = b
                    self.rounds[a] = k
                    self.matches[a] = fit
            if not add:
                break
            anchors.update(add)
            used.update(add.values())
        return anchors


    def validate(self,db):
        # The old export names, runtime registrations and callback identifiers
        # are held out of scoring. These checks require no layout transfer.
        with sqlite3.connect(':memory:') as tmp:
            for alias,path in [('e',regions.we.DB),('n',regions.wn.DB)]:
                tmp.execute('ATTACH ? AS '+alias,(path.resolve().as_uri()+'?mode=ro',))
            tmp.execute('CREATE TABLE validation(method,reference,old,actual,predicted)')
            cross.validate_old(tmp,self.old.binary,
                {(f.old,f.new):('graph',0) for f in self.matches.values()})
            db.executemany('INSERT INTO checks VALUES(?,?,?,?)',
                (('DLL records',a,t,b) for a,t,b in tmp.execute('SELECT old,actual,predicted FROM validation')))

    def save_pairs(self,db):
        db.executemany('INSERT INTO seeds VALUES(?,?)',self.seed.items())
        seen = set(self.seed)
        for a,f in self.matches.items():
            i,stable = self.bridge.get(a,(None,False))
            r = self.reg.M[i] if i is not None else None
            aligned = self.reg.R['new'][1].get(r)==f.new
            db.execute('INSERT INTO matches VALUES('+','.join(['?']*13)+')',
                (a,f.new,self.rounds[a],f.score,f.margin,f.shared,f.context,f.alternate_new,
                 f.alternate_old,r,stable,aligned,f.new in self.unknown))
            for (op,k,c),weight in f.evidence:
                if any(t not in seen or self.rounds.get(t,0)>=self.rounds[a] for t in (k,c) if t):
                    raise ValueError('circular graph evidence')
                db.execute('INSERT INTO shared VALUES(?,?,?,?,?)',(a,op,k,c,weight))
            seen.add(a)
            if i is not None:
                answers = {self.known[n] for n,o in self.reg.info[i] if n in self.known}
                if len(answers)==1:
                    db.execute('INSERT INTO checks VALUES(?,?,?,?)',
                               ('names',a,next(iter(answers)),f.new))

    def names(self,db):
        # Evaluate checks before using the known locations as vetoes.
        blocked,refs,past = self.reg.blockers()
        contradicted = {a for a, in db.execute(
            "SELECT old FROM checks WHERE actual!=predicted AND reference='DLL records'")}
        rejected = {a for a, in self.db.execute("""SELECT current FROM conflicts
           UNION SELECT rva FROM n.conflicts UNION SELECT rva FROM e.disputed
           UNION SELECT rva FROM e.fixed UNION SELECT predicted FROM validation WHERE predicted!=actual""")}
        excluded = {a for a, in self.db.execute(
            'SELECT old FROM conflicts UNION SELECT old FROM validation WHERE predicted<>actual')}
        # Run each round again without tainted inputs. Only accept the
        # same pair if it still wins both ways with the original thresholds.
        clean = {a:b for a,b in self.seed.items() if a not in excluded and b not in rejected}
        for k in sorted(set(self.rounds.values())):
            extra = {}
            for f in score(self.old,self.new,clean):
                a,b = f.old,f.new
                if (self.rounds.get(a)!=k or self.matches[a].new!=b or not accepted(f)
                        or a in excluded or b in rejected or a in contradicted or past.get(a,b)!=b):
                    continue
                extra[a] = b
                db.execute('INSERT INTO confirmed VALUES(?,?,?,?,?,?)',
                           (a,b,f.score,f.margin,f.shared,f.context))
                db.executemany('INSERT INTO clean_edges VALUES(?,?,?,?,?)',
                               ((a,*key,w) for key,w in f.evidence))
            clean.update(extra)
        db.executemany('INSERT INTO clean_nodes VALUES(?,?)',sorted(clean.items()))
        for a,f in self.matches.items():
            b = f.new
            if b not in self.unknown or a not in self.bridge:
                continue
            i,stable = self.bridge[a]
            r = self.reg.M[i]
            n,o = self.reg.scope[i][0]
            if b in self.new.binary.imports or a in self.old.binary.imports:
                why = 'import stub'
            elif len(self.reg.info[i])!=1:
                why = 'aliases'
            elif not stable:
                why = 'uncertain old name'
            elif self.reg.R['new'][1].get(r)!=b:
                why = 'layout differs'
            elif n in self.prior:
                why = 'name already used'
            elif a not in clean or n in blocked or (refs.get(n) and refs[n]!={b}):
                why = 'conflict'
            else:
                why = 'proposed'
            db.execute('INSERT INTO candidates VALUES(?,?,?,?,?)',(a,b,n,o,why))


SCHEMA = """
CREATE TABLE metadata(key TEXT PRIMARY KEY,value TEXT);
CREATE TABLE seeds(old INTEGER PRIMARY KEY,current INTEGER UNIQUE);
CREATE TABLE matches(old INTEGER PRIMARY KEY,current INTEGER UNIQUE,round INTEGER,score REAL,
  margin REAL,neighbors INTEGER,context INTEGER,alternate_new INTEGER,alternate_old INTEGER,
  map_rva INTEGER,old_name_supported INTEGER,new_layout_agrees INTEGER,unnamed INTEGER);
CREATE TABLE shared(old INTEGER,direction TEXT,neighbor INTEGER,adjacent INTEGER,weight REAL,
                    PRIMARY KEY(old,direction,neighbor,adjacent));
CREATE TABLE checks(reference TEXT,old INTEGER,actual INTEGER,predicted INTEGER,
                    PRIMARY KEY(reference,old));
CREATE TABLE clean_nodes(old INTEGER PRIMARY KEY,current INTEGER UNIQUE);
CREATE TABLE confirmed(old INTEGER PRIMARY KEY,current INTEGER UNIQUE,score REAL,margin REAL,
                       neighbors INTEGER,context INTEGER);
CREATE TABLE clean_edges(old INTEGER,direction TEXT,neighbor INTEGER,adjacent INTEGER,weight REAL,
                         PRIMARY KEY(old,direction,neighbor,adjacent));
CREATE TABLE holdout(old INTEGER PRIMARY KEY,actual INTEGER,predicted INTEGER);
CREATE TABLE candidates(old INTEGER PRIMARY KEY,rva INTEGER UNIQUE,symbol TEXT,object TEXT,decision TEXT);
CREATE VIEW additions AS SELECT c.*,f.score,f.margin,f.neighbors,f.context,m.round,m.map_rva
  FROM candidates c JOIN matches m USING(old) JOIN confirmed f USING(old) WHERE decision='proposed';
CREATE VIEW correspondences AS SELECT old,current,0 AS round FROM seeds
  UNION ALL SELECT old,current,round FROM matches;
CREATE VIEW evidence AS SELECT a.rva,a.symbol,s.direction,s.neighbor,n.current AS current_neighbor,
    s.adjacent,v.current AS current_adjacent,s.weight,n.round AS neighbor_round
  FROM additions a JOIN clean_edges s USING(old) JOIN correspondences n ON n.old=s.neighbor
  LEFT JOIN correspondences v ON v.old=s.adjacent;
"""


def inputs(study):
    meta = dict(study.db.execute('SELECT * FROM metadata'))
    prev = dict(study.db.execute('SELECT * FROM r.metadata'))
    if (regions.fingerprint(study.db)!=prev['cross'] or study.old.binary.digest!=meta['old']
            or study.new.binary.digest!=meta['new']):
        raise ValueError('rebuild the previous Windows reports')
    return hashlib.sha256(regions.DB.read_bytes()).hexdigest()


def build():
    study = Study()
    version = inputs(study)
    study.fit()
    with tempfile.TemporaryDirectory(dir=DB.parent) as folder:
        temp = Path(folder)/DB.name
        db = sqlite3.connect(temp)
        try:
            db.executescript(SCHEMA)
            db.execute('INSERT INTO metadata VALUES(?,?)',('regions',version))
            db.execute('INSERT INTO metadata VALUES(?,?)',('unnamed',len(study.unknown)))
            db.execute('INSERT INTO metadata VALUES(?,?)',('no_edges',sum(
                not study.new.neighbors[a] for a in study.unknown)))
            study.save_pairs(db)
            study.validate(db)
            study.names(db)
            if inputs(study)!=version:
                raise ValueError('inputs changed during the run')
            db.commit()
        finally:
            db.close()
        temp.replace(DB)


def holdout():
    study = Study()
    # No 2020 or 2024 name, address ordering or target-body comparison is
    # passed to the scorer. Hide a fixed fifth of byte-derived correspondences.
    hidden = {a:b for a,b in study.seed.items()
              if int.from_bytes(hashlib.sha256(struct.pack('<I',a)).digest()[:4],'little')%5==0}
    study.seed = {a:b for a,b in study.seed.items() if a not in hidden}
    study.fit()
    guesses = [(a,b,study.matches[a].new) for a,b in hidden.items() if a in study.matches]
    print('Hidden',len(hidden),'predicted',len(guesses),'correct',sum(b==p for a,b,p in guesses))
    return [(a,b,study.matches[a].new if a in study.matches else None) for a,b in hidden.items()]


def report(db):
    print('Graph pairs and previously unnamed addresses',
          db.execute('SELECT count(*),sum(unnamed) FROM matches').fetchone())
    print('Matches with an eligible old name',
          dict(db.execute('SELECT decision,count(*) FROM candidates GROUP BY 1')))
    for row in db.execute("""SELECT reference,count(*),sum(actual=predicted) FROM checks JOIN matches USING(old)
          WHERE reference='DLL records' OR (old_name_supported AND new_layout_agrees) GROUP BY 1"""):
        print(*row)


if __name__=='__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--build',action='store_true')
    p.add_argument('--holdout',action='store_true')
    args = p.parse_args()
    if args.build:
        build()
    if args.holdout:
        rows = holdout()
        with sqlite3.connect(DB.resolve().as_uri()+'?mode=rw',uri=True) as output:
            output.execute('DELETE FROM holdout')
            output.executemany('INSERT INTO holdout VALUES(?,?,?)',rows)
    if DB.is_file():
        with sqlite3.connect(DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
            report(db)
