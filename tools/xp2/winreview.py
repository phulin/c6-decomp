"""Review gaps in the Windows XP2 mapping using compiled C++ and the loaded image."""
import argparse
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
import hashlib
from pathlib import Path
import pickle
import re
import sqlite3
import struct

import cmp
import winevidence as we
import wincross as cross
import winstartup
import winname_report
import winnames as wn
import winreplay

REVIEW_CACHE_VERSION = 3


def type_ids(img):
    ids={}
    for file in sorted(Path('src/Civ6/Src/GameCore').rglob('GameEffects_Objects_*.cpp')):
        for m in re.finditer(r'\b(\w+)_TypeId\s*=\s*\{([^;]+);',file.read_text()):
            fields=[int(x,0) for x in re.findall(r'0x[0-9a-fA-F]+|\b\d+\b',m[2])]
            if len(fields)==11:
                ids[struct.pack('<IHH8B',*fields)]=m[1]
    for a in range(0x9576a0,0x9577d0,16):
        if img[a:a+3]!=bytes.fromhex('0f 10 05'):continue
        if img[a+7:a+14]!=bytes.fromhex('48 8b c2 0f 11 02 c3'):
            continue
        target=wn.relative(img,a+3)
        if img[target:target+16] in ids:
            yield a,target,ids[img[target:target+16]]

def record_review_correction(r,a,label,proof,changes):
    status=r.original[a][0]
    # A review can prove an unnamed in-scope RVA just as directly as it can
    # correct an estimate. Keep named/direct results immutable; the caller
    # must still pass its independent reference or type check.
    allowed=(status=='estimate' or (status=='unnamed' and a in r.unknown))
    if not allowed or a in r.revised:
        raise ValueError(('only uncorrected estimates may change',a))
    r.revised[a]=label
    changes.append((hex(a),r.original[a][2],label,proof))


def check_estimates(r):
    """Use unique type constants and independently checked callback owners."""
    changes=[]
    def revise(a,label,proof):
        record_review_correction(r,a,label,proof,changes)

    ids=list(type_ids(r.img))
    if len(ids)!=19 or len({name for a,t,name in ids})!=len(ids):
        raise ValueError('expected 19 unique modifier object IDs')
    for a,addr,name in ids:
        if a in r.unknown:
            continue
        n='GameEffects::Objects::'+name+'::GetTypeId'
        if n not in r.original[a][2]:
            revise(a,n,f'16 bytes at {addr:#x} equal {name}_TypeId in GameEffects_Objects_{name}.cpp')
    for a,n,check,why in [
        (0x33460,'GameCore::Map::Territory::Container::GetAtPlot and EditAtPlot',
         bytes.fromhex('0f af 4a 04') in r.code[0x33460][:18],
         'Computes width times y plus x, then looks up the territory. The First iterator is at 0x334c0.'),
        (0x526d0,'GameCore::Map::Instance::GetAreas and EditAreas',
         all(r.ptr[p]==0x526d0 for p in (0x9c06e8,0x9c06f0,0xa45cb8,0xa45cc0)),
         'In both map tables these slots follow GetCities and EditCities at 0x526e0. The compiled area accessors use the offset 0x60.'),
        (0x7f2f0,'GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate',
         r.code[0x7f2f0].startswith(bytes.fromhex('8b 51 0c 8b 49 08 e9')),
         'Loads stream ID and event type and jumps to Process. The publisher is at 0x7f300.'),
        (0x911a0,'GameCore::Cache::GameEras::EventStream::Manager::OnGameEraChanged (shared)',
         any(t==0xb8aa80 for _,_,t in r.events[0x911a0]),
         'Adds the game data and sends a cache update. The consumer at 0x911f0 calls Process.'),
        (0x9607d0,'GameEffects::Requirements::PlotWonderEra::OnBuildingConstructed (shared)',
         [t for _,_,t in r.events[0x9607d0]]==[0x7d04a0,0xa9a488,0x95c140],
         'Wonder requirements subscribe to this callback. It checks the building, queries the city and invalidates the requirement. The modifier attachment code is at 0x960870.'),
        (0x961c30,'GameEffects::Requirements::PlayerCoastalCities::OnCityConquered (shared)',
         [t for _,_,t in r.events[0x961c30]]==[0xa9a4f8,0xa9a4f8,0x9755e0],
         'The registered requirements check player interfaces and update state. TeamCapturedCities adds a collection item at 0x961d10.')]:
        if not check:
            raise ValueError(('unexpected method',hex(a)))
        revise(a,n,why)
    # The earlier order estimates interchanged adjacent archive fields.
    # The constructor installs separate tables for promises and visibility.
    for slot, target, jump, kind in [
            (0x9e8200, 0x2bae80, 0x290420, 'PromiseData'),
            (0x9e7a20, 0x2bb540, 0x28fa90, 'DiplomaticVisibilitySources')]:
        if (r.ptr[slot]!=target or r.code[target][-5]!=0xe9 or
                wn.relative(r.img,target+11)!=jump):
            raise ValueError(('diplomacy field',hex(slot)))
        n, = (symbol for table,i,symbol in r.shared_tables_by_site[slot]
              if kind in symbol and 'VDiplomacy@Player@GameCore' in symbol
              and (8*i,symbol) in r.tables[table] and 0x2952d0 in r.incoming[slot-8*i])
        if n not in r.prior[target]:
            revise(target,n,f'Player diplomacy table at slot {slot:#x}, jump to {jump:#x}')
    # ExtendArguments calls this accessor on its local TypeInfo, then
    # iterates the vector and calls TypeInfoArgument::HasDefaultValue.
    if r.code[0x950890]!=bytes.fromhex('48 8d 81 c0 00 00 00 c3') or not all(
            any(op=='call' and t==b for _,op,t in r.events[0x625710])
            for b in (0x950890,0x95b280)):
        raise ValueError('unexpected argument list accessor')
    n, = (n for n in r.funcs if n.startswith('?GetArguments@TypeInfo@GameEffects@@'))
    if n not in r.prior[0x950890]:
        revise(0x950890,n,'ExtendArguments reads the vector following six strings in TypeInfo.')
    return changes

def read(folder, file):
    with (folder/file).open(encoding='utf-8-sig',newline='') as f:
        rows=csv.reader(f,delimiter="\t" if file.endswith(".tsv") else ",")
        next(rows)
        yield from rows


def save(folder,file,header,rows):
    with (folder/file).open('w',encoding='utf-8-sig',newline='') as f:
        w=csv.writer(f)
        w.writerow(header)
        w.writerows(rows)


# These calls are transitive users of the same number formatting code.
JSON_NUMBERS = {
    0x616340: ('u32toa', (0x6156d0,0x616210)),
    0x616570: ('u64toa', (0x615640,0x616190)),
    0x616290: ('dtoa', (0x615500,)),
    0x614ba0: ('Grisu2', (0x616290,)),
    0x614830: ('DigitGen', (0x614ba0,)),
    0x6147c0: ('CountDecimalDigit32', (0x614830,)),
    0x614e30: ('Prettify', (0x616290,)),
    0x6155b0: ('WriteExponent', (0x614e30,)),
}
SHARED_JSON=set(JSON_NUMBERS) | {0x6143a0,0x614440,0x6144f0,0x614520,0x614b30,0x614db0,0x6153e0,
             0x615500,0x615640,0x6156d0,0x615e70,0x616040,0x616190,0x616210,
             0x616a90,0x616aa0}
# Context::Achievements, VictoryManager and the modifier serializer all
# call the same integer sort. Its driver happens to lie in the AI range.
SHARED_SORT = {0x449a40, 0x16d0c0, 0x252d50, 0x252e00}
# Entries are fixed across builds. Losing a match must not make the
# corresponding address disappear from the next comparison.
SHARED_REFERENCES = {
    int(rva, 16):(kind, int(site, 16), obj, prefix)
    for rva,kind,site,obj,prefix in read(Path.cwd(), 'windows-shared.tsv')
}
SHARED = SHARED_JSON | SHARED_SORT | set(SHARED_REFERENCES) | {0x60d810}


def exclusions(a):
    # Reviewed object runs in the current XP2 image. Keep mixed boundary
    # objects outside these intervals. Never infer a symbol from a range.
    # Cleanup and startup entries for IAiCityBuild, IAiDiplomacy and
    # IAiGrandStrategic. The objects themselves are in the Lua cache.
    if a in (0x41c0,0x41d0,0x41e0,0x9b5630,0x9b5650,0x9b5670):
        return 'AI'
    if a in (0xc5e10,0x3cd2f0,0x3cd430):
        return 'UI'
    if a in (0x6a3f0,0x751950,0x751960,0x1a6250,0x1a63f0,0x3170,0x3190,0x37b0,0x9b44e0,0x6c53dc,0xb11d0):
        return 'AI'
    if a in (0x45b00,0x45d50,0x5bf010,0x3fc0,0x9b5060,0x165aa0,0x1699b0,0x169b60,0x22a6d0,0x590520,0x5906c0) or 0x5a2d20<=a<0x5a2ee0:
        return 'World Builder'
    if a in SHARED:
        return ''
    if 0x3d4260<=a<0x57dee0:
        return 'AI'
    # Shared JSON routines in this block have non-editor callers as well.
    if 0x6064d0<=a<0x61eea0:
        return 'World Builder'
    return ''


def split_entries(binary,pointers):
    """Check all runtime records including chained unwind regions."""
    data=binary.image
    rows=list(struct.iter_unpack('<III',data[slice(*binary.sections[b'.pdata'])]))
    ranges={a:(b,u) for a,b,u in rows}
    protected=set(pointers.values())|{t for _,_,k,t in binary.refs.values() if k!='rip'}
    extra={a for a in set(pointers.values()) if binary.sections[b'.text'][0]<=a<binary.sections[b'.text'][1]}
    inside={}
    for a in binary.starts:
        if a in protected:
            continue
        j=bisect_right(rows,(a,len(data)))-1
        if j<0:
            continue
        x,y,u=rows[j]
        if a>=y or (a==x and not data[u]&32):
            continue
        # UNW_FLAG_CHAININFO. Unwind codes occupy two bytes per slot
        # and the chained RUNTIME_FUNCTION is aligned to four bytes.
        root=x
        seen=set()
        while data[u]&32:
            if root in seen:
                raise ValueError('cyclic chained unwind data')
            seen.add(root)
            pos=u+4+2*((data[u+2]+1)&~1)
            root,end,u=struct.unpack_from('<III',data,pos)
            if ranges.get(root)!=(end,u):
                raise ValueError('unrecognized chain parent')
        inside[a]=(root,x,y)
    extra.update(a for a,b,u in rows if not data[u]&32)
    for a in binary.imports:
        if a >= binary.sections[b'.text'][1]:
            continue
        # An inline tail call can encode jmp [rip+disp32] as 48 FF 25 ...
        # LLVM sees one seven-byte instruction. FF is not a second entry.
        if (data[a-1:a+2] == b'\x48\xff\x25' and
                binary.refs.get(a-1, ())[:3] == (a+2, a+6, 'rip') and a not in protected):
            continue
        extra.add(a)
    for _,_,k,a in binary.refs.values():
        if a%16 or not binary.sections[b'.text'][0]<=a<binary.sections[b'.text'][1]:
            continue
        j=bisect_right(rows,(a,len(data)))-1
        if j>=0 and rows[j][1]<=a and data[a-1] in (0xc3,0xcc):
            extra.add(a)
    # The first byte 0xcc of the SetExcludedItem argument 0x8bbf84cc
    # was interpreted as padding. It lies inside mov r8d, imm32.
    if (0x2aacf0 not in protected and 0x2aacf0 in binary.starts and
            data[0x2aaced:0x2aacf3]==bytes.fromhex('41 b8 cc 84 bf 8b')):
        inside[0x2aacf0]=(0x2aace0,0x2aace0,0x2aacff)
    return inside,extra-set(binary.starts)


def load_objects_with_owners():
    paths=we.objects()
    digest=we.digest(paths)
    # Changes to COFF decoding invalidate cached literals and function records.
    cache_key=(digest,we.digest([Path(cmp.__file__),Path(we.cmp2.__file__)]))
    cache=Path('matches/review-cache.pkl')
    if cache.exists():
        with cache.open('rb') as f:
            record=pickle.load(f)
        if (isinstance(record, tuple) and len(record)==7 and
                record[0]==REVIEW_CACHE_VERSION):
            _,h,funcs,literals,tables,copies,table_owners=record
        else:
            h=funcs=literals=tables=copies=table_owners=None
        if h==cache_key:
            return funcs,literals,tables,copies,table_owners
    copies=defaultdict(set)
    funcs,literals=we.definitions(paths,copies)
    table_owners=defaultdict(set)
    tables=wn.load_tables(paths,table_owners)
    if digest!=we.digest(paths):
        raise ValueError('object files changed during analysis')
    with cache.open('wb') as f:
        pickle.dump((REVIEW_CACHE_VERSION,cache_key,dict(funcs),literals,tables,
                     dict(copies),dict(table_owners)),f)
    return funcs,literals,tables,dict(copies),dict(table_owners)


def load_objects():
    funcs,literals,tables,_,_=load_objects_with_owners()
    return funcs,literals,tables


def load_object_copies():
    """Return the cached owners of duplicate complete function bodies."""
    return load_objects_with_owners()[3]


def key(code):
    return len(code),code[:2]


class Review:
    def __init__(self,folder):
        self.folder=folder
        self.original={int(a,16):(how,why,n) for a,how,why,n,_ in read(folder,'addresses.csv')}
        self.scope={int(a,16):area for a,_,area in read(folder,'scope.csv') if area}
        self.prior=defaultdict(set)
        for a,how,why,cpp,n in read(folder,'names.csv'):
            self.prior[int(a,16)].add(n)
        with sqlite3.connect(cross.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
            from_db = list(winname_report.rows(db,objects=True))
            if self.original.keys()!={a for a,_,_ in from_db} or any(
                    self.original[a][0]!=method or self.prior.get(a,set())!=
                    {n for values in groups.values() for why,n in values}
                    for a,method,groups in from_db):
                raise ValueError('refresh the input report with winname_report.py --objects')
            self.instances={a for a, in db.execute('SELECT instance FROM e.registrations')}
            self.meta=dict(db.execute('SELECT * FROM e.metadata'))
        binary=cross.Binary('new',sorted(self.original))
        self.check_inputs()
        self.img=data=binary.image
        p,q=binary.sections[b'.reloc']
        self.ptr={k:wn.U64.unpack_from(data,k)[0]-cross.BASE
                  for k in winstartup.base_relocations(data,p,q-p)}
        self.interior,self.extra=split_entries(binary,self.ptr)
        self.starts=sorted((self.original.keys()|self.extra)-self.interior.keys())
        self.end=dict(zip(self.starts,self.starts[1:]+[binary.sections[b'.text'][1]]))
        self.unresolved={a for a in self.starts if not self.prior.get(a)}
        self.scope.update({a:exclusions(a) for a in self.starts if exclusions(a)})
        for a in SHARED:
            self.scope.pop(a,None)
        self.unknown=self.unresolved-self.scope.keys()
        self.fixed,_,self.tls,_,_=we.ws.pe_symbols(binary.path,data)
        self.imports=binary.imports
        self.fields=defaultdict(list)
        self.events=defaultdict(list)
        self.incoming=defaultdict(set)
        for s in binary.by_addr:
            off,end,op,t=binary.refs[s]
            if self.starts[0]<=s<self.end[self.starts[-1]]:
                a=self.starts[bisect_right(self.starts,s)-1]
                if not a<=t<self.end[a]:
                    self.fields[a].append(off-a)
                    self.events[a].append((s,op,t))
                    self.incoming[t].add(a)
        self.code={a:data[a:b].rstrip(b'\xcc') for a,b in self.end.items()}
        self.funcs,self.lit,self.tables=load_objects()
        self.excluded=wn.exclusions()
        self.omit={r.split('\t')[1] for r in Path('windows-exclusions.tsv').read_text().splitlines()[1:]}
        self.evidence=defaultdict(list)
        self.sources=defaultdict(set)
        self.known=defaultdict(set)
        for a,names in self.prior.items():
            if a in self.end:
                for n in names:
                    self.known[n].add(a)
        for n,(a,why) in self.fixed.items():
            self.known[n].add(a)
        self.observed=defaultdict(set)
        self.fits=defaultdict(set)
        self.defs={}
        self.named={}
        self.links=defaultdict(set)
        self.provenance={}
        self.checks=Counter()
        self.by_member=defaultdict(set)
        for n,slots in self.tables.items():
            if n.startswith('??_7?$FAutoVariable@'):
                for row in slots:
                    self.by_member[row].add(n)

    def check_inputs(self):
        if (we.digest(we.objects())!=self.meta['objects'] or
            hashlib.sha256(Path(cmp.DLL['new']).read_bytes()).hexdigest()!=self.meta['sha256']):
            raise ValueError('refresh the Windows evidence for the changed objects or DLL')

    def allowed(self,n,owner=''):
        return (n not in self.omit and not any(t in n for t in
            ('WorldBuilder','@AI@','@UI@','ForUI@','PlayerAi@','IAi@'))
            and 'WorldBuilder' not in owner and '_Ai_' not in owner
            and owner.replace('.cpp.obj','.obj') not in self.excluded)

    def add(self,a,n,reason,witness,source=''):
        if a not in self.unknown or not self.allowed(n) or not n:
            return
        if self.known.get(n,{a})!={a}:
            return
        row=(reason,n,str(witness),source)
        if row not in self.evidence[a]:
            self.evidence[a].append(row)
        if a not in self.named:
            self.named[a]=row

    def candidates(self):
        # Compile-time relocations can start within the first three bytes.
        # Compare the complete body, pending a separate check of each field.
        by_size=defaultdict(list)
        for a,c in self.code.items():
            if len(c)>=4:
                by_size[key(c)].append(a)
        patterns={}
        self.common=set()
        for n,defs in self.funcs.items():
            for (c,rs),o in defs.items():
                if len(c)<4 or not self.allowed(n,o):
                    continue
                pattern=cmp.mask(c,rs)
                if any(off<2 or k not in (3,4,5,6,7,8,9,11) for off,k,*_ in rs):
                    continue
                idx=(n,o,len(c))
                prefix=c[:min((r[0] for r in rs),default=len(c))]
                sig=pattern,tuple((r[0],r[1]) for r in rs)
                if sig not in patterns:
                    patterns[sig]=tuple(a for a in by_size.get(key(c),())
                        if self.img.startswith(prefix,a) and cmp.mask(self.code[a],rs)==pattern)
                places=patterns[sig]
                if len(places)>80:
                    self.common.add(idx)
                    places=self.known.get(n,set()).intersection(places)
                for a in places:
                    pairs={}
                    for r in rs:
                        op=we.ws.decode(self.img,a,c,r,self.tls)
                        t=op.name
                        addr=op.address
                        if op.local is not None:
                            if op.local!=addr:
                                break
                            continue
                        if addr<0 or pairs.setdefault(t,addr)!=addr:
                            break
                        if t in self.fixed and self.fixed[t][0]!=addr:
                            break
                        if t.startswith('??_R0?AV<lambda_'):
                            continue
                        value=we.ws.literal(t,self.lit[o])
                        if value and we.ws.literal_status(self.img,addr,t,value)=='different literal':
                            break
                    else:
                        if winreplay.bind(c,rs,a,self.tls,pairs)!=self.code[a]:
                            continue
                        self.fits[a].add(idx)
                        self.observed[idx].add(a)
                        self.defs[idx,a]=(c,rs,pairs)

    def learn(self,idx,a):
        n,o,size=idx
        c,rs,pairs=self.defs[idx,a]
        for t,b in pairs.items():
            if not t.startswith(('$','??_C','__real@','__xmm@')):
                self.links[t].add(b)
                self.provenance[t,b]=a

    def bodies(self):
        for a,items in self.fits.items():
            for idx in items:
                n,o,size=idx
                c,rs,pairs=self.defs[idx,a]
                if self.known.get(n)=={a} and len(c)-4*len(rs)>=12:
                    self.learn(idx,a)
                elif (idx not in self.common and len(items)==1 and len(self.observed[idx])==1 and
                      size-4*len(rs)>=32 and self.known.get(n,{a})=={a}
                      and not any(t in self.known and b not in self.known[t] for t,b in pairs.items())):
                    self.learn(idx,a)
        for _ in range(3):
            new=[]
            for a in sorted(self.unknown-self.named.keys()):
                choices=[]
                for idx in sorted(self.fits.get(a,())):
                    n,o,size=idx
                    c,rs,pairs=self.defs[idx,a]
                    if any(t in self.known and b not in self.known[t] for t,b in pairs.items()):
                        continue
                    if any(t in self.links and b not in self.links[t] for t,b in pairs.items()):
                        continue
                    if idx in self.common or self.known.get(n,{a})!={a}:
                        continue
                    agree={t for t,b in pairs.items() if self.known.get(t)=={b} or self.links.get(t)=={b}}
                    direct=self.links.get(n)=={a}
                    unique=len(self.observed[idx])==1
                    size_ok=size-4*len(rs)>=24
                    specific=any(len(self.incoming[b])<10 for t,b in pairs.items() if t in agree)
                    if direct or (unique and size_ok) or (agree and size>=12 and (specific or len(agree)>=2)):
                        choices.append((direct,len(agree),idx))
                if not choices:
                    continue
                choices.sort(reverse=True)
                direct,hits,idx=choices[0]
                if len(choices)>1 and choices[1][:2]==(direct,hits):
                    continue
                n,o,size=idx
                # Distinguish multiple locations for the same compiled body.
                if not direct and len(self.observed[idx])>1:
                    if any(all((t not in self.links or b in self.links[t]) and
                               (t not in self.known or b in self.known[t])
                               for t,b in self.defs[idx,v][2].items())
                           for v in self.observed[idx] if v!=a):
                        continue
                new.append((idx,a,hits,direct))
            counts=Counter(i[0] for i,a,h,d in new)
            for idx,a,hits,direct in new:
                n,o,size=idx
                if counts[n]>1:
                    continue
                self.add(a,n,'compiled body',f'{size} bytes, {hits} known targets, reference to body {direct}',o)
                self.learn(idx,a)

    def callbacks(self):
        data=self.img
        self.callback_types={}
        for site,t in self.ptr.items():
            if data[t:t+3]!=b'\x48\x8d\x05' or data[t+7:t+8]!=b'\xc3':
                continue
            desc=wn.relative(data,t+3)
            if desc not in self.ptr or data[desc+8:desc+16]!=bytes(8):
                continue
            typ=data[desc+16:desc+1040].split(b'\0')[0]
            if not typ.startswith((b'.?A',b'.P6')) or not typ.isascii():
                continue
            p=site-24
            slots=[self.ptr.get(p+i*8) for i in range(6)]
            if not all(a in self.end for a in slots):
                continue
            if self.code[slots[5]]!=b'\x48\x8d\x41\x08\xc3':
                continue
            if not any(v==p for a in slots[:2] for _,_,v in self.events[a]):
                continue
            key=typ.decode()
            if key.startswith('.?AV<lambda_') and key.endswith('@@'):
                key=key[4:-2]
            self.callback_types[p]=key
            for i,a in enumerate(slots):
                self.add(a,f'std::_Func_impl<{key}>::{wn.METHODS[i]}',
                         'callback type',f'table {p:#x}, type {desc:#x}, slot {i}')
        for a,n in self.imports.items():
            if self.img[a:a+2]==b'\xff\x25':
                self.add(a,n,'import jump',hex(wn.relative(self.img,a+2)))

    def virtuals(self):
        # Both known methods and matching compiled bodies can identify
        # a vtable. Require at least two different, specific slots or
        # a corroborating code reference at the start of the table.
        locations=defaultdict(set)
        for p,a in self.ptr.items():
            if a in self.end:
                locations[a].add(p)
        names=defaultdict(set)
        for a,items in self.fits.items():
            for idx in items:
                if len(self.observed[idx])<=5 and idx not in self.common and idx[-1]>=16:
                    names[idx[0]].add(a)
        tables=defaultdict(set)
        for t,slots in self.tables.items():
            if not self.allowed(t) or not slots:
                continue
            score=defaultdict(set)
            for off,n in slots:
                candidates=self.known.get(n,names.get(n,()))
                for a in candidates:
                    if len(locations[a])>100:
                        continue
                    for p in locations[a]:
                        score[p-off].add(a)
            direct=self.links.get(t,set())
            for p in direct:
                score[p]
            matches=[]
            for p,hits in score.items():
                if direct and direct!={p}:
                    continue
                if len(hits)<(1 if direct else 2):
                    continue
                if any(self.ptr.get(p+off) not in self.end for off,n in slots):
                    continue
                if any(n in self.known and self.ptr[p+off] not in self.known[n] for off,n in slots):
                    continue
                matches.append((p,len(hits)))
            if len(matches)==1:
                p,k=matches[0]
                tables[p].add((t,k))
        self.vtables={}
        for p,candidates in tables.items():
            if len(candidates)!=1:
                continue
            t,k=next(iter(candidates))
            self.vtables[p]=t
            for off,n in self.tables[t]:
                a=self.ptr[p+off]
                if a in self.unknown and (k>=2 or any(i[0]==n for i in self.fits.get(a,()))):
                    self.add(a,n,'compiled vtable',f'{t} at {p:#x} + {off:#x}, {k} matching entries')

    def influence_map_cleanup(self):
        # The player cache Lua binding contains @AI@ in its template argument.
        # Its release routine was confused with the adjacent IGame cleanup.
        register,methods,end = 0x6a0be0,0x6a0b90,0x9b59a0
        table,storage = 0xa325c8,0xb6b940
        if (self.ptr.get(table)!=methods or
                not any('PushMethods@IInfluenceMap@Lua@Cache' in n for n in self.prior[methods]) or
                [t for _,_,t in self.events[register]].count(storage)!=3 or
                register not in self.incoming[table] or end not in self.incoming[storage] or
                wn.relative(self.img,0x4390+3)!=end or 0x4390 not in self.ptr.values()):
            raise ValueError('unexpected player influence map registration')
        n, = (n for n in self.funcs if n.startswith(
            '??__F?ms_pkInitializer@?$ScopedVirtualInstance@VIInfluenceMap@Lua@Cache@'))
        if (self.code[0x4390][:3]!=bytes.fromhex('48 8d 0d') or
                self.code[0x4390][7]!=0xe9 or wn.relative(self.img,0x4390+8) not in self.known['atexit']):
            raise ValueError('unexpected influence map cleanup registration')
        for a,label,how in ((end,n,'Lua cache cleanup'),(0x4390,'register cleanup for '+n,'atexit')):
            if a in self.unknown:
                row=(how,label,'Register at 0x6a0be0 stores the pointer at 0xb6b940. '
                     'The callback registered by 0x4390 releases that pointer.','Cache_Lua_IInfluenceMap.cpp.obj')
                self.evidence[a].append(row)
                self.named[a]=row

    def startup(self):
        # The compiler emits a separate registration thunk and atexit
        # destructor, sometimes using the same decorated spelling.
        for p,a in self.ptr.items():
            if a not in self.end or a>=0x14000:
                continue
            c=self.code[a]
            if len(c)==12 and c[:3]==b'\x48\x8d\x0d' and c[7]==0xe9:
                b=wn.relative(self.img,a+3)
                if wn.relative(self.img,a+8) not in self.known['atexit']:
                    continue
                if b in self.named:
                    name=self.named[b][1]
                elif len(self.prior.get(b,()))==1:
                    name=next(iter(self.prior[b]))
                else:
                    continue
                if name.startswith('??__F'):
                    self.add(a,'register cleanup for '+name,'atexit',f'{p:#x} -> {a:#x} -> {b:#x}')
            if len(c)==5 and c[0]==0xe9:
                b=wn.relative(self.img,a+1)
                for _,op,table in self.events[b]:
                    t=self.vtables.get(table,'')
                    if not t.startswith('??_7') or '@History@Game@GameCore@@' not in t:
                        continue
                    cls=t[4:].split('@')[0]
                    self.add(b,'GameCore::Game::History::Register<'+cls+'>','history registration',hex(table))
                    self.add(a,'initialize '+cls,'history initializer',f'{p:#x} -> {a:#x} -> {b:#x}')
            if a in self.unknown and a not in self.named and self.img[a:a+4]==b'\x48\x83\xec\x28':
                for site,op,b in self.events[a]:
                    if op!='call' or not any(n.startswith('?DefaultKeyCreator@VariantManager@Data@@') for n in self.prior.get(b,())):
                        continue
                    seen=[t for _,k,t in self.events[a] if k=='rip']
                    if len(seen)==2:
                        lit=self.img[seen[0]:seen[0]+100].split(b'\0')[0]
                        if re.fullmatch(b'[a-zA-Z0-9_]+',lit):
                            self.add(a,'initialize configuration key '+lit.decode(),'key string',hex(seen[0]))

    def repeated(self):
        # Revisit very common bodies with addresses recovered independently
        # from the previous pass. Group by relocation shape, then index the
        # actual target addresses so generic getters cannot win by elimination.
        by_code=defaultdict(set)
        for a,c in self.code.items():
            by_code[key(c)].add(a)
        lookup={}
        proposals=defaultdict(set)
        for idx in sorted(self.common):
            n,o,size=idx
            for (c,rs),owner in self.funcs[n].items():
                if size!=len(c) or o!=owner or not rs:
                    continue
                targets={}
                for off,k,t,value,same in rs:
                    if same or k not in (4,5,6,7,8,9):
                        break
                    places=self.links.get(t,set()) | self.known.get(t,set())
                    if len(places)!=1:
                        literal=we.ws.literal(t,self.lit[o])
                        if not literal or len(literal)<4 or t.startswith('??_R0'):
                            break
                        pos=self.img.find(literal)
                        if pos<0 or self.img.find(literal,pos+1)>=0:
                            break
                        places={pos}
                    targets[t],=places
                else:
                    if not any(len(self.incoming[b])<12 for b in targets.values()):
                        continue
                    sig=c,tuple((r[0],r[1]) for r in rs)
                    if sig not in lookup:
                        index=defaultdict(set)
                        for a in by_code[key(c)]:
                            if cmp.mask(self.code[a],rs)==cmp.mask(c,rs):
                                index[tuple(we.ws.decode(self.img,a,c,r,self.tls).address for r in rs)].add(a)
                        lookup[sig]=index
                    hits=lookup[sig].get(tuple(targets[r[2]] for r in rs),())
                    if len(hits)!=1:
                        continue
                    a,=hits
                    if a in self.unknown and winreplay.bind(c,rs,a,self.tls,targets)==self.code[a]:
                        proposals[a].add((n,o,tuple(sorted(targets.values()))))
        for a,choices in proposals.items():
            if len(choices)==1:
                n,o,targets=next(iter(choices))
                self.add(a,n,'all fields resolved',', '.join(map(hex,targets)),o)

    def trace(self):
        # Recover calls and vtable stores from independently identified
        # C++ bodies, even if the destination changed in this patch.
        by_address=defaultdict(set)
        for n,places in self.links.items():
            if len(places)!=1 or not self.allowed(n):
                continue
            a,=places
            if a in self.unknown and n in self.funcs and (n not in self.known or self.known[n]=={a}):
                by_address[a].add(n)
        for a,options in by_address.items():
            if len(options)!=1:
                continue
            n,=options
            site=self.provenance[n,a]
            if site not in self.prior and site not in self.named:
                continue
            if len(self.funcs[n])!=1:
                continue
            (c,rs),=self.funcs[n]
            o=self.funcs[n][c,rs]
            if not self.allowed(n,o):
                continue
            if cmp.mask(c,rs)==cmp.mask(self.code[a],rs):
                for r in rs:
                    op=we.ws.decode(self.img,a,c,r,self.tls)
                    lit=we.ws.literal(op.name,self.lit[o])
                    if lit and we.ws.literal_status(self.img,op.address,op.name,lit)=='different literal':
                        break
                    if op.name in self.fixed and op.address!=self.fixed[op.name][0]:
                        break
                else:
                    self.add(a,n,'compiled reference and body',hex(site),o)
            elif len(c)>=32 and 0.6<len(c)/len(self.code[a])<1.6:
                self.sources[a].add(n)

    def decorations(self):
        # Name the actual wrapper from its table. This avoids transferring a
        # particular lambda id from our rebuild into the shipped DLL.
        for a in self.unknown-self.named.keys():
            c=self.code[a]
            if c.startswith(b'\x48\xc7\x41\x38'+bytes(4)) and len(c)<=64:
                targets=[b for _,k,b in self.events[a] if k=='rip' and b in self.callback_types]
                if len(targets)==1:
                    p=targets[0]
                    self.add(a,'std::function constructor for '+self.callback_types[p],
                             'callback constructor',hex(p))
            if len(c)==8 and c[:3]==b'\x48\x8d\x05' and c[-1]==195:
                pos=wn.relative(self.img,a+3)
                literal=self.img[pos:pos+150].split(b'\0')[0]
                if re.fullmatch(b'[A-Za-z_][A-Za-z0-9_]{4,}',literal) and self.img.count(literal+b'\0')==1:
                    self.add(a,'return "'+literal.decode()+'"','constant accessor',hex(pos))

    def similarity(self):
        """Compare changed bodies using rare overlapping eight-byte sequences.

        Read the target sequences first, then stream all compiled methods and
        count their shared sequences. Require at least 16 distinct uncommon sequences.
        """
        self.similar={}
        wanted=self.unknown-self.named.keys()
        # Keep a deterministic sample of known methods as positive controls.
        controls={a for a,names in self.prior.items() if a in self.end and a%127==1 and
                  any(n in self.funcs and len(self.funcs[n])==1 for n in names)}
        wanted=wanted|controls
        index=defaultdict(set)
        features={}
        for a in wanted:
            if len(self.code[a])<48:
                continue
            c=bytearray(self.code[a])
            for pos in self.fields[a]:
                if pos+4<=len(c):
                    c[pos:pos+4]=bytes(4)
            c=bytes(c)
            f={c[i:i+8] for i in range(len(c)-7)}
            features[a]=f
            for v in f:
                index[v].add(a)
        index={v:x for v,x in index.items() if len(x)<=12 and v.count(0)<=4}
        ranked=defaultdict(list)
        for n,defs in self.funcs.items():
            if len(defs)!=1:
                continue
            (c,rs),o=next(iter(defs.items()))
            if len(c)<40 or not self.allowed(n,o):
                continue
            masked=cmp.mask(c,rs)
            hits=Counter()
            tokens=set()
            for i in range(len(masked)-7):
                v=masked[i:i+8]
                if v in index and v not in tokens:
                    tokens.add(v)
                    hits.update(index[v])
            for a,count in hits.items():
                if count<8 or not 0.48*len(c)<=len(self.code[a])<=2.1*len(c):
                    continue
                parts={masked[i:i+8] for i in range(len(masked)-7)}
                same=len(features[a]&parts)
                score=2*same/(len(features[a])+len(parts))
                if score>=0.24:
                    ranked[a].append((round(score,4),n,o,count))
        reverse=defaultdict(list)
        for a,items in ranked.items():
            items.sort(reverse=True)
            for score,n,o,count in items:
                reverse[n].append((score,a))
            best,n,o,count=items[0]
            gap=best-(items[1][0] if len(items)>1 else 0)
            self.similar[a]=(best,n,o,round(gap,4),count)
        for a,(s,n,o,gap,k) in self.similar.items():
            if s<0.55 or gap<0.12 or k<16:
                continue
            if any(b!=a and s-score<0.12 for score,b in reverse[n]):
                continue
            if a in controls:
                self.checks['agree' if n in self.prior[a] else 'different']+=1
                continue
            (c,rs),=self.funcs[n]
            shared=set()
            for _,_,t,*_ in rs:
                loc=self.known.get(t,set())|self.links.get(t,set())
                if len(loc)==1:
                    b=next(iter(loc))
                    if a in self.incoming[b] and len(self.incoming[b])<=40:
                        shared.add(b)
            if n in self.sources[a] or shared or (k>=35 and s>=0.78):
                self.add(a,n,'similar code',f'similarity {s}, lead {gap}, rare sequences {k}, shared targets {len(shared)}',o)

    def reviewed(self):
        for a,n,path,explanation in read(Path('.'),'windows-reviewed.tsv'):
            a=int(a,16)
            if not (Path('src')/path).is_file() or a not in self.end:
                raise ValueError((a,n,path))
            self.add(a,n,'manual review',explanation,path)

    def shared_tables(self):
        # Identical COMDAT folding also merges entire tables. Retain all
        # supported aliases, with each witness tied to its actual pointer.
        for p,a in self.ptr.items():
            if a not in self.unknown or a in self.named:
                continue
            for owner in sorted(self.incoming[p]):
                names=set(self.prior.get(owner,()))
                if owner in self.named:
                    names.add(self.named[owner][1])
                for n in sorted(names):
                    m=re.match(r'(?:\?BuildDefinition@(\w+)CollectionBuilder|\?\?0(\w+))@Definition@GameCore@@',n)
                    if not m:
                        continue
                    cls=m[1] or m[2]
                    destructor='??_G'+cls+'@Definition@GameCore@@UEAAPEAXI@Z'
                    for idx in sorted(self.fits.get(a,())):
                        if idx[0]==destructor:
                            self.add(a,destructor,'definition destructor',
                                     f'{n} uses table {p:#x} at {owner:#x}',idx[1])
            for off in (0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128):
                table=p-off
                if table not in self.incoming or not self.incoming[table]:
                    continue
                if not all(table+j in self.ptr for j in range(0,136,8)):
                    continue
                candidates=Counter()
                for j in (0,8,32,56,64,72,88,112):
                    if off==j:
                        continue
                    b=self.ptr[table+j]
                    methods=self.prior.get(b,set())|{v[1] for v in self.evidence.get(b,())}
                    for method in methods:
                        if '?$FAutoVariable@' not in method:
                            continue
                        for vt in self.by_member.get((j,method),()):
                            candidates[vt]+=1
                for vt,hits in sorted(candidates.items()):
                    if hits<2:
                        continue
                    name=dict(self.tables[vt]).get(off)
                    if not name:
                        continue
                    if not any(x[0]==name for x in self.fits.get(a,())):
                        continue
                    self.add(a,name,'archive table',f'{vt} at {table:#x}, slot {off//8}, {hits} matches')

    def globals(self):
        notification_sources = {
            p.stem.removeprefix('Notification_'): str(p.relative_to('src'))
            for p in Path('src/Civ6/Src/GameCore').rglob('Notifications/Notification_*.cpp')
        }
        # Diagnose shared variable pools from the pair of methods accessing
        # each one. Their destructors all have the same instructions.
        for a in self.unknown-self.named.keys():
            if a<0x9b1100 or not self.events[a]:
                continue
            b=self.events[a][0][2]
            methods=defaultdict(set)
            for owner in self.incoming[b]:
                for n in self.prior.get(owner,set()):
                    m=re.match(r'\?(Create|Unregister)@(\w+)@Notification@Reporting@GameCore@@',n)
                    if m:
                        methods[m[2]].add(m[1])
            if len(methods)==1 and len(self.code[a])==39:
                cls,=methods
                if len(methods[cls])==2:
                    path=notification_sources.get(cls)
                    if path and (Path('src')/path).exists() and 'ms_InstancePool' in (Path('src')/path).read_text():
                        self.add(a,'destroy GameCore::Reporting::Notification::'+cls+'::ms_InstancePool',
                                 'notification pool',f'Create and Unregister use {b:#x}',path)
        for p,a in self.ptr.items():
            if a>=0x14000 or a not in self.unknown or a in self.named:
                continue
            c=self.code[a]
            if len(c)==5 and c[0]==0xe9:
                b=wn.relative(self.img,a+1)
                ns={n for n in self.prior.get(b,set())|{row[1] for row in self.evidence.get(b,())} if n.startswith('??$Register@')}
                if len(ns)==1:
                    self.add(a,'initialize '+next(iter(ns)),'startup jump',hex(b))
                continue
            if not any(t in self.known['atexit'] for _,_,t in self.events[a]):
                continue
            for _,op,t in self.events[a]:
                if op=='rip' and t in self.named:
                    _,n,why,obj=self.named[t]
                    if n.startswith('destroy '):
                        self.add(a,'initialize '+n[8:],'startup cleanup',f'{p:#x} -> {a:#x} -> {t:#x}',obj)

    def check_shared(self):
        """Check scope against the XP2 image before comparing any bodies."""
        with sqlite3.connect(wn.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
            self.shared_tables_by_site=defaultdict(list)
            for p,i,t,n in db.execute('SELECT vtable,slot,table_name,symbol FROM methods'):
                if p+8*i in (0x9e8200,0x9e7a20):
                    self.shared_tables_by_site[p+8*i].append((t,i,n))
            entries = {(p+8*i,a,obj,n.split('@')[0]):(table,i,n) for p,i,a,obj,n,table
                       in db.execute('SELECT vtable,slot,rva,object,symbol,table_name FROM methods')
                       if a in SHARED_REFERENCES}
        for a,(name,callers) in JSON_NUMBERS.items():
            if not all(any(op in ('call','jmp') and t==a for _,op,t in self.events[b])
                       for b in callers):
                raise ValueError(('number formatting',hex(a)))
            self.add(a,'rapidjson::internal::'+name,'JSON writer',
                     'called from '+', '.join(map(hex,callers)))
        for a,(kind,site,obj,prefix) in SHARED_REFERENCES.items():
            if a not in self.end or not self.allowed(prefix,obj):
                raise ValueError(('invalid shared function',hex(a),obj))
            if kind=='call':
                if site in self.scope or not any(op in ('call','jmp') and target==a
                                                 for _,op,target in self.events[site]):
                    raise ValueError(('shared call',hex(site),hex(a)))
            elif kind=='slot':
                table,i,n = entries[site,a,obj,prefix]
                if self.ptr.get(site)!=a or (8*i,n) not in self.tables.get(table,()):
                    raise ValueError(('shared slot',hex(site),hex(a),table))
                # A destructor alone can fit the wrong table when only
                # its address field differs. Require a gameplay user too.
                if not self.incoming[site-8*i]-self.scope.keys()-{self.ptr[site-8*i]}:
                    raise ValueError(('no shared table user',hex(a),table))
                if a in self.unknown and n in self.known and self.known[n]!={a}:
                    if any(self.original[b][0]!='estimate' for b in self.known[n]):
                        raise ValueError(('conflicting table entry',hex(a),n))
                    self.known[n]={a}
                self.add(a,n,'shared virtual method',f'{table} at {site:#x}, slot {i}',obj)
            else:
                raise ValueError(kind)

    def separate_areas(self):
        # Identify isolated helpers used exclusively by an excluded area.
        # Require at least one non-startup reference to the same global for
        # a destructor, and leave mixed users in the queue.
        addressed=set(self.ptr.values())
        isolated={}
        for a in sorted(self.unknown):
            users=self.incoming.get(a,set())
            if a>=0x9b1100 and self.events[a]:
                t=self.events[a][0][2]
                if t>=0xb60000:
                    users={b for b in self.incoming[t] if b!=a and b>=0x14000}
            categories=set()
            for b in users:
                area=self.scope.get(b,'')
                names=self.prior.get(b,set())
                if names and all('WorldBuilder' in n for n in names):
                    area='World Builder'
                if names and all('Tooltip@' in n or 'ForUI@' in n or 'SimulateAttackInto@' in n
                                or 'SimulatePriorityAttackInto@' in n for n in names):
                    area='UI'
                categories.add(area)
            if a in SHARED or a in self.imports:
                continue
            if len(categories)==1 and '' not in categories and (a>=0x9b1100 or a not in addressed):
                isolated[a]=next(iter(categories))
        self.scope.update(isolated)
        for a in sorted(self.unknown-isolated.keys()):
            if a<0x9000:
                targets={self.scope[t] for _,op,t in self.events[a] if t in self.scope}
                if len(targets)==1:
                    self.scope[a]=next(iter(targets))
        self.unknown-=self.scope.keys()
        self.check_shared()


    def archives(self):
        # Identify each archive from the constructor which installs the
        # table. The name getter and setter must share their private map
        # and its initialization guard. Other tables can share the destructor.
        for site,a in self.ptr.items():
            if a not in self.unknown or len(self.code[a])!=206:
                continue
            b=self.ptr.get(site+8)
            if b not in self.code or len(self.code[b])!=276:
                continue
            if not all(self.ptr.get(site+k) in self.code for k in (-8,16,24)):
                continue
            common={t for _,op,t in self.events[a] if op=='rip' and self.incoming[t]=={a,b}}
            if len(common)!=2 or max(common)-min(common)!=4:
                continue
            if not any(n.startswith('?FAutoArchive_GetClassNameMap@') for _,_,v in self.events[a]
                       for n in self.prior.get(v,())):
                continue
            constructors=set()
            for parent in self.incoming[site-8]:
                for name in self.prior.get(parent,set())|{row[1] for row in self.evidence.get(parent,())}:
                    match=re.match(r'^\?\?0((?:\w+@)+GameCore)@@',name)
                    if match:
                        constructors.add(('::'.join(reversed(match[1].split('@'))),parent))
            if len(constructors)!=1:
                continue
            cls,parent=next(iter(constructors))
            for i,(p,func) in enumerate(((a,'getVariableName'),(b,'setVariableName')),1):
                self.add(p,f'FAutoArchiveClassContainerBase<{cls}>::{func}','archive constructor',
                         f'constructor {parent:#x}, table {site-8:#x}, slot {i}, shared fields {min(common):#x} and {max(common):#x}')

    def event_pools(self):
        for a in sorted(self.unknown-self.named.keys()):
            if a>0xe0000 or len(self.code[a])!=294:
                continue
            methods=[(b,n) for b in sorted(self.incoming[a]) for n in sorted(self.prior.get(b,()))
                     if n.startswith('?Uninitialize@Manager@EventStream@')]
            if not methods:
                continue
            names={n.split('@EventStream@')[1].split('@Cache@')[0] for b,n in methods}
            if len(names)!=1:
                continue
            name,=names
            if 'Ai' in name:
                continue
            calls=[b for _,op,b in self.events[a] if op=='call']
            if len(calls)<2 or not any(n.startswith('??3@') for n in self.prior.get(calls[1],())):
                continue
            pool='GameCore::Cache::'+'::'.join(reversed(name.split('@'))) + '::EventStream'
            t=calls[0]
            if not any('FreeAll@' in n for n in self.prior.get(t,())) and (
                    t not in self.unknown or len(self.code[t]) not in (189,192) or self.incoming[t]!={a}):
                continue
            self.add(a,'KeyedBlockContainer<'+pool+'::Entry>::clear','event pool',
                     f'Uninitialize at {methods[0][0]:#x} calls this, first call to {t:#x}')
            self.add(t,'CustomIterableBlockAllocator<'+pool+'::Entry>::FreeAll','event pool',
                     f'only caller is clear at {a:#x}')

    def families(self):
        # The linker groups identical specializations. Give each distinct
        # entry point all corroborated names instead of picking an arbitrary
        # template argument when the compiler emitted the same code.
        src=defaultdict(set)
        for p,typ in self.callback_types.items():
            for i in (0,2):
                method=self.ptr[p+i*8]
                seq=[(k,b) for s,k,b in self.events[method] if k!='rip']
                if len(seq)!=1 or seq[0][0]!='jmp' or len(self.code[method])>64:
                    continue
                a=seq[0][1]
                if a not in self.unknown or '<lambda_' not in typ:
                    continue
                if i==0 and any(t==p and op=='rip' for _,op,t in self.events[a]):
                    self.add(a,'std::_Func_impl<'+typ+'>::_Clone','callback copy',f'{p:#x} via {method:#x}')
                if i==2:
                    src[a].add((p,method,typ))
        for a,items in src.items():
            if len(items)==1 and a not in self.named:
                p,method,typ=next(iter(items))
                # Give the role only. The implementation may have been
                # outlined, so do not claim the original operator() spelling.
                self.add(a,'callback body for '+typ,'callback jump',f'{p:#x} via {method:#x}')

        for a in sorted(self.unknown-self.named.keys()):
            fits=self.fits.get(a,set())
            if len(fits)!=1:
                continue
            idx,=fits
            n,obj,size=idx
            if len(self.observed[idx])!=1 or idx in self.common or size<12:
                continue
            c,rs,pairs=self.defs[idx,a]
            if not rs or any(self.known.get(t,set())!={b} for t,b in pairs.items()):
                continue
            if any(self.links.get(t,{b})!={b} for t,b in pairs.items()):
                continue
            if winreplay.bind(c,rs,a,self.tls,pairs)==self.code[a]:
                self.add(a,n,'unique linked method',', '.join(hex(b) for b in pairs.values()),obj)

        # _Ref_count_obj_alloc<T> has _Destroy and _Delete_this in the first
        # two slots. Confirm both the factory reference and the adjustment
        # past the two reference counts (16 bytes on this platform).
        for p,a in self.ptr.items():
            if a not in self.unknown or a in self.named or p+8 not in self.ptr:
                continue
            c=self.code[a]
            if p in self.instances or len(c)!=9 or not c.startswith(b'\x48\x83\xc1') or c[3]!=16 or c[4]!=0xe9:
                continue
            if not self.code.get(self.ptr[p+8],b'').startswith((b'\xba',b'\x48',b'\x40')):
                continue
            for b in sorted(self.incoming[p]):
                for n in sorted(self.prior.get(b,())):
                    m=re.match(r'\?Create@\?\$\w+Factory@V(\w+)@(\w+)@GameEffects@@',n)
                    if not m:
                        continue
                    if not any(t==p and k=='rip' for _,k,t in self.events[b]):
                        continue
                    label='std::_Ref_count_obj_alloc<GameEffects::'+m[2]+'::'+m[1]+'>::_Destroy'
                    self.add(a,label,'shared object destruction',f'Create at {b:#x}, table {p:#x}, adjustment {c[3]}')

        # Positions within the two inspected CRT runs, relative to their
        # historical function names. Keep the exception handlers separate.
        _,_,info=cmp.loadmap()
        runtime=[
            0x9b028c,0x9b02b8,0x9b03d8,0x9b04c8,0x9b080c,0x9b085c,0x9b0988,
            0x9b0a0c,0x9b0b04,0x9b0b58,0x9b0db0,0x9b0de0,0x9b0e2c,0x9b0eb8,0x9b0f44,
            0x9b1060,0x9b1062,0x9b107a,0x9b1095,0x9b10ac,0x9b10c8]
        order=sorted(info)
        for a in runtime:
            if a not in self.unknown:
                continue
            b=a-(0x7d4f0 if a<0x9b1060 else 0x7d510)
            if b not in info:
                continue
            limit=order[bisect_right(order,b)]
            if abs((limit-b)-len(self.code[a]))>16 and a!=0x9b107a:
                continue
            n,obj=info[b][0]
            self.add(a,n,'runtime review',f'map {b:#x}, next map entry {limit:#x}',obj)

    def object_lifetimes(self):
        """Private shared_ptr control blocks have a two-slot vtable.
        Only use a table referenced by a factory of the identified type."""
        with sqlite3.connect(we.DB.resolve().as_uri()+'?mode=ro',uri=True) as db:
            factories = {a for a, in db.execute('SELECT create_rva FROM registrations')}
        for p,a in self.ptr.items():
            if a not in self.unknown or a in self.named or p in self.instances:
                continue
            if self.ptr.get(p+8) not in self.end:
                continue
            c=self.code[a]
            for parent in sorted(self.incoming.get(p,())):
                for n in sorted(self.prior.get(parent,())):
                    m=re.match(r'\?\?0(\w+)@Objects@GameEffects@@',n)
                    if m and any(k=='rip' and t==p for _,k,t in self.events[a]) and self.end[a]-a>=48:
                        self.add(a,f'GameEffects::Objects::{m[1]} deleting destructor',
                                 'object constructor',f'{n} at {parent:#x} and slot zero both reference {p:#x}')
                    m=re.match(r'\?\?\$DefaultMakeObject@V(\w+)@Objects@GameEffects@@',n)
                    if m and len(c)>100 and any(k=='rip' and t==p for _,k,t in self.events[a]):
                        self.add(a,f'GameEffects::Objects::{m[1]} deleting destructor',
                                 'object constructor',f'{n} at {parent:#x} and slot zero both reference {p:#x}')
                    if m and len(c)<=100 and not any(t==p for _,k,t in self.events[a]):
                        self.add(a,'std::_Ref_count_obj_alloc<GameEffects::Objects::'+m[1]+'>::_Destroy',
                                 'object factory',f'{n} at {parent:#x}, table {p:#x}')
                    m=re.match(r'\?Create@\?\$\w+Factory@V(\w+)@(\w+)@GameEffects@@',n)
                    if not m or parent not in factories or len(c) not in (9,14,19):
                        continue
                    if c[:3] not in (b'\x48\x83\xc1',b'\x48\x8d\x49',b'\x48\x8d\x41',b'\x48\x8b\x49',b'\x48\x8b\x41'):
                        continue
                    if len(c)==19 and not any(t in self.instances and k=='rip' for _,k,t in self.events[a]):
                        continue
                    self.add(a,'std::_Ref_count_obj_alloc<GameEffects::'+m[2]+'::'+m[1]+'>::_Destroy',
                             'object factory',f'{n} at {parent:#x}, table {p:#x}')

    def library_helpers(self):
        # These labels describe observed roles. Private 2020 lambda names
        # are not public function names. Preserve the 2024 calling pairs.
        def uses(a,b):
            return any(t==b for _,k,t in self.events[a])
        for kind,w,read,parse,ctor,load,save in (
            ('TypedVariantMap',0x9a84e0,0x9a86b0,0x9a89d0,0x99e4b0,0x9a8d50,0x9a9120),
            ('TypedVariantVector',0x9a8560,0x9a86c0,0x9a8a60,0x9a7740,0x9a8e50,0x9a9480)):
            if not (uses(0x9200,w) and uses(0x9200,read) and uses(read,parse)
                    and uses(parse,ctor) and uses(parse,load)):
                raise ValueError(('serializer callbacks changed',kind))
            if self.img[w+13:w+15]!=b'\x0f\x85' or wn.relative(self.img,w+15)!=save:
                raise ValueError(('serializer dispatch changed',kind))
            proof=f'startup 0x9200, reader {read:#x} -> {parse:#x}, constructor {ctor:#x}, FromJSON {load:#x}, writer {w:#x} -> {save:#x}'
            for a,fn in ((w,'Write'),(read,'Read'),(parse,'ReadIntoNew')):
                self.add(a,'Data::VariantJSON::'+fn+kind,'serializer table',proof,'Data_Variant_JSONSerialization.obj')
            if kind=='TypedVariantVector' and uses(save,0x9a8f30):
                self.add(save,'Data::ToJSON(TypedVariantVector)','serializer table',proof,'Data_Variant_JSONSerialization.obj')

        for a in sorted(self.unknown-self.named.keys()):
            # Delegate wrappers can have several callers for the same
            # handler. Verify that all callers have typed _Do_call slots.
            if not 0x930000<=a<0x950000 or not self.incoming.get(a):
                continue
            wrappers=[]
            for parent in sorted(self.incoming[a]):
                types={t for p,t in self.callback_types.items() if self.ptr[p+16]==parent}
                if not types or len(self.code[parent])>160:
                    break
                wrappers.extend((parent,t) for t in sorted(types))
            else:
                for parent,t in wrappers:
                    self.add(a,'callback body for '+t,'callback dispatch',f'_Do_call at {parent:#x}')

    def export_tables(self):
        """Correct estimates in three inspected tables using COFF slots.

        Require a gap on each side, the right number of slots, and a
        majority of different known targets. Keep aliases within the table.
        Never revise an address with a directly verified label.
        """
        self.revised={}
        self.corrections=[]
        for cls,p in [('MapFeatureManager',0xa11838),('Plot',0xa12490),('TradeManager',0xa12730)]:
            table='??_7'+cls+'@Exports@GameCore@@6B@'
            slots=self.tables[table]
            if [off for off,n in slots]!=list(range(0,len(slots)*8,8)):
                raise ValueError(table)
            if self.ptr.get(p-8) in self.end or self.ptr.get(p+len(slots)*8) in self.end:
                raise ValueError(('table size changed',table))
            confirmed={self.ptr[p+off] for off,n in slots if self.ptr[p+off] in self.known.get(n,())}
            if len(confirmed)*2<=len(slots):
                raise ValueError(('insufficient anchors',table))
            actual=defaultdict(list)
            for off,n in slots:
                a=self.ptr[p+off]
                if a not in self.end:
                    raise ValueError(('bad table entry',table,off))
                actual[a].append((off,n))
            for a,items in actual.items():
                before=self.prior.get(a,set())
                after={n for off,n in items}
                if before==after or a in self.scope:
                    continue
                if before and (self.original[a][0]!='estimate' or
                          any('@'+cls+'@Exports@GameCore@@' not in name for name in before)):
                    continue
                for off,n in items:
                    proof=f'{table} at {p:#x}, slot {off//8}, {len(confirmed)} other or shared targets agree'
                    if before:
                        self.corrections.append((hex(a),hex(p),off//8,' | '.join(sorted(before)),n))
                        self.revised.setdefault(a,n)
                    else:
                        self.evidence[a].append(('reviewed export table',n,proof,cls+'.cpp'))
                        self.named.setdefault(a,self.evidence[a][-1])

    def reviewed_helpers(self):
        for address,label,note in read(Path('.'),'windows-helpers.tsv'):
            a=int(address,16)
            if a not in self.end or not note:
                raise ValueError((address,label))
            self.add(a,label,'reviewed helper',note)
        for a in (0x81a610,0x83ec00,0x8ce660,0x8ec940):
            c=self.code[a]
            if len(c)!=43 or c[24]!=0xba or wn.relative(self.img,a+9)!=0x9c2628 or wn.relative(self.img,a+30)!=0x9afea8:
                raise ValueError(('control block destructor',a))
            size=struct.unpack_from('<I',c,25)[0]
            self.add(a,f'MSVC shared control block deleting destructor ({size} bytes)',
                     'reviewed helper','Restores the control block base table at 0x9c2628 before sized deletion.')

    def signal_names(self):
        """Follow the handle through registration, the Lua hook and cleanup."""
        self.signal_changes=[]
        registrations=self.events[0x5a9500]
        for init in range(0x3b10,0x3cf0,0x20):
            v,ctor,end,atexit=[t for _,_,t in self.events[init]]
            if (ctor,atexit)!=(0x602980,0x9b0274) or [t for _,_,t in self.events[end]]!=[v,0x6029a0]:
                raise ValueError(('handle lifetime',init))
            i,=[i for i,(_,_,t) in enumerate(registrations) if t==v]
            table=next(b for _,_,b in reversed(registrations[max(0,i-6):i])
                       if b+16 in self.ptr and self.ptr[b+16] in self.end)
            call=self.ptr[table+16]
            body,=[t for _,_,t in self.events[call] if t in self.end]
            hook,=[self.img[t:t+64].split(b'\0')[0].decode() for _,_,t in self.events[body]
                   if 0xa13500<=t<0xa13820]
            if hook=='PolicyChanged':
                # Each of these callbacks pushes two booleans. The first
                # distinguishes enactment and the second obsolescence.
                flags=tuple(re.findall(rb'(\xb2\x01|\x33\xd2)\x48\x8b\xce\x41\xff\x50\x38',self.code[body]))
                yes,no=b'\xb2\x01',b'\x33\xd2'
                event={(yes,no):'OnPolicyEnacted',(no,no):'OnPolicyRetracted',
                       (no,yes):'OnPolicyObsoleted'}[flags]
            elif hook=='OnTechnologyResearched':
                event='OnTechResearched'
            else:
                event=hook if hook.startswith(('On','Post')) else 'On'+hook
            var='g_'+event
            if 'Message::Handle '+var+';' not in Path('src/Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.cpp').read_text():
                raise ValueError(('unrecognized game signal',event))
            for a,kind in ((init,'E'),(end,'F')):
                n='??__'+kind+var+'@@YAXXZ'
                before=self.prior.get(a,set())
                if before=={n}:
                    continue
                if before and self.original[a][0]!='estimate':
                    raise ValueError(('signal conflict',a))
                self.signal_changes.append((hex(a),hex(v),hex(table),hex(body),hook,' | '.join(sorted(before)),n))
                if before:
                    self.revised[a]=n
                else:
                    item=('Lua event handle',n,f'{hook} at {body:#x}, table {table:#x}, handle {v:#x}','Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.cpp')
                    self.evidence[a].append(item)
                    self.named[a]=item

    def folded_properties(self):
        # Most ResolveProperties instantiations are folded by field offset.
        # Check the exact SQL string, every relative call and all bytes.
        for a in sorted(self.unknown-self.named.keys()):
            if not (0x76c300<=a<=0x76cc20 and self.incoming[a]):
                continue
            if not all(any(n.startswith('?Initialize@Repository@Definition@') for n in self.prior[b])
                       for b in self.incoming[a]):
                continue
            for idx in sorted(self.fits[a]):
                n,obj,size=idx
                if not n.startswith('??$ResolveProperties@') or self.observed[idx]!={a}:
                    continue
                c,rs,actual=self.defs[idx,a][:3]
                if set(actual.values()) not in ({0xa6b610},{0xa6b610,0x625350}):
                    continue
                if not all((t==0xa6b610 and name.startswith('??_C@') and
                            we.ws.literal_status(self.img,t,name,we.ws.literal(name,self.lit[obj]))=='literal')
                           or (t==0x625350 and name.startswith('?_ResolveProperties@IProperties@'))
                           for name,t in actual.items()):
                    continue
                if winreplay.bind(c,rs,a,self.tls,actual)==self.code[a]:
                    self.add(a,n,'folded property resolver',
                             f'Repository::Initialize, SQL at 0xa6b610, {size} identical bytes',obj)

    def archive_fields(self):
        # The type here describes the observed storage. Where the same
        # table serves several field types, do not invent a single owner.
        for p,typ in (
            (0x9bfa98,'Data::TypedVariantMap'), (0x9c13e8,'shared scalar enum'),
            (0x9c1f08,'shared scalar'), (0x9fa558,'DistrictTypes'),
            (0x9d5660,'vector<ArchaeologicalRecord>'), (0x9d6320,'vector<CivicNode>'),
            (0x9d6a70,'Vector<DiplomaticRelationship<AllianceTypes>>'),
            (0x9fa4d0,'BuildingTypes'), (0x9fa7e8,'CivicTypes'),
            (0x9e8060,'vector<int>'), (0x9c9898,'IndexList<int, Yield>'),
            (0x9ea900,'EraTypes'), (0x9ebd08,'vector<GreatPersonEarnedBoost>'),
            (0x9ec980,'Vector<UnitPromotionClassTypes>'), (0x9eccb8,'vector<FixedPoint>'),
            (0x9ec6d8,'Vector<ImprovementTypes>'), (0x9ee390,'Vector<CityResource>'),
            (0x9f0688,'Vector<UnitTypes>'), (0x9f10c8,'shared integer'),
            (0x9f50d8,'Unit::HealthModifiers'), (0xa22980,'Data::VariantMap'),
            (0xa22e28,'vector<HeroClaimData>'), (0xa22da0,'vector<HeroDiscoveryWeightData>'),
            (0x9ecc30,'vector<bool>')):
            slots=[self.ptr[p+8*i] for i in range(17)]
            if not all(a in self.end for a in slots) or not self.incoming[p]:
                raise ValueError(('archive table',p))
            hits={i for i,b in enumerate(slots) if any('?$FAutoVariable@' in n for n in self.prior.get(b,()))}
            if len(hits)<3:
                raise ValueError(('archive slots',p,hits))
            for i,fn in ((0,'deleting destructor'),(1,'load'),(3,'dummyLoadDelta'),(4,'save'),
                         (7,'calculateDataHash'),(8,'compare'),(14,'toString')):
                a=slots[i]
                if a not in self.unknown or a in self.named:
                    continue
                if i==0 and not any(t==p for _,_,t in self.events[a]):
                    continue
                self.add(a,f'FAutoVariable<{typ}>::{fn}','reviewed archive field',
                    f'table {p:#x}, slot {i}, {len(hits)} other archive slots, see FAutoVariableBase.hpp')

    def late_tables(self):
        # For an archive field, use the complete slot pattern and compare
        # with the next best class. Many template methods share code.
        for p,a in sorted(self.ptr.items()):
            if a not in self.unknown or a in self.named:
                continue
            for pos in (0,8,32,56,64,112):
                table=p-pos
                if not self.incoming.get(table) or not all(
                        self.ptr.get(table+j) in self.end for j in range(0,136,8)):
                    continue
                votes=defaultdict(set)
                for j in range(0,136,8):
                    if j==pos:
                        continue
                    b=self.ptr[table+j]
                    methods=self.prior.get(b,set())|{v[1] for v in self.evidence.get(b,())}
                    for n in methods:
                        for vt in self.by_member.get((j,n),()):
                            votes[vt].add(j)
                ranked=sorted(((len(hits),t) for t,hits in votes.items()),reverse=True)
                if not ranked:
                    continue
                hits,t=ranked[0]
                alt=ranked[1][0] if len(ranked)>1 else 0
                if hits>=11 and hits-alt>=3:
                    n=dict(self.tables[t]).get(pos)
                    if n and self.allowed(n):
                        self.add(a,n,'archive slot agreement',
                                 f'{t} at {table:#x} + {pos:#x}, {hits} slots agree, next best {alt}')

    def old_bodies(self,old,new,maps,order,info):
        """Use agreement of both map alignments with a direct code comparison.

        Keep the 2020 lambda identifiers only in the evidence. They are
        compiler-generated and need not survive a change in the source file.
        """
        known_pairs=cross.distinctive_pairs(old,new)
        targets=defaultdict(set)
        witnesses=defaultdict(set)
        for x,y in known_pairs.items():
            for (_,k,t),(_,_,u) in zip(old.bodies[x][1],new.bodies[y][1]):
                targets[t].add(u)
                witnesses[t,u].add(x)
        old_names=defaultdict(list)
        for i,m in enumerate(order[:-1]):
            x=maps['old'][0].get(m)
            y=maps['new'][1].get(m)
            if x is None or y not in self.unknown or y in self.named:
                continue
            if not cross.compatible(old,new,x,y) or order[i+1]-m!=self.end[y]-y:
                continue
            old_names[y].append((m,x))
        for a,items in sorted(old_names.items()):
            if len(items)!=1:
                continue
            m,b=items[0]
            if a not in SHARED and any(not self.allowed(n,obj) for n,obj in info[m]):
                continue
            # Check each reference observed in a different matching function.
            checked=set()
            for (_,op,t),(_,_,u) in zip(old.bodies[b][1],new.bodies[a][1]):
                if t in known_pairs and known_pairs[t]!=u:
                    break
                if targets.get(t) and u not in targets[t]:
                    break
                if known_pairs.get(t)==u or (targets[t]=={u} and witnesses[t,u]-{b}):
                    checked.add(t)
            else:
                pattern=new.bodies[a][0]
                distinctive=len(old.by_pattern[pattern])==len(new.by_pattern[pattern])==1
                if len(self.code[a])<32 and not checked:
                    continue
                if not distinctive and not checked and (
                        maps['new'][0].get(m)!=a or len(self.code[a])<96):
                    continue
                labels=set()
                for n,obj in info[m]:
                    if n in self.known and self.known[n]!={a}:
                        break
                    # Scalar and vector deleting destructors can share code.
                    label=re.sub(r'<lambda_[0-9a-f]{32}>','<lambda>',n)
                    label=label.replace('??_E','??_G',1) if label.startswith('??_E') else label
                    labels.add((label,obj))
                else:
                    if len(labels)!=1:
                        continue
                    n,obj=next(iter(labels))
                    if '<lambda>' in n:
                        func=re.match(r'^\?\?\$(\w+)@',n)
                        role=func[1] if func else ('operator()' if n.startswith('??R') else '')
                        if not role:
                            continue
                        n=f'{obj.removesuffix(".obj")}::{role} (lambda at {a:#x})'
                    why=f'map {m:#x}, DLL {b:#x}, {len(checked)} references corroborated, '
                    why+=' | '.join(sorted(n for n,obj in info[m]))
                    self.add(a,n,'two alignments and instructions',why,obj)

    def historical(self):
        """Use named neighbors to find map entries in the corrected list."""
        import wingraph
        from winregions import increasing
        with (Path(cmp.S)/'al2.pkl').open('rb') as f:
            _,order,old_starts,_,maps=pickle.load(f)
        _,_,info=cmp.loadmap()
        by_name=defaultdict(set)
        for i,b in enumerate(order):
            for n,o in info[b]:
                by_name[n].add(i)
        anchors={}
        for j,a in enumerate(self.starts):
            names=self.prior.get(a,set())|{n for _,n,_,_ in self.evidence.get(a,())}
            positions={i for n in names if len(by_name.get(n,()))==1 for i in by_name[n]}
            if len(positions)==1:
                anchors[j]=next(iter(positions))
        chain=increasing(sorted(anchors.items()))
        old=cross.Binary('old',wingraph.clean_old(old_starts))
        new=cross.Binary('new',self.starts)
        self.old_matches={}
        for a in self.unknown-self.named.keys():
            if a in new.bodies:
                self.old_matches[a]=sorted(b for b in old.by_pattern.get(new.bodies[a][0],())
                                           if cross.compatible(old,new,b,a))
        self.old_bodies(old,new,maps,order,info)
        self.suggestions=defaultdict(list)
        self.bounds={}
        for (j,l),(k,h) in zip(chain,chain[1:]):
            if k-j<=1:
                continue
            for d in range(1,k-j):
                a=self.starts[j+d]
                if a not in self.unknown or a in self.named:
                    continue
                self.bounds[a]=(self.starts[j],self.starts[k])
                if h-l!=k-j or k-j>30:
                    continue
                b=order[l+d]
                o=maps['old'][1].get(b)
                exact=(o is not None and cross.compatible(old,new,o,a))
                width=order[l+d+1]-b
                length=self.starts[j+d+1]-a
                stable=(maps['new'][1].get(b)==a and width==length)
                if not (exact or stable or k-j<=4):
                    continue
                names=[(n,obj) for n,obj in info[b] if self.allowed(n,obj) and len(by_name[n])==1
                       and n not in self.known and '<lambda_' not in n]
                if len(names)!=1:
                    continue
                n,obj=names[0]
                witness=f'map {b:#x}, between {self.starts[j]:#x} and {self.starts[k]:#x}'
                if exact:
                    witness+=f', same instructions as {o:#x} in 2020'
                self.suggestions[a].append((n,obj,witness))
                sim=self.similar.get(a)
                fit=any(idx[0]==n for idx in self.fits.get(a,()))
                concurs=sim and sim[1]==n and sim[0]>=0.32 and sim[3]>=0.10
                if fit or concurs or n in self.sources[a] or (
                        exact and stable and len(info[b])==1 and len(self.code[a])>=32 and k-j<=6):
                    self.add(a,n,'bounded map and code',witness,obj)

    def export(self,out):
        out.mkdir(exist_ok=True,parents=True)
        selected=self.named
        current={a:self.original[a][2] for a in self.starts if a not in self.unresolved}
        symbols={n for rows in self.evidence.values() for how,n,w,o in rows}
        reviewed=list(read(Path('.'),'windows-reviewed.tsv'))
        save(out,'reviewed.csv',['2024 RVA','Reviewed name','Source unit','Evidence'],
             sorted(reviewed,key=lambda row:int(row[0],16)))
        symbols.update(n for _,n,*_ in self.similar.values())
        symbols.update(n for v in self.suggestions.values() for n,_,_ in v)
        symbols.update(n for v in self.sources.values() for n in v)
        symbols.update(self.revised.values())
        dem=we.ws.demangle(symbols)
        def label(n):
            return dem.get(n,n)
        current.update((a,label(row[1])) for a,row in selected.items())
        current.update((a,label(n)) for a,n in self.revised.items())
        save(out,'corrections.csv',['2024 RVA','Table','Slot','Prior raw names','Revised raw name'],
             self.corrections)
        save(out,'signals.csv',['2024 RVA','Handle','Callback table','Callback body','Lua hook','Previous','Revised'],self.signal_changes)
        save(out,'estimate-changes.csv',['2024 RVA','Previous name','Revised name','Reason'],self.estimate_changes)
        corrections={int(row[0],16) for row in self.estimate_changes}
        def method(a):
            if a in corrections:
                return 'corrected from source'
            if a in self.revised and any(row[0]==hex(a) for row in self.signal_changes):
                return 'corrected from Lua hook'
            if a in self.revised:
                return 'corrected from export table'
            if a in selected:
                return selected[a][0]
            return self.original[a][0] if a in self.original else 'unnamed'
        save(out,'mapping.csv',['2024 RVA','Name','Evidence','Likely excluded area','Size before padding'],
            ((hex(a),current.get(a,''),method(a),self.scope.get(a,''),len(self.code[a])) for a in self.starts))
        save(out,'evidence.csv',['2024 RVA','Name','Method','Witness','Object or source','Raw label'],
            ((hex(a),label(n),how,w,obj,n) for a in sorted(self.evidence)
             for how,n,w,obj in sorted(self.evidence[a])))
        save(out,'boundaries.csv',['2024 RVA','Action','Primary function','Containing range','End','Previous name'],
            [(hex(a),'merge',hex(root),hex(x),hex(y),self.original[a][2])
             for a,(root,x,y) in sorted(self.interior.items())]+
            [(hex(a),'add','','','','') for a in sorted(self.extra)])
        todo=[]
        counts=Counter()
        for a in sorted(self.unknown-selected.keys()):
            s,n,obj,gap,k=self.similar.get(a,('','','','',''))
            guess=self.suggestions.get(a,())
            nearby=[current.get(b,'') for b in self.bounds.get(a,(0,0))]
            calls=[current[b] for _,op,b in self.events[a] if b in current and op!='rip']
            users=[current[b] for b in sorted(self.incoming[a]) if b in current]
            literals=[]
            for _,op,b in self.events[a]:
                if op=='rip' and 0x9b7000<=b<0xb60000:
                    text=self.img[b:b+120].split(b'\0')[0]
                    if re.fullmatch(b'[ -~]{4,}',text):
                        literals.append(text.decode())
            old=self.old_matches.get(a,())
            # A positive instruction comparison is useful for triage even
            # when the references are too ambiguous to assign a name.
            cpp=sorted({n for n,o,size in self.fits.get(a,())})
            kind=('both' if old and cpp else '2020 only' if old else 'C++ only' if cpp else 'neither')
            counts[kind]+=1
            todo.append((hex(a),len(self.code[a]),label(n),s,gap,obj,
                         ' | '.join(map(label,sorted(self.sources[a]))),
                         label(guess[0][0]) if guess else '',len(self.fits.get(a,())),
                         ' | '.join(dict.fromkeys(literals)),*nearby,
                         ' | '.join(dict.fromkeys(users))[:1500],
                         ' | '.join(dict.fromkeys(calls))[:2500],kind,len(old),
                         ' | '.join(hex(b) for b in old[:20]),' | '.join(cpp[:16])[:6000]))
        save(out,'inspect.csv',['2024 RVA','Bytes','Closest C++ candidate','Similarity','Lead','Object',
             'Candidate by reference','Candidate by order','Bodies matching before address checks',
             'Strings','Earlier known function','Later known function','Callers','Callees',
             'Instruction candidates','2020 candidates','2020 RVAs (first 20)','C++ symbols (first 16)'],todo)
        print('Candidates in unresolved group',dict(counts))
        print('Methods',Counter(t[0] for t in selected.values()))
        print('Controls',dict(self.checks))
        print('Scope',Counter((self.scope.get(a,'review'),a in current) for a in self.starts))
        print('Named',len(current),'of',len(self.starts))
        print('Still to inspect',len(todo))

def analyze(folder):
    r=Review(folder)
    r.separate_areas()
    r.reviewed()
    r.influence_map_cleanup()
    r.candidates()
    r.bodies()
    r.callbacks()
    r.virtuals()
    r.shared_tables()
    r.repeated()
    r.trace()
    r.decorations()
    r.startup()
    r.globals()
    r.archives()
    r.event_pools()
    r.families()
    r.similarity()
    r.historical()
    r.startup()
    r.globals()
    r.late_tables()
    r.object_lifetimes()
    r.library_helpers()
    r.export_tables()
    r.signal_names()
    r.estimate_changes=check_estimates(r)
    r.reviewed_helpers()
    r.folded_properties()
    r.archive_fields()
    r.check_inputs()
    return r


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--input',type=Path,default=Path('matches/updated-report'))
    parser.add_argument('--out',type=Path,default=Path('matches/current-report'))
    args=parser.parse_args()
    analyze(args.input).export(args.out)
