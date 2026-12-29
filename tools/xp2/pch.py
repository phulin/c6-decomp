# pch.py: build a precompiled header with every header and inline file that compiles together; drops what clashes
import run,sys,re,glob,os,subprocess,time
from definitions import DEF
run.LIM=1500
def go(n,H,I,iters=40):
    drop=[];pre=[]
    for k in range(iters):
        open(f'{n}.hpp','w').write('#pragma once\n'+''.join(f'#include "{h}"\n' for h in pre+[h for h in H if h not in pre]+I));open(f'{n}.cpp','w').write(f'#include "{n}.hpp"\n')
        t=time.time();r=run.run(f'{n}.cpp',f'{run.R}/{n}.obj',['/DAU=0',f'/Yc{n}.hpp','/Fp'+run.w(f'{run.R}/{n}.pch')])
        print(k,'rc',r[1],int(time.time()-t),'s','drop',len(drop),'pre',len(pre),flush=True)
        if r[1]==0:print('size',os.path.getsize(f'{run.R}/{n}.pch')>>20,'MB');open(n+'.drop','w').write('\n'.join(drop));return True
        un=[DEF[u] for u in dict.fromkeys(re.findall(r"undefined (?:type|class|struct) '(?:const )?([\w:]+)'",r[2])) if u in DEF and DEF[u] not in pre]
        B=set()
        for m in re.finditer(r'^(.*?)\((\d+)\): (?:fatal )?error (C\d+): (.*)',r[2],re.M):
            p=m[1].replace('\\','/');p=p.split(run.R+'/',1)[-1];p=p[2:] if p.startswith('./') else p;q=p[4:] if p.lower().startswith('src/') else p
            B.add(next((x for x in I+H if x.lower()==q.lower()),None))
            if len(B)<=6:print('   ',q[-70:],m[2],m[3],m[4][:130])
        if un:pre=un+pre;print('   pre',un[:5]);continue
        B.discard(None)
        if not B:print(r[2][-600:]);return
        for x in B:
            drop.append(x)
            if x in I:I.remove(x)
            elif x in H:H.remove(x)
def H():
    import hashlib
    INC=re.compile(rb'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]',re.M);seen={};st=['_pch0.hpp','shim.h','run.py',str(run.CL)]
    while st:
        x=st.pop()
        if x in seen:continue
        b=open(x,'rb').read();seen[x]=hashlib.md5(b).digest()
        for h in INC.findall(b):
            for d in [os.path.dirname(x),'.','src','eastl','eabase','stl']:
                q=os.path.normpath(os.path.join(d,h.decode('latin1')))
                if os.path.isfile(q):st.append(q);break
    return hashlib.md5(b''.join(seen[k] for k in sorted(seen))).hexdigest()
if __name__=='__main__':
    if os.path.exists('_pch0.hash') and os.path.exists('_pch0.pch') and open('_pch0.hash').read()==H() and not open('_pch0.drop').read().strip():print('current');sys.exit()
    import collections
    C=collections.Counter();first={}
    for p in glob.glob('au/**/*.h',recursive=True):
        for i,x in enumerate(re.findall(r'#include "([^"]+)"',open(p,encoding='latin1').read())):
            if x.endswith('.inl'):C[x]+=1;first[x]=first.get(x,0)+i
    I=[x for x in sorted(C,key=lambda x:first[x]/C[x]) if C[x]>=10 and os.path.exists('src/'+x)]
    print(len(I),'inl')
    if not go('_pch0',[x for x in re.findall(r'#include "([^"]+)"',open('src/Reconstruction/inc/XP2.hpp').read()) if x not in('Reconstruction/inc/mbstate_t.hpp','Reconstruction/inc/wctrans_t.hpp')],I):sys.exit(1)
    open('_pch0.hash','w').write(H())
