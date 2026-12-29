"""Predict XP2 bytes from COFF and independent addresses before consulting layout."""
from collections import defaultdict
import hashlib
from pathlib import Path
import sqlite3
import struct

import winevidence as we


def bind(code, relocs, addr, tls, targets):
    """Apply AMD64 fixups. Never take an address from the bytes being compared."""
    out = bytearray(code)
    for off, kind, name, value, same in relocs:
        if same and name.startswith('$') and value < len(code):
            target = addr + value
        else:
            target = targets.get(name)
        if target is None:
            return None
        addend, = struct.unpack_from('<i', code, off)
        if 4 <= kind <= 9:
            base = addr + off + kind
        elif kind == 3:
            base = 0
        elif kind == 11 and name == '_Init_thread_epoch' and tls is not None:
            base = tls
        else:
            return None
        if not -2**31 <= target+addend-base < 2**31:
            return None
        struct.pack_into('<i', out, off, target+addend-base)
    return bytes(out)


class Inputs:
    def __init__(self):
        self.db = sqlite3.connect(we.DB.resolve().as_uri()+'?mode=ro', uri=True)
        self.meta = dict(self.db.execute('SELECT * FROM metadata'))
        self.dll = Path(we.cmp.DLL['new'])
        self.paths = we.objects()
        self.check()
        self.image, _, sections = we.reg.pd.load(self.dll)
        fixed, _, self.tls, self.begin, self.end = we.ws.pe_symbols(self.dll, self.image)
        self.rdata = next((a,a+size) for n,a,size,*_ in sections if n == b'.rdata')
        self.funcs, self.literals = we.definitions(self.paths)
        self.index = we.ws.BodyIndex(self.image, self.begin, self.end)
        direct = defaultdict(set)
        for n, a in self.db.execute('SELECT DISTINCT symbol,rva FROM roots'):
            direct[n].add(a)
        self.direct = {n:next(iter(v)) for n,v in direct.items() if len(v) == 1}
        self.fixed = {n:a for n,(a,_) in fixed.items()}
        self.fixed.update(self.direct)
        self.fixed.update(self.db.execute("SELECT symbol,rva FROM fixed WHERE evidence='registered table'"))
        self.values = {}
        self.exact = set()
        self.replayed = {}

    def check(self):
        if (we.digest(self.paths) != self.meta['objects'] or
                hashlib.sha256(self.dll.read_bytes()).hexdigest() != self.meta['sha256']):
            raise ValueError('Windows inputs changed, rebuild winevidence.py first')

    def literal(self, value):
        if value not in self.values:
            start, end = self.rdata
            pos = self.image.find(value, start, end)
            self.values[value] = pos if pos >= 0 and self.image.find(value, pos+1, end) < 0 else None
        return self.values[value]

    def targets(self, name, obj, relocs, known):
        result = {}
        for off, kind, target, value, same in relocs:
            if same and (target.startswith('$') or target == name):
                continue
            literal = we.ws.literal(target, self.literals[obj])
            if literal:
                if target.startswith('??_R0'):
                    return None
                a = self.literal(literal)
            else:
                a = known.get(target)
            if a is None:
                return None
            result[target] = a
        return result

    def replay(self):
        # The result is a byte observation. A unique occurrence need not have a
        # unique name (e.g. identical COMDAT folding, or a changed source body).
        # Never give a speculative name to the next round of this calculation.
        used = defaultdict(set)
        for n, defs in self.funcs.items():
            if len(defs) != 1 or n in self.direct:
                continue
            (code, relocs), obj = next(iter(defs.items()))
            if not relocs and len(code) < 3:
                continue
            if any(not same and t not in self.fixed and not t.startswith(
                    ('??_C', '__real@', '__xmm@', '?id@?1', '?CurrentVersion'))
                   for _,_,t,_,same in relocs):
                continue
            places = self.index.locations(code, relocs)
            if not places or (not relocs and len(places) > 1):
                continue
            targets = self.targets(n, obj, relocs, self.fixed)
            if targets is None:
                continue
            found = []
            for a in places:
                linked = bind(code, relocs, a, self.tls, dict(targets, **{n:a}))
                if linked is not None and self.image.startswith(linked, a):
                    found.append(a)
                    if len(found) > 1:
                        break
            if len(found) == 1:
                a = found[0]
                self.replayed[n] = a, obj, len(code), len(relocs), targets
                used[a].add(n)
        self.exact = {n for n,(a,_,size,fields,_) in self.replayed.items()
                      if len(used[a]) == 1 and size-4*fields >= 16}
        print('Other names with exactly one byte-for-byte fit among aligned starts',
              len(self.replayed), 'at', len(used), 'addresses', flush=True)

    def save(self, db):
        db.executescript("""
        CREATE TABLE byte_fits(symbol TEXT PRIMARY KEY, rva INTEGER, object TEXT,
                               size INTEGER, fields INTEGER, distinctive INTEGER);
        CREATE TABLE predicted(symbol TEXT, offset INTEGER, coff_kind INTEGER, target TEXT,
                               target_rva INTEGER, addend INTEGER, PRIMARY KEY(symbol,offset));
        """)
        for n,(a,obj,size,fields,targets) in self.replayed.items():
            db.execute('INSERT INTO byte_fits VALUES(?,?,?,?,?,?)', (n,a,obj,size,fields,n in self.exact))
            code, relocs = next(iter(self.funcs[n]))
            for off,kind,t,value,same in relocs:
                addr = a+value if same and t.startswith('$') else a if same and t == n else targets[t]
                addend, = struct.unpack_from('<i', code, off)
                db.execute('INSERT INTO predicted VALUES(?,?,?,?,?,?)', (n,off,kind,t,addr,addend))
