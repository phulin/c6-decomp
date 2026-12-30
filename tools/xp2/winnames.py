"""Recover additional names from 2024 DLL type information, tables and strings.

Run after winevidence.py and wininterpolate.py. No position or address from the
old map enters the lookup. Exact lambda type strings can identify their owners.
"""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
import hashlib
import json
from pathlib import Path
import pickle
import re
import sqlite3
import struct
import tempfile

import wininterpolate as wi
import winstartup
from winreplay import Inputs, we

DB = Path('matches/windows-names.sqlite')
LAMBDA = re.compile(r'<lambda_[0-9a-f]{32}>')
METHODS = ('_Copy', '_Move', '_Do_call', '_Target_type', '_Delete_this', '_Get')
FUNC = '??_7?$_Func_impl@V<lambda_'
TYPE = re.compile(rb'\.\?AV(<lambda_[0-9a-f]{32}>)@@\0')
U64 = struct.Struct('<Q')
I32 = struct.Struct('<i')


def exclusions():
    units = json.loads(Path('units.json').read_text())['units']
    return {o for o,files in units.items() if
            sum('/AI/' in f for f in files) > len(files)/2 or 'WorldBuilder' in o}


def historical_types():
    """Group by the exact type spelling. Do not normalize lambda identifiers."""
    result = defaultdict(lambda:defaultdict(set))
    with open(we.cmp.MP, errors='replace') as stream:
        for line in stream:
            if '<lambda_' not in line or '?$_Func_impl@V<lambda_' not in line:
                continue
            fields = line.split()
            if len(fields)<5 or not fields[0].startswith('0001:') or 'f' not in fields[3:5]:
                continue
            name = fields[1]
            method = name[1:].partition('@')[0]
            m = LAMBDA.search(name)
            if method in METHODS and m:
                result[m[0]][method].add((fields[-1],name))
    return result


def load_tables(paths, owners=None):
    tables = {}
    conflicts = set()
    with ProcessPoolExecutor(6) as pool:
        for path, data in zip(paths, pool.map(we.cmp2.vtabs, paths, chunksize=8)):
            for n, rows in data.items():
                rows = tuple(sorted(rows))
                if owners is not None:
                    owners.setdefault((n, rows), set()).add(Path(path).name)
                if tables.setdefault(n,rows) != rows:
                    conflicts.add(n)
    for n in conflicts:
        del tables[n]
    return tables


def relative(image, off):
    return off+4+I32.unpack_from(image,off)[0]


def lambda_descriptors(image, sections, fixups):
    lo, length = sections[b'.data']
    return {m.start()-16:m[1].decode() for m in TYPE.finditer(image,lo,lo+length)
            if m.start()-16 in fixups and image[m.start()-8:m.start()] == bytes(8)}


def callback_slots(image, sections, base, fixups):
    """Find callback tables without inspecting the type getter or its operand."""
    text, size = sections[b'.text']
    rd, rsize = sections[b'.rdata']
    for site in sorted(fixups):
        p = site-24
        if not rd <= p <= rd+rsize-48 or not all(p+i in fixups for i in range(0,48,8)):
            continue
        slots = tuple(x-base for x in struct.unpack_from('<6Q',image,p))
        if not all(text <= a < text+size for a in slots):
            continue
        # _Get returns the address of the stored callable. _Move installs this
        # same vtable in its result. Both checks are independent of type names.
        if not image.startswith(b'\x48\x8d\x41\x08\xc3',slots[5]):
            continue
        move = slots[1]
        refs = [a for a in range(move+3,move+128)
                if image[a-3:a-1] in (b'\x48\x8d',b'\x4c\x8d')
                and image[a-1]&0xc7 == 5 and relative(image,a) == p]
        if len(refs) == 1:
            yield p, refs[0], slots


def lambda_tables(image, sections, base, fixups):
    text, size = sections[b'.text']
    descriptors = lambda_descriptors(image, sections, fixups)
    getters = {}
    for m in re.finditer(rb'\x48\x8d\x05....\xc3',image[text:text+size],re.S):
        a = text+m.start()
        target = relative(image,a+3)
        if target in descriptors:
            getters[a] = target
    for p, ref, slots in callback_slots(image, sections, base, fixups):
        if slots[3] in getters:
            d = getters[slots[3]]
            yield p, descriptors[d], d, ref, slots


def check_code(inp, name, a):
    """Require matching non-linker bytes and reject wrong constants or imports."""
    found = []
    for (code,rs),obj in inp.funcs.get(name,{}).items():
        if not inp.begin <= a <= inp.end-len(code):
            continue
        if we.cmp.mask(code,rs) != we.cmp.mask(inp.image[a:a+len(code)],rs):
            continue
        for r in rs:
            op = we.ws.decode(inp.image,a,code,r,inp.tls)
            value = we.ws.literal(op.name,inp.literals[obj])
            if value:
                if we.ws.literal_status(inp.image,op.address,op.name,value) == 'different literal':
                    break
            elif op.local is not None:
                if op.address != op.local:
                    break
            elif op.name in inp.fixed and op.name not in inp.direct and op.address != inp.fixed[op.name]:
                break
        else:
            found.append((len(code)-4*len(rs),obj))
    if len(found) == 1:
        return found[0]


def literals(inp, n, code, rs, obj):
    """Find the one location where the whole instruction pattern and literals fit."""
    pool = inp.literals[obj]
    values = [(r,pool[r[2]]) for r in rs if r[2].startswith('??_C') and r[2] in pool
              and len(pool[r[2]]) >= 8 and not we.cmp2.ispath(pool[r[2]])]
    if not values:
        return
    places = inp.index.locations(code,rs)
    if not places:
        return
    unique = [(r,b) for r,b in values if inp.literal(b) is not None]
    if not unique or (len(code)-4*len(rs)<16 and len(set(b for _,b in unique))<2):
        return
    matches = []
    for a in places:
        if all(we.ws.decode(inp.image,a,code,r,inp.tls).address == inp.literal(b) for r,b in unique):
            if check_code(inp,n,a):
                matches.append(a)
                if len(matches)>1:
                    return
    if matches:
        return matches[0], [(r[0],r[2],inp.literal(b),len(b)) for r,b in unique]


SCHEMA = """
CREATE TABLE metadata(key TEXT PRIMARY KEY, value TEXT);
CREATE TABLE conflicts(name TEXT,rva INTEGER,other_rva INTEGER,method TEXT,other_method TEXT);
CREATE TABLE branches(caller TEXT,caller_rva INTEGER,site INTEGER,kind TEXT,target TEXT,
                      rva INTEGER,PRIMARY KEY(caller,site));
CREATE TABLE labels(rva INTEGER, name TEXT, method TEXT, witness INTEGER,
                    PRIMARY KEY(rva,name,method,witness));
CREATE TABLE lambda_tables(vtable INTEGER PRIMARY KEY, type TEXT, descriptor INTEGER,
                           move_operand INTEGER, owner TEXT, scope TEXT);
CREATE TABLE slots(vtable INTEGER, slot INTEGER, target INTEGER, method TEXT,
                   historical_symbol TEXT, PRIMARY KEY(vtable,slot));
CREATE TABLE strings(symbol TEXT,rva INTEGER,object TEXT,offset INTEGER,literal TEXT,
                     literal_rva INTEGER,length INTEGER,PRIMARY KEY(symbol,rva,offset));
CREATE TABLE table_refs(vtable INTEGER, symbol TEXT, caller TEXT, caller_rva INTEGER, offset INTEGER,
                        PRIMARY KEY(vtable,symbol,caller,caller_rva,offset));
CREATE TABLE methods(vtable INTEGER, table_name TEXT, slot INTEGER, symbol TEXT, rva INTEGER,
                     fixed_bytes INTEGER, object TEXT, PRIMARY KEY(vtable,table_name,slot));
CREATE TABLE validation(method TEXT, symbol TEXT, actual INTEGER, predicted INTEGER,
                        PRIMARY KEY(method,symbol,actual,predicted));
CREATE TABLE addresses(rva INTEGER PRIMARY KEY, previously_listed INTEGER, previously_named INTEGER);
CREATE INDEX label_address ON labels(rva);
CREATE VIEW additions AS SELECT l.* FROM labels l JOIN addresses a USING(rva) WHERE NOT a.previously_named;
CREATE VIEW checks AS SELECT method,count(*) tests,sum(actual=predicted) correct FROM
 (SELECT DISTINCT method,actual,predicted FROM validation) GROUP BY method;
"""


class Recovery:
    def __init__(self, inp, db):
        self.inp = inp
        self.db = db
        self.base = int(inp.meta['image_base'],0)
        self.image = inp.image
        self.sections = {n:(a,size) for n,a,size,*_ in we.reg.pd.load(inp.dll)[2]}
        self.fixups = set(winstartup.base_relocations(self.image,*self.sections[b'.reloc']))
        self.excluded = exclusions()
        self.omit = {line.split('\t')[1] for line in Path('windows-exclusions.tsv').read_text().splitlines()[1:]}
        self.tables = load_tables(inp.paths)
        self.existing = {a for a, in db.execute('SELECT rva FROM p.proposals UNION SELECT rva FROM e.roots')}
        with open(Path(we.cmp.S)/'al2.pkl','rb') as f:
            self.starts = set(pickle.load(f)[3])
        self.owners = historical_types()
        self.origins = defaultdict(set)
        self.accepted = set()

    def eligible(self,n,obj=''):
        o = obj.replace('.cpp.obj','.obj')
        return (wi.active(self.omit,n) and 'WorldBuilder' not in o and o not in self.excluded
                and not re.search(r'@(?:AI|UI)@GameCore@|ForUI@|@UI@',n))

    def validate(self, method, n, predicted):
        if n in self.inp.direct:
            self.db.execute('INSERT OR IGNORE INTO validation VALUES(?,?,?,?)',
                            (method,n,self.inp.direct[n],predicted))

    def label(self, a, n, method, witness):
        self.db.execute('INSERT OR IGNORE INTO labels VALUES(?,?,?,?)',(a,n,method,witness))
        self.accepted.add(a)

    def string_names(self):
        matches = defaultdict(list)
        for n,defs in self.inp.funcs.items():
            if len(defs)!=1 or '<lambda_' in n:
                continue
            (code,rs),obj = next(iter(defs.items()))
            if not rs or not self.eligible(n,obj):
                continue
            hit = literals(self.inp,n,code,rs,obj)
            if hit:
                a, refs = hit
                matches[a].append((n,refs,obj))
        for a,candidates in matches.items():
            if len(candidates)!=1:
                continue
            n,refs,obj = candidates[0]
            self.validate('strings',n,a)
            self.db.executemany('INSERT INTO strings VALUES(?,?,?,?,?,?,?)',
                                ((n,a,obj,*r) for r in refs))
            if self.inp.direct.get(n,a)==a:
                self.label(a,n,'strings',a+refs[0][0])

    def references(self):
        sql = """SELECT o.target_rva,o.target,o.caller,o.caller_rva,o.offset FROM e.operands o
                 WHERE o.target LIKE '??_7%' AND o.addend=0 AND o.coff_kind=4
                 UNION SELECT o.observed,o.target,o.caller,o.caller_rva,o.offset
                 FROM p.tentative_operands o JOIN p.proposals f ON o.caller=f.symbol
                 WHERE o.target LIKE '??_7%' AND o.addend=0 AND o.coff_kind=4"""
        for p,t,n,a,off in self.db.execute(sql):
            if t not in self.tables or not self.eligible(n) or not self.eligible(t):
                continue
            if relative(self.image,a+off)!=p:
                raise ValueError('stale reference')
            self.origins[t].add(p)
            self.db.execute('INSERT INTO table_refs VALUES(?,?,?,?,?)',(p,t,n,a,off))

    def callbacks(self):
        local = defaultdict(set)
        for t,places in self.origins.items():
            if not t.startswith(FUNC) or len(places)!=1:
                continue
            p, = places
            rows = self.tables[t]
            if len(rows)!=6 or any(o!=i*8 or not n.startswith('?'+METHODS[i]+'@')
                                   for i,(o,n) in enumerate(rows)):
                raise ValueError('unexpected std::function table layout')
            local[p].add(t)
        for p,key,desc,move,slots in lambda_tables(self.image,self.sections,self.base,self.fixups):
            names = self.owners.get(key,{})
            owners = {o for records in names.values() for o,n in records}
            source = ', '.join(sorted(owners))
            if any(not self.eligible('',o) for o in owners):
                continue
            # Where the old map has no such type, require a local named
            # reference and agreement with the actual callback's instructions.
            checked = []
            for t in local[p]:
                cb = self.tables[t][2][1]
                match = check_code(self.inp,cb,slots[2])
                if match and self.eligible(cb,match[1]):
                    checked.append((t,match[1]))
            if owners:
                scope = 'exact type'
            elif len(checked)==1:
                source = checked[0][1]
                scope = 'compiled callback'
            else:
                continue
            self.db.execute('INSERT INTO lambda_tables VALUES(?,?,?,?,?,?)',
                            (p,key,desc,move,source,scope))
            for i,(method,a) in enumerate(zip(METHODS,slots)):
                records = names.get(method,())
                full = next(iter(records))[1] if len(records)==1 else None
                self.db.execute('INSERT INTO slots VALUES(?,?,?,?,?)',(p,i,a,method,full))
                # The DLL supplies the closure type, not the complete original
                # function signature. Keep the old spelling in a separate field.
                self.label(a,f'std::_Func_impl<{key}>::{method}', 'callback',p+i*8)
            for t,_ in checked:
                for i,(off,n) in enumerate(self.tables[t]):
                    ok = check_code(self.inp,n,slots[i])
                    if ok:
                        self.db.execute('INSERT OR IGNORE INTO methods VALUES(?,?,?,?,?,?,?)',
                                        (p,t,i,n,slots[i],*ok))

    def virtual_methods(self):
        groups = defaultdict(set)
        for t,places in self.origins.items():
            if len(places)!=1 or '<lambda_' in t:
                continue
            p, = places
            rows = self.tables[t]
            if not rows or any(off!=i*8 or p+off not in self.fixups for i,(off,_) in enumerate(rows)):
                continue
            hits = []
            strong = set()
            for off,n in rows:
                a = U64.unpack_from(self.image,p+off)[0]-self.base
                if not self.inp.begin <= a < self.inp.end:
                    break
                ok = check_code(self.inp,n,a)
                if ok and self.eligible(n,ok[1]):
                    hits.append((off,n,a,ok))
                    if ok[0]>=16:
                        strong.add(a)
            else:
                if len(strong)<2:
                    continue
                for off,n,a,ok in hits:
                    self.db.execute('INSERT INTO methods VALUES(?,?,?,?,?,?,?)',(p,t,off//8,n,a,*ok))
                    groups[n].add((a,p+off))
        for n,sites in groups.items():
            if len({a for a,p in sites})!=1:
                continue
            a,site = min(sites)
            self.validate('virtual methods',n,a)
            if self.inp.direct.get(n,a)==a:
                self.label(a,n,'virtual methods',site)

    def follow(self):
        """One step from a named body with matching bytes. No self-endorsement."""
        inp = self.inp
        branches = we.branches(inp.dll,self.base)
        sources = set(self.db.execute("""SELECT name,rva FROM labels WHERE method!='callback'
            UNION SELECT symbol,rva FROM methods JOIN lambda_tables USING(vtable)
            WHERE slot=2 AND vtable IN (SELECT vtable FROM methods JOIN lambda_tables USING(vtable)
            WHERE slot=2 GROUP BY vtable HAVING count(*)=1)"""))
        targets = defaultdict(lambda:defaultdict(set))
        for n,a in sorted(sources):
            defs = inp.funcs.get(n,{})
            if len(defs)!=1:
                continue
            code,rs = next(iter(defs))
            for r in rs:
                off,k,t,_,_ = r
                site = a+off-1
                if (k!=4 or code[off:off+4]!=bytes(4) or site not in branches or
                        not self.eligible(t) or t==n or '<lambda_' in t
                        or code[off-1:off] not in (b'\xe8',b'\xe9')):
                    continue
                op = we.ws.decode(inp.image,a,code,r,inp.tls)
                opcode,b = branches[site]
                if op.local is None and b==op.address and inp.begin<=b<inp.end and a!=b:
                    targets[t][b].add((n,a,site,opcode))
        disputed = {n for n, in inp.db.execute('SELECT DISTINCT target FROM disputed')}
        for n,options in targets.items():
            if len(options)!=1 or n in disputed:
                continue
            b, = options
            sites = options[b]
            match = check_code(inp,n,b)
            if not match or not self.eligible(n,match[1]):
                continue
            if match[0]<16 and len({a for _,a,_,_ in sites})<2:
                continue
            self.validate('branch',n,b)
            if inp.direct.get(n,b)!=b:
                continue
            for caller,a,site,op in sorted(sites):
                self.db.execute('INSERT INTO branches VALUES(?,?,?,?,?,?)',
                                (caller,a,site,op,n,b))
            self.label(b,n,'branch',min(site for _,_,site,_ in sites))

    def finalize(self):
        # Prior placements remain intact. When two techniques disagree, keep
        # both in the audit table and do not count a second location for a name.
        self.db.executescript("""
        INSERT INTO conflicts
        SELECT l.name,l.rva,p.rva,l.method,p.reason FROM labels l JOIN p.proposals p
          ON p.symbol=l.name WHERE p.rva<>l.rva
        UNION SELECT l.name,l.rva,b.rva,l.method,b.method FROM labels l JOIN labels b
          ON b.name=l.name WHERE b.rva<>l.rva;
        DELETE FROM labels WHERE (name,rva) IN (SELECT name,rva FROM conflicts);
        """)
        self.accepted = {r for r, in self.db.execute('SELECT DISTINCT rva FROM labels')}

    def run(self):
        self.references()
        self.callbacks()
        self.virtual_methods()
        self.string_names()
        self.finalize()
        self.follow()
        self.finalize()
        self.db.executemany('INSERT INTO addresses VALUES(?,?,?)',
            ((a,a in self.starts,a in self.existing) for a in sorted(self.starts|self.existing|self.accepted)))


def build():
    inp = Inputs()
    with tempfile.TemporaryDirectory(dir=DB.parent) as directory:
        path = Path(directory)/DB.name
        db = sqlite3.connect(path.resolve().as_uri(),uri=True)
        try:
            db.executescript(SCHEMA)
            metadata = dict(inp.meta)
            for schema,src in [('e',we.DB),('p',wi.DB)]:
                db.execute('ATTACH ? AS '+schema,(src.resolve().as_uri()+'?mode=ro',))
                metadata[schema] = hashlib.sha256(src.read_bytes()).hexdigest()
            previous = dict(db.execute('SELECT * FROM p.metadata'))
            if (previous['input'] != metadata['e'] or
                    previous['map'] != hashlib.sha256(Path(we.cmp.MP).read_bytes()).hexdigest() or
                    previous['alignment'] != hashlib.sha256((Path(we.cmp.S)/'al2.pkl').read_bytes()).hexdigest()):
                raise ValueError('rebuild wininterpolate.py first')
            db.executemany('INSERT INTO metadata VALUES(?,?)',metadata.items())
            Recovery(inp,db).run()
            inp.check()
            db.commit()
        finally:
            db.close()
        path.replace(DB)


def report(db):
    for row in db.execute('SELECT method,count(distinct rva) FROM additions GROUP BY method'):
        print(*row)
    for row in db.execute('SELECT * FROM checks'):
        print('check',*row)
    for row in db.execute('SELECT scope,count(*) FROM lambda_tables GROUP BY scope'):
        print('lambda',*row)
    print('Additional addresses',db.execute('SELECT count(distinct rva) FROM additions').fetchone()[0])
    print('Named, total',*db.execute("""SELECT count(*), (SELECT count(*) FROM addresses)
        FROM addresses WHERE previously_named OR rva IN (SELECT rva FROM labels)""").fetchone())


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',action='store_true')
    if parser.parse_args().build:
        build()
    with sqlite3.connect(DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        report(db)
