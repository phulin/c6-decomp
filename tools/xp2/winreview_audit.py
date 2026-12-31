"""Check manually reviewed XP2 labels against the old map and built sources.

The same qualified name can have multiple overloads. Name lookup here
identifies source candidates. Only the replay tests establish byte equality.
"""
from collections import Counter, defaultdict
from pathlib import Path
import re
import sqlite3

import cmp
import winreviewed
from winreview import read, save, load_objects


def path_key(label):
    label = label.split(' (')[0].split('(')[0].split(' and ')[0]
    if not re.fullmatch(r'\w+(?:::\w+)+',label):
        return None
    return '?'+'@'.join(reversed(label.split('::')))+'@'


def by_method(symbols):
    methods=defaultdict(set)
    for n in symbols:
        if not n.startswith('?') or n.startswith('??'):
            continue
        methods[n.split('@',1)[0]].add(n)
    return methods


def find(index, label):
    key=path_key(label)
    if not key:
        return []
    return sorted(n for n in index.get(key.split('@',1)[0],()) if n.startswith(key))


def validate_reviewed_pairs(rows, mapping, aliases, current, old, checked, original=None):
    """Validate every reviewed name, preserving aliases at folded RVAs."""
    original = original or {}
    original_index = by_method(original)
    seen=set()
    raw_by_address=defaultdict(set)
    for raw, addresses in aliases.items():
        for address in addresses:
            raw_by_address[address].add(raw)
    for raw, addresses in original.items():
        for address in addresses:
            raw_by_address[hex(address)].add(raw)
    audited=[]
    for address,label,path,proof in rows:
        a=int(address,16)
        pair=(a,label)
        if pair in seen:
            raise ValueError(f'duplicate reviewed pair {address} {label}')
        seen.add(pair)
        if address not in mapping or not label or not proof or not path or not (Path('src')/path).is_file():
            raise ValueError(f'incomplete reviewed evidence at {address}: {label}')
        candidates=set(find(current,label))|set(find(old,label))|set(find(original_index,label))
        if path_key(label):
            witnesses=sorted(n for n in candidates if address in aliases.get(n,()))
            validation='symbol alias'
            original_witnesses=sorted(n for n in find(original_index,label)
                                      if a in original.get(n,()))
            if not witnesses and original_witnesses:
                witnesses=original_witnesses
                validation='original symbol'
            if not witnesses and label.endswith(' (shared handler)'):
                owner=label.split(' (',1)[0].rsplit('::',1)[0]
                owner_key='@'.join(reversed(owner.split('::')))+'@@'
                witnesses=sorted(n for n in raw_by_address.get(address,()) if owner_key in n)
                if witnesses:
                    validation='shared handler alias'
            if not witnesses and 'folded alias' in proof.lower():
                leaf=label.split(' (',1)[0].rsplit('::',1)[-1].split('(',1)[0]
                witnesses=sorted(n for n in raw_by_address.get(address,()) if leaf in n)
                if witnesses:
                    validation='reviewed folded alias'
            if not witnesses and not (a in checked and checked[a] in candidates):
                raise ValueError(f'reviewed label has no exported alias at {address}: {label}')
        else:
            witnesses=sorted(raw_by_address.get(address,()))
            if not witnesses and a not in checked:
                raise ValueError(f'descriptive review has no exported target label at {address}: {label}')
            validation='descriptive label'
        audited.append((address,label,path,proof,' | '.join(witnesses),validation))
    return audited


def audit(out):
    compiled=load_objects()[0]
    current=by_method(compiled)
    _,_,groups=cmp.loadmap()
    old=by_method(n for entries in groups.values() for n,o in entries)
    manual_rows=list(read(out,'reviewed.csv'))
    manual={}
    seen_pairs=set()
    for a,n,p,w in manual_rows:
        pair=(a,n)
        if pair in seen_pairs:
            raise ValueError(f'duplicate reviewed pair {a} {n}')
        seen_pairs.add(pair)
        # Keep one representative for address-level checks below. Every
        # distinct folded alias is validated and exported separately later.
        manual.setdefault(a,(n,'src/'+p,w))
    helpers={a:(n,'',w) for a,n,w in read(Path('.'),'windows-helpers.tsv')}
    if manual.keys() & helpers.keys():
        raise ValueError('reviewed entries overlap helper entries')
    mapping={a:(n,how,area,int(size)) for a,n,how,area,size in read(out,'mapping.csv')}
    work={**helpers,**manual}
    for a,n,how,proof,unit,raw in read(out,'evidence.csv'):
        if how in ('reviewed archive field','reviewed helper','serializer table'):
            work.setdefault(a,(n,unit,proof))
    aliases=defaultdict(set)
    for folder,file in [(out,'evidence.csv'),(Path('matches/updated-report'),'names.csv')]:
        for a,*_,raw in read(folder,file):
            if a in mapping:
                aliases[raw].add(a)
    # Coverage records the actual linked COFF symbol even when no naming pass
    # proposed it. Include that label as independent evidence for reviewed
    # source names at different-code or otherwise unmatched addresses.
    for a,status,name,how,size,obj,raw,*_ in read(out,'coverage.csv'):
        if a in mapping and obj and raw:
            aliases[raw].add(a)
    with sqlite3.connect('matches/windows-symbols.sqlite') as db:
        original=defaultdict(set)
        for raw,rva in db.execute('SELECT s.decorated,l.rva FROM locations l '
                                  'JOIN symbols s ON s.id=l.symbol'):
            original[raw].add(rva)
    # Private callbacks in the old linker map use compiler-generated
    # identifiers. Check the map entry, the object and the two reader pairs.
    callbacks={'0x9a84e0':0x92aff0,'0x9a8560':0x92b070,
               '0x9a86b0':0x92b1c0,'0x9a86c0':0x92b1d0,
               '0x9a89d0':0x92b4e0,'0x9a8a60':0x92b570}
    callback_symbols={}
    for a,m in callbacks.items():
        sym,=[n for n,o in groups[m] if o.endswith('Data_Variant_JSONSerialization.obj')]
        assert '<lambda_' in sym
        callback_symbols[a]=sym
    for forward,body in [('0x9a86b0','0x9a89d0'),('0x9a86c0','0x9a8a60')]:
        assert callback_symbols[forward].split('<lambda_')[-1].split('>')[0] in callback_symbols[body]
    checked = {}
    winreviewed.check(checked)
    pair_audit=validate_reviewed_pairs(manual_rows,mapping,aliases,current,old,checked,original)
    save(out,'reviewed-pairs.csv',['2024 RVA','Reviewed name','Source unit','Evidence',
                                  'Exported label or alias','Validation'],pair_audit)
    # Keep all reviewed container routines in the audit after the automatic
    # passes have learned their names. A lambda name is local to the build.
    for a, (_, key) in winreviewed.METHODS.items():
        if hex(a) not in work:
            name = 'Data::ToJSON(TypedVariantVector)' if a == 0x9a9480 else 'Data::VariantJSON::' + key.strip('?@')
            work[hex(a)] = (name, '', 'Verified against XP2 and the registered serializer table.')
    positions={n:k for k,items in groups.items() for n,o in items}
    exclusions=set(Path("windows-exclusions.tsv").read_text().splitlines())
    missing=[]
    data=[]
    for a,(n,unit,proof) in sorted(work.items(),key=lambda item:int(item[0],16)):
        first,how,area,length=mapping[a]
        assert first and not area and proof
        cpp=find(current,n)
        historical=find(old,n)
        address=int(a,16)
        if address in checked:
            symbol=checked[address]
            assert symbol in compiled
            cpp=[symbol]
            unit=winreviewed.source_path(winreviewed.METHODS[address][0])
            proof='All bytes match the 2024 DLL. '+proof
        if a in callback_symbols:
            historical=[callback_symbols[a]]
        if a=='0x9a9480':
            historical=[n for n in historical if '@AEBVTypedVariantVector@' in n]
        if address in (0x7b030,0xcaf90):
            assert all('UI\t'+symbol in exclusions for symbol in historical)
            proof='Excluded UI function. '+proof
        if not cpp and historical:
            missing.append((a,n,unit,' | '.join(hex(positions[s]) for s in historical),
                            ' | '.join(historical),proof))
        other={b for raw in cpp+historical for b in aliases[raw] if b!=a}
        if not path_key(n):
            kind='descriptive or template'
        elif cpp and historical:
            kind='C++ and map'
        elif cpp:
            kind='C++ symbol only'
        elif historical:
            kind='map symbol only'
        else:
            kind='no separate symbol found'
        data.append((a,n,unit,kind,' | '.join(cpp),' | '.join(historical),
                     ' | '.join(sorted(other)),first,how,proof))
    save(out,'source-audit.csv',['2024 RVA','Reviewed name','Related file or object','Qualified name search',
                               'C++ symbol candidates','2020 map candidates','Other addresses with candidate names',
                               'Display name','Display name evidence','Review notes'],data)
    save(out,'historical-only.csv',['2024 RVA','Reviewed name','Related file or object',
                                  '2020 map RVA','2020 map symbol','Review notes'],missing)
    print('Qualified names',Counter(row[3] for row in data))
    print('Other addresses with related names',sum(bool(row[6]) for row in data))


if __name__=='__main__':
    audit(Path('matches/current-report'))
