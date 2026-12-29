# ub.py DIR [REGEX]: build src by the original object files (units.json); files that clash are built alone; only what changed is rebuilt
import sys,re,os,json,hashlib,run,time,collections,concurrent.futures as cf,glob,threading
run.LIM=1500;D=sys.argv[1];d=run.R+'/'+D;os.makedirs(d,exist_ok=True);J=int(os.environ.get('J','11'))
from winunits import dh, regular_units
from definitions import DEF
ERR=re.compile(r'^(.*?)\((\d+)\): (?:fatal )?error (C\d+): (.*)',re.M)
def low(p):return p.replace('\\','/').lower()
PRE={};FIRST={};PCH=[os.path.exists('_pch0.pch')]
def comp(name,files,au,al):
    # Windows.h declares DWORD differently from the shared game headers.
    P=au==0 and PCH[0] and files != ['Reconstruction/src/Platform/Functions.cpp']
    if not P and files==[al.get(name)] and not PRE.get(name):s=files[0]
    else:
        s=f'_U_{name}.cpp';open(s,'w').write(('#include "_pch0.hpp"\n' if P else '')+'#define C6_UNIT\n'+''.join(f'#include "{h}"\n' for h in PRE.get(name,()))+''.join(f'#include "{f}"\n' for f in files))
    o=f'{d}/{name}.cpp.obj.new'
    try:x=run.run(s,o,(f'/DAU={au}',)+(('/Yu_pch0.hpp','/Fp'+run.w(run.R+'/_pch0.pch')) if P else ()))
    finally:
        if s.startswith('_U_'):os.unlink(s)
    if x[1]==0:os.replace(o,f'{d}/{name}.cpp.obj')
    return x
def build(name,files,al,LOG):
    """returns (level, files left out)"""
    out=[];fs=list(files);au=0;msg=''
    for it in range(20):
        x=comp(name,fs,au,al)
        if x[1]==0:return au,out,''
        un={DEF[u] for u in re.findall(r"undefined (?:type|class|struct) '(?:const )?([\w:]+)'",x[2]) if u in DEF}-set(PRE.get(name,()))
        if un and len(PRE.get(name,()))<40:PRE[name]=sorted({*PRE.get(name,()),*un});continue
        E=ERR.findall(x[2]);msg=(x[2][-200:] if not E else f'{E[0][0][-60:]}({E[0][1]}) {E[0][2]} {E[0][3][:120]}') if x[1] is not None else 'timeout'
        if len(fs)==1:
            if au>=4:return 9,out,msg
            FIRST.setdefault(name,msg);au+=1;continue
        w={low(f):f for f in fs};bad=[]
        for p,_,_,_ in E:
            q=low(p)
            for k,f in w.items():
                if q.endswith('/src/'+k) and f not in bad:bad.append(f)
        if not bad:
            # an included file fails: which member was being compiled? take the "see reference/in file included" lines, else raise the level, else the last file
            for l in x[2].splitlines():
                q=low(l)
                for k,f in w.items():
                    if '/src/'+k+'(' in q and f not in bad:bad.append(f)
                if bad:break
        if not bad:
            if au<3 and x[1] is not None:FIRST.setdefault(name,msg);au+=1;continue
            bad=[fs[-1]]
        LOG.append(f'{name}: {bad[0]} alone: {msg}')
        bad=bad[:max(1,len(bad)//2)] if len(bad)>3 else bad[:1] if it<3 else bad
        for f in bad:fs.remove(f);out.append(f)
        if not fs:return 9,out,msg
    return 9,files,msg
def main():
    rx = re.compile(sys.argv[2]) if len(sys.argv)>2 else None
    U = {k:v for k,v in regular_units().items() if not rx or rx.search(k)}
    pch = open('_pch0.hash').read() if PCH[0] else 'no-pch'
    hp=d+'/hash.json';O=json.load(open(hp)) if os.path.exists(hp) else {};H={k:pch+dh(['src/'+f for f in v]) for k,v in U.items()}
    def current(k):
        if k not in O or O[k][0] != H[k]:
            return False
        return all(os.path.isfile(f'{d}/{n}.cpp.obj') for n in [k, *O[k][1]])
    todo=[k for k in U if not current(k)];todo.sort(key=lambda k:-len(U[k]));t=time.time();print('units',len(U),'to build',len(todo),'files',sum(len(U[k]) for k in todo),flush=True);LOG=[];L=collections.Counter();lock=threading.Lock()
    def go(k):
        lv,out,msg=build(k,U[k],{k:U[k][0]},LOG);r=[]
        for f in out:
            n='S_'+f[:-4].replace('/','_');l2,_,m2=build(n,[f],{n:f},LOG);r.append((f,l2,m2))
        return k,lv,r,msg
    with cf.ThreadPoolExecutor(J) as ex:
        n=0
        for x in cf.as_completed([ex.submit(go,k) for k in todo]):
            k,lv,r,msg=x.result();n+=1;L[lv]+=1;L['alone']+=len(r)
            keep={'S_'+f[:-4].replace('/','_') for f,_,_ in r}
            for q in O.get(k,['',[]])[1]:
                if q not in keep and os.path.exists(f'{d}/{q}.cpp.obj'):os.unlink(f'{d}/{q}.cpp.obj')
            if lv<9 and all(a[1]<9 for a in r):O[k]=[H[k],sorted(keep)]
            else:O.pop(k,None)
            if lv or any(a[1] for a in r):print('  ',k,'level',lv,FIRST.get(k,msg)[:230],[(a[0],a[1],a[2][:150]) for a in r if a[1]][:3],flush=True)
            if n%100==0:print(n,int(time.time()-t),'s',dict(L),flush=True);json.dump(O,open(hp,'w'))
    json.dump(O,open(hp,'w'));open(d+'/alone.log','w').write('\n'.join(LOG));print('done',int(time.time()-t),'s',dict(L))
    failed = [k for k in todo if not current(k)]
    if failed:
        print('failed units', *failed)
        sys.exit(1)
if __name__=='__main__':main()
