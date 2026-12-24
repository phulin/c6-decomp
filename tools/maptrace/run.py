#!/usr/bin/env python3
"""Compare the C++ map scripts with the Lua ones, in the stock engine.

Launches the pinned game once with trace.c attached. Just before it generates
the map, the game forks one Lua child and one C++ child for each case. Both
record every random draw, every map change and the finished map. This prints
the first difference for each case and exits 1 if there is any.

The launch goes through c6-native-arena's benchmark.py, which holds the
engine lock. Traces that differ stay in the output directory; do not commit
them.
"""
import argparse
import concurrent.futures
import difflib
import hashlib
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys
import time

ROOT = pathlib.Path(__file__).resolve().parents[2]
HERE = pathlib.Path(__file__).resolve().parent
ASSETS = pathlib.Path(os.environ.get('C6_LINUX_ASSETS', ROOT.parent / 'c6-assets-linux'))
ARENA = pathlib.Path(os.environ.get('C6_NATIVE_ARENA', ROOT.parent / 'c6-native-arena'))
CORE = ASSETS / 'libGameCore_XP2.so'
CORE_SHA = 'a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa'
OPTIONS = ('world_age', 'temperature', 'rainfall', 'sea_level', 'resources', 'start')
FIXTURE_SEED = 917431


def make_hash(text):
    """GameCore::MakeHash: an inverted CRC-32."""
    import zlib
    return ~zlib.crc32(text.encode()) & 0xffffffff


def run(command, **options):
    result = subprocess.run([str(part) for part in command], text=True, capture_output=True, **options)
    if result.returncode:
        sys.exit(f'failed: {" ".join(map(str, command))}\n{result.stdout}{result.stderr}')
    return result.stdout


def symbols(path, *options):
    return [line.split() for line in run(['nm', *options, path]).splitlines()]


def build_trace(output):
    run(['cc', '-shared', '-fPIC', '-O2', '-Wall', '-Wextra', '-Werror', HERE / 'trace.c', '-o', output / 'trace.so'])
    exported = {row[-1] for row in symbols(CORE, '-D', '--defined-only')}
    text = run(['cc', '-E', '-P', HERE / 'trace.c'])
    text = re.sub(r'"\s*"', '', text)
    # SetMapSize is the host's.
    wrong = [name for name in re.findall(r'"(_ZN\w+)"', text) if name not in exported and 'SetMapSize' not in name]
    if wrong:
        sys.exit('trace.c names symbols the game does not export:\n' + '\n'.join(wrong))


def build_port(output):
    """Build port.so, which may only need what the game exports."""
    objects = output / 'objects'
    objects.mkdir()
    ninja = ROOT / 'target/cpp/reconstruction.ninja'
    if not ninja.exists():
        sys.exit('configure target/cpp first; see AGENTS.md')
    compiler = re.search(r'^compiler = (.*)$', ninja.read_text(), re.M)[1].split()
    sources = sorted((ROOT / 'src/Host/Scripting/Maps').glob('*.cpp')) + [HERE / 'port.cpp']

    def compile_source(source):
        target = objects / (source.stem + '.o')
        # As a DLL, EASTL puts a header before each block and lets the game's
        # own vector code, which has none, replace half of the port's.
        run([*compiler, '-UEASTL_DLL', '-DEASTL_DLL=0', '-O1', '-fPIC', '-fvisibility-inlines-hidden', '-c', source, '-o', target], cwd=ROOT)
        return target

    with concurrent.futures.ThreadPoolExecutor(min(6, os.cpu_count() or 1)) as pool:
        built = list(pool.map(compile_source, sources))

    exported = {row[-1] for row in symbols(CORE, '-D', '--defined-only')}
    needed = {row[-1] for path in built for row in symbols(path, '-u')}
    # Clang 6 calls complete-object constructors (C1); the game exports the
    # identical base-object ones (C2).
    stubs = ['.text']
    for name in sorted(needed - exported):
        base = re.sub(r'C1(?=E)', 'C2', name)
        if base != name and base in exported:
            stubs += [f'.globl {name}', f'.hidden {name}', f'{name}: jmp {base}@PLT']
    stubs.append('.section .note.GNU-stack,"",@progbits')
    (objects / 'stubs.S').write_text('\n'.join(stubs) + '\n')
    libraries = ROOT / 'target/clang6/root/usr/lib/llvm-6.0/lib'
    if not (libraries / 'libc++.a').exists():
        libraries = next((ROOT / 'target/clang6/root').rglob('libc++.a')).parent
    # Memory passes between the port and the game, so new and delete must both
    # be the game's.
    archives = []
    for name in ('libc++.a', 'libc++abi.a'):
        archives.append(shutil.copy(libraries / name, objects / name))
        members = run(['ar', 't', archives[-1]]).split()
        run(['ar', 'd', archives[-1], *{'new.cpp.o', 'stdlib_new_delete.cpp.o'}.intersection(members)])
    port = output / 'port.partial.so'
    run(['cc', '-shared', '-o', port, *built, objects / 'stubs.S', *archives,
         '-Wl,--exclude-libs,ALL', '-lm', '-lpthread'])

    # The game also loads libstdc++, whose nothrow new calls the game's.
    libstdcxx = run(['cc', '-print-file-name=libstdc++.so.6']).strip()
    host = {row[-1].split('@')[0] for library in (ASSETS / 'Civ6', libstdcxx)
            for row in symbols(library, '-D', '--defined-only')}
    missing = [row[-1] for row in symbols(port, '-D', '-u')
               if '@' not in row[-1] and row[0] == 'U' and row[-1] not in exported | host]
    if missing:
        sys.exit('the game does not export:\n' + run(['c++filt', *missing]))
    port.rename(output / 'port.so')


def choose_cases(count):
    """The fixture's own game, then other seeds and options."""
    cases = [dict(name='fixture', seed=None, options={})]
    for index in range(1, count):
        # 1 to 3 are the choices and 4 is random; start has 1 to 3.
        options = {name: (index // (4 ** place if place < 3 else 1) + place) % 4 + 1
                   for place, name in enumerate(OPTIONS[:5])}
        options['start'] = index % 3 + 1
        cases.append(dict(name=f'case{index:03}', seed=FIXTURE_SEED + index * 7919, options=options))
    return cases


def write_config(path, port, cases, map_size):
    lines = [f'port {port}']
    if map_size:
        lines.append(f'mapsize {make_hash(map_size)}')
    for case in cases:
        for native in (0, 1):
            lines += [f'case {case["name"]}.{"cpp" if native else "lua"}', f'native {native}']
            if case['seed'] is not None:
                lines.append(f'seed {case["seed"]}')
            lines += [f'map {make_hash(name)} {value}' for name, value in case['options'].items()]
    path.write_text('\n'.join(lines) + '\n')


def launch(output, trace):
    if hashlib.sha256(CORE.read_bytes()).hexdigest() != CORE_SHA:
        sys.exit(f'{CORE} is not the pinned library')
    harness = ARENA / 'artifacts' / f'maptrace-{output.name}'
    if harness.exists():
        sys.exit(f'{harness} already exists; choose another output name')
    environment = dict(os.environ, C6_ARENA_LUA_TRACE_AUDIT=str(output / 'trace.so'),
                       C6_ARENA_LUA_TRACE_OUTPUT=str(trace))
    command = ['python3', 'tools/benchmark.py', '--runtime', 'native', '--rounds', '1', '--policy-seed', '1',
               '--production-pool', 'basic', '--profile', 'timing', '--native-camp', '--trace-rng', '--snapshot',
               '--trace-crash', '--build-cache', 'ccache', '--output', str(harness)]
    # The game ends inside map generation, so benchmark.py always reports a
    # failure here. The traces say whether the run worked.
    with (output / 'launch.log').open('w') as log:
        return subprocess.run(command, cwd=ARENA, env=environment, stdout=log, stderr=subprocess.STDOUT).returncode


def compare(trace, case, keep):
    """The number of matching lines, and None or a description of the first difference."""
    paths = [trace.with_name(f'{trace.name}.{case["name"]}.{side}') for side in ('lua', 'cpp')]
    texts = []
    for path in paths:
        if not path.exists():
            return 0, f'{path.name} is missing'
        texts.append(path.read_text(errors='replace').splitlines())
    lua, cpp = texts
    for index, (expected, actual) in enumerate(zip(lua, cpp)):
        if expected != actual:
            break
    else:
        index = min(len(lua), len(cpp))
        if len(lua) == len(cpp):
            if not lua or lua[-1] != 'complete':
                return index, 'both traces end early'
            if 'result 1' not in lua:
                return index, 'both generators failed'
            if not keep:
                for path in paths:
                    path.unlink()
            return index, None
    first = max(0, index - 4)
    detail = difflib.unified_diff(lua[first:index + 6], cpp[first:index + 6], 'lua', 'c++', lineterm='', n=20)
    return index, f'first difference at line {index + 1} of {len(lua)}\n' + '\n'.join(detail)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--output', type=pathlib.Path, required=True, help='new directory for traces')
    parser.add_argument('--cases', type=int, default=16, help='maps to compare, at most 128')
    parser.add_argument('--only', nargs='+', metavar='NAME', help='run just these, such as fixture or case027')
    parser.add_argument('--map-size', help='a MapSizeType such as MAPSIZE_STANDARD, instead of MAPSIZE_DUEL')
    parser.add_argument('--keep', action='store_true', help='keep traces that match, about 15 MB each')
    parser.add_argument('--build-only', action='store_true', help='build both libraries and stop')
    arguments = parser.parse_args()
    if not 1 <= arguments.cases <= 128:
        parser.error('--cases must be from 1 to 128')
    output = arguments.output.resolve()
    output.mkdir(parents=True)
    build_trace(output)
    if arguments.build_only:
        build_port(output)
        return 0

    trace = output / 'trace'
    cases = choose_cases(arguments.cases)
    if arguments.only:
        cases = [case for case in choose_cases(128) if case['name'] in arguments.only]
        if len(cases) != len(set(arguments.only)):
            parser.error('--only names an unknown case')
    write_config(output / 'trace.config', output / 'port.so', cases, arguments.map_size)
    started = time.monotonic()
    # The game takes longer to reach map generation than the port to build.
    with concurrent.futures.ThreadPoolExecutor(1) as pool:
        launched = pool.submit(launch, output, trace)
        build_port(output)
        status = launched.result()
    summary = trace.read_text().splitlines() if trace.exists() else []
    if not summary or summary[-1] != 'complete':
        print('\n'.join(summary))
        sys.exit(f'the game did not reach the end of its cases (status {status}); see {output / "launch.log"}')
    for line in summary[:-1]:
        if line.startswith('error') or not line.endswith(' status 0'):
            print(line)

    results = []
    for case in cases:
        matched, difference = compare(trace, case, arguments.keep)
        results.append(dict(case, matched_lines=matched, difference=difference))
        print(f'{case["name"]}: {difference or f"{matched} lines match"}')
    different = sum(result['difference'] is not None for result in results)
    (output / 'results.json').write_text(json.dumps(dict(map_size=arguments.map_size or 'MAPSIZE_DUEL',
        seconds=round(time.monotonic() - started, 1), cases=results), indent=2) + '\n')
    print(f'{len(results) - different} of {len(results)} maps match')
    return 1 if different else 0


if __name__ == '__main__':
    sys.exit(main())
