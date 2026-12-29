"""Apply the same call similarity comparison to reconstructed C++ objects."""
from collections import defaultdict
import argparse
import hashlib
import struct
import tempfile
from pathlib import Path
import sqlite3
import wingraph as g
import winreplay
import winnames
import types


def prepare():
    import winname_report as report
    with sqlite3.connect(g.cross.DB.resolve().as_uri()+'?mode=ro',uri=True) as d:
        data=list(report.rows(d,graph=True))
    inp=winreplay.Inputs()
    obj=types.SimpleNamespace(events=defaultdict(list))
    obj.allowed=set()
    skip=winnames.exclusions()
    omit={r.split('\t')[1] for r in Path('windows-exclusions.tsv').read_text().splitlines()[1:]}
    for n,defs in inp.funcs.items():
        if len(defs)!=1:
            continue
        (code,rs),owner=next(iter(defs.items()))
        if not g.cross.eligible(n,owner.replace('.cpp.obj','.obj'),skip,omit):
            continue
        obj.allowed.add(n)
        for off,k,t,*_ in rs:
            if (k==4 and off>0 and t!=n and code[off-1] in (0xe8,0xe9) and code[off:off+4]==bytes(4)):
                op='call' if code[off-1]==0xe8 else 'jmp'
                obj.events[n].append((off-1,op,t))
        if n in obj.events:
            obj.events[n].sort()
    dll=g.Graph(g.cross.Binary('new',[a for a,_,_ in data]))
    known={}
    owners={}
    unknown=set()
    for a,method,groups in data:
        if method=='unnamed':
            unknown.add(a)
            continue
        for group,items in groups.items():
            for how,n in items:
                known[n]=a
                owners[n]=group,how
    seeds={n:a for n,a in known.items() if n in inp.funcs and
           owners[n][0] not in ('regional estimate','call graph') and
           owners[n][1] not in ('map and neighbours','same order','call alone')}
    return obj,dll,inp,known,owners,seeds,unknown


def match(obj,dll,seeds):
    return g.compare(g.Graph.profile(obj,seeds),dll.profile({a:a for a in seeds.values()}))


DB=Path('matches/windows-object-graph.sqlite')
SCHEMA="""
CREATE TABLE metadata(key TEXT PRIMARY KEY,value TEXT);
CREATE TABLE anchors(symbol TEXT PRIMARY KEY,rva INTEGER);
CREATE TABLE candidates(symbol TEXT PRIMARY KEY,rva INTEGER,object TEXT,method TEXT,score REAL,
    margin REAL,neighbors INTEGER,context INTEGER,alternative INTEGER,other_symbol TEXT,
    same_instructions INTEGER,decision TEXT);
CREATE TABLE evidence(symbol TEXT, direction TEXT, neighbor INTEGER, adjacent INTEGER,
    weight REAL, PRIMARY KEY(symbol,direction,neighbor,adjacent));
CREATE TABLE holdout(symbol TEXT PRIMARY KEY,actual INTEGER,predicted INTEGER);
CREATE VIEW additions AS SELECT * FROM candidates WHERE decision='proposed';
"""


def wrappers(obj,dll,inp,seeds):
    """Resolve short adjustment-and-jump wrappers by the complete linked bytes."""
    by_target=defaultdict(set)
    for n in obj.allowed:
        (code,rs), = inp.funcs[n]
        if len(code)!=9 or code[:3]!=b'\x48\x83\xc1' or code[4:]!=b'\xe9\0\0\0\0':
            continue
        if len(rs)==1 and rs[0][:2]==(5,4) and rs[0][2] in seeds:
            by_target[code[:5],seeds[rs[0][2]]].add(n)
    hits=defaultdict(list)
    for a,seq in dll.events.items():
        if len(seq)!=1:
            continue
        site,op,target=seq[0]
        if site!=a+4 or op!='jmp':
            continue
        names=by_target.get((inp.image[a:a+5],target))
        if not names or len(names)!=1:
            continue
        n, = names
        (code,rs), = inp.funcs[n]
        if winreplay.bind(code,rs,a,inp.tls,seeds)==inp.image[a:a+9]:
            hits[n].append((a,target))
    return {n:rows[0] for n,rows in hits.items() if len(rows)==1}


def holdout(db,obj,dll,inp,seeds):
    # Withhold by address to remove all aliases at a hidden position.
    hidden={a for a in seeds.values() if int.from_bytes(
        hashlib.sha256(struct.pack('<I',a)).digest()[:4],'little')%5==0}
    visible={n:a for n,a in seeds.items() if a not in hidden}
    truth={n:a for n,a in inp.direct.items() if n in obj.allowed and a in hidden}
    predictions={f.old:f.new for f in match(obj,dll,visible) if g.accepted(f) and f.old in truth}
    db.executemany('INSERT INTO holdout VALUES(?,?,?)',
                   ((n,a,predictions.get(n)) for n,a in truth.items()))


def build():
    obj,dll,inp,known,owners,seeds,unknown=prepare()
    with sqlite3.connect(g.cross.DB.resolve().as_uri()+'?mode=ro',uri=True) as prev:
        for schema,path in [('p',g.regions.wi.DB),('e',g.regions.we.DB),('n',winnames.DB)]:
            prev.execute('ATTACH ? AS '+schema,(path.resolve().as_uri()+'?mode=ro',))
        blocked,refs,_=g.regions.Study.blockers(types.SimpleNamespace(db=prev))
        reserved={a for a, in prev.execute("""SELECT rva FROM e.disputed UNION SELECT rva FROM e.fixed
            UNION SELECT rva FROM n.conflicts""")}
    with sqlite3.connect(g.DB.resolve().as_uri()+'?mode=ro',uri=True) as graph:
        graph.execute('ATTACH ? AS r',(g.regions.DB.resolve().as_uri()+'?mode=ro',))
        alternatives=defaultdict(set)
        for a,n in graph.execute('SELECT rva,symbol FROM candidates UNION SELECT rva,symbol FROM r.candidates'):
            alternatives[a].add(n)
    with tempfile.TemporaryDirectory(dir=DB.parent) as folder:
        out=Path(folder)/DB.name
        db=sqlite3.connect(out)
        try:
            db.executescript(SCHEMA)
            db.execute('INSERT INTO metadata VALUES(?,?)',('graph',hashlib.sha256(g.DB.read_bytes()).hexdigest()))
            db.executemany('INSERT INTO anchors VALUES(?,?)',sorted(seeds.items()))
            holdout(db,obj,dll,inp,seeds)
            fits={f.old:f for f in match(obj,dll,seeds) if g.accepted(f) and f.old in obj.allowed}
            short=wrappers(obj,dll,inp,seeds)
            for n in sorted(fits.keys()|short.keys()):
                f=fits.get(n)
                a=f.new if f else short[n][0]
                if n in known or a not in unknown:
                    continue
                (code,rs), = inp.funcs[n]
                owner=inp.funcs[n][code,rs]
                span=dll.binary.starts[dll.binary.index[a]+1]-a
                same=g.cross.we.cmp.mask(code,rs)==g.cross.we.cmp.mask(inp.image[a:a+len(code)],rs)
                evidence=f.evidence if f else [(('out',short[n][1],0),1.0)]
                method='C++ calls' if f else 'adjustment and jump'
                if '_Ai_' in owner or 'WorldBuilder' in owner or 'PlayerAi@' in n:
                    continue
                if n in short and short[n][0]!=a:
                    decision='wrapper disagreement'
                elif n in blocked or a in reserved or (n in refs and refs[n]!={a}):
                    decision='existing disagreement'
                elif alternatives[a]-{n}:
                    decision='other candidate'
                elif not same and (len(code)>3*span or span>3*(len(code)+15)):
                    decision='size mismatch'
                elif same and not winnames.check_code(inp,n,a):
                    decision='literal or import differs'
                elif f and not same and f.shared<3:
                    decision='weak support'
                else:
                    decision='proposed'
                db.execute('INSERT INTO candidates VALUES(?,?,?,?,?,?,?,?,?,?,?,?)',
                    (n,a,owner,method,f.score if f else None,f.margin if f else None,
                     f.shared if f else 1,f.context if f else 0,f.alternate_new if f else None,
                     f.alternate_old if f else None,same,decision))
                db.executemany('INSERT INTO evidence VALUES(?,?,?,?,?)',((n,*key,w) for key,w in evidence))
            db.execute("""UPDATE candidates SET decision='competing names' WHERE rva IN
                (SELECT rva FROM candidates WHERE decision='proposed' GROUP BY rva HAVING count(*)>1)""")
            inp.check()
            db.commit()
        finally:
            db.close()
        out.replace(DB)


def report(db):
    print('Hidden, predicted, correct',db.execute("""SELECT count(distinct actual),count(predicted),
        sum(predicted=actual) FROM holdout""").fetchone())
    for row in db.execute('SELECT method,decision,count(*),sum(same_instructions) FROM candidates GROUP BY 1,2'):
        print(*row)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',action='store_true')
    if parser.parse_args().build:
        build()
    with sqlite3.connect(DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        report(db)
