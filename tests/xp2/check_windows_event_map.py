"""Verify the XP2 event stream lookup and the vector copy it calls."""
from pathlib import Path
import sys

import wincoverage
from winreview import read
import winregistrations
import cmp
import winsymbols

# These event producers use different node types but share one implementation.
CALLERS = (
    0x6d470,0x6e5e0,0x6f420,0x7cc10,0x8c140,0x8c200,0x90df0,0x91640,0x91760,
    0x92a40,0x92b90,0x95720,0x9ac20,0x9c490,0x9d5c0,0xb3d50,0xb6d60,0xb8320,
    0xb84a0,0xb8580,0xbbab0,0xbc290,0xbca60,0xbcf70,0xc0940,0xc1ec0,0xc2de0,
    0xc45e0,0xc66e0,0xc9d00,0xcb570,0xcbc40,0xce0b0,0xcece0,0xd2300,0xd2950,
)
LOOKUP = '??A?$vector_map@IPEAU?$BlockAllocatorEventStreamNodePolicy@'


def check():
    image = winregistrations.pd.load(cmp.DLL['new'])[0]
    inventory = wincoverage.inventory()
    targets = {'??_U@YAPEAX_KPEBDHI1H@Z':0x994970, '?deallocate@allocator@eastl@@QEAAXPEAX_K@Z':0x36e20}
    # Determine the template argument from the producer's relocation. The
    # caller itself is checked separately in the full coverage run.
    owners = {int(row[0],16):(row[5],row[6]) for row in read(wincoverage.REPORT,'coverage.csv')}
    seen = set()
    bodies = {}
    for site in CALLERS:
        owner,producer = owners[site]
        assert owner.startswith('Cache_') and 'EventStream' in owner
        methods = {n:(c,rs) for n,c,rs,_ in cmp.objfuncs(Path('obj6')/owner)[1]}
        c,rs = methods[producer]
        assert len(c)==inventory[site][-1] and cmp.mask(c,rs)==cmp.mask(image[site:site+len(c)],rs),hex(site)
        field, = [r for r in rs if r[2].startswith(LOOKUP)]
        assert winsymbols.decode(image,site,c,field,None).address==0xcdfb0
        seen.add(field[2])
        bodies.update(methods)
    assert len(seen)==len(CALLERS)
    for name in sorted(seen):
        c,rs = bodies[name]
        call, = rs
        insert = call[2]
        assert insert.startswith('?DoInsertValue@?$vector@U?$pair@I')
        for n,a in [(insert,0x2f78c0),(name,0xcdfb0)]:
            code,relocs = bodies[n]
            size = inventory[a][-1]
            result = wincoverage.check_body(image,a,size,a+size,n,code,relocs,{},targets,None)
            assert result[0]=='match',(hex(a),n,result)
            targets[n] = a
    print('Event stream vector map',len(seen),'specializations, two shared bodies,',len(CALLERS),'call sites')


if __name__=='__main__':
    check()
