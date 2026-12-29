"""Check selected VS2015 objects against XP2 without rebuilding the project."""
import argparse
from collections import ChainMap, defaultdict
from pathlib import Path

import cmp
import track
import winbindings as wb
import wincoverage as wc
import winevidence as we
import winsymbols


def load():
    state = track.read(wc.REPORT/'focus.json.gz')
    dll = Path(cmp.DLL['new'])
    reports = [wc.REPORT/name for name in ('mapping.csv','coverage.csv')]
    if state['dll'] != track.match_linux.sha(dll) or state['reports'] != we.digest(reports):
        raise ValueError('DLL or inventory changed. Refresh with wincoverage.py --prepare-focus')
    image = we.reg.pd.load(dll)[0]
    tls = winsymbols.pe_symbols(dll,image)[2]
    names = defaultdict(set, {int(a,16):set(v) for a,v in state['names'].items()})
    local = {(int(a,16),n):v for a,n,v in state['local']}
    rows = {int(r[0],16):r for r in wc.read(wc.REPORT,'coverage.csv')}
    for a,r in rows.items():
        if r[6]:
            names[a].add(r[6])
    return image,tls,wc.inventory(),rows,names,state['known'],set(state['layout']),local


def check(image, tls, mapping, rows, names, known, layout, local, funcs, pools):
    ends = dict(zip(mapping,list(mapping)[1:]+[len(image)]))

    def matches():
        for a,r in rows.items():
            for n in sorted(names.get(a,())):
                if known.get(n,a)!=a:
                    continue
                targets = ChainMap(known,local.get((a,n),{}))
                for (code,rs),obj in funcs.get(n,{}).items():
                    status,_ = wc.check_body(image,a,int(r[4]),ends[a],n,code,rs,pools[obj],targets,tls)
                    if status=='match':
                        yield a,n,code,rs,obj

    verified = {a for a,r in rows.items() if r[1]=='match' and r[6] and r[8]=='0' and r[4]==r[7]}
    wb.reviewed_methods(mapping,funcs,names)
    known.update(wb.getter_aliases(image,mapping,funcs,known,verified))
    wb.body_addresses(image,tls,mapping,funcs,pools,names,known,layout)
    # Use the same two-independent-caller check as the whole DLL.
    wb.shared_references(image,tls,mapping,funcs,pools,names,known)
    wb.body_addresses(image,tls,mapping,funcs,pools,names,known,layout)
    # Older objects can also emit an inline method that just changed.
    # Disambiguate only with complete matches, then require the normal
    # unique body search before using that symbol to check any callers.
    duplicates = {n for n,bodies in funcs.items() if len(bodies)>1}
    while duplicates:
        verified = defaultdict(dict)
        for a,n,code,rs,obj in matches():
            if n in duplicates:
                verified[n][code,rs] = obj
        unique = {n:v for n,v in verified.items() if len(v)==1}
        if not unique:
            break
        duplicates.difference_update(unique)
        wb.body_addresses(image,tls,mapping,ChainMap(unique,funcs),pools,names,known,layout)
    cleanups = wb.scoped_initializers(image,tls,mapping,funcs,pools,names,known)
    cleanups.update(wb.cleanup_registrations(image,tls,mapping,funcs,pools,names,known,wc.check_body))
    hits = dict(cleanups)
    for a,n,code,rs,obj in matches():
        hits.setdefault(a,(obj,n,len(code),len(rs)))
    return hits


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('objects',type=Path,nargs='+')
    parser.add_argument('--save', type=Path, help='write newly matched addresses to a separate CSV')
    args = parser.parse_args()
    if len(set(p.name for p in args.objects)) != len(args.objects):
        parser.error('provide only one version of each object')
    data = load()
    rows = data[3]
    funcs,pools = we.definitions(args.objects)
    hits = check(*data,funcs,pools)
    gains = [(hex(a),*hits[a]) for a in sorted(hits) if rows[a][1]!='match']
    missing = [a for a,r in rows.items() if r[1]=='match' and r[5] in pools and r[6] and a not in hits]
    print(f'{len(hits)} matches in selected objects, {len(gains)} new addresses, '
          f'{len(missing)} previous matches to check')
    for a,obj,n,_,_ in gains:
        print('+',a,obj,n)
    if args.save:
        wc.save(args.save.parent,args.save.name,
                ['2024 RVA','Object','MSVC symbol','Object bytes','Address fields'],gains)
    if missing:
        raise SystemExit('Previously matched in these objects: '+' '.join(hex(a) for a in missing))


if __name__=='__main__':
    main()
