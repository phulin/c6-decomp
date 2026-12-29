"""Verify Lua stack operations and typed fields against the latest XP2 exports."""
from pathlib import Path
import re
import sys

import cmp
import cmp2
import wincoverage
import winevidence
import winsymbols

# The PE names the public entry points, including all aliases for a body.
# The conversion and string assignment helpers are internal to XP2.
HELPERS = {
    '?hks_obj_topointer@@YAPEBXPEBUHksObject@@@Z': 0x98d200,
    '?set@?$_hks_rawsetslotv_translator@PEBD@hks@@SAXPEAUlua_State@@PEAVStructInst@2@IPEBDI2@Z': 0x990610,
    '?hksi_lua_pushlstring@@YAXPEAUlua_State@@PEBD_K@Z': 0xd760,
}
SETTINGS = {
    0x2c590, 0x6c0f0, 0x902e0, 0x902f0, 0xbc970, 0x215e30, 0x215ef0,
    0x57fc70, 0x956030, 0x98d030, 0x98d060, 0x98d080, 0x98d0b0,
    0x98d0d0, 0x98d170, 0x98d1c0, 0x98d1d0,
}
EXPECTED = SETTINGS | {
    0xd760, 0x98d620, 0x98d750, 0x98d880, 0x98e360, 0x98e490, 0x98e5c0,
    0x98e6f0, 0x98e820,
    0x98d1e0, 0x98d1f0, 0x98d200, 0x98d9a0, 0x98de40, 0x98df40, 0x98e050,
    0x98e160, 0x98e270, 0x98ed00, 0x98ee10, 0x98ef20, 0x98f030, 0x98f140,
    0x98f250, 0x98f370, 0x98f380, 0x98f510, 0x98f600, 0x98f6f0, 0x98f7c0,
    0x98f8b0, 0x98f970, 0x98fb00, 0x98fd60, 0x98fe10, 0x98fec0, 0x98ff70,
    0x9900c0, 0x990190, 0x990250, 0x990310, 0x9903d0, 0x990490, 0x9904a0,
    0x9904b0, 0x9904c0, 0x9904d0, 0x990540, 0x990550, 0x990560, 0x990570,
    0x9905a0, 0x9905b0, 0x9905c0, 0x9905d0, 0x9905e0, 0x9905f0, 0x990600,
}


def check():
    dll = Path(cmp.DLL['new'])
    image = winevidence.reg.pd.load(dll)[0]
    fixed, _, tls, lo, hi = winsymbols.pe_symbols(dll, image)
    known = {name: a for name, (a, _) in fixed.items()}
    exports = {name: a for name, a, _, _ in winevidence.exports(dll, image, lo, hi)}
    known.update(exports)
    known.update(HELPERS)
    inventory = wincoverage.inventory()
    checked, bodies = set(), {}
    for unit in ('Havok', 'HavokSlots', 'HavokSettings'):
        obj = Path(f'obj6/Host_Windows_Lua_{unit}.cpp.obj')
        public = {n.decode() for n in re.findall(rb'/EXPORT:([^\s\0]+)', obj.read_bytes())}
        assert public <= exports.keys(), public - exports.keys()
        pool = cmp2.lits(obj)
        for name, code, refs, _ in cmp.objfuncs(obj)[1]:
            a = known.get(name)
            if a not in EXPECTED:
                continue
            if name in exports:
                assert name in public, name
            size = inventory[a][-1]
            status, why = wincoverage.check_body(
                image, a, size, a + size, name, code, refs, pool, known, tls)
            assert status == 'match', (name, status, why)
            bodies[a] = len(code), len(refs)
            checked.add(name)
    assert bodies.keys() == EXPECTED, EXPECTED - bodies.keys()
    aliases = {n for n, a in exports.items() if a in EXPECTED
               and n.startswith(('?hks', '?lua', '??4Hks'))}
    aliases.update(n for n, a in exports.items() if a in SETTINGS and 'Settings@' in n)
    assert aliases <= checked, aliases - checked
    print('Lua stack, fields and settings', len(aliases), 'export names,', len(bodies), 'bodies,',
          sum(n for n, _ in bodies.values()), 'bytes,',
          sum(n for _, n in bodies.values()), 'address fields')


if __name__ == '__main__':
    check()
