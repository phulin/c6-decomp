"""Rebuild the map correspondence used as evidence for Windows names."""
import bisect
import collections
import math
import pickle
from pathlib import Path
import re
import subprocess

from cmp import DLL, MP
from pd import load, symbols


def starts(f):
    img,fn,secs=load(f);t=secs[0];lo,hi=t[1],t[1]+t[2]
    st={a for a,b in fn}
    command = ['llvm-objdump-18', '-d', '--no-show-raw-insn', f]
    with subprocess.Popen(command, stdout=subprocess.PIPE, text=True) as dis:
        for l in dis.stdout:
            m=re.search(r'\bcallq?\s+0x18([0-9a-f]{7})',l)
            if m:
                a=int(m[1],16)
                if lo<=a<hi: st.add(a)
        if dis.wait():
            raise subprocess.CalledProcessError(dis.returncode, command)
    # after padding
    for p in range(lo+16,hi,16):
        if img[p-1]==0xcc and img[p]!=0xcc: st.add(p)
    return img,sorted(st),dict(fn)
def anchors(A,B,k):
    # A,B: sorted start lists; match unique k-grams of sizes
    da=[A[i+1]-A[i] for i in range(len(A)-1)];db=[B[i+1]-B[i] for i in range(len(B)-1)]
    def idx(d):
        r=collections.defaultdict(list)
        for i in range(len(d)-k+1): r[tuple(d[i:i+k])].append(i)
        return r
    ia,ib=idx(da),idx(db);pairs=[]
    for g,v in ia.items():
        if len(v)==1 and len(ib.get(g,()))==1: pairs.append((v[0],ib[g][0]))
    pairs.sort()
    # LIS on second
    tails=[];ti=[];prev=[None]*len(pairs)
    for n,(a,b) in enumerate(pairs):
        j=bisect.bisect_left(tails,b)
        if j==len(tails): tails.append(b);ti.append(n)
        else: tails[j]=b;ti[j]=n
        prev[n]=ti[j-1] if j else None
    m={};n=ti[-1] if ti else None
    while n is not None:
        a,b=pairs[n]
        for q in range(k+1): m[A[a+q]]=B[b+q]
        n=prev[n]
    # extend by equal size neighbours
    pa={x:i for i,x in enumerate(A)};pb={x:i for i,x in enumerate(B)}
    ch=list(m.items())
    while ch:
        a,b=ch.pop();i,j=pa[a],pb[b]
        for d in(1,-1):
            if 0<=i+d<len(A) and 0<=j+d<len(B) and A[i+d] not in m and abs(A[i+d]-a)==abs(B[j+d]-b):
                m[A[i+d]]=B[j+d];ch.append((A[i+d],B[j+d]))
    return m

def fill(A,B,base):
    # round 2: DP inside each gap; keep k=3 anchors consistent w/ base
    out=dict(base)
    ia={x:i for i,x in enumerate(A)};ib={x:i for i,x in enumerate(B)}
    an=sorted((ia[a],ib[b]) for a,b in base.items())
    # monotone filter
    mono=[];last=-1
    for a,b in an:
        if b>last: mono.append((a,b));last=b
    mono=[(0,0)]+mono+[(len(A)-1,len(B)-1)]
    conf={}
    sz=lambda X,i:X[i+1]-X[i] if i+1<len(X) else 16
    for (a0,b0),(a1,b1) in zip(mono,mono[1:]):
        m,k=a1-a0-1,b1-b0-1
        if m<=0 or k<=0 or m*k>4_000_000: continue
        G=0.9
        prev=[j*G for j in range(k+1)];bt=[]
        sb=[math.log(sz(B,b0+1+j)) for j in range(k)]
        for i in range(m):
            sa=math.log(sz(A,a0+1+i));cur=[(i+1)*G];row=bytearray(k+1);row[0]=1
            for j in range(k):
                d=prev[j]+min(abs(sa-sb[j])*4,1.9);u=prev[j+1]+G;l=cur[j]+G
                if d<=u and d<=l: cur.append(d);row[j+1]=0
                elif u<=l: cur.append(u);row[j+1]=1
                else: cur.append(l);row[j+1]=2
            prev=cur;bt.append(row)
        i,j=m,k
        while i and j:
            t=bt[i-1][j]
            if t==0:
                out.setdefault(A[a0+i],B[b0+j]);i-=1;j-=1
            elif t==1:i-=1
            else:j-=1
    return out

def main():
    functions = set()
    with open(MP, errors='replace') as stream:
        for line in stream:
            fields = line.split()
            if (len(fields) >= 4 and fields[0].startswith('0001:')
                    and len(fields[2]) == 16 and 'f' in fields[3:5]):
                functions.add(int(fields[2], 16) - 0x180000000)
    order = sorted(functions)
    offsets = {}
    result = {}
    for name, dll in DLL.items():
        positions = starts(dll)[1]
        offsets[name] = positions
        seeds = anchors(order, positions, 4)
        result[name] = seeds, fill(order, positions, seeds)
        print(name, len(positions), 'starts,', len(result[name][1]), 'paired')
    data = symbols(MP), order, offsets['old'], offsets['new'], result
    tmp = Path('al2.pkl.tmp')
    with tmp.open('wb') as stream:
        pickle.dump(data, stream)
    tmp.replace('al2.pkl')


if __name__ == '__main__':
    main()
