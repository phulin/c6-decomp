"""Verify linker-generated jump instructions using the actual VS2015 inputs."""
from collections import defaultdict
from pathlib import Path
import os
import re
import struct
import subprocess
import tempfile

import cmp
import link_xp2 as link
import run
import track
import winregistrations as reg
from winreview import save

CACHE = Path('matches/windows-imports.gz')


def import_jumps(path):
    """Index each jump by both DLL and decorated export, independent of order."""
    image, _, sections = reg.pd.load(path)
    with Path(path).open('rb') as stream:
        header = stream.read(4096)
    pe, = struct.unpack_from('<I', header, 60)
    desc, = struct.unpack_from('<I', header, pe+24+112+8)
    slots = {}
    while desc:
        lookup, _, _, dll, start = struct.unpack_from('<5I', image, desc)
        if not dll:
            break
        module = image[dll:image.index(b'\0',dll)].decode('ascii').lower()
        off = 0
        while True:
            entry, = struct.unpack_from('<Q', image, (lookup or start)+off)
            if not entry:
                break
            if entry < 1<<63:
                name = image[entry+2:image.index(b'\0',entry+2)].decode('ascii')
                slots[start+off] = (module,name)
            off += 8
        desc += 20
    lo,hi = next((a,a+size) for n,a,size,*_ in sections if n==b'.text')
    jumps = defaultdict(list)
    for m in re.finditer(b'\xff\x25',image[lo:hi]):
        a = lo+m.start()
        if image[a-1] == 0x48:
            continue  # possible REX-prefixed tail call inside a C++ function
        slot = a+6+struct.unpack_from('<i',image,a+2)[0]
        if slot in slots:
            jumps[slots[slot]].append((a,slot,image[a:a+6]))
    return jumps


def diagnostic_link(folder, path):
    # /FORCE:UNRESOLVED permits inspection of genuine linker output while
    # excluded code is missing. The temporary image is never loaded or shipped.
    env = dict(os.environ, WINEPREFIX=str(link.TOOLS/'wine'), WINEDEBUG='-all', WINEARCH='win64',
               LIB=';'.join(run.w(str(d)) for d in (link.VC,link.UCRT,link.SDK)))
    cmd = ['/usr/lib/wine/wine64',link.TOOLS/'vc/bin/amd64/link.exe','/nologo',
           '/MAP:'+run.w(str(path.with_suffix('.map'))),
           '/DLL','/MACHINE:X64','/OPT:NOREF','/FORCE:UNRESOLVED','/OUT:'+run.w(str(path)),
           'kernel32.lib','ole32.lib',*(p.stem+'.lib' for p in link.DEPENDENCIES),'@active.rsp']
    result = subprocess.run(cmd,cwd=folder,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    if result.returncode or not path.is_file():
        raise RuntimeError(result.stdout.decode('latin1')[-2000:])


def report(folder, rows):
    save(folder,'imports.csv',['2024 RVA','DLL','Export','2024 import slot',
                               'Linked RVA','Linked import slot'],sorted(rows))
    return {int(a,16):sym for a,mod,sym,*_ in rows}


def check(folder=Path('matches/current-report')):
    data = track.read(Path('matches/windows.cache.gz'))
    if track.windows_link_scope(data['unresolved'])['in scope']:
        raise ValueError('unresolved in-scope Windows symbols')
    dll = Path(cmp.DLL['new'])
    inputs = [Path('obj6/active.rsp'),Path('_pch0.obj'),dll,link.TOOLS/'vc/bin/amd64/link.exe',
              *(Path('obj6')/(p.stem+'.lib') for p in link.DEPENDENCIES),Path(__file__)]
    key = [data['key'],track.digest(inputs)]
    if CACHE.exists():
        prior = track.read(CACHE)
        if prior['key']==key:
            return report(folder, prior['rows'])
    with tempfile.TemporaryDirectory() as tmp:
        image = Path(tmp)/'inspect.dll'
        diagnostic_link(Path('obj6'),image)
        actual = import_jumps(image)
        runtime = []
        with image.with_suffix('.map').open(encoding='latin1') as stream:
            for line in stream:
                if not line.startswith(' 0001:'):
                    continue
                parts = line.split()
                if len(parts)<5 or parts[3]!='f':
                    continue
                lib,_,member = parts[-1].partition(':')
                if lib.lower() in ('msvcrt','msvcprt') and member.endswith('.obj'):
                    runtime.append((lib.lower(),member,parts[1]))
    expected = import_jumps(dll)
    rows = []
    for (module, name),targets in expected.items():
        sources = actual.get((module,name),())
        if len(sources)!=1 or len(targets)!=1:
            continue
        a,slot,code = targets[0]
        addr,oldslot,original = sources[0]
        if original[:2]+struct.pack('<i',slot-(a+6))!=code:
            raise AssertionError(name)
        rows.append([hex(a),module,name,hex(slot),hex(addr),hex(oldslot)])
    track.save(CACHE,dict(key=key,rows=rows,runtime=runtime),replace=True)
    return report(folder, rows)


if __name__=='__main__':
    print(len(check()),'named import jumps verified in VS2015 linker output')
