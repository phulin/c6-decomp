"""Exercise the full ELF comparison against a one-byte change in a private copy."""
from pathlib import Path
import sys
import tempfile

import build_linux
import match_linux
import track


def main():
    root = build_linux.BUILD
    paths = [root / (name + '.o') for name in build_linux.groups()]
    before = track.read(track.REPORTS / 'linux.cache.gz')['results']['linux']
    address, row = next((a, r) for a, r in before.items()
                        if r[0] == 'exact' and r[3] == 'strong'
                        and (root / r[2]).stat().st_size < 500000)
    original = root / row[2]
    obj = match_linux.Object(original)
    other = match_linux.ExtendedObject(original)
    for field in ('sections', 'functions', 'locals', 'constants', 'initialized',
                  'bss', 'vtables', 'relro_objects', 'relocations'):
        if getattr(obj, field) != getattr(other, field):
            raise AssertionError(f'ELF readers disagree on {field}')
    symbol, = obj.functions[row[1]]
    index = obj.sections[symbol.section].offset + symbol.value
    with tempfile.TemporaryDirectory(dir=root) as tmp:
        copy = Path(tmp) / original.name
        data = bytearray(obj.data)
        data[index] ^= 1
        copy.write_bytes(data)
        paths[paths.index(original)] = copy
        after = match_linux.measure(paths, 4)
    for metric, _, gained, lost in track.changes('linux', before, after):
        expected = [address] if metric == 'matched' else []
        if gained or lost != expected:
            raise AssertionError(f'{metric} gained {gained[:5]}, lost {lost[:5]}')
    print(f'Detected one loss in {original.name} at {address} {row[1]}')


if __name__ == '__main__':
    main()
