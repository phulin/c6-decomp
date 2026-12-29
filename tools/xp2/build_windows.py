"""Build all VS2015 objects and check the set of inputs against Linux."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
import json
import os
from pathlib import Path
import subprocess
import sys

import build_linux
import run
import winunits

BUILD = Path(run.R) / 'obj6'
EASTL = run.ROOT / 'target/reconstruction/EASTL-3.05.02/source'
EASTL_UNITS = ('allocator_eastl', 'fixed_pool', 'hashtable', 'red_black_tree', 'string')


def eastl_objects():
    # Compile the pinned implementation against the same headers and flags as XP2.
    BUILD.mkdir(exist_ok=True)
    sources = [EASTL / (name + '.cpp') for name in EASTL_UNITS]
    paths = [BUILD / (name + '.obj') for name in EASTL_UNITS]
    stamp = BUILD / 'eastl.inputs'
    digest = winunits.dh([str(p) for p in sources])
    if (not stamp.exists() or stamp.read_text() != digest
            or not all(p.exists() and p.stat().st_size for p in paths)):
        stamp.unlink(missing_ok=True)
        subprocess.run([run.CL, *run.FL,
                        '/Fo' + run.w(str(BUILD) + '/'), *(run.w(str(s)) for s in sources)],
                       check=True)
        stamp.write_text(digest)
    return paths


def check_sources(regular, large):
    files = Counter(f for group in [*regular.values(), *large.values()] for f in group)
    expected = build_linux.sources()
    expected = expected.union(p.relative_to('src').as_posix() for p in Path('src/Host/Windows').rglob('*.cpp'))
    extra = sorted(set(files) - expected)
    missing = sorted(expected - set(files))
    repeated = sorted(f for f, count in files.items() if count > 1)
    if extra or missing or repeated:
        raise ValueError(f'Windows coverage: {missing=} {extra=} {repeated=}')
    return len(files)


def regular_build(jobs):
    subprocess.run([sys.executable, '-B', 'pch.py'], check=True)
    subprocess.run([sys.executable, '-B', 'ub.py', BUILD.name],
                   env=dict(os.environ, J=str(jobs)), check=True)


def large_build(key, files, digest):
    target = BUILD / f'_unit_{key}.cpp.obj'
    stamp = target.with_suffix('.inputs')
    if target.is_file() and target.stat().st_size and stamp.exists() and stamp.read_text() == digest:
        print(key, len(files), 'current', flush=True)
        return
    source = Path(run.R) / f'_u_{key}9.cpp'
    source.write_text(''.join(f'#include "{file}"\n' for file in files))
    temporary = str(target) + '.new'
    try:
        _, rc, log, elapsed = run.run(source.name, temporary)
        print(key, len(files), 'rc', rc, round(elapsed), 's', flush=True)
        if rc != 0:
            raise RuntimeError(log[-3000:] + f'\nSee {temporary}.log')
        os.replace(temporary, target)
        stamp.write_text(digest)
    finally:
        source.unlink(missing_ok=True)


def objects(regular):
    cache = json.loads((BUILD / 'hash.json').read_text())
    expected = {BUILD / f'{key}.cpp.obj' for key in regular}
    for key in regular:
        expected.update(BUILD / f'{name}.cpp.obj' for name in cache[key][1])
    expected.update(BUILD / f'_unit_{key}.cpp.obj' for key in ('def', 'all'))
    missing = [p for p in expected if not p.exists() or not p.stat().st_size]
    if missing:
        raise RuntimeError(f'missing objects: {missing}')
    return sorted(expected)


def build(jobs):
    regular = winunits.regular_units()
    large = winunits.large_units()
    count = check_sources(regular, large)
    BUILD.mkdir(exist_ok=True)
    run.LIM = 7000
    with ThreadPoolExecutor(3) as pool:
        tasks = [pool.submit(regular_build, jobs)]
        for key, members in large.items():
            digest = winunits.dh(['src/' + f for f in members])
            tasks.append(pool.submit(large_build, key, members, digest))
        for task in tasks:
            task.result()
    files = objects(regular)
    print(f'Windows built {count} sources in {len(files)} objects', flush=True)
    return sorted(files + eastl_objects())


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('-j', type=int, default=8)
    build(parser.parse_args().j)
