"""Incrementally compile the ordinary VS2015 sources in units.json."""
import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import json
import os
from pathlib import Path
import re

import run
from winunits import dh, regular_units


def uses_game_pch(source):
    # DataVariant sets its floating-point mode before its inline definitions.
    # The game PCH would have compiled them already, using the default mode.
    # XP2 GameCore entrypoints under Windows still use the game interfaces.
    path = Path(source)
    # The Platform library uses the SDK's locale definitions independently
    # of GameCore, including the char16_t ctype specialization.
    gamecore_windows = path.parts[:4] == ('Civ6', 'Src', 'GameCore', 'XP2')
    return not {'DataVariant', 'Platform'}.intersection(path.parts) and (
        'Windows' not in path.parts or gamecore_windows)


def compile_unit(directory, name, source):
    flags = []
    # Host services use Windows SDK and library headers independently of GameCore.
    if uses_game_pch(source):
        flags = ['/FI_pch0.hpp', '/Yu_pch0.hpp', '/Fp' + run.w(str(Path('_pch0.pch').resolve()))]
    target = directory / (name + '.cpp.obj')
    temporary = str(target) + '.new'
    _, status, log, _ = run.run(source, temporary, flags)
    if status != 0:
        print(f'{source} failed. See {temporary}.log\n{log[-800:]}', flush=True)
        return False
    os.replace(temporary, target)
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    parser.add_argument('pattern', nargs='?', default='.')
    args = parser.parse_args()
    run.LIM = 1500
    directory = args.directory.resolve()
    directory.mkdir(parents=True, exist_ok=True)
    selected = re.compile(args.pattern)
    units = {k: f for k, (f,) in regular_units().items() if selected.search(k)}
    if not units:
        parser.error('no matching units')
    header = Path('_pch0.hash').read_text()
    cache = directory / 'hash.json'
    old = json.loads(cache.read_text()) if cache.exists() else {}
    hashes = {k: (header if uses_game_pch(f) else '') + dh(['src/' + f, 'ub.py'])
              for k, f in units.items()}
    pending = [k for k in units if old.get(k) != hashes[k]
               or not (directory / (k + '.cpp.obj')).is_file()]
    print(f'Building {len(pending)} of {len(units)} objects', flush=True)
    failed = []
    with ThreadPoolExecutor(int(os.environ.get('J', '8'))) as pool:
        jobs = {pool.submit(compile_unit, directory, k, units[k]): k for k in pending}
        for count, job in enumerate(as_completed(jobs), 1):
            key = jobs[job]
            if job.result():
                old[key] = hashes[key]
            else:
                old.pop(key, None)
                failed.append(key)
            if count % 100 == 0:
                print(count, 'completed', flush=True)
                cache.write_text(json.dumps(old))
    cache.write_text(json.dumps(old))
    if failed:
        raise SystemExit('Failed units ' + ' '.join(sorted(failed)))


if __name__ == '__main__':
    main()
