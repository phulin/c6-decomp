"""Rank candidate XP2 names separately from independent relocation evidence."""
import argparse
from bisect import bisect_left, bisect_right
from collections import defaultdict
import hashlib
from pathlib import Path
import pickle
import sqlite3
import tempfile

from winreplay import Inputs, we

DB = Path('matches/windows-interpolation.sqlite')


class Brackets:
    """Predict a rank only between two ordered neighbours. Omit all aliases at x."""
    def __init__(self, rows, starts):
        self.rows = sorted(rows)
        self.keys = [r[0] for r in self.rows]
        self.starts = starts

    def guess(self, x):
        left = bisect_left(self.keys, x) - 1
        right = bisect_right(self.keys, x)
        if left < 0 or right == len(self.keys):
            return
        i, lo, obj1 = self.rows[left]
        j, hi, obj2 = self.rows[right]
        if hi <= lo+1:
            return
        rank = lo + ((x-i)*(hi-lo)+(j-i)//2)//(j-i)
        if lo < rank < hi:
            return (self.starts[rank], self.starts[lo], self.starts[hi],
                    j-i, hi-lo, obj1, obj2)


def singleton(values):
    if values and len(values) == 1:
        return next(iter(values))


def active(excluded, name):
    return name not in excluded and not any(part in name for part in
        ('WorldBuilder', '@AI@GameCore@@', '@UI@GameCore@@'))


class Layout:
    def __init__(self, inp, additional=None):
        self.file = Path(we.cmp.S)/'al2.pkl'
        with self.file.open('rb') as stream:
            _, previous, _, starts, align = pickle.load(stream)
        self.strong, self.full = align['new']
        _, _, info = we.cmp.loadmap()
        if sorted(info) != previous or not inp.begin <= min(starts) <= max(starts) < inp.end:
            raise ValueError('alignment is for another image or map')
        old = defaultdict(set)
        normalized = defaultdict(set)
        for addr, aliases in info.items():
            for name, obj in aliases:
                old[name].add((addr, obj))
                normalized[we.cmp.norm(name)].add((addr, obj))
        self.mapped = {}
        self.normalized = set()
        for n in inp.funcs.keys() | inp.direct.keys():
            matches = old.get(n) or normalized.get(we.cmp.norm(n))
            if not matches:
                continue
            if len(matches) != 1:
                # Never choose the first of several file-local implementations.
                owners = {Path(obj).name.removesuffix('.cpp.obj') for obj in inp.funcs.get(n,{}).values()}
                matches = {(a,o) for a,o in matches if any(
                    owner.endswith(o.split(':')[-1].removesuffix('.obj')) for owner in owners)}
            pair = singleton(matches)
            if pair:
                self.mapped[n] = pair
                if n not in old:
                    self.normalized.add(n)
        self.pos = {a:i for i,a in enumerate(previous)}
        self.rank = {a:i for i,a in enumerate(starts)}
        self.starts = starts
        anchors = {**(additional or {}), **inp.direct}
        # Direct anchors alone for validation, then extend for prediction.
        # Keep a split old address out of the anchor list entirely.
        groups = defaultdict(set)
        for n,(a,obj) in self.mapped.items():
            if n in anchors:
                groups[a].add(anchors[n])
        self.local = defaultdict(set)
        global_rows = set()
        for n,(a,obj) in self.mapped.items():
            if n not in anchors or len(groups[a]) != 1 or anchors[n] not in self.rank:
                continue
            row = self.pos[a], self.rank[anchors[n]], obj
            self.local[obj].add(row)
            global_rows.add(row)
        self.local = {o:Brackets(rows,starts) for o,rows in self.local.items()}
        self.across = Brackets(global_rows, starts)
        # The reconstructed compiler's emission order is a separate experiment.
        self.emitted = {}
        counters = defaultdict(int)
        by_file = defaultdict(list)
        for n, defs in inp.funcs.items():
            if len(defs) != 1 or n not in self.mapped:
                continue
            obj = next(iter(defs.values()))
            x = counters[obj]
            counters[obj] += 1
            self.emitted[n] = obj,x
            if n in anchors and anchors[n] in self.rank:
                by_file[obj].append((x,self.rank[anchors[n]],obj))
        self.by_file = {o:Brackets(rows,starts) for o,rows in by_file.items()}

    def guesses(self, name):
        pair = self.mapped.get(name)
        if not pair:
            return
        a, obj = pair
        if a in self.full:
            yield ('map sizes' if a in self.strong else 'map gap', self.full[a], None)
        x = self.pos[a]
        if obj in self.local:
            hit = self.local[obj].guess(x)
            if hit:
                yield 'within object' if hit[3] == hit[4] else 'within stretched', hit[0], hit
        hit = self.across.guess(x)
        if hit and (hit[-1] != obj or hit[-2] != obj):
            yield 'across objects' if hit[3] == hit[4] else 'across stretched', hit[0], hit
        if name in self.emitted:
            o, i = self.emitted[name]
            if o in self.by_file:
                hit = self.by_file[o].guess(i)
                if hit:
                    yield 'compiled order' if hit[3] == hit[4] else 'compiled stretched', hit[0], hit


def choose(guesses, places, disputed):
    """Choose a fallback, never a proof. Do not force a placement after a tie."""
    if disputed:
        return None, 'disputed'
    call = guesses.get('call')
    exact = guesses.get('byte fit')
    unique = guesses.get('one pattern')
    mapped = guesses.get('map sizes') or guesses.get('map gap')
    within = guesses.get('within object')
    across = guesses.get('across objects')
    if call:
        if (unique and call != unique) or (exact and call != exact):
            return None, 'call disagrees with code'
        return call, 'call and code' if call in places else 'call alone'
    if exact:
        return exact, 'byte fit'
    if unique:
        return unique, 'one pattern'
    compiled = guesses.get('compiled order')
    supported = {a for a in (mapped,within,across,compiled) if a and a in places}
    if len(supported) == 1:
        return next(iter(supported)), 'order and code'
    if len(supported) > 1:
        return None, 'order disagrees'
    if mapped and mapped in (within, across, compiled):
        return mapped, 'map and neighbours'
    if within and within == compiled:
        return within, 'same order'
    return None, 'unsettled'


SCHEMA = """
CREATE TABLE metadata(key TEXT PRIMARY KEY,value TEXT);
CREATE TABLE guesses(symbol TEXT, method TEXT, rva INTEGER, left_rva INTEGER, right_rva INTEGER,
                     old_span INTEGER, new_span INTEGER, left_object TEXT, right_object TEXT,
                     PRIMARY KEY(symbol,method));
CREATE TABLE results(symbol TEXT PRIMARY KEY, old_rva INTEGER, object TEXT, normalized INTEGER,
                     direct_rva INTEGER, estimate INTEGER, reason TEXT, body TEXT, choices INTEGER);
CREATE TABLE calibration(method TEXT, old_rva INTEGER, actual INTEGER, predicted INTEGER,
                         PRIMARY KEY(method,old_rva,actual,predicted));
CREATE VIEW accuracy AS
 SELECT method,count(*) AS tests,sum(actual=predicted) AS correct,
        round(100.0*sum(actual=predicted)/count(*),2) AS pct FROM calibration GROUP BY method;
CREATE VIEW interpolated AS SELECT * FROM results WHERE direct_rva IS NULL AND estimate IS NOT NULL;
CREATE TABLE extra_calls(caller TEXT, caller_rva INTEGER, site INTEGER, target TEXT,
                         target_rva INTEGER, kind TEXT, PRIMARY KEY(caller,site));
CREATE TABLE tentative_operands(caller TEXT, caller_rva INTEGER, offset INTEGER, coff_kind INTEGER,
             target TEXT, addend INTEGER, observed INTEGER, predicted INTEGER, source TEXT,
             PRIMARY KEY(caller,offset));
CREATE VIEW tentative_replay AS
 SELECT i.symbol,i.estimate,i.reason,count(o.offset) AS fields,count(o.predicted) AS predicted,
        count(CASE WHEN o.observed!=o.predicted THEN 1 END) AS wrong
 FROM interpolated i LEFT JOIN tentative_operands o ON o.caller=i.symbol
 WHERE i.body='same instructions' GROUP BY i.symbol;
"""


def test_body(inp, n, a):
    if n not in inp.funcs:
        return 'no definition'
    matched = []
    for (code,rs), obj in inp.funcs[n].items():
        if a+len(code) > inp.end or we.cmp.mask(inp.image[a:a+len(code)],rs) != we.cmp.mask(code,rs):
            continue
        status = 'same instructions'
        for r in rs:
            op = we.ws.decode(inp.image,a,code,r,inp.tls)
            lit = we.ws.literal(op.name,inp.literals[obj])
            if lit is not None:
                if we.ws.literal_status(inp.image,op.address,op.name,lit) == 'different literal':
                    status = 'contradiction'
            elif op.local is not None:
                if op.address != op.local:
                    status = 'contradiction'
            elif op.name in inp.fixed and inp.fixed[op.name] != op.address:
                status = 'contradiction'
        matched.append(status)
    if not matched:
        return 'different'
    return matched[0] if len(matched) == 1 else 'ambiguous definition'


def extend(inp, db, layout, excluded):
    """Use code as an order hint, and follow direct branches for one more pass."""
    possible = defaultdict(list)
    for n in layout.mapped:
        defs = inp.funcs.get(n)
        if n in inp.direct or not active(excluded,n) or not defs or len(defs) != 1:
            continue
        code,rs = next(iter(defs))
        if len(code)-len(rs)*4 < 16:
            continue
        loc = inp.index.locations(code,rs)
        if len(loc) == 1 and test_body(inp,n,loc[0]) == 'same instructions':
            possible[loc[0]].append(n)
    anchors = {names[0]:a for a,names in possible.items() if len(names)==1}
    anchors.update({n:inp.replayed[n][0] for n in inp.exact if active(excluded,n)})
    branches = we.branches(inp.dll,int(inp.meta['image_base'],0))
    calls = defaultdict(set)
    for n,a in anchors.items():
        code,rs = next(iter(inp.funcs[n]))
        for r in rs:
            off,kind,target,*_ = r
            site = a+off-1
            if (kind != 4 or site not in branches or code[off:off+4] != bytes(4)
                    or target in inp.fixed or target == n or not active(excluded,target)
                    or code[off-1:off] not in (b'\xe8',b'\xe9')):
                continue
            op = we.ws.decode(inp.image,a,code,r,inp.tls)
            opcode,dest = branches[site]
            if op.local is not None or op.address != dest or not inp.begin <= dest < inp.end:
                continue
            db.execute('INSERT INTO extra_calls VALUES(?,?,?,?,?,?)',(n,a,site,target,dest,opcode))
            calls[target].add(dest)
    print('Extra order anchors',len(anchors),'extra callee names',len(calls),flush=True)
    return Layout(inp,anchors),calls


def tentative(inp,db):
    """Test the complete estimate once, without feeding it back to any proof."""
    estimates = dict(db.execute('SELECT symbol,estimate FROM interpolated'))
    for n,a in db.execute("SELECT symbol,estimate FROM interpolated WHERE body='same instructions'"):
        variants = inp.funcs[n]
        for (code,rs),obj in variants.items():
            if we.cmp.mask(inp.image[a:a+len(code)],rs) != we.cmp.mask(code,rs):
                continue
            for r in rs:
                op = we.ws.decode(inp.image,a,code,r,inp.tls)
                name = op.name
                lit = we.ws.literal(name,inp.literals[obj])
                if op.local is not None or (op.same_section and name==n):
                    value,source = (op.local if op.local is not None else a),'local'
                elif lit and not name.startswith('??_R0'):
                    value,source = inp.literal(lit),'literal'
                elif name in inp.fixed:
                    value,source = inp.fixed[name],'direct'
                else:
                    value,source = estimates.get(name),'estimate'
                if value is None:
                    source = 'unresolved'
                db.execute('INSERT INTO tentative_operands VALUES(?,?,?,?,?,?,?,?,?)',
                           (n,a,op.offset,op.kind,name,op.addend,op.address,value,source))
            break


def interpolate(inp, db):
    layout = Layout(inp)
    db.executescript(SCHEMA)
    meta = dict(inp.meta)
    for key,p in [('map',Path(we.cmp.MP)),('alignment',layout.file),('input',we.DB)]:
        meta[key] = hashlib.sha256(p.read_bytes()).hexdigest()
    db.executemany('INSERT INTO metadata VALUES(?,?)', meta.items())
    excluded = {line.split('\t')[1] for line in Path('windows-exclusions.tsv').read_text().splitlines()[1:]}
    extended,extra = extend(inp,db,layout,excluded)
    # For testing a known address, only use calls from a separate direct root.
    # No chain through the hidden function can contribute to its prediction.
    direct_calls = defaultdict(set)
    for n,a,caller in inp.db.execute("""SELECT c.target,c.target_rva,c.caller_rva FROM calls c
            JOIN functions f ON (f.symbol,f.rva)=(c.caller,c.caller_rva) WHERE f.depth=0"""):
        if a != caller:
            direct_calls[n].add(a)
    propagated = dict(inp.db.execute('SELECT symbol,rva FROM functions WHERE depth>0'))
    blocked = {n for n, in inp.db.execute('SELECT DISTINCT target FROM disputed')}
    for n,targets in extra.items():
        if n in propagated:
            targets.add(propagated[n])
        if len(targets) == 1:
            propagated[n] = singleton(targets)
        else:
            blocked.add(n)
    names = layout.mapped.keys() | propagated.keys() | inp.exact | inp.direct.keys()
    for n in sorted(names):
        if not active(excluded,n):
            continue
        truth = inp.direct.get(n)
        address,obj = layout.mapped.get(n,(None,None))
        guesses = {}
        def add(method, a, bracket=None):
            guesses[method] = a
            db.execute('INSERT INTO guesses VALUES(?,?,?,?,?,?,?,?,?)',
                       (n,method,a,*(bracket[1:] if bracket else [None]*6)))
            if truth and address:
                db.execute('INSERT OR IGNORE INTO calibration VALUES(?,?,?,?)',
                           (method,address,truth,a))
        for method, a, bracket in (layout if truth else extended).guesses(n):
            add(method,a,bracket)
        call = singleton(direct_calls.get(n)) if truth else propagated.get(n)
        if call:
            add('call',call)
        if n in inp.exact:
            add('byte fit',inp.replayed[n][0])
        places = ()
        defs = inp.funcs.get(n)
        if defs and len(defs) == 1:
            code,rs = next(iter(defs))
            places = inp.index.locations(code,rs)
            if len(places) == 1 and len(code)-len(rs)*4 >= 16:
                add('one pattern',places[0])
        chosen, reason = choose(guesses,places,n in blocked)
        body = test_body(inp,n,chosen) if chosen else None
        if chosen and body in ('contradiction','ambiguous definition'):
            chosen,reason = None,body
        if truth and address and chosen:
            db.execute('INSERT OR IGNORE INTO calibration VALUES(?,?,?,?)',
                       ('chosen',address,truth,chosen))
        db.execute('INSERT INTO results VALUES(?,?,?,?,?,?,?,?,?)',
                   (n,address,obj,n in layout.normalized,truth,chosen,reason,body,len(places)))


def reconcile(inp, db):
    """Remove conflicting callers and withdraw inferences supported only by them."""
    db.executescript("""
    CREATE TABLE withheld(symbol TEXT PRIMARY KEY, reason TEXT);
    CREATE TABLE proposals(symbol TEXT PRIMARY KEY, rva INTEGER, reason TEXT, body TEXT,
                           fields INTEGER, predicted INTEGER, estimated_fields INTEGER,
                           old_rva INTEGER, object TEXT);
    CREATE INDEX proposal_rva ON proposals(rva);
    """)
    rows = {n:(a,why,body,old,obj) for n,a,why,body,old,obj in db.execute(
        'SELECT symbol,estimate,reason,body,old_rva,object FROM interpolated')}
    withheld = {n:'relocation disagreement' for n, in db.execute(
        'SELECT symbol FROM tentative_replay WHERE wrong>0')}
    sources = defaultdict(set)
    for caller,a,n,dest in list(db.execute('SELECT caller,caller_rva,target,target_rva FROM extra_calls')) + list(
            inp.db.execute("SELECT caller,caller_rva,target,target_rva FROM calls WHERE evidence='followed'")):
        if n in rows and rows[n][0] == dest:
            sources[n].add((caller,a))
    # Recompute reachability rather than allowing a cycle to sustain itself.
    usable = set(inp.direct.items())
    pending = {}
    for n,(a,why,*_) in rows.items():
        if n in withheld:
            continue
        if why in ('call alone','call and code'):
            pending[n] = a
        else:
            usable.add((n,a))
    while pending:
        new = {n for n in pending if not sources[n].isdisjoint(usable)}
        if not new:
            break
        for n in new:
            usable.add((n,pending.pop(n)))
    withheld.update((n,'lost caller') for n in pending)
    db.executemany('INSERT INTO withheld VALUES(?,?)',sorted(withheld.items()))
    fields = defaultdict(list)
    for n,t,v,src in db.execute('SELECT caller,target,predicted,source FROM tentative_operands'):
        if src == 'estimate' and (t,v) not in usable:
            v = None
        fields[n].append((v,src))
    for n,(a,why,body,old,obj) in rows.items():
        if n in withheld:
            continue
        known = [src for v,src in fields[n] if v is not None]
        counts = (len(fields[n]),len(known),known.count('estimate'))
        if body != 'same instructions':
            counts = None,None,None
        db.execute('INSERT INTO proposals VALUES(?,?,?,?,?,?,?,?,?)',
                   (n,a,why,body,*counts,old,obj))


def build():
    inp = Inputs()
    inp.replay()
    with tempfile.TemporaryDirectory(dir=DB.parent) as folder:
        temp = Path(folder)/DB.name
        db = sqlite3.connect(temp)
        try:
            inp.save(db)
            interpolate(inp,db)
            tentative(inp,db)
            reconcile(inp,db)
            inp.check()
            db.commit()
        finally:
            db.close()
        temp.replace(DB)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--build', action='store_true')
    args = p.parse_args()
    if args.build:
        build()
    with sqlite3.connect(DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        print('Known locations recovered when hidden, grouped by map address and prediction')
        for method,total,correct,rate in db.execute('SELECT * FROM accuracy'):
            print(f'  {method:24} {correct:6}/{total:6}   {rate:6}%')
        print('Estimates by source (a shared address can appear on several lines)')
        for why,n,a in db.execute('SELECT reason,count(*),count(distinct rva) FROM proposals GROUP BY 1'):
            print(f'  {why:24} {n:6} names at {a:6} addresses')
        print('Withheld',dict(db.execute('SELECT reason,count(*) FROM withheld GROUP BY 1')))
        db.execute('ATTACH DATABASE ? AS e',(we.DB.resolve().as_uri()+'?mode=ro',))
        for title, where in [('All estimates','1'),('Matching instructions','fields IS NOT NULL'),
                             ('All fields reproduced','fields=predicted')]:
            print(title, db.execute('SELECT count(*) FROM (SELECT rva FROM proposals WHERE '+where+
                                    ' EXCEPT SELECT rva FROM e.roots)').fetchone()[0],
                  'additional addresses')


if __name__ == '__main__':
    main()
