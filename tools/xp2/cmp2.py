"""Compare candidate bodies around estimated map positions."""
import cmp,sys,bisect,collections,pickle,struct,glob,re
from concurrent.futures import ProcessPoolExecutor
def masked_rel(rel):
    s=set()
    for r in rel:s.update(range(r[0],r[0]+cmp.RS.get(r[1],4)))
    return s
# Const arrays emitted by RapidJSON 1.1.0's writer. Only use a complete
# read-only section with the expected size and no unresolved pointers.
JSON_TABLES = {
    b'?kPow10@?1??DigitGen@': 40, b'?cDigitsLut@?1??GetDigitsLut@': 200,
    b'?kCachedPowers_F@?1??GetCachedPowerByIndex@': 696,
    b'?kCachedPowers_E@?1??GetCachedPowerByIndex@': 174,
    b'?escape@?1??WriteString@': 256, b'?hexDigits@?1??WriteString@': 16,
}
JSON_PREFIXES = tuple(JSON_TABLES)

# These three lookup tables have external linkage. MSVC places them in
# one .data section with alignment padding between arrays.
UTF_TABLES = {
    b'?offsetsFromFUTF8@UTF@Platform@@3PA_UA': 6 * 4,
    b'?firstByteMark@UTF@Platform@@3PAEA': 7,
    b'?bytesFromFUTF8@UTF@Platform@@3PADA': 256,
}
UTF_PREFIXES = tuple(UTF_TABLES)


def lits(f):
    """Read literal bytes from this object, including file-local constants."""
    with open(f,'rb') as stream:
        d=stream.read()
    big=d[:4]==b'\0\0\xff\xff'
    if big:ns,so,nsym=struct.unpack_from('<III',d,44);sh=56;ss=20
    else:
        _,ns,_,so,nsym,oh,_=struct.unpack_from('<HHIIIHH',d);sh=20+oh;ss=18
    st=so+nsym*ss;out={};i=0
    while i<nsym:
        e=d[so+i*ss:so+i*ss+ss]
        if e[:4]==b'\0\0\0\0':
            o=st+struct.unpack_from('<I',e,4)[0]
            standard=d.startswith((b'??_C',b'__real@'),o)
            # MSVC encodes file-local const int and const unsigned with
            # storage class STATIC and a 3HB or 3IB suffix. Their source
            # names are arbitrary and can repeat across objects.
            integer = False
            if e[ss-2] == 3 and d.startswith(b'?', o):
                end = d.index(b'\0', o)
                integer = d[o:end].endswith((b'@@3HB', b'@@3IB'))
            utf = e[ss-2] == 2 and d.startswith(UTF_PREFIXES, o)
            if standard or integer or utf or d.startswith(JSON_PREFIXES,o) or d.startswith((b'?table@?$lookup@',b'?id@?1'),o):
                v=struct.unpack_from('<I',e,8)[0];sc=struct.unpack_from('<i' if big else '<h',e,12)[0]
                if sc>0:
                    h=sh+40*(sc-1);z=struct.unpack_from('<IIIIIIHHI',d,h+8)
                    n=d[o:d.index(b'\0',o)].decode('latin1')
                    if standard:
                        out[n]=d[z[3]+v:z[3]+z[2]]
                    elif utf and d[h:h+8] == b'.data\0\0\0' and z[3] and not z[6]:
                        size = UTF_TABLES.get(n.encode('latin1'))
                        if size and v + size <= z[2] and z[3] + z[2] <= len(d):
                            out[n] = d[z[3]+v:z[3]+v+size]
                    elif d[h:h+6]==b'.rdata':
                        # A single section can mix constants with pointers.
                        if (integer and z[8] & 0xc0000000 == 0x40000000
                                and z[3] and v+4<=z[2] and z[6]!=0xffff):
                            for k in range(z[6]):
                                off,_,kind=struct.unpack_from('<IIH',d,z[4]+10*k)
                                if off<v+4 and off+cmp.RS.get(kind,8)>v:
                                    break
                            else:
                                out[n]=d[z[3]+v:z[3]+v+4]
                        elif ('@rapidjson@@' in n and not z[6] and not v
                              and any(n.startswith(k.decode()) and z[2]==size
                                      for k,size in JSON_TABLES.items())):
                            out[n]=d[z[3]:z[3]+z[2]]
                        elif (n.startswith('?table@?$lookup@') and '@rapidxml@@' in n
                              and not z[6] and not v and z[2]==256):
                            out[n]=d[z[3]:z[3]+z[2]]
                        elif n.startswith('?id@?1') and not z[6] and not v and z[2] in (4,16):
                            out[n]=d[z[3]:z[3]+z[2]]
        i+=1+e[ss-1]
    return out
def lk(f):return f,lits(f)
def ispath(b):return b':\\' in b or b'../' in b
def alllits(od,objects=None,by_object=None):
    if objects is None:objects=sorted(glob.glob(od+'/*.obj'))
    G={}
    with ProcessPoolExecutor(6) as ex:
        for f,o in ex.map(lk,objects,chunksize=16):
            if by_object is not None:by_object[f]=o
            for k,b in o.items():
                if k.startswith(('??_C','__real@')) and not ispath(b):G.setdefault(k,b)
    return G
def vtabs(f):
    # virtual function tables in an object: name -> [(offset, function)]
    d=open(f,'rb').read()
    if b'??_7' not in d:return {}
    big=d[:4]==b'\0\0\xff\xff'
    if big:ns,so,nsym=struct.unpack_from('<III',d,44);sh=56;ss=20
    else:
        _,ns,_,so,nsym,oh,_=struct.unpack_from('<HHIIIHH',d);sh=20+oh;ss=18
    st=so+nsym*ss
    def nm(i):
        e=d[so+i*ss:so+i*ss+8]
        if e[:4]!=b'\0\0\0\0':return e.rstrip(b'\0').decode('latin1')
        o=st+struct.unpack_from('<I',e,4)[0];return d[o:d.index(b'\0',o)].decode('latin1')
    out={};i=0
    while i<nsym:
        e=d[so+i*ss:so+i*ss+ss];sc=struct.unpack_from('<i' if big else '<h',e,12)[0]
        if sc>0 and e[:4]==b'\0\0\0\0':
            n=nm(i)
            if n.startswith('??_7'):
                v=struct.unpack_from('<I',e,8)[0];z=struct.unpack_from('<IIIIIIHHI',d,sh+40*(sc-1)+8);l=[]
                for k in range(z[6]):
                    va,si,t=struct.unpack_from('<IIH',d,z[4]+10*k)
                    if t==1 and va>=v:l.append((va-v,nm(si)))
                out[n]=l
        i+=1+e[ss-1]
    return out

def summary_callbacks(functions, addresses):
    """The 15 subscriptions in GeneralPlayerDataProvider::Initialize.

    Both DLLs construct the same handlers in the same sequence. The 2020
    map has six entries per std::function table, starting at 0x9a1fa8.
    Bind the callback by its owner and signature before considering other
    lambdas with a common signature. OnFindWonder gained a PlotCoord.
    """
    prefix = '?Initialize@GeneralPlayerDataProvider@GameSummary@GameCore@@MEAA_NAEAVInstance@Game@'
    tables = {address: name for name, locations in addresses.items()
              if name.startswith('??_7?$_Func_impl@V<lambda_')
              for address in locations if 0x9a1fa8 <= address < 0x9a2278}
    aliases = {}
    for owner, variants in functions.items():
        if not owner.startswith(prefix):
            continue
        for _, relocs in variants:
            refs = [name for _, _, name, *_ in relocs if name.startswith('??_7?$_Func_impl@V<lambda_')]
            if len(refs) != 15:
                continue
            for i, name in enumerate(refs):
                old = tables.get(0x9a1fa8 + 48*i)
                if old and cmp.norm(old) == cmp.norm(name):
                    aliases[name.split('>')[0].split('<')[-1]] = old.split('>')[0].split('<')[-1]
    return aliases


def main(which,od,objects=None,evidence=None):
    objects=sorted(map(str,objects)) if objects is not None else sorted(glob.glob(od+'/*.obj'))
    ad,nmz,info=cmp.loadmap();M,strong,loc,img,B=cmp.locate(which)
    F={};nobj=0;ORD={};pend=collections.defaultdict(list)
    with ProcessPoolExecutor(6) as ex:
        for f,out in ex.map(cmp.objfuncs,objects,chunksize=16):
            nobj+=1;ORD[f]=[x[0] for x in out]
            for n,c,rel,s in out:F.setdefault(n,{}).setdefault((c,tuple(rel)),f)
    # possible function starts: unwind starts, and 16-byte boundaries after padding or a return/jump
    end=max(B)+4096
    ks=[x for x in M if x in strong];vs=[strong[x] for x in ks]
    mono=[];hi=0
    # window: lowest/highest address among the 12 nearest anchors on each side
    def window(r):
        k=bisect.bisect(ks,r);v=sorted(vs[max(0,k-12):k+12])
        return v[4]-0x400 if len(v)>8 else v[0],(v[-5] if len(v)>8 else v[-1])+0x4000
    Mi={x:i for i,x in enumerate(M)}
    byrva=collections.defaultdict(list);nomap=0;amb=0
    # These four callbacks belong to a requirement absent from the map.
    # Their generic std::function signatures otherwise consume unrelated
    # historical slots. The XP2-only comparison still checks their real tables.
    aliases=summary_callbacks(F,ad)
    current_callbacks=set()
    for owner,variants in F.items():
        if owner.startswith('?OnInitialize@PlayerHasGreatPersonClass@Requirements@GameEffects@@') and owner not in ad:
            for code,rs in variants:
                for off,kind,t,*_ in rs:
                    current_callbacks.update(re.findall(r'<lambda_[0-9a-f]{32}>',t))
    for n,vs2 in F.items():
        if '<lambda_' in n and n not in ad and any(t in n for t in current_callbacks):
            nomap+=1
            continue
        historical=n
        if '<lambda_' in n:
            historical=re.sub(r'lambda_[0-9a-f]{32}',lambda x:aliases.get(x[0],x[0]),n)
        rv=[r for r in (ad.get(historical) or nmz.get(cmp.norm(n)) or ()) if r in info]
        if not rv:nomap+=1;continue
        if len(rv)==1:byrva[rv[0]]+=[(n,c,rel,f) for (c,rel),f in vs2.items()];continue
        # same name at several addresses (file-local functions, lambdas): settled below by object file and order
        amb+=1
        for (c,rel),f in vs2.items():pend[(cmp.norm(n),f)].append((n,c,rel))
    # k-th of a name in our object is the k-th in the original object when both have equally many
    order={}
    for r in M:
        for a,b in info.get(r,()):order.setdefault((cmp.norm(a),re.split(r'[:]',b)[-1][:-4]),[]).append(r)
    bases=collections.defaultdict(list)
    for (nn,b),l in order.items():bases[nn].append((b,sorted(set(l))))
    def match(a,c,rel,m):
        e=a+len(c)
        if e%16 and img[e]!=0xcc:return False
        if img[a]!=c[0] and 0 not in m:return False
        t=img[a:e]
        if cmp.mask(t,rel)!=cmp.mask(c,rel):return False
        for x,ty,sn,*_ in rel:
            b=GL.get(sn)
            if b is not None and 4<=ty<=9:
                q=a+x+ty+struct.unpack_from('<i',img,a+x)[0]-struct.unpack_from('<i',c,x)[0]
                if bytes(img[q:q+len(b)])!=b:return False
        return True
    GL=alllits(od,objects,{} if evidence is None else evidence.setdefault("literals",{}));lam=collections.Counter();used=set();rest=[]
    def at(r,c,rel,m):
        L=loc.get(r);return any(a is not None and match(a,c,rel,m) for a in (L if isinstance(L,tuple) else (L,)))
    # one of ours for one of theirs: same name (lambda numbering aside) and same code at the mapped place; same object first, then any object
    groups=collections.defaultdict(list)
    for (nn,f),l in pend.items():
        pos={n:i for i,n in enumerate(ORD[f])};l.sort(key=lambda x:pos.get(x[0],0));groups[nn].append((f,l))
    for nn,fl2 in groups.items():
        left=[]
        for f,l in sorted(fl2,key=lambda x:x[0]):
            fb=f.split('/')[-1][:-8];q=[x for b,x in bases[nn] if fb.endswith(b)];q=[r for r in (max(q,key=len) if q else []) if r not in used]
            for n,c,rel in l:
                m=masked_rel(rel);p=next((r for r in q if r not in used and at(r,c,rel,m)),None)
                if p is None:left.append((n,c,rel,f,q));continue
                used.add(p);byrva[p].append((n,c,rel,f));lam['same object']+=1
        allr=sorted({x for b,z in bases[nn] for x in z});l2=[]
        for n,c,rel,f,q in left:
            m=masked_rel(rel);p=next((r for r in allr if r not in used and at(r,c,rel,m)),None)
            if p is None:l2.append((n,c,rel,f,q));continue
            used.add(p);byrva[p].append((n,c,rel,f));lam['other object']+=1
        # not equal at the mapped place: keep in order as candidates
        for n,c,rel,f,q in l2:
            p=next((r for r in q if r not in used),None) or next((r for r in allr if r not in used),None)
            if p is None:lam['ours left over']+=1;continue
            used.add(p);byrva[p].append((n,c,rel,f));lam['paired, different']+=1
    print('repeated names',dict(lam))
    found={};how=collections.Counter()
    for r,l in byrva.items():
        L=loc.get(r);L=L if isinstance(L,tuple) else (L,)
        hit=None
        for n,c,rel,f in l:
            m=masked_rel(rel)
            for a in L:
                if a is not None and match(a,c,rel,m):hit=(a,n,c,rel,f,'mapped');break
            if hit:break
        if not hit and r not in strong:
            lo,hi=window(r);lo&=~15
            for n,c,rel,f in l:
                m=masked_rel(rel)
                if len(c)-len(m)<12:continue
                # exact bytes before the first masked byte narrow the scan
                k=min(m) if m else len(c);pre=c[:k];c2=[]
                if k>=3:
                    p=img.find(pre,lo,hi)
                    while p!=-1:
                        if p%16==0 and match(p,c,rel,m):c2.append(p)
                        p=img.find(pre,p+1,hi)
                else:c2=[a for a in range(lo,hi,16) if match(a,c,rel,m)]
                if c2:
                    g=min(c2,key=lambda a:min(abs(a-(x or a)) for x in L));hit=(g,n,c,rel,f,'nearby' if len(c2)==1 else 'nearby, several');break
        if hit:found[r]=hit;how[hit[5]]+=1
    # anywhere else: only with agreeing literals, or a single candidate with enough bytes
    starts=sorted({a for a in range(0x1000,end,16) if img[a-1] in(0xcc,0xc3,0) or img[a-1]==0x90}|{b for b in B if b%16==0})
    ix={}
    for a in starts:
        for k in(3,8):ix.setdefault(bytes(img[a:a+k]),[]).append(a)
    left={r:l for r,l in byrva.items() if r not in found}
    for r,l in left.items():
        for n,c,rel,f in l:
            m=masked_rel(rel);q=[GL[s] for x,t,s,*_ in rel if s in GL and 4<=t<=9];strong_lit=any(len(b)>=7 for b in q);u=len(c)-len(m)
            if u<(4 if strong_lit else 24):continue
            k=min(m) if m else len(c);k=8 if k>=8 else 3
            if k==3 and m and min(m)<3:continue
            h=[a for a in ix.get(c[:k],()) if match(a,c,rel,m)]
            if not h or u<24 and len(h)>1:continue
            hit=(h[0],n,c,rel,f,'elsewhere, same literals' if q else 'elsewhere, only candidate' if len(h)==1 else 'elsewhere, several');found[r]=hit;how[hit[5]]+=1;break
    # follow references: what a matching function calls or loads, and the slots of virtual tables, give the real address of a symbol
    VT={}; conflicts=set()
    with ProcessPoolExecutor(6) as ex:
        for o in ex.map(vtabs,objects,chunksize=16):
            for n,l in o.items():
                if VT.setdefault(n,l)!=l:conflicts.add(n)
    votes=collections.defaultdict(collections.Counter);done=set();sure=('mapped','elsewhere, same literals','referenced')
    byname={n:r for r,l in byrva.items() for n,*_ in l};vdone=set()
    def best(n):
        v=votes.get(n)
        if not v:return None
        a,k=v.most_common(1)[0];return a if k>0 and k>=.8*sum(v.values()) else None
    # where each function address is stored in the read-only data
    import array
    raw=array.array('Q',bytes(img[end&~7:len(img)&~7]));ptr=collections.defaultdict(list);e8=end&~7;hi_=0x180000000+end
    for i_,v_ in enumerate(raw):
        if 0x180001000<=v_<hi_:ptr[v_-0x180000000].append(e8+i_*8)
    slot=collections.defaultdict(list)
    for n,l in VT.items():
        for o,sn in l:slot[sn].append((n,o))
    rdone=set()
    def refs(a,c,rel):
        for x,ty,sn,sv,same in rel:
            if 4<=ty<=9 and sn[:1]=='?' and sn[:4]!='??_C':yield sn,a+x+ty+struct.unpack_from('<i',img,a+x)[0]-struct.unpack_from('<i',c,x)[0]
    def conf(a,c,rel):
        # references that disagree with what everything else says / references that agree
        b=g=0
        for sn,tg in refs(a,c,rel):
            w_=best(sn)
            if w_ is not None:
                if w_==tg:g+=1
                elif sn[:4]=='??_7':b+=1
        return b,g
    def settle():
        # near-identical functions put at each other's place: move them to where their virtual tables are
        mv=0
        for r,h in list(found.items()):
            a,n,c,rel,f,w_=h
            if not any(x[2][:4]=='??_7' for x in rel) or not conf(a,c,rel)[0]:continue
            m=masked_rel(rel);k=min(m) if m else len(c);k=8 if k>=8 else 3
            if k==3 and m and min(m)<3:continue
            q=[x for x in ix.get(c[:k],()) if match(x,c,rel,m) and not conf(x,c,rel)[0] and conf(x,c,rel)[1]]
            if r in done:
                for sn,tg in refs(a,c,rel):votes[sn][tg]-=1
                done.discard(r)
            how[w_]-=1
            if len(q)==1:found[r]=(q[0],n,c,rel,f,'referenced');how['referenced']+=1;mv+=1
            else:found[r]=(a,n,c,rel,f,'same code, other place');how['same code, other place']+=1
        return mv
    for rnd in range(14):
        new=0
        if rnd in(3,6,9):new+=settle()
        for r in [r for r,h in found.items() if r not in rdone and h[5] in sure]:
            rdone.add(r);a,n=found[r][:2];ls=ptr.get(a,())
            if len(ls)==1 and len(slot.get(n,()))==1:v_,o_=slot[n][0];votes[v_][ls[0]-o_]+=6
        for r in [r for r,h in found.items() if r not in done and h[5] in sure]:
            done.add(r);a,n,c,rel,f,w=found[r]
            for x,ty,sn,sv,same in rel:
                if 4<=ty<=9 and sn[:1]=='?' and sn[:4]!='??_C':votes[sn][a+x+ty+struct.unpack_from('<i',img,a+x)[0]-struct.unpack_from('<i',c,x)[0]]+=1
        for n in VT:
            if n in vdone:continue
            a=best(n)
            if a is None:continue
            vdone.add(n)
            for o,sn in VT[n]:
                t=struct.unpack_from('<Q',img,a+o)[0]-0x180000000
                if 0x1000<=t<end:votes[sn][t]+=1
        for n,r in byname.items():
            if r in found and found[r][5] in sure:continue
            a=best(n)
            if a is None or not 0x1000<=a<end:continue
            for m2,c,rel,f in byrva[r]:
                if match(a,c,rel,masked_rel(rel)):
                    if r in found:how[found[r][5]]-=1
                    found[r]=(a,m2,c,rel,f,'referenced');how['referenced']+=1;new+=1;break
        if not new:break
    # exact code in one single place of the whole library that no other function claims (weaker evidence, counted apart)
    taken={h[0] for h in found.values()};cl=collections.defaultdict(list)
    for r,l in byrva.items():
        if r in found:continue
        for n,c,rel,f in l[:3]:
            m=masked_rel(rel)
            if len(c)-len(m)<8:continue
            runs=[];s=0
            for i in range(len(c)+1):
                if i==len(c) or i in m:
                    if i>s:runs.append((i-s,s))
                    s=i+1
            L,s=max(runs);pre=c[s:s+L];o=[];p=img.find(pre,0,end)
            while p!=-1 and len(o)<2:
                a=p-s
                if a>=0x1000 and a%16==0 and match(a,c,rel,m):o.append(a)
                p=img.find(pre,p+1,end)
            if len(o)!=1 or o[0] in taken:continue
            L=loc.get(r);L=[x for x in (L if isinstance(L,tuple) else (L,)) if x];d=min((abs(o[0]-x) for x in L),default=1<<30)
            if len(c)-len(m)>=12 or d<1024:cl[o[0]].append((d,r,n,c,rel,f));break
    for a,l in cl.items():
        d,r,n,c,rel,f=min(l,key=lambda x:x[0]);found[r]=(a,n,c,rel,f,'only place with this code');how['only place with this code']+=1
    # call targets
    inv=collections.defaultdict(set)
    place={r:({v} if not isinstance(v,tuple) else set(v)) for r,v in loc.items()}
    for r,h in found.items():place[r]={h[0]}
    ok=bad=0;badset=set();chk=0
    for r,(a,n,c,rel,f,w) in found.items():
        b=False
        for x,ty,sn,sv,same in rel:
            if 4<=ty<=9:
                want=ad.get(sn)
                if not want:continue
                ls=set().union(*[place.get(q,set()) for q in want]);tg=a+x+4+(ty-4)+struct.unpack_from('<i',img,a+x)[0]-struct.unpack_from('<i',c,x)[0]
                if ls and tg not in ls and min(want) in info and all(q in strong or q in found for q in want):b=True
        bad+=b
        if b:badset.add(r)
    print(which,'objects',nobj,'| functions emitted',len(F),'| in the map',len(F)-nomap,'(ambiguous names',amb,')')
    print(' library functions',len(M),'| compiled by us',len(byrva),'| same code',len(found),dict(how),'| of which some call goes elsewhere',bad)
    if evidence is not None:
        # Preserve the actual definitions used here. The reference check needs
        # targets even when their own name has no slot in the linker map.
        evidence['tables']={n:slots for n,slots in VT.items() if n not in conflicts}
        wanted={s for _,_,_,rel,_,_ in found.values() for _,_,s,_,_ in rel}
        wanted.update(s for slots in VT.values() for _,s in slots)
        evidence['definitions']={n:F[n] for n in wanted if n in F}
    return dict(M=M,byrva=byrva,found=found,bad=badset,strong=strong,loc=loc,votes={n:best(n) for n in votes},info=info,img=img,B=B)
