"""Build all non-host XP2 sources with Clang 6. Use a fixed compilation unit manifest."""
import argparse
import json
import re
from pathlib import Path
import shlex
import subprocess

import lin

ROOT = Path(lin.R)
BUILD = ROOT / 'lin' / 'xp2'
FLAGS = [*lin.B, '-O1', '-fno-strict-aliasing', '-g']
HOST_OWNED = {'CivTech/Libs/String/Common/String_Tokenizer.cpp'}


def sources(*, windows=False):
    root = ROOT / 'src'
    # Host scripts run in the separate scripting tools. Windows host services
    # in Host/Windows are linked into the DLL and stay in its source set.
    paths = (p.relative_to(root) for p in root.rglob('*.cpp'))
    return {path.as_posix() for path in paths
            if not path.is_relative_to('Host/Scripting')
            and not any(part.startswith('_') for part in path.parts)
            and (windows or path.as_posix() not in HOST_OWNED)
            and (windows or 'Windows' not in path.parts
                 or path.as_posix() == 'Civ6/Src/GameCore/XP2/Windows/CvGameCoreDLL.cpp')}


def groups():
    files = sources()
    units = {}
    manifest = json.loads((ROOT / 'linux-units.json').read_text())
    for filename, members in manifest.items():
        name = filename.removesuffix('.cpp').replace('/', '_')
        if not members or name in units or not name.replace('_', '').isalnum():
            raise ValueError(f'invalid unit: {filename}')
        if len(members) > 1:
            combined = ROOT / 'src/Aspyr/Public/Mac/GameCore/AutoGen' / filename
            if re.findall(r'^#include "(.+\.cpp)"$', combined.read_text(), re.M) != members:
                raise ValueError(f'compiled members differ from linux-units.json: {filename}')
        for source in members:
            if source not in files:
                raise ValueError(f'missing or duplicate source in linux-units.json: {source}')
            files.remove(source)
        units[name] = members
    if files:
        raise ValueError(f'add new sources to linux-units.json: {sorted(files)}')
    return units


def update(path, contents):
    if not path.exists() or path.read_text() != contents:
        path.write_text(contents)


def build(jobs, selected=(), *, common_text=False):
    units = groups()
    if selected:
        missing = set(selected) - units.keys()
        if missing:
            raise ValueError(f'unknown Linux units: {sorted(missing)}')
    output = BUILD.with_name('common') if common_text else BUILD
    output.mkdir(parents=True, exist_ok=True)
    flags = [f for f in FLAGS if not common_text or f != '-ffunction-sections']
    command = shlex.join(flags).replace('$', '$$')
    lines = [
        'rule clang6',
        f'  command = {command} -MD -MF $out.d -c $in -o $out',
        '  depfile = $out.d',
        '  deps = gcc',
        '  description = Clang 6 $in',
    ]
    for name, members in sorted(units.items(), key=lambda item: -len(item[1])):
        source = (members[0] if len(members) == 1 else
                  f'Aspyr/Public/Mac/GameCore/AutoGen/{name}.cpp')
        lines.append(f'build {name}.o: clang6 {ROOT / "src" / source} | {lin.B[0]}')
    update(output / 'build.ninja', '\n'.join(lines) + '\n')
    subprocess.run(['ninja', '-k', '0', '-j', str(jobs), *(n + '.o' for n in selected)], cwd=output, check=True)
    return units


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('-j', type=int, default=8)
    parser.add_argument('--unit', action='append', default=[], help='compile just this object stem')
    args = parser.parse_args()
    build(args.j, args.unit)
