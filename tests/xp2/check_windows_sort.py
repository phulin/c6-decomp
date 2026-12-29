"""Replay the VS2015 sort specializations, including all recursive calls."""
from pathlib import Path
import sys

import cmp
import wincoverage
import winregistrations
import winsymbols

# Match each caller's element type first. Several 274-byte sort drivers
# have identical instructions, and differ only in the helpers they call.
ROLES = ('Sort_unchecked1', 'Partition_by_median_guess_unchecked',
         'Guess_median_unchecked', 'Insertion_sort_unchecked',
         'Make_heap_unchecked', 'Sort_heap_unchecked', 'Med3_unchecked',
         'Pop_heap_hole_by_index', 'Push_heap_by_index', 'Move_backward_unchecked1')
OBJECTS = 'PEAV?$shared_ptr@VIModifierObject@GameEffects@@@std@@_J'
SIGNED = (0x449a40, 0x16d0c0, 0x16c8e0, 0x252d50, 0x252e00, 0x253420)
SORTS = [
    ('Area_Container', 'PEAH_JV<lambda_', (0x274a0, 0x271d0, 0x26ee0, 0x27030, 0x270e0, 0x27370)),
    ('Configuration_Game_Resolver', 'PEAI_JU?$less', (0x166b90, 0x1667a0, 0x166030, 0x166600, 0x1666b0, 0x166a60)),
    ('Context_Achievements', 'PEAH_JU?$less', SIGNED),
    ('Game_VictoryManager', 'PEAW4TeamTypes', SIGNED),
    ('Game_Capabilities', 'PEAVInstance@Capabilities', (0x47fd0, 0x47cb0, 0x47910, 0x47ab0, 0x47b60, 0x47e80)),
    ('Game_NameManager', 'PEAPEAV?$BasicT', (0x230330, 0x22fa80, 0x22f270, 0x22f4b0, 0x22f670, 0x230010)),
    ('Emergency_Manager', 'PEAV?$tuple@W4PlayerTypes', (0x195b60, 0x1957f0, 0x195330, 0x1955a0, 0x1956c0, 0x1959f0)),
    ('Player_Culture', 'PEAVGovernmentSlot', (0x271a50, 0x2715c0, 0x271170, 0x271250,
                                              0x271410, 0x271900, 0x271530, None, 0x2717f0)),
    ('Player_Resources', 'PEAUAvailableResource', (0x31a170, 0x319880, 0x318eb0, 0x319150, 0x3193d0, 0x319fa0)),
    ('Player_Resources', 'PEAUCityHousingLevel', (0x31a290, 0x319a50, 0x319070, 0x319220,
                                                 0x319520, 0x31a0f0, 0x319780, 0x319db0, 0x319ed0)),
    ('Tag_Repository', 'PEAV?$tuple@II', (0x603a20, 0x6035e0, 0x602f30, 0x603010,
                                         0x603400, 0x603970, 0x603550, 0x603840)),
    ('_unit_all', 'PEAPEBVScoringLineItem', (0x927050, 0x9254d0, 0x921370, 0x9242a0, 0x924b60, 0x926c30)),
    ('_unit_all', OBJECTS+'U?$less', (0x927170, 0x9256b0, 0x921510, 0x924370, 0x924c90,
                                     0x926d90, 0x924e90, 0x925c10, 0x925f80, 0x924ff0)),
    ('_unit_all', OBJECTS+'VDynamicModifierComparator', (0x927290, 0x9258f0, 0x9215f0, 0x924530,
                                                        0x924d90, 0x926ef0, 0x924f00, 0x925dc0,
                                                        0x9260f0, 0x924ff0)),
]
EXTERNAL = {
    '??RPreviousGovernmentPolicySort@Player@GameCore@@': 0x2795f0,
    '?GetPolicyDefinitions@Definitions@GameCore@@': 0x7d1320,
    '?Get@Economic@Rules@GameCore@@': 0x370f30,
    '?GetAmenitiesNeeded@Instance@Economic@Rules@GameCore@@': 0x370f40,
}


def check(folder=Path('obj6'), suffix='.cpp.obj'):
    dll = Path(cmp.DLL['new'])
    image = winregistrations.pd.load(dll)[0]
    imports = winsymbols.pe_symbols(dll, image)[0]
    inventory = wincoverage.inventory()
    checked = {}
    last_unit = None
    for unit, element, addresses in SORTS:
        if unit != last_unit:
            funcs = {n:(c,rs) for n,c,rs,_ in cmp.objfuncs(folder/(unit+suffix))[1]
                     if n.startswith('??$_')}
            last_unit = unit
        roots = [n for n in funcs if n.startswith('??$_Sort_unchecked1@'+element)]
        assert roots, (unit, element)
        roles = {role:a for role,a in zip(ROLES, addresses) if a is not None}
        for root in roots:
            targets = {'__imp_memmove':imports['__imp_memmove'][0]}
            pending = [root]
            methods = {}
            while pending:
                n = pending.pop()
                if n in targets:
                    continue
                if not n.startswith('??$_'):
                    targets[n], = [a for prefix,a in EXTERNAL.items() if n.startswith(prefix)]
                    continue
                a = roles[n[4:].split('@')[0]]
                targets[n] = a
                methods[n] = a
                pending.extend(r[2] for r in funcs[n][1])
            assert set(methods.values()) == set(roles.values()), root
            for n,a in methods.items():
                c,rs = funcs[n]
                size = inventory[a][-1]
                result = wincoverage.check_body(image,a,size,a+size,n,c,rs,{},targets,None)
                assert result[0]=='match', (n,hex(a),result)
                checked[a] = size,len(rs)
    print('Sorting',len(checked),'functions,',sum(s for s,_ in checked.values()),
          'bytes,',sum(f for _,f in checked.values()),'address fields')


if __name__ == '__main__':
    check()
