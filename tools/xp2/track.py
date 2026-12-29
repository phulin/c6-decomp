"""Build both XP2 targets, verify link diagnostics and compare named snapshots."""
import argparse
from collections import Counter
import gzip
import hashlib
import json
from pathlib import Path
import re
import tempfile

import build_linux
import build_windows
import cmp
import link_xp2
import match_linux
import match_windows
import registered
import xp2scope

REPORTS = Path('matches')
WINDOWS_TARGET = 'new'


def digest(paths):
    h = hashlib.sha256()
    for path in map(Path, paths):
        h.update(path.name.encode() + b'\0' + match_linux.sha(path).encode())
    return h.hexdigest()


def save(path, data, replace=False):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        tmp = Path(f.name)
        with gzip.GzipFile(fileobj=f, mode='wb', compresslevel=2) as stream:
            stream.write(json.dumps(data, separators=(',', ':')).encode())
    try:
        if replace:
            tmp.replace(path)
        else:
            path.hardlink_to(tmp)
    finally:
        tmp.unlink(missing_ok=True)


def read(path):
    with gzip.open(path) as f:
        return json.load(f)


def inputs():
    """Detect edits while the two toolchains are running."""
    sources = [Path(f) for f in ('../../data/ports.tsv', 'havokscript.tsv', 'linux-units.json', 'units.json',
                                  'windows-effects.txt', 'shim.h', 'linshim.h', 'lin.py', 'run.py')]
    for folder in ('src', 'stl', 'eastl', 'eabase'):
        sources.extend(p for p in Path(folder).rglob('*') if p.is_file()
                       and not (p.parent == Path('src') and p.name.startswith('_')))
    return {p: p.stat().st_mtime_ns for p in sources}


def run_target(platform, jobs):
    linux = platform == 'linux'
    if linux:
        units = build_linux.build(jobs)
        paths = [build_linux.BUILD / (key + '.o') for key in units]
        refs = [match_linux.IMAGE, match_linux.IMAGE.parent / 'Civ6']
        tools = ['match_linux.py', 'xp2scope.py', 'havokscript.tsv', 'extended_elf.py', 'linmatch.py',
                 'registered.py', 'build_linux.py', 'linux-units.json', '../../data/ports.tsv', match_linux.tools / 'reconstruction/match.py',
                 match_linux.tools / 'reconstruction/match_elf.py']
        products = ['XP2.a', 'libGameCore_XP2.so', 'extra-imports.txt']
    else:
        paths = build_windows.build(jobs)
        refs = [cmp.MP, cmp.DLL[WINDOWS_TARGET], Path(cmp.S) / 'al2.pkl']
        tools = ['match_windows.py', 'cmp.py', 'cmp2.py', 'winrefs.py', 'winsymbols.py',
                 'winregistrations.py', Path(cmp.S) / 'pd.py',
                 '_pch0.obj', *link_xp2.DEPENDENCIES, *link_xp2.RUNTIME]
        symbols = REPORTS / 'windows-symbols.sqlite'
        products = ['XP2.lib', 'link.log', 'unresolved.txt', symbols.resolve()]
    key = {'objects': digest(paths), 'reference': digest(refs),
           'tools': digest([*tools, 'link_xp2.py'])}
    cache = REPORTS / (platform + '.cache.gz')
    if cache.exists() and all((paths[0].parent / f).is_file() for f in products):
        previous = read(cache)
        if previous['key'] == key and (linux or previous.get('symbol_map') == match_linux.sha(symbols)):
            print(platform, 'unchanged objects, references and comparison tools', flush=True)
            return previous
    if linux:
        unresolved = link_xp2.linux(paths)
        results = {'registered': registered.measure(build_linux.BUILD, jobs),
                   'linux': match_linux.measure(paths, min(6, jobs))}
    else:
        unresolved = link_xp2.windows(paths)
        results = {WINDOWS_TARGET: match_windows.measure(paths, WINDOWS_TARGET)}
    data = dict(key=key, count=len(paths), results=results, unresolved=unresolved)
    if not linux and symbols.is_file():
        data['symbol_map'] = match_linux.sha(symbols)
    save(cache, data, replace=True)
    return data


def metrics(target, rows):
    def addresses(test):
        return {key for key, row in rows.items() if test(row)}

    scores = {'present': addresses(lambda r: r[0] != 'missing')}
    if target in ('linux', 'registered'):
        scores['matched'] = addresses(lambda r: r[0] in ('exact', 'relocated'))
    else:
        scores['candidate'] = addresses(lambda r: r[0] not in ('missing', 'different'))
        scores['anchored'] = addresses(lambda r: r[0] == 'anchored')
        scores['candidate without flagged call'] = addresses(lambda r: len(r) > 5 and not r[5])
    return scores


def changes(target, old, new):
    if old.keys() != new.keys():
        raise ValueError(f'{target} reference addresses changed')
    if target == 'registered' and any(old[a][1] != new[a][1] for a in old):
        raise ValueError('Linux registration symbols changed')
    previous = metrics(target, old)
    for metric, now in metrics(target, new).items():
        yield metric, len(now), sorted(now - previous[metric]), sorted(previous[metric] - now)


def windows_link_scope(missing, manifest=Path('windows-exclusions.tsv')):
    """Classify exact MSVC names. Keep unrecognized diagnostics visible."""
    header, *rows = manifest.read_text().splitlines()
    if header != 'Area\tSymbol':
        raise ValueError(f'{manifest} has an unexpected header')
    excluded = {}
    for row in rows:
        area, symbol = row.split('\t')
        if symbol in excluded or not symbol or area not in ('World Builder', 'Major civilization AI', 'UI'):
            raise ValueError(f'invalid exclusion in {manifest}: {row}')
        excluded[symbol] = area
    counts = Counter()
    for diagnostic in missing:
        _, sep, name = diagnostic.rpartition(' (')
        symbol = name[:-1] if sep and name.endswith(')') else diagnostic
        area = 'HavokScript' if symbol in xp2scope.WINDOWS_SYMBOLS else 'in scope'
        counts[excluded.get(symbol, area)] += 1
    return counts


def report(data, baseline):
    losses = False
    for platform, run in data.items():
        before = baseline[platform] if baseline else run
        if before['key']['reference'] != run['key']['reference'] and not (
                platform == 'windows' and 'old' in before['results'] and
                # Pre-migration snapshots hashed all inputs into a single digest.
                before['key']['reference'] == digest([cmp.MP, *cmp.DLL.values(), Path(cmp.S) / 'al2.pkl']) and
                run['key']['reference'] == digest([cmp.MP, cmp.DLL[WINDOWS_TARGET], Path(cmp.S) / 'al2.pkl'])):
            raise ValueError(f'{platform} target binaries or map changed')
        if before['key']['tools'] != run['key']['tools']:
            print(platform, 'comparison inputs changed, review deltas')
        old, new = set(before['unresolved']), set(run['unresolved'])
        print(platform, run['count'], 'objects,', len(new), 'link issues,',
              len(new - old), 'new,', len(old - new), 'resolved')
        if platform == 'windows':
            counts = windows_link_scope(new)
            remaining = counts.pop('in scope', 0)
            print(f'  {remaining} missing in scope, {sum(counts.values())} excluded', dict(counts))
        losses |= bool(new - old)
        details = [f'new link issue\t{s}' for s in sorted(new - old)]
        details += [f'resolved link issue\t{s}' for s in sorted(old - new)]
        if 'registered' in before['results'] and 'registered' not in run['results']:
            raise ValueError('Linux registration results missing')
        for target, rows in run['results'].items():
            if target == 'registered':
                matched = metrics(target, rows)['matched']
                moved = sum(1 for r in rows.values() if r[0] == 'missing' and len(r) > 3 and r[3])
                print(f'Linux registered {len(matched):,} / {len(rows):,}, {moved:,} emitted elsewhere')
                if target not in before['results']:
                    print('Previous snapshot predates registration tracking')
                    continue
            prev = before['results'][target]
            label = 'Linux whole library' if target == 'linux' else target
            print(label, len(rows), 'addresses', dict(Counter(r[0] for r in rows.values())))
            for metric, count, gained, lost in changes(target, prev, rows):
                print(f'  {metric} {count:,} (+{len(gained)} -{len(lost)})')
                losses |= bool(lost)
                for sign, keys, source in [('-', lost, prev), ('+', gained, rows)]:
                    for addr in keys:
                        _, name, owner, *_ = source[addr]
                        details.append(f'{target}\t{metric}\t{sign}{addr}\t{owner}\t{name}'
                                       f'\t{prev[addr][0]} -> {rows[addr][0]}')
        if baseline:
            (REPORTS / (platform + '.diff')).write_text(''.join(line+'\n' for line in details))
    return losses


def snapshot(name):
    if not re.fullmatch('[A-Za-z0-9_-]+', name):
        raise ValueError(f'invalid snapshot name {name!r}')
    return REPORTS / (name + '.json.gz')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('-j', type=int, default=8)
    parser.add_argument('--platform', choices=['linux', 'windows', 'both'], default='both')
    parser.add_argument('--save', help='create a new snapshot without replacing existing ones')
    parser.add_argument('--baseline', help='compare with this saved snapshot (default baseline)')
    parser.add_argument('--fail-on-regression', action='store_true')
    args = parser.parse_args()
    if args.j < 1:
        parser.error('-j must be positive')
    if args.save and snapshot(args.save).exists():
        parser.error(f'snapshot {args.save!r} already exists')
    baseline = None
    if args.baseline or not args.save or args.fail_on_regression:
        baseline = read(snapshot(args.baseline or 'baseline'))
    platforms = ['linux', 'windows'] if args.platform == 'both' else [args.platform]
    if baseline and not set(platforms) <= baseline.keys():
        parser.error('the chosen baseline does not cover all requested platforms')
    before = inputs()
    data = {platform: run_target(platform, args.j) for platform in platforms}
    if inputs() != before:
        raise RuntimeError('inputs changed during the build, rerun before saving a snapshot')
    lost = report(data, baseline)
    if args.save:
        save(snapshot(args.save), data)
        print('Saved', snapshot(args.save))
    if lost and args.fail_on_regression:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
