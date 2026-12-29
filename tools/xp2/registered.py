"""Measure the original data/ports.tsv registrations in the XP2 object build."""
import argparse
from collections import defaultdict
from pathlib import Path

import build_linux
import match_linux
import match


def group_rows(units, rows):
    """Map source paths to their containing object without changing any registration."""
    owners = {match.ROOT / 'src' / src: unit for unit, members in units.items() for src in members}
    groups = defaultdict(list)
    seen, symbols = set(), set()
    for row in rows:
        addr = int(row['rva'], 16)
        source = match.ROOT / row['output']
        if addr in seen or not row['linkage'] or row['linkage'] in symbols or source not in owners:
            raise ValueError(f"invalid registration {row['rva']} in {source}")
        seen.add(addr)
        symbols.add(row['linkage'])
        groups[owners[source]].append(row)
    return groups


def check(image, obj, aliases, row):
    try:
        original, symbol = match.identify(image, obj, int(row['rva'], 16), row['linkage'])
    except ValueError:
        return 'missing', False
    obj.needs_common_text = False
    result = match.compare(image, original, obj, symbol, aliases)
    retry = match.needs_unsplit(obj, result)
    if retry and obj.common_text is not None:
        if match.short_tail_jump(result):
            result = match.verify_short_tail(image, obj.common_text, original, result, aliases) or result
        else:
            result = obj.verified_text.get(original, result)
    return result.status, retry


def measure(folder, jobs):
    """Run the same symbol, alias and short-jump checks as match.py --all."""
    args = argparse.Namespace(all=True, calibrate=False, file=None, catalog=False)
    units = build_linux.groups()
    groups = group_rows(units, match.select(args))
    match_linux.CACHE.mkdir(parents=True, exist_ok=True)
    image = match.Image(match.IMAGE, match.MODULE, build_linux.BUILD / 'units')
    host = match.host_symbols(match.IMAGE.parent / 'Civ6', match.EXECUTABLE_SHA256)
    aliases = match.linked_aliases(image, host)
    objects = {unit: match_linux.read_object(folder / (unit + '.o')) for unit in units}
    # candidate_aliases looks up ABI peers by registered source path. Several
    # sources can share the same object after restoring the DWARF layout.
    sources = {match.ROOT / r['output']: objects[unit] for unit, rows in groups.items() for r in rows}
    aliases.update(match.candidate_aliases(args, image, groups, {**objects, **sources}, 'O1-dwarf', aliases))
    results = {}
    pending = defaultdict(list)
    for unit, rows in groups.items():
        obj = objects[unit]
        obj.common_text = None
        for row in rows:
            status, retry = check(image, obj, aliases, row)
            results[row['rva']] = [status, row['linkage'], unit + '.o']
            if retry:
                pending[unit].append(row)
    if pending:
        build_linux.build(jobs, list(pending), common_text=True)
        for unit, rows in pending.items():
            obj = objects[unit]
            path = build_linux.BUILD.with_name('common') / (unit + '.o')
            obj.common_text = match_linux.read_object(path)
            obj.verified_text = match.verified_text(image, obj.common_text, aliases)
            for row in rows:
                results[row['rva']][0] = check(image, obj, aliases, row)[0]
    # Keep the original owner test. A copy in a different object explains a
    # failed registration but does not silently change which copy we tested.
    missing = {r[1] for r in results.values() if r[0] == 'missing'}
    other = defaultdict(list)
    for unit, obj in objects.items():
        for name in missing.intersection(obj.functions):
            other[name].append(unit + '.o')
    for status in results.values():
        if status[0] == 'missing':
            status.append([name for name in other[status[1]] if name != status[2]])
    return results


if __name__ == '__main__':
    import track
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--objects', type=Path, default=build_linux.BUILD)
    parser.add_argument('--save', type=Path, required=True)
    parser.add_argument('-j', type=int, default=5)
    args = parser.parse_args()
    results = measure(args.objects, args.j)
    print(match.summarize([dict(status=r[0]) for r in results.values()]))
    track.save(args.save, results)
