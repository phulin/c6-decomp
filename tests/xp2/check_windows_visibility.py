"""Check player bounds in map visibility, city commands and city operations."""
from pathlib import Path
import sys

import cmp
import wincoverage
import winregistrations

METHODS = {
    'Player_Visibility_Manager': {
        '?GetRevealedImprovementType@Manager@Visibility@': 0x35b4a0,
        '?GetRevealedResourceType@Manager@Visibility@': 0x35b520,
        '?GetRevealedRouteType@Manager@Visibility@': 0x35b5a0,
        '?GetVisibility@Manager@Visibility@': 0x35b620,
        '?IsVisibleToAnyHuman@Manager@Visibility@': 0x35bcf0,
        '?IsVisibleToAnyPlayer@Manager@Visibility@': 0x35bdc0,
        '?IsVisibleToNonOwner@Manager@Visibility@': 0x35be60,
        '?IsVisibleToPlayerOfCivLevel@Manager@Visibility@': 0x35bf10,
    },
    'Export_CityCommands': {
        '?CanStart@CityCommands@Exports@': 0x58eae0,
        '?Request@CityCommands@Exports@': 0x58ed10,
    },
    'Export_CityOperations': {
        '?CanStart@CityOperations@Exports@': 0x58f390,
        '?Request@CityOperations@Exports@': 0x58f590,
    },
}

# Identical lookup and message destruction methods share code in XP2.
TARGETS = {
    '??0CityCommand@Messages@': 0x33c40,
    '??0CityOperation@Messages@': 0x34070,
    '??1CityCommand@Messages@': 0x3a300,
    '??1CityOperation@Messages@': 0x3a300,
    '?BroadcastMessage@Manager@Messages@': 0x366b0,
    '?Edit@Manager@Commands@City@': 0x13a10,
    '?Edit@Manager@Player@': 0x306b80,
    '?Find@Cities@Player@': 0x2c4360,
    '?Find@Districts@Player@': 0x2c4360,
    '?Get@Manager@Commands@City@': 0x13a10,
    '?Get@Manager@Operations@City@': 0x141e0,
    '?GetCityID@Instance@District@': 0x1915e0,
    '?GetInstance@Manager@Player@Cache@': 0xbf4d0,
    '?GetLevel@Instance@Player@': 0x2f7f20,
    '?GetPlayer@Globals@Context@': 0x44f00,
    '?Init@CityCommand@Messages@': 0x33f70,
    '?Init@CityOperation@Messages@': 0x34450,
    '?IsHuman@Instance@Player@': 0x2f9820,
    '?IsVisible@Instance@Visibility@Player@Map@': 0x358010,
}


def check(folder=Path('obj6')):
    image = winregistrations.pd.load(cmp.DLL['new'])[0]
    inventory = wincoverage.inventory()
    count = total = fields = 0
    for unit, methods in METHODS.items():
        funcs = cmp.objfuncs(folder / (unit+'.cpp.obj'))[1]
        for key, address in methods.items():
            (name, code, refs, _), = [f for f in funcs if f[0].startswith(key)]
            targets = {}
            for _, _, target, _, _ in refs:
                targets[target], = [p for prefix,p in TARGETS.items() if target.startswith(prefix)]
            size = inventory[address][-1]
            status, why = wincoverage.check_body(
                image, address, size, address+size, name, code, refs, {}, targets, None)
            assert status == 'match', (name,status,why)
            count += 1
            total += len(code)
            fields += len(refs)
    print('Player bounds',count,'functions,',total,'bytes,',fields,'address fields')


if __name__ == '__main__':
    check()
