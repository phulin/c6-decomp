import struct
def load(f):
    d=open(f,'rb').read();p=struct.unpack_from('<I',d,60)[0];n=struct.unpack_from('<H',d,p+6)[0];o=struct.unpack_from('<H',d,p+20)[0]
    secs=[]
    for i in range(n):
        s=p+24+o+40*i;vs,va,rs,ro=struct.unpack_from('<IIII',d,s+8);secs.append((d[s:s+8].rstrip(b'\0'),va,vs,ro,rs))
    img=bytearray(max(s[1]+max(s[2],s[4]) for s in secs))
    for _,va,vs,ro,rs in secs: img[va:va+rs]=d[ro:ro+rs]
    pd=[s for s in secs if s[0]==b'.pdata'][0]
    fn=[struct.unpack_from('<III',img,pd[1]+12*i) for i in range(pd[2]//12)]
    return bytes(img),[(a,b) for a,b,u in fn if a and a%16==0 and not (img[u]>>3)&4],secs
def symbols(m):
    import re
    r={}
    for l in open(m,errors='replace'):
        t=l.split()
        if len(t)>=3 and re.match(r'^000[0-9a-f]:[0-9a-f]{8}$',t[0]) and len(t[2])==16:
            r.setdefault(int(t[2],16)-0x180000000,[]).append(t[1])
    return r
