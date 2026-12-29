"""Check runtime code selected by VS2015 against the XP2 image."""
from collections import defaultdict
from pathlib import Path
import subprocess
import tempfile

import cmp
import cmp2
import link_xp2
import track
import winimports
import winbindings


def load():
    """Restrict the search to actual .lib members in our diagnostic link."""
    symbols = defaultdict(set)
    for lib, member, name in track.read(winimports.CACHE)['runtime']:
        symbols[lib,member].add(name)
    funcs = defaultdict(dict)
    literals = {}
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder)/'runtime.obj'
        for lib in sorted({lib for lib,_ in symbols}):
            archive = link_xp2.VC/(lib+'.lib')
            names = subprocess.check_output(['llvm-ar-18','t',archive],text=True).splitlines()
            for name in names:
                member = name.split('\\')[-1]
                if (lib,member) not in symbols:
                    continue
                obj = lib+'.lib('+member+')'
                path.write_bytes(subprocess.check_output(['llvm-ar-18','p',archive,name]))
                literals[obj] = cmp2.lits(path)
                for n,c,rs,_ in cmp.objfuncs(path)[1]:
                    if n in symbols[lib,member] and c:
                        funcs[n][c,tuple(rs)] = obj
    return funcs,literals


def candidates(image, mapping, names, known, funcs):
    """Use independent names or a unique instruction sequence in the CRT."""
    starts = [a for a in mapping if 0x9afea8<=a<0x9b1100]
    bounds = dict(zip(mapping,list(mapping)[1:]+[len(image)]))
    proposals = defaultdict(set)
    for n,defs in funcs.items():
        for c,rs in defs:
            if any(r[1] not in (3,4,5,6,7,8,9,11) for r in rs):
                continue
            for a in starts:
                if not mapping[a][-1] <= len(c) <= bounds[a]-a:
                    continue
                if cmp.mask(c,rs)==cmp.mask(image[a:a+len(c)],rs):
                    proposals[n].add(a)
    for n,places in proposals.items():
        if len(places)!=1:
            continue
        a, = places
        if known.get(n,a)!=a:
            continue
        if n in names.get(a,()) or all(len(c)-4*len(rs)>=16 for c,rs in funcs[n]):
            known[n] = a
            names[a].add(n)


def verified(image, tls, mapping, names, known, check_body):
    # Keep these bindings local to the runtime audit. Only fully linked
    # functions from selected members can contribute to the runtime count.
    funcs,literals = load()
    targets = dict(known)
    labels = defaultdict(set,{a:set(names[a]) for a in mapping if 0x9afea8<=a<0x9b1100})
    candidates(image,mapping,labels,targets,funcs)
    winbindings.shared_references(image,tls,mapping,funcs,literals,labels,targets)
    bounds = dict(zip(mapping,list(mapping)[1:]+[len(image)]))
    matches = {}
    for n,defs in funcs.items():
        a = targets.get(n)
        if a not in labels or n not in labels[a]:
            continue
        for (c,rs),obj in defs.items():
            status,_ = check_body(image,a,mapping[a][-1],bounds[a],n,c,rs,literals[obj],targets,tls)
            if status=='match':
                row = obj,n,len(c),len(rs)
                matches[a] = min(matches.get(a,row),row)
    return matches
