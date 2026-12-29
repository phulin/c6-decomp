"""Combine Windows naming passes, one row per current DLL address."""
import argparse
from collections import defaultdict, Counter
import csv
import hashlib
from pathlib import Path
import sqlite3

import winevidence as we
import wininterpolate as wi
import winnames as wn
import wincross as cross
import winregions as regions
import wingraph
import winobjectgraph


def rows(db,regional=False,graph=False,objects=False):
    graph = graph or objects
    meta = dict(db.execute('SELECT * FROM metadata'))
    for key,src in [('n',wn.DB),('e',we.DB),('p',wi.DB)]:
        if hashlib.sha256(src.read_bytes()).hexdigest()!=meta[key]:
            raise ValueError('stale results, rebuild the subsequent naming passes')
        db.execute('ATTACH ? AS '+key,(src.resolve().as_uri()+'?mode=ro',))
    result = defaultdict(lambda:defaultdict(set))
    for a,src,n in db.execute('SELECT DISTINCT rva,source,symbol FROM e.roots'):
        result[a]['direct'].add((src,n))
    for a,n,why in db.execute('SELECT rva,symbol,reason FROM p.proposals'):
        result[a]['estimate'].add((why,n))
    for a,n,why in db.execute('SELECT rva,name,method FROM n.additions'):
        result[a]['current DLL'].add((why,n))
    for a,n,why in db.execute('SELECT current,symbol,method FROM additions'):
        result[a]['two DLLs'].add((why,n))
    addresses = {a for a, in db.execute('SELECT rva FROM n.addresses')}
    if regional or graph:
        db.execute('ATTACH ? AS r',(regions.DB.resolve().as_uri()+'?mode=ro',))
        prev = dict(db.execute('SELECT * FROM r.metadata'))
        if prev['cross']!=hashlib.sha256(cross.DB.read_bytes()).hexdigest():
            raise ValueError('stale regional results, rebuild winregions.py first')
        for a,named in db.execute('SELECT rva,previously_named FROM r.interior'):
            if a not in addresses or bool(named)!=(a in result):
                raise ValueError('inconsistent start list')
            addresses.remove(a)
            result.pop(a,None)
        for a,n in db.execute('SELECT rva,symbol FROM r.additions'):
            if a in result or a not in addresses:
                raise ValueError(f'not an unnamed start: {a:#x}')
            result[a]['regional estimate'].add(('regional order',n))
    if graph:
        db.execute('ATTACH ? AS g',(wingraph.DB.resolve().as_uri()+'?mode=ro',))
        prev = dict(db.execute('SELECT * FROM g.metadata'))
        if prev['regions']!=hashlib.sha256(regions.DB.read_bytes()).hexdigest():
            raise ValueError('stale graph results, rebuild wingraph.py first')
        for a,n in db.execute('SELECT rva,symbol FROM g.additions'):
            if a in result or a not in addresses:
                raise ValueError(f'not an unnamed start: {a:#x}')
            result[a]['call graph'].add(('shared callers and callees',n))
    if objects:
        db.execute('ATTACH ? AS z',(winobjectgraph.DB.resolve().as_uri()+'?mode=ro',))
        if dict(db.execute('SELECT * FROM z.metadata'))['graph']!=hashlib.sha256(wingraph.DB.read_bytes()).hexdigest():
            raise ValueError('stale object graph, rebuild winobjectgraph.py first')
        for a,n,how in db.execute('SELECT rva,symbol,method FROM z.additions'):
            if a in result or a not in addresses:
                raise ValueError(f'not an unnamed start: {a:#x}')
            result[a]['object graph'].add((how,n))
    for a in sorted(addresses | result.keys()):
        groups = result[a]
        yield a,next(iter(groups),'unnamed'),groups


def scope_estimates(study):
    """Approximate scope from the existing Windows exclusions and local map order.

    Mixed aliases and uncertain boundaries remain in the denominator. These
    labels are only for planning inspection and never create a function name.
    """
    from bisect import bisect_left,bisect_right
    def area(n,o):
        if 'WorldBuilder' in n or 'WorldBuilder' in o:
            return 'World Builder'
        if 'ForUI@' in n or '@UI@' in n:
            return 'UI'
        if o in study.excluded or '@AI@' in n:
            return 'AI'
        return 'other'

    locations = defaultdict(set)
    for i,r in enumerate(study.M):
        b = study.R['new'][1].get(r)
        if b in study.rank:
            locations[study.rank[b]].update(area(n,o) for n,o in study.info[i])
    indices = sorted(locations)
    result = {}
    for i,b in enumerate(study.B):
        left,right = bisect_left(indices,i),bisect_right(indices,i)
        if left<3 or right+3>len(indices):
            continue
        neighbors = indices[left-3:left]+indices[right:right+3]
        if neighbors[-1]-neighbors[0]>40:
            continue
        kinds = set().union(*(locations[k] for k in neighbors))
        if len(kinds)==1 and 'other' not in kinds:
            if i not in locations or locations[i]==kinds:
                result[b] = next(iter(kinds))
    return result


def graph_files(db,data,cpp,folder,objects):
    def friendly(a):
        return names.get(a,'')
    def output(file,header,rows):
        with (folder/file).open('w',encoding='utf-8-sig',newline='') as stream:
            writer = csv.writer(stream)
            writer.writerow(header)
            writer.writerows(rows)
    names = {a:min((cpp.get(n,n) for vals in g.values() for why,n in vals),key=lambda v:(len(v),v))
             for a,group,g in data if group!='unnamed'}
    output('graph.csv',['2024 RVA','Proposed name','2020 DLL RVA','Map RVA','Object','Similarity',
           'Margin','Shared functions','Call context matches','Round','Initial alternative in 2024','Initial alternative in 2020'],
           ((hex(a),cpp.get(n,n),hex(b),hex(r),obj,score,margin,count,context,k,
             hex(alt) if alt else '',hex(back) if back else '')
            for a,n,b,r,obj,score,margin,count,context,k,alt,back in db.execute("""
            SELECT f.rva,f.symbol,f.old,f.map_rva,f.object,f.score,f.margin,f.neighbors,f.context,
                   f.round,m.alternate_new,m.alternate_old FROM g.additions f
            JOIN g.matches m USING(old) ORDER BY f.margin,f.rva""")))
    output('neighbors.csv',['2024 RVA','Name','Direction','2024 neighbor','Neighbor name',
           '2020 neighbor','Adjacent call in 2024','Weight'],
           ((hex(a),friendly(a),op,hex(b),friendly(b),hex(old),hex(adj) if adj else '',w)
            for a,op,b,old,adj,w in db.execute("""SELECT rva,direction,current_neighbor,
            neighbor,current_adjacent,weight FROM g.evidence ORDER BY rva,direction,weight DESC""")))
    if objects:
        output('object-graph.csv',['2024 RVA','Proposed name','Object file','Evidence','Similarity',
                'Margin','Shared functions','Call context matches','Matching instructions'],
                ((hex(a),cpp.get(n,n),obj,how,s,m,k,c,bool(same)) for
                 a,n,obj,how,s,m,k,c,same in db.execute("""SELECT rva,symbol,object,method,score,margin,
                 neighbors,context,same_instructions FROM z.additions ORDER BY rva""")))
        output('object-neighbors.csv',['2024 RVA','Name','Direction','2024 neighbor','Example name',
                'Adjacent call','Weight'],((hex(a),friendly(a),op,hex(b),friendly(b),hex(adj) if adj else '',w)
                for a,op,b,adj,w in db.execute("""SELECT rva,direction,neighbor,adjacent,weight
                 FROM z.evidence JOIN z.additions USING(symbol) ORDER BY rva,weight DESC""")))
    study = regions.Study()
    scope = scope_estimates(study)
    raw = wingraph.Graph(cross.Binary('new',[a for a,_,_ in data]))
    hints = dict(db.execute("SELECT rva,object FROM r.object_only"))
    old = dict(db.execute("SELECT current,old FROM g.clean_nodes"))
    rejected = dict(db.execute("SELECT rva,decision FROM g.candidates WHERE decision!='proposed'"))
    pending = {}
    for a,n,obj in db.execute("""SELECT rva,symbol,object FROM r.candidates WHERE decision='review'
                                 UNION SELECT rva,symbol,object FROM g.candidates
                                 WHERE decision IN ('uncertain old name','layout differs')"""):
        pending.setdefault(a,set()).add((n,obj))
    if objects:
        for a,n,obj in db.execute("""SELECT rva,symbol,object FROM z.candidates
               WHERE decision IN ('weak support','size mismatch')"""):
            pending.setdefault(a,set()).add((n,obj))
    demangled = we.ws.demangle({n for items in pending.values() for n,o in items})
    queue = []
    for a,group,_ in data:
        if group!='unnamed':
            continue
        review = pending.get(a,set())
        n,o = next(iter(review)) if len(review)==1 else ('','')
        if a in scope:
            n,o = '',''
        outgoing = {t for site,op,t in raw.events.get(a,())}
        incoming = {t for t in raw.neighbors[a] if (t,a) in raw.sites}
        queue.append((hex(a),scope.get(a,''),hints.get(a,o),demangled.get(n,n),
                     hex(old[a]) if a in old else '',rejected.get(a,''),len(incoming),len(outgoing),
                     len(raw.neighbors[a]&names.keys())))
    queue.sort(key=lambda row:(bool(row[1]),not row[3],not row[2],-row[-1],int(row[0],16)))
    output('review.csv',['Unnamed RVA','Likely excluded area','Object hint','Unconfirmed candidate',
           '2020 graph counterpart','Reason withheld','Callers','Callees','Named neighbors'],queue)
    output('scope.csv',['2024 RVA','Status','Likely excluded area'],
           ((hex(a),'named' if a in names else 'unnamed',scope.get(a,'')) for a,_,_ in data))
    print('Estimated area, named',Counter(scope.get(a,'uncertain or in scope') for a in names))
    print('Estimated area, unnamed',Counter(row[1] or 'uncertain or in scope' for row in queue))


def report(db,folder,regional=False,graph=False,objects=False):
    graph = graph or objects
    regional = regional or graph
    data = list(rows(db,regional,graph,objects))
    counts = Counter(group for a,group,groups in data)
    known = len(data)-counts['unnamed']
    print(f'{known:,} named of {len(data):,} candidate 2024 addresses ({known/len(data):.1%})')
    print(dict(counts))
    if not folder:
        return
    folder.mkdir(parents=True,exist_ok=True)
    names = {n for _,_,groups in data for items in groups.values() for why,n in items}
    cpp = we.ws.demangle(names)
    with (folder/'addresses.csv').open('w',encoding='utf-8-sig',newline='') as out, \
            (folder/'names.csv').open('w',encoding='utf-8-sig',newline='') as full:
        summary = csv.writer(out)
        details = csv.writer(full)
        summary.writerow(['2024 RVA','First named by','Evidence','Example name','Distinct names'])
        details.writerow(['2024 RVA','Pass','Evidence','Name','Symbol or type and method'])
        for a,group,groups in data:
            symbols = set()
            for layer,items in groups.items():
                for why,n in sorted(items):
                    details.writerow([hex(a),layer,why,cpp.get(n,n),n])
                    symbols.add(n)
            methods = sorted({why for why,n in groups.get(group,())})
            display = min((cpp.get(n,n) for why,n in groups.get(group,())),key=lambda s:(len(s),s),default='')
            summary.writerow([hex(a),group,', '.join(methods),display,len(symbols)])
    remaining = {a for a,g,_ in data if g=='unnamed'}
    if graph:
        graph_files(db,data,cpp,folder,objects)
    if regional:
        with (folder/'interior.csv').open('w',encoding='utf-8-sig',newline='') as out:
            writer = csv.writer(out)
            writer.writerow(['Excluded RVA','Unwind start','Unwind end','Previous estimate'])
            for a,l,h,n in db.execute("""SELECT i.rva,i.start,i.end,p.symbol FROM r.interior i
                        LEFT JOIN p.proposals p ON i.rva=p.rva ORDER BY i.rva"""):
                writer.writerow([hex(a),hex(l),hex(h),n or ''])
        extra = list(db.execute("""SELECT a.rva,a.symbol,a.object,a.map_count,a.dll_count,
                    a.left_rva,a.right_rva,a.same_before,a.same_after,a.reference_agrees,
                    a.other_prediction FROM r.additions a ORDER BY a.rva"""))
        with (folder/'regional.csv').open('w',encoding='utf-8-sig',newline='') as out:
            writer = csv.writer(out)
            writer.writerow(['2024 RVA','Proposed name','Object','2020 map count','2024 count',
                             'Left anchor','Right anchor','Matching sizes before','Matching sizes after',
                             'Reference confirms','DLL comparison agrees'])
            for a,n,obj,m,k,l,h,b,f,ref,other in extra:
                writer.writerow([hex(a),cpp.get(n,n),obj,m,k,hex(l),hex(h),b,f,
                                 'yes' if ref else '', 'yes' if other==a else ''])
        with (folder/'objects.csv').open('w',encoding='utf-8-sig',newline='') as out:
            writer = csv.writer(out)
            writer.writerow(['Unnamed 2024 RVA','Likely object','Outer left anchor','Outer right anchor'])
            for a,o,l,h in db.execute('SELECT rva,object,left_rva,right_rva FROM r.object_only ORDER BY rva'):
                if not graph or a in remaining:
                    writer.writerow([hex(a),o,hex(l),hex(h)])
    with (folder/'branches.csv').open('w',encoding='utf-8-sig',newline='') as out:
        writer = csv.writer(out)
        writer.writerow(['2020 site','2020 destination','2024 site','2024 destination','kind','2024 candidate'])
        for a,b,off,op,t,u,n in db.execute("""SELECT b.old,b.current,b.offset,b.kind,b.old_target,
                 b.current_target,a.symbol FROM branches b JOIN additions a ON a.current=b.current_target
                 JOIN supported s ON s.current=b.current WHERE NOT b.conflict AND a.method!='body'
                 ORDER BY b.current_target,b.current,b.offset,a.symbol"""):
            writer.writerow([hex(a+off),hex(t),hex(b+off),hex(u),op,cpp.get(n,n)])


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--export',type=Path,metavar='FOLDER')
    parser.add_argument('--regions',action='store_true',help='include regional estimates and object report')
    parser.add_argument('--graph',action='store_true',help='include regions and call-graph estimates')
    parser.add_argument('--objects',action='store_true',help='include regions and both call-graph passes')
    args = parser.parse_args()
    with sqlite3.connect(cross.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
        report(db,args.export,args.regions,args.graph,args.objects)
