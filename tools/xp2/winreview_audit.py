"""Check manually reviewed XP2 labels against the old map and built sources.

The same qualified name can have multiple overloads. Name lookup here
identifies source candidates. Only the replay tests establish byte equality.
"""
from collections import Counter, defaultdict
from pathlib import Path
import re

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


def audit(out):
    compiled=load_objects()[0]
    current=by_method(compiled)
    _,_,groups=cmp.loadmap()
    old=by_method(n for entries in groups.values() for n,o in entries)
    manual={a:(n,'src/'+p,w) for a,n,p,w in read(out,'reviewed.csv')}
    helpers={a:(n,'',w) for a,n,w in read(Path('.'),'windows-helpers.tsv')}
    assert len(manual)==len(list(read(out,'reviewed.csv')))
    assert not manual.keys() & helpers.keys()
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
