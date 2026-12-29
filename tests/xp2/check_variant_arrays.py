"""Check the array and string SetVariant overloads in the built Windows objects.

The linker combines identical bodies across types. Check each method at its
own virtual table slot so a shared address cannot hide a missing overload.
"""
from pathlib import Path
import struct
import sys

import build_windows
import cmp
import winrefs
import winunits

# XP2 RVAs in the order TypedVariantMap, TypedVariantVectorMap.
TABLES = {'new': (0xabf080, 0xabf918)}
# MSVC encodes the pointed-to element type between PEB and the unsigned count.
ELEMENTS = ('M', '_K', '_J', 'I', 'H', '_N', 'E', 'D', '_S')


def check(target, methods):
    _, strong, _, image, _ = cmp.locate(target)
    # Only the UTF-16 string overload calls out for its length.
    targets = {'??$impl_strlen@_S@Details@Platform@@YA_KPEB_S@Z': {strong[0x915760]}}
    starts = set()
    for kind, name, table in zip((2, 3), ('TypedVariantMap', 'TypedVariantVectorMap'), TABLES[target]):
        def entry(slot):
            return struct.unpack_from('<Q', image, table + slot * 8)[0] - 0x180000000

        # Slot 1 returns the container type.
        start = entry(1)
        if image[start:start+6] != b'\xb8' + struct.pack('<I', kind) + b'\xc3':
            raise AssertionError(f'{target} {name} virtual table changed')
        suffixes = [element + 'I' for element in ELEMENTS] + ['_S', 'D']
        for slot, suffix in enumerate(suffixes, 23):
            symbol = f'?SetVariant@{name}@Data@@UEAAPEAVTypedVariant@2@IPEB{suffix}@Z'
            code, relocs = methods[symbol]
            start = entry(slot)
            if not code.endswith(b'\xc3') or winrefs.check_body(image, start, code, relocs, {}, targets):
                raise AssertionError(f'{target} {symbol} differs at {start:#x}')
            starts.add(start)
    print(target, len(suffixes) * 2, 'array and string setters matched at', len(starts), 'addresses')


if __name__ == '__main__':
    unit, = [key for key, files in winunits.regular_units().items() if 'Data/TypedVariantMap.cpp' in files]
    obj = build_windows.BUILD / (unit + '.cpp.obj')
    methods = {name: (code, relocs) for name, code, relocs, _ in cmp.objfuncs(obj)[1]}
    for target in TABLES:
        check(target, methods)
