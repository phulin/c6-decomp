"""Compare XP2 gossip descriptions, including their text keys and Localization calls.

Internal game calls are checked separately by the full Windows tracker.
"""
from pathlib import Path
import sys

import build_windows
import cmp
import cmp2
import winrefs
import winunits


def check(target, methods, literals, addresses):
    _, _, locations, image, _ = cmp.locate(target)
    imports = winrefs.imports(Path(cmp.DLL[target]), image)
    starts = set()
    for name, code, relocs in methods:
        rva, = addresses[name]
        location = locations[rva]
        options = location if isinstance(location, tuple) else (location,)
        start, = [a for a in options
                  if cmp.mask(image[a:a+len(code)], relocs) == cmp.mask(code, relocs)]
        issues = winrefs.check_body(image, start, code, relocs, literals, imports)
        for kind, symbol in issues:
            if kind != 'unresolved' or symbol.startswith(('__imp_', '??_C@')):
                raise AssertionError(f'{target} {name} {kind} {symbol}')
        if not any(literals.get(symbol, b'').startswith(b'LOC_GOSSIP_')
                   for _, _, symbol, _, _ in relocs):
            raise AssertionError(f'{name} missing gossip text key')
        starts.add(start)
    if len(starts) != len(methods) or len(starts) < 41:
        raise AssertionError(f'{target} expected distinct descriptions, got {len(starts)}')
    print(target, len(starts), 'descriptions matched instructions, keys and imports')


if __name__ == '__main__':
    source = 'Civ6/Src/GameCore/XP2/Common/Game_Gossip_OccurrenceHandlers.parts/ProjectData.cpp'
    unit, = [key for key, files in winunits.regular_units().items() if source in files]
    obj = build_windows.BUILD / (unit + '.cpp.obj')
    methods = [(n, c, r) for n, c, r, _ in cmp.objfuncs(obj)[1]
               if n.startswith('?GetDescription@?$OccurrenceInstance@')]
    literals = cmp2.lits(obj)
    addresses = cmp.loadmap()[0]
    check('new', methods, literals, addresses)
