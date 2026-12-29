"""Check Windows XML tree operations, conversions and allocation against XP2."""
from collections import defaultdict
from pathlib import Path
import os
import subprocess
import sys
import tempfile

import cmp
import link_xp2
import run
import winbindings
import wincoverage
import winevidence
import winnames
import winsymbols

# The named and unnamed overloads each have a separate entry point.
ADDRESSES = {
    0x9aa530, 0x9aa610, 0x9aa700, 0x9aa7f0, 0x9aa8e0, 0x9aaae0, 0x9aab70,
    0x9aac00, 0x9aac70, 0x9aadb0, 0x9aaef0, 0x9ab030, 0x9ab170, 0x9ab320,
    0x9ab4e0, 0x9ab670, 0x9aba10, 0x9abd40, 0x9ac070, 0x9ac2b0, 0x9ac4f0,
    0x9ad400, 0x9ad490,
    0x9aa440, 0x9ac730, 0x9ac750, 0x9ac850, 0x9ac870, 0x9ac880, 0x9ac8d0,
    0x9ac8e0, 0x9ac910, 0x9ac980, 0x9ac9b0, 0x9aca10, 0x9aca40, 0x9acaa0,
    0x9acac0, 0x9acb90, 0x9acbb0, 0x9acc80, 0x9acc90, 0x9acd00, 0x9acd10,
    0x9acd40, 0x9acd60, 0x9ace30, 0x9acec0, 0x9acf50, 0x9acfc0, 0x9ad000,
    0x9ad040, 0x9ad0c0, 0x9ad130, 0x9ad1b0, 0x9ad540, 0x9ad560, 0x9ad6a0,
    0x9ad710, 0x9ad780, 0x9ad810, 0x9ad840,
}

TARGETS = {
    '__ImageBase': 0,
    '?FreeAligned@Platform@@YAXPEAX@Z': 0x9908f0,
    '??0MemoryBuffer@Platform@@QEAA@PEAVAllocator@1@_K@Z': 0x991940,
    '??1MemoryBuffer@Platform@@QEAA@XZ': 0x9919e0,
    '??1?$BasicT@V?$StaticHeapAllocator@$04$0A@@Platform@@$0A@@String@@QEAA@XZ': 0x993590,
    '??3@YAXPEAX_K@Z': 0x9afea8,
    '??_V@YAXPEAX@Z': 0x9908f0,
    '?GetUniversalEmptyBasicString@Details@String@@YAPEBDXZ': 0x993b30,
    '?MallocAligned@Platform@@YAPEAX_K0PEBDHHH@Z': 0x990920,
    '?allocate_aligned@?$memory_pool@D@rapidxml@@AEAAPEAX_K@Z': 0x9ad580,
    '?empty@?$xml_base@D@rapidxml@@2DA': 0xb90c9c,
}


def check(paths=None):
    if paths is None:
        paths = [Path('obj6') / ('Host_Windows_XML_'+p+'.cpp.obj') for p in ('Document','Traverser')]
    funcs, literals = winevidence.definitions(paths)
    image = winevidence.reg.pd.load(cmp.DLL['new'])[0]
    imports, base, tls, _, _ = winsymbols.pe_symbols(Path(cmp.DLL['new']), image)
    targets = dict(TARGETS)
    targets.update({n:imports[n][0] for n in ['memcpy','__imp_atoi']})
    assert image[targets['?empty@?$xml_base@D@rapidxml@@2DA']] == 0
    names = defaultdict(set)
    tables = winnames.load_tables(paths)
    aliases = winbindings.fallbacks(paths,funcs)
    verified = winbindings.xml_tables(image, base, tables, aliases, names)
    assert sum(n.startswith('??_7') for n in verified)==5
    targets.update(verified)
    targets.update(winbindings.xml_parsers(image,funcs,names))
    classes = {data for pool in literals.values() for n,data in pool.items()
               if n.startswith('?table@?$lookup@') and '@rapidxml@@' in n}
    assert len(classes)==10
    for table in classes:
        assert len(table)==256 and image.count(table)==1
    for addr,*_,n in wincoverage.read(Path('matches/updated-report'),'names.csv'):
        a = int(addr,16)
        if a in ADDRESSES and n in funcs:
            names[a].add(n)
            targets[n] = a
    mapping = wincoverage.inventory()
    total = fields = 0
    for a in sorted(ADDRESSES):
        assert names[a], hex(a)
        size = mapping[a][-1]
        for n in names[a]:
            ((code,rs),obj), = funcs[n].items()
            status,why = wincoverage.check_body(
                image,a,size,a+size,n,code,rs,literals[obj],targets,tls)
            assert status == 'match', (hex(a),n,status,why)
        total += size
        fields += len(rs)
    print('XML',len(ADDRESSES),'functions,',total,'bytes,',fields,'address fields, 5 virtual tables and 10 character tables')


def run_xml_test():
    tools = link_xp2.TOOLS
    src = Path(__file__).resolve().with_name('windows_xml.cpp')
    env = dict(os.environ, WINEPREFIX=str(tools/'wine'), WINEDEBUG='-all', WINEARCH='win64',
               LIB=';'.join(run.w(str(p)) for p in [link_xp2.VC,link_xp2.UCRT,link_xp2.SDK]))
    wine = '/usr/lib/wine/wine64'
    with tempfile.TemporaryDirectory() as temp:
        obj = run.w(str(Path(temp)/'xml.obj'))
        exe = Path(temp)/'xml.exe'
        subprocess.run([run.CL,*run.FL,'/DAU=3','/Fo'+obj,run.w(str(src))],check=True)
        subprocess.run([wine,tools/'vc/bin/amd64/link.exe','/nologo','/OPT:REF',
                        '/OUT:'+run.w(str(exe)),obj,*[run.w(str(p)) for p in link_xp2.RUNTIME]],
                       env=env,check=True)
        subprocess.run([wine,exe],env=env,check=True)


if __name__ == '__main__':
    check()
    run_xml_test()
