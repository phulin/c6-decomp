"""Check XP2's string conversions including the three UTF table references."""
import csv
from pathlib import Path
import struct
import sys

import cmp
import cmp2
import wincoverage
import winregistrations
import winreplay


def check(folder):
    obj = folder / 'Platform_4DLLs_Platform_String.cpp.obj'
    image = winregistrations.pd.load(Path(cmp.DLL['new']))[0]
    pool = cmp2.lits(obj)
    tables = {
        '?offsetsFromFUTF8@UTF@Platform@@3PA_UA':
            struct.pack('<6I', 0, 0x3080, 0xe2080, 0x3c82080, 0xfa082080, 0x82082080),
        '?firstByteMark@UTF@Platform@@3PAEA': bytes((0, 0, 192, 224, 240, 248, 252)),
        '?bytesFromFUTF8@UTF@Platform@@3PADA':
            bytes(sum(b >= start for start in (192, 224, 240, 248, 252)) for b in range(256)),
    }
    addresses = {}
    for name, data in tables.items():
        assert pool[name] == data
        a = image.index(data)
        assert image.find(data, a + 1) == -1
        addresses[name] = a

    starts = {0x990de0, 0x990f60, 0x990fb0, 0x991000, 0x991070, 0x991130, 0x991300}
    with open('windows-ports.tsv') as f:
        functions = {r['linkage']: int(r['rva'], 16) for r in csv.DictReader(f, delimiter='\t')
                     if int(r['rva'], 16) in starts}
    assert set(functions.values()) == starts
    known = dict(functions, __ImageBase=0)
    checked = set()
    used = set()
    for n, code, refs, _ in cmp.objfuncs(obj)[1]:
        if n not in functions:
            continue
        a = functions[n]
        assert winreplay.bind(code, refs, a, None, {**known, **addresses}) == image[a:a+len(code)]
        args = image, a, len(code), a + len(code), n, code, refs
        assert wincoverage.check_body(*args, pool, known, None)[0] == 'match'
        for name in tables.keys() & {r[2] for r in refs}:
            damaged = bytearray(pool[name])
            damaged[-1] ^= 1
            status = wincoverage.check_body(*args, {**pool, name: damaged}, known, None)
            assert status == ('different literal', name)
            used.add(name)
        checked.add(a)
    assert checked == starts and used == tables.keys()
    print('Verified seven UTF conversions and all three lookup tables.')


if __name__ == '__main__':
    check(Path(sys.argv[1]) if len(sys.argv) > 1 else Path('obj6'))
