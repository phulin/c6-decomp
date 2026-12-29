"""Inputs shared between the VS2015 builds and the regression report."""
import os, json, re, hashlib
import run
from pathlib import Path

DR=['.','src','eastl','eabase','stl']
INC=re.compile(rb'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]',re.M);TX={}
def find(own,h):
    for b in ([os.path.dirname(own)] if own else [])+DR:
        p=os.path.normpath(os.path.join(b,h))
        if p in TX or os.path.isfile(p):return p
def info(p):
    if p not in TX:
        t=open(p,'rb').read();TX[p]=(hashlib.md5(t).digest(),[x for x in (find(p,h.decode('latin1')) for h in INC.findall(t)) if x])
    return TX[p]
def dh(ps):
    seen=set();st=[*ps,'compiler.h','run.py',str(run.CL)]
    while st:
        x=st.pop()
        if x not in seen:seen.add(x);st+=info(x)[1]
    digest = hashlib.sha256(json.dumps(ps).encode())
    for x in sorted(seen):
        digest.update(x.encode())
        digest.update(info(x)[0])
    return digest.hexdigest()

def regular_units():
    # Keep object identities stable even when the source paths change.
    manifest = json.loads(Path('units.json').read_text())['units']
    return {name.removesuffix('.obj').replace(':', '_'): members
            for name, members in manifest.items()}


def large_units():
    definitions = json.loads(Path('units.json').read_text())['definitions']
    effects = Path('windows-effects.txt').read_text().splitlines()
    return {'def': definitions, 'all': effects}
