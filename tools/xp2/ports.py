"""Refresh the XP2 source registrations from the compiled definitions."""
import argparse
from collections import Counter, defaultdict
import csv
from functools import cache
import io
from pathlib import Path
import re
import subprocess

import build_linux
from workspace import ROOT, DATA

LINUX = ROOT / 'data/ports.tsv'
WINDOWS = DATA / 'windows-ports.tsv'
FIELDS = ('rva', 'output', 'evidence', 'linkage')
WINDOWS_FIELDS = (*FIELDS, 'name', 'object', 'name_evidence')
SOURCE_ROWS = {'native', 'inline', 'included'}
WEAK = {'inline', 'source-inline', 'included', 'defaulted'}


def read(path):
    with path.open() as stream:
        records = csv.DictReader(stream, delimiter='\t')
        expected = WINDOWS_FIELDS if path == WINDOWS else FIELDS
        if tuple(records.fieldnames) != expected:
            raise ValueError(f'unexpected columns in {path}')
        return list(records)


def render(rows, fields=FIELDS):
    addresses, symbols = set(), set()
    out = io.StringIO()
    writer = csv.DictWriter(out, fields, delimiter='\t', lineterminator='\n')
    writer.writeheader()
    for row in sorted(rows, key=lambda r: int(r['rva'], 16)):
        addr, name = int(row['rva'], 16), row['linkage']
        # Only a DLL address uniquely identifies a Windows entry. Local
        # functions may repeat a symbol, and some have only a display name.
        invalid = not row['name'] if fields == WINDOWS_FIELDS else not name or name in symbols
        if addr in addresses or invalid:
            raise ValueError(f'ambiguous registration {row}')
        addresses.add(addr)
        symbols.add(name)
        writer.writerow(row)
    return out.getvalue()


def linux_definitions(folder, units, names):
    paths = {str(folder / (unit + '.o')): unit for unit in units}
    copies = defaultdict(list)
    command = ['nm', '-A', '-P', '-g', '--defined-only', *paths]
    with subprocess.Popen(command, text=True, stdout=subprocess.PIPE) as proc:
        for line in proc.stdout:
            path, fields = line.split(': ', 1)
            name, kind, *_ = fields.split()
            if name in names and kind in ('T', 'W'):
                copies[name].append((kind, paths[path]))
    if proc.returncode:
        raise subprocess.CalledProcessError(proc.returncode, command)
    return copies


@cache
def mentions(path):
    return set(re.findall(r'\b(\w+)\s*\(', (ROOT / 'src' / path).read_text()))


def member(unit, files, method):
    """The path identifies a build unit. Prefer a member that calls the inline method."""
    if len(files) == 1:
        return files[0]
    callers = [f for f in files if method in mentions(f)]
    choices = callers or files
    return next((p for p in choices if Path(p).stem == unit), choices[0])


def caller_sources(anchors, edges):
    """Find the nearest caller with a known source in a multi-file build unit."""
    owners = dict(anchors)
    pending = list(owners)
    for name in pending:
        for callee in edges.get(name, ()):
            if callee not in owners:
                owners[callee] = owners[name]
                pending.append(callee)
    return owners


def refine_linux(rows, units, folder):
    import match_linux
    match_linux.CACHE.mkdir(parents=True, exist_ok=True)
    owners = {'src/' + src: unit for unit, files in units.items() for src in files}
    groups = defaultdict(list)
    for row in rows:
        groups[owners[row['output']]].append(row)
    for unit, group in groups.items():
        included = [r for r in group if r['evidence'] == 'included']
        if len(units[unit]) == 1 or not included:
            continue
        obj = match_linux.read_object(folder / (unit + '.o'))
        edges = {}
        for name, copies in obj.functions.items():
            edges[name] = [r.symbol.name for s in copies for r in obj.relocations.get(s.section, ())]
        paths = caller_sources({r['linkage']: r['output'] for r in group if r['evidence'] != 'included'}, edges)
        for row in included:
            row['output'] = paths.get(row['linkage'], row['output'])


def linux_rows(rows, units, copies):
    owners = {'src/' + src: unit for unit, files in units.items() for src in files}
    names = subprocess.run(['c++filt', '-p'], text=True, check=True, stdout=subprocess.PIPE,
                           input=''.join(r['linkage'] + '\n' for r in rows)).stdout.splitlines()
    for row, name in zip(rows, names, strict=True):
        previous = owners[row['output']]
        candidates = copies.get(row['linkage'], ())
        if not candidates:
            # A regression must never remove a row from the denominator.
            yield row
            continue
        strong = [u for t, u in candidates if t == 'T']
        if len(strong) > 1:
            raise ValueError(f"duplicate strong definition {row['linkage']}")
        # Keep an existing owner when possible. Otherwise take the first
        # emitting unit in archive order, independent of the match result.
        target = strong[0] if strong else next((u for _, u in candidates if u == previous), candidates[0][1])
        if target != previous:
            path = member(target, units[target], name.split('::')[-1])
            row = dict(row, output='src/' + path, evidence='native' if strong else 'included')
        elif not strong and row['evidence'] not in WEAK:
            row = dict(row, evidence='source-inline' if row['evidence'] == 'source' else 'inline')
        elif strong and row['evidence'] in WEAK:
            row = dict(row, evidence='native')
        yield row


def coff_functions(path):
    """Return external function names and whether the linker permits multiple definitions."""
    import struct
    data = path.read_bytes()
    big = data[:4] == b'\0\0\xff\xff'
    offset, count = struct.unpack_from('<II', data, 48 if big else 8)
    symbol = struct.Struct('<8sIiHBB' if big else '<8sIhHBB')
    strings = offset + count * symbol.size
    sections = {}
    functions = []
    while offset < strings:
        name, _, section, kind, storage, aux = symbol.unpack_from(data, offset)
        if section > 0 and storage == 3 and aux and kind == 0 and name.startswith(b'.text'):
            sections[section] = data[offset + symbol.size + 14]
        elif section > 0 and storage == 2 and kind == 0x20:
            if name.startswith(bytes(4)):
                start = strings + int.from_bytes(name[4:], 'little')
                name = data[start:data.index(0, start)]
            functions.append((name.rstrip(b'\0').decode('latin1'), section))
        offset += symbol.size * (1 + aux)
    for name, section in functions:
        if section in sections:
            # IMAGE_COMDAT_SELECT_NODUPLICATES is a strong /Gy function.
            yield name, sections[section] not in (0, 1)


def windows_units():
    import winunits
    regular = winunits.regular_units()
    units = {k + '.cpp.obj': members for k, members in regular.items()}
    units.update({'_unit_' + k + '.cpp.obj': v for k, v in winunits.large_units().items()})
    return units


def signature(text):
    """Normalize demangler spelling only. Do not collapse parameter types or overloads."""
    text = text.split('__cdecl ', 1)[-1].replace('(void)', '()').replace('std::__1::', 'std::')
    text = re.sub(r'\b(class|struct|enum|union) ', '', text)
    text = re.sub(r'(\d+)[uUlL]+\b', r'\1', text)
    return re.sub(r'\s+', '', text)


def linux_signatures(rows):
    symbols = ''.join(r['linkage'] + '\n' for r in rows)
    names = subprocess.run(['c++filt'], input=symbols, text=True, check=True,
                           stdout=subprocess.PIPE).stdout.splitlines()
    sources = defaultdict(list)
    for row, name in zip(rows, names, strict=True):
        if row['linkage'].endswith('D0Ev'):
            name = name.split('::~')[0] + "::\x60scalar deleting dtor'(unsigned int)"
        sources[signature(name)].append(row['output'].removeprefix('src/'))
    return sources


def windows_definitions(units, names, objects):
    definitions = defaultdict(dict)
    for obj in objects:
        if obj.name in units:
            for name, weak in coff_functions(obj):
                if name in names:
                    definitions[name][obj.name] = weak
    return definitions


def windows_rows(rows, names, known, definitions, units, sources, previous=()):
    """Use the 2024 address assignments independently of the comparison status."""
    import winsymbols
    registered = {r['rva']: r['linkage'] for r in previous}
    demangled = winsymbols.demangle(set(definitions))
    candidates = defaultdict(set)
    assigned = {}
    for row in rows:
        addr = int(row[0], 16)
        assigned[addr] = row[5], row[6]
        for symbol in {*names.get(addr, ()), row[6]}:
            if symbol in definitions and known.get(symbol, addr) == addr:
                candidates[symbol].add(addr)
    methods = defaultdict(set)
    for sig, files in sources.items():
        methods[sig.partition('(')[0]].update(files)
    by_address = defaultdict(list)
    for symbol, addresses in candidates.items():
        if len(addresses) != 1:
            continue
        addr, = addresses
        c_export = re.fullmatch(r'[A-Za-z_]\w*', symbol) and symbol in names.get(addr, ())
        if symbol not in demangled:
            if not c_export:
                continue
            # Plain C exports do not demangle. Their PE export name identifies
            # the target, while a unique strong definition in a one-source
            # object establishes its owner without guessing a C++ signature.
            strong = [obj for obj, weak in definitions[symbol].items() if not weak]
            if len(strong) != 1 or len(units[strong[0]]) != 1:
                continue
            obj = strong[0]
            by_address[addr].append((obj, symbol, 'src/' + units[obj][0], 'native'))
            continue
        cpp = demangled[symbol]
        # Ignore generated initializers, thunks, local functions and callbacks.
        if ('__cdecl ' not in cpp and not c_export) or ('\x60' in cpp and not symbol.startswith('??_G')):
            continue
        copies = definitions[symbol]
        strong = [obj for obj, weak in copies.items() if not weak]
        if len(strong) > 1:
            raise ValueError(f'duplicate strong Windows definition {symbol}')
        shared = sources.get(signature(cpp), ())
        # Weak registrations require a previously identified inline or
        # defaulted body. A template appearing in an object isn't sufficient.
        if not strong and len(shared) != 1:
            continue
        obj, label = assigned[addr]
        if strong:
            obj, = strong
        elif label != symbol or obj not in copies:
            continue
        members = units[obj]
        qualified = signature(cpp).partition('(')[0]
        method = qualified.split('::')[-1]
        options = set(shared).intersection(members)
        if not options and strong:
            options = methods[qualified].intersection(members)
        if len(options) == 1:
            source, = options
        elif len(members) == 1:
            source, = members
        else:
            mentions_method = [p for p in members if method in mentions(p)]
            if len(mentions_method) != 1:
                continue
            source, = mentions_method
        evidence = 'native' if strong else ('inline' if source in shared else 'included')
        by_address[addr].append((obj, symbol, 'src/' + source, evidence))
    for row in rows:
        choices = by_address[int(row[0], 16)]
        ordinary = [c for c in choices if c[3] == 'native']
        # A folded address can have several strong definitions under
        # different names. Follow an existing registration to its unique
        # defining file only when the DLL report also identifies that name.
        if ordinary and row[6] == registered.get(row[0]):
            ordinary = [c for c in ordinary if c[1] == row[6]]
        selected = ordinary or choices
        if len(selected) != 1:
            continue
        obj, symbol, source, evidence = selected[0]
        # A folded address can have a different representative after a
        # rebuild. Only the registered symbol can establish a new owner.
        if row[0] in registered and registered[row[0]] != symbol:
            print(f"Keeping {row[0]} registration {registered[row[0]]}, alternative {symbol}")
            continue
        # A focused build can move an inline definition back to its source
        # file. Follow the single strong definition of the same symbol.
        # Weak copies must still come from the object in the DLL report.
        direct_c_export = (re.fullmatch(r'[A-Za-z_]\w*', symbol)
                           and row[2] == symbol and symbol in names.get(int(row[0], 16), ()))
        if (row[6] != symbol and not direct_c_export) or (row[5] != obj and evidence != 'native'):
            continue
        yield dict(rva=row[0], output=source, evidence=evidence, linkage=symbol)


def windows(linux, focused, previous, focus_report=None):
    import winports
    import build_windows
    import winfocus
    import winunits
    _, _, _, rows, names, known, _, _ = winfocus.load()
    units = windows_units()
    objects = {p.name: p for p in build_windows.objects(winunits.regular_units())}
    for obj in focused:
        if obj.name not in objects:
            raise ValueError(f'unknown Windows object {obj}')
        objects[obj.name] = obj
    if focus_report:
        winports.overlay(rows, focus_report)
    symbols = {n for a in rows for n in names.get(a, ())}
    definitions = windows_definitions(units, symbols, objects.values())
    source_rows = [r for r in previous if r['evidence'] in SOURCE_ROWS]
    found = list(windows_rows(rows.values(), names, known, definitions, units,
                              linux_signatures(linux), source_rows))
    print('Windows candidates', len(found), dict(Counter(r['evidence'] for r in found)))
    selected = extend(source_rows, found)
    return winports.inventory(rows, names, known, units, definitions, selected, objects)


def windows_results(rows, hits, registrations, units, selected=()):
    """Require the specific registered object and linkage, even at folded addresses."""
    current = {r[0]: (r[5], r[6], r[1] == 'match') for r in rows}
    results = {}
    changed = {p for obj in selected for p in units.get(obj, ())}
    for r in registrations:
        addr, symbol = r['rva'], r['linkage']
        if addr not in current:
            raise ValueError(f'address outside Windows inventory {addr}')
        obj, actual, matched = current[addr]
        source = r['output'].removeprefix('src/')
        if source in changed:
            matched = any(source in units.get(o, ()) for o in hits.get((int(addr, 16), symbol), ()))
        else:
            matched = matched and symbol == actual and source in units.get(obj, ())
        results[addr] = [symbol, matched]
    return results


def record_windows(snapshot, rows, hits, selected=()):
    # Retain source-level regression checks for snapshots from before the
    # inventory included generated code. The DLL total already covers all rows.
    source = [r for r in read(WINDOWS) if r['evidence'] in SOURCE_ROWS]
    results = windows_results(rows, hits, source, windows_units(), selected)
    count = sum(matched for _, matched in results.values())
    print(f'Windows source subset {count:,} / {len(results):,}')
    snapshot['registered'] = results


def windows_delta(before, after):
    if 'registered' not in before:
        return set(), set()
    if 'registered' not in after:
        raise ValueError('Windows registration results missing')
    old, new = before['registered'], after['registered']
    # Restoring an out-of-line definition adds a source registration within
    # the same DLL inventory. No old entry may disappear or change linkage.
    if any(a not in new or new[a][0] != symbol for a, (symbol, _) in old.items()):
        raise ValueError('Windows registrations changed')
    previous = {a for a, (_, matched) in old.items() if matched}
    current = {a for a, (_, matched) in new.items() if matched}
    return current - previous, previous - current


def extend(previous, candidates):
    # Keep previously registered addresses even when the current compiler
    # fails to emit them. Never retarget a row to a different overload.
    by_addr = {r['rva']: r for r in previous}
    for row in candidates:
        addr = row['rva']
        if addr in by_addr and by_addr[addr]['linkage'] != row['linkage']:
            raise ValueError(f'conflicting Windows linkage at {addr}')
        by_addr[addr] = row
    return list(by_addr.values())


def update(path, rows, write):
    text = render(rows, WINDOWS_FIELDS if path == WINDOWS else FIELDS)
    if path.exists() and text == path.read_text():
        print(f'{path.name} unchanged')
    elif write:
        path.write_text(text)
        print(f'Updated {path.name}')
    else:
        raise SystemExit(f'{path} differs. Review the inputs and rerun with --write.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('platform', choices=['linux', 'windows'])
    parser.add_argument('--write', action='store_true', help='update the file instead of checking it')
    parser.add_argument('--objects', type=Path, help='directory of Linux object files')
    parser.add_argument('--focus', type=Path, nargs='+', default=[], help='replacement Windows objects')
    parser.add_argument('--focus-report', type=Path, help='CSV saved by winfocus for the replacement objects')
    args = parser.parse_args()
    if args.focus_report and not args.focus:
        parser.error('--focus-report requires --focus')
    if args.objects and args.platform != 'linux' or args.focus and args.platform != 'windows':
        parser.error('--objects is for Linux and --focus is for Windows')
    args.objects = args.objects or build_linux.BUILD
    rows = read(LINUX)
    if args.platform == 'linux':
        units = build_linux.groups()
        copies = linux_definitions(args.objects, units, {r['linkage'] for r in rows})
        updated = list(linux_rows([r.copy() for r in rows], units, copies))
        refine_linux(updated, units, args.objects)
        moved = sum(a['output'] != b['output'] for a, b in zip(rows, updated))
        print(f'{len(rows):,} registrations, {moved:,} moved, {len(rows)-len(copies):,} missing')
        update(LINUX, updated, args.write)
    else:
        current = read(WINDOWS) if WINDOWS.is_file() else []
        updated = windows(rows, args.focus, current, args.focus_report)
        print(f'{len(updated):,} in-scope addresses, {len(updated)-len(current):,} added')
        update(WINDOWS, updated, args.write)


if __name__ == '__main__':
    main()
