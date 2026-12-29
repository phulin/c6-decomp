"""Build C++ sources and compare Clang 6 objects against Linux XP2.

Run from this checkout, e.g. python3 -B tools/xp2/xp2.py linmatch Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.cpp --diff GetGoldToBalance
The default counts strong definitions. --weak includes each emitted weak copy,
so the totals are per definition, not unique addresses in the original image.
"""
import argparse
from collections import Counter
from pathlib import Path
import re
import shlex
import subprocess
import sys

import lin
import xp2scope

ROOT = Path(lin.D)
BUILD = Path(lin.R) / 'lin' / 'match'
tools = Path(lin.D) / 'tools'
sys.path[:0] = [str(tools / 'reconstruction'), str(tools)]
from inventory import IMAGE, MODULE
from host_audit import EXECUTABLE_SHA256
from match_diff import difference
from match_elf import Image, Object, compare, host_symbols, linked_aliases


def compile_sources(sources, jobs):
    """Use the include paths and the reconstruction O1-dwarf profile."""
    BUILD.mkdir(parents=True, exist_ok=True)
    flags = [*lin.B, '-O1', '-fno-strict-aliasing', '-g']
    command = shlex.join(flags).replace('$', '$$')
    lines = [
        'rule clang6',
        f'  command = {command} -MD -MF $out.d -c $in -o $out',
        '  depfile = $out.d',
        '  deps = gcc',
        '  description = Clang 6 $in',
    ]
    for source in sources:
        path = source.replace('$', '$$').replace(' ', '$ ').replace(':', '$:')
        lines.append(f'build {path}.o: clang6 {ROOT}/src/{path} | {lin.B[0]}')
    (BUILD / 'build.ninja').write_text('\n'.join(lines) + '\n')
    return subprocess.run(['ninja', '--quiet', '-j', str(jobs)], cwd=BUILD,
                          stdout=sys.stderr).returncode


def check_object(image, aliases, source, weak, diff, totals):
    obj = Object(BUILD / (source + '.o'))
    symbols = [s for group in obj.functions.values() for s in group
               if s.info >> 4 == 1 or (weak and s.info >> 4 == 2)]
    print(source)
    if not symbols:
        return
    names = subprocess.check_output(['c++filt'], input=''.join(s.name+'\n' for s in symbols),
                                    text=True).splitlines()
    for s, name in zip(symbols, names):
        targets = image.functions.get(s.name, ())
        if len(targets) != 1 or len(obj.functions[s.name]) != 1:
            status = 'ambiguous' if targets else 'absent'
            print('-', status, name)
        else:
            target, = targets
            if target.value in xp2scope.LINUX:
                continue
            result = compare(image, target, obj, s, aliases)
            status = result.status if target.info == s.info else 'binding'
            print(hex(target.value), status, name)
            if diff and diff.search(name) and status not in ('exact', 'relocated'):
                print(difference(result, target.value, image.labels))
        totals[status] += 1


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('sources', nargs='+', help='C++ paths relative to src/')
    parser.add_argument('-j', type=int, default=6)
    parser.add_argument('--diff', type=re.compile, help='show differences for matching demangled names')
    parser.add_argument('--weak', action='store_true', help='also check weak definitions')
    args = parser.parse_args()
    files = []
    for name in args.sources:
        source = (ROOT / 'src' / name.removeprefix('src/')).resolve()
        if not source.is_relative_to(ROOT / 'src') or source.suffix != '.cpp' or not source.is_file():
            parser.error(f'expected a source under src/: {name}')
        files.append(str(source.relative_to(ROOT / 'src')))
    files = list(dict.fromkeys(files))
    if compile_sources(files, args.j):
        return 1
    image = Image(IMAGE, MODULE, BUILD / 'units')
    aliases = linked_aliases(image, host_symbols(IMAGE.parent / 'Civ6', EXECUTABLE_SHA256))
    totals = Counter()
    for source in files:
        check_object(image, aliases, source, args.weak, args.diff, totals)
    print('files', len(files), 'matching', totals['exact'] + totals['relocated'],
          'of', totals.total(), dict(totals))
    return 0


if __name__ == '__main__':
    sys.exit(main())
