import os
import subprocess
import time
from workspace import ROOT, WORK
CL = ROOT / 'tools/xp2/cl'
R = str(WORK)
w=lambda p:'Z:'+p.replace('/','\\')
LIM=300
FL=['/DC6_STD_HASH']+['/D_HAS_EXCEPTIONS=0','/c','/O2','/Ob2','/GS-','/Gy','/GR-','/MD','/std:c++latest','/w','/bigobj','/FIcompiler.h','/DEASTL_OPENSOURCE=1','/DEASTL_DLL=0','/DEASTL_DEBUGPARAMS_LEVEL=0','/DEASTL_NAME_ENABLED=0','/DEASTL_SIZE_T_32BIT=1','/DEASTL_LIST_SIZE_CACHE=0','/DNOMINMAX','/D_CRT_SECURE_NO_WARNINGS','/D_SILENCE_ALL_CXX17_DEPRECATION_WARNINGS']+['/I'+w(f'{R}/{d}') for d in ['stl','.','src','eastl','eabase']]
def run(f,out=None,ex=(),timeout=None):
    o=out or f'{R}/obj/{f.replace("/","_")}.obj';t=time.time()
    log=o+'.log'
    with open(log,'wb') as h:
        p=subprocess.Popen([CL,*FL,*ex,'/Fo'+w(o),w(str((WORK if f.startswith('_') else WORK / 'src') / f))],stdout=h,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,start_new_session=True)
        try:rc=p.wait(LIM if timeout is None else timeout)
        except subprocess.TimeoutExpired:os.killpg(p.pid,9);rc=None
    return f,rc,open(log,encoding='latin1').read().replace('\r',''),time.time()-t
