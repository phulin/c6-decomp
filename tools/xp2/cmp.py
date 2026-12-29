"""Read VS2015 COFF functions and locate them in the reference images."""
import struct,sys,re,pickle,glob,collections,os,bisect
from concurrent.futures import ProcessPoolExecutor
from workspace import ROOT, WORK
S = str(WORK)
MP = str(ROOT.parent / 'c6-assets-linux/DLC/expansion2/binaries/win64/gamecore_xp2_finalrelease.map')
DLL = {'old': MP[:-3] + 'dll', 'new': str(ROOT.parent / 'c6-assets/DLC/Expansion2/Binaries/Win64/GameCore_XP2_FinalRelease.dll')}
RS={1:8,2:4,3:4,4:4,5:4,6:4,7:4,8:4,9:4,10:2,11:4}
norm=lambda n:re.sub(r'<lambda_[0-9a-f]{32}>','<lambda_>',re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n))
def objfuncs(f):
    d=open(f,'rb').read();out=[]
    if d[:4]==b'\0\0\xff\xff':
        ns,so,nsym=struct.unpack_from('<III',d,44);sh=56;ss=20
    else:
        _,ns,_,so,nsym,_,_=struct.unpack_from('<HHIIIHH',d);sh=20;ss=18
    st=so+nsym*ss
    def nm(b):
        if b[:4]==b'\0\0\0\0':
            o=st+struct.unpack_from('<I',b,4)[0];return d[o:d.index(b'\0',o)].decode('latin1')
        return b.rstrip(b'\0').decode('latin1')
    syms=[None]*nsym;i=0;bysec=collections.defaultdict(list)
    while i<nsym:
        e=d[so+i*ss:so+i*ss+ss];n=nm(e[:8])
        if ss==20:v,sec,ty,sc,na=struct.unpack_from('<IiHBB',e,8)
        else:v,sec,ty,sc,na=struct.unpack_from('<IhHBB',e,8)
        syms[i]=(n,v,sec,ty,sc)
        if sec>0 and sc in(2,3) and ty==0x20:bysec[sec].append((v,n))
        i+=1+na
    for s in range(1,ns+1):
        h=sh+40*(s-1);name=d[h:h+8].rstrip(b'\0');_,_,rs,ro,rr,_,nr,_,ch=struct.unpack_from('<IIIIIIHHI',d,h+8)
        if not name.startswith(b'.text') or s not in bysec:continue
        if ch&0x01000000 and nr==0xffff:nr=struct.unpack_from('<I',d,rr)[0]
        rel=[]
        for k in range(nr):
            va,si,t=struct.unpack_from('<IIH',d,rr+10*k)
            if syms[si]:rel.append((va,t,syms[si][0],syms[si][1],syms[si][2]))
        fs=sorted(bysec[s])
        for j,(v,n) in enumerate(fs):
            e=fs[j+1][0] if j+1<len(fs) else rs
            c=d[ro+v:ro+e]
            if j+1<len(fs):c=c.rstrip(b'\xcc')
            out.append((n,c,[(a-v,t,x,y,s2==s) for a,t,x,y,s2 in rel if v<=a<e],name.decode()))
    return f,out
def loadmap():
    ad=collections.defaultdict(set);nmz=collections.defaultdict(set);info={}
    for l in open(MP,errors='replace'):
        t=l.split()
        if len(t)>=4 and re.match(r'000[0-9]:[0-9a-f]{8}$',t[0]) and len(t[2])==16:
            r=int(t[2],16)-0x180000000
            ad[t[1]].add(r)
            if t[0].startswith('0001:') and 'f' in t[3:5]:
                nmz[norm(t[1])].add(r);info.setdefault(r,[]).append((t[1],t[-1]))
    return ad,nmz,info
def locate(which):
    sys.path.insert(0,S);import pd
    sy,M,o,n,R=pickle.load(open(S+'/al2.pkl','rb'));strong,full=R[which];B=sorted(o if which=='old' else n)
    img,fn,secs=pd.load(DLL[which]);loc=dict(full);bs=set(B)
    # functions without unwind data: fill in between located neighbours at equal spacing
    ks=[x for x in M if x in full]
    for i,x in enumerate(M):
        if x in loc:continue
        k=bisect.bisect(ks,x)
        c=set()
        if k:c.add(full[ks[k-1]]+x-ks[k-1])
        if k<len(ks):c.add(full[ks[k]]+x-ks[k])
        loc[x]=tuple(c)
    return M,strong,loc,img,B
def mask(c,rel):
    b=bytearray(c)
    for r in rel:
        a,t=r[:2]
        for q in range(a,min(a+RS.get(t,4),len(b))):b[q]=0
    return bytes(b)
def main(which,od,verbose=1):
    ad,nmz,info=loadmap();M,strong,loc,img,B=locate(which)
    objs=glob.glob(od+'/*.obj')
    F={};nobj=0
    with ProcessPoolExecutor(8) as ex:
        for f,out in ex.map(objfuncs,objs,chunksize=16):
            nobj+=1
            for n,c,rel,sec in out:F.setdefault(n,{}).setdefault((c,tuple(rel)),f)
    st=collections.Counter();res={}
    dloc=lambda r:loc.get(r)
    for n,vs in F.items():
        rv=ad.get(n) or nmz.get(norm(n))
        rv=[r for r in (rv or ()) if r in info]
        if not rv:st['name not in map']+=1;res[n]=(0,None,None);continue
        best=(1,None,None)
        for r in rv:
            L=loc.get(r)
            for a in (L if isinstance(L,tuple) else (L,)):
                if a is None:continue
                for (c,rel),f in vs.items():
                    t=img[a:a+len(c)]
                    tail=img[a+len(c):a+len(c)+1]
                    ok=mask(c,rel)==mask(t,rel) and ((a+len(c))%16==0 or tail==b'\xcc')
                    if ok:
                        bad=good=0
                        for x,ty,sn,sv,same in rel:
                            if ty in(4,5,6,7,8,9):
                                want=ad.get(sn)
                                if not want:continue
                                tg=a+x+4+(ty-4)+struct.unpack_from('<i',img,a+x)[0]
                                ls=set()
                                for w in want:
                                    q=loc.get(w)
                                    if q is not None:ls|=set(q if isinstance(q,tuple) else (q,))
                                if ls:
                                    if tg in ls:good+=1
                                    else:bad+=1
                        sc=(4 if not bad else 3,r,f)
                    else:sc=(2,r,f)
                    if sc[0]>best[0]:best=sc
        res[n]=best
    return dict(res=res,F=F,info=info,M=M,nobj=nobj,loc=loc,strong=strong)
def report(o):
    res,info=o['res'],o['info']
    a=collections.defaultdict(int)
    for n,(k,r,f) in res.items():
        if r is not None:a[r]=max(a[r],k)
    c=collections.Counter(a.values())
    print('objects',o['nobj'],'functions emitted (names)',len(res),'names in map',sum(k>0 for k,_,_ in res.values()))
    print('library functions',len(o['M']),'compiled by us',len(a),'| same code',c[3]+c[4],'of which every checkable target right',c[4],'| different',c[2])
    return a
