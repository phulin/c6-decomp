"""One row per in-scope 2024 DLL entry, including estimates and generated code."""
from collections import defaultdict
from functools import cache
from pathlib import Path
import re
import sqlite3

import cmp
from winreview import read
from workspace import DATA, ROOT


def overlay(rows, report):
    """Use the actual COFF name from the latest focused comparison."""
    for addr, obj, symbol, size, fields in read(report.parent, report.name):
        row = rows[int(addr, 16)]
        row[1] = 'match'
        row[5:9] = obj, symbol, size, fields


def unique(values):
    return next(iter(values)) if len(values) == 1 else ''


def hints(report, units):
    """Translate the review notes written before the source tree was restored."""
    paths = {p: p for members in units.values() for p in members}
    for old, current, *_ in read(DATA, 'source-layout.tsv'):
        paths[old.removeprefix('src/')] = current.removeprefix('src/')
    sources, objects = {}, {}
    for filename, col in [('evidence.csv', 4), ('source-audit.csv', 2),
                          ('reviewed.csv', 2), ('reconstructed.csv', 2)]:
        if not (report / filename).exists():
            continue
        for r in read(report, filename):
            addr, hint = r[0], r[col].removeprefix('src/')
            if hint in paths:
                sources[addr] = paths[hint]
            elif hint.endswith('.obj'):
                objects[addr] = hint
    return sources, objects


def original_objects():
    """The earlier map and callback owners are hints about files, never addresses."""
    by_symbol, by_address = defaultdict(set), defaultdict(set)
    for entries in cmp.loadmap()[2].values():
        for name, obj in entries:
            by_symbol[name].add(obj)
    creators = defaultdict(set)
    path = Path('matches/windows-names.sqlite')
    if path.exists():
        with sqlite3.connect(path.resolve().as_uri() + '?mode=ro', uri=True) as db:
            for addr, obj in db.execute('SELECT target, owner FROM slots JOIN lambda_tables USING(vtable)'):
                if obj:
                    by_address[addr].add(obj)
            for target, caller in db.execute(
                    'SELECT target, caller_rva FROM slots JOIN table_refs USING(vtable)'):
                creators[target].add(caller)
    return by_symbol, by_address, creators


def index_sources(members):
    """Identify an originating file within a combined object by type or identifier."""
    stems, identifiers = defaultdict(set), defaultdict(set)
    for p in members:
        stem = Path(p).stem
        parts = stem.split('_')
        for i in range(len(parts)):
            stems[''.join(parts[i:])].add(p)
        stems[stem].add(p)
        text = (ROOT / 'src' / p).read_text(errors='replace')
        text = re.sub(r'^\s*#include.*$', '', text, flags=re.M)
        for word in set(re.findall(r'\b[A-Za-z_]\w{4,}\b', text)):
            identifiers[word].add(p)
    return stems, identifiers


def infer_source(index, symbol, label):
    stems, identifiers = index
    # The first concrete template type usually owns a factory or registration.
    # Argument types do not identify the file containing a callback.
    if '<lambda_' in symbol or '<lambda_' in label:
        return ''
    # A deleting destructor has no ordinary method name. Its class
    # follows the ABI prefix directly. Short class names such as Met
    # can also be the first template argument of a factory.
    match = re.match(r'^(?:[?][?]_[GE]|[?]\w+@[?]\$\w+Factory@V)(\w+)@', symbol)
    if match:
        candidate = unique(stems.get(match[1], ()))
        if candidate:
            return candidate
    owner = symbol.split('@@', 1)[0] if symbol else label.partition('(')[0]
    words = re.findall(r'[A-Za-z_]\w{4,}', owner)
    for word in words:
        for prefix in ('__Eautoreg', '__Fautoreg', 'autoreg', '__E', '__F', 'V', 'U', ''):
            if word.startswith(prefix):
                candidate = unique(stems.get(word[len(prefix):], ()))
                if candidate:
                    return candidate
    for word in words:
        for key in (word, word[1:] if word.startswith(('V', 'U')) else ''):
            candidate = unique(identifiers.get(key, ()))
            if candidate:
                return candidate
    return ''


def related_sources(entries, objects, units, index, creators):
    """Trace generated methods back to callers and lambda owners in the same object."""
    by_object = defaultdict(list)
    for row in entries:
        if row['object'] in objects and len(units[row['object']]) > 1:
            by_object[row['object']].append(row)
    locations = {int(r['rva'], 16): r['output'] for r in entries if r['output']}
    for obj, rows in by_object.items():
        pending = [r for r in rows if not r['output'] and r['linkage']]
        if not pending:
            continue
        edges = defaultdict(set)
        # The full report and the replacement can spell the same lambda
        # differently. Keep the caller for each spelling.
        for path in sorted({objects[obj], Path('obj6') / obj}):
            for name, _, refs, _ in cmp.objfuncs(path)[1]:
                for _, _, target, _, _ in refs:
                    edges[name].add(target)
        owners = defaultdict(set)
        for r in rows:
            if r['output'] and r['linkage']:
                owners[r['linkage']].add(r['output'])
        # A callback can be registered in an unlisted helper. The owner of
        # that helper can still be visible in its qualified method name.
        for name, refs in edges.items():
            if name not in owners and any('<lambda_' in t for t in refs):
                source = infer_source(index(obj), name, '')
                if source:
                    owners[name].add('src/' + source)
        for _ in range(3):
            links = defaultdict(set)
            for caller, paths in owners.items():
                if len(paths) != 1:
                    continue
                for target in edges.get(caller, ()):
                    if target not in owners:
                        links[target].update(paths)
                    for token in re.findall(r'<lambda_[0-9a-f]+>', target):
                        links[token].update(paths)
            owners.update(links)
            for r in pending:
                if r['output']:
                    continue
                symbol = r['linkage']
                key = re.search(r'<lambda_[0-9a-f]+>', symbol)
                callers = creators.get(int(r['rva'], 16), ())
                source = unique({locations[a] for a in callers if a in locations
                                 and locations[a].removeprefix('src/') in units[obj]})
                source = source or unique(owners.get(symbol, ()))
                if not source and key:
                    source = unique(owners.get(key[0], ()))
                if source:
                    r.update(output=source, evidence='caller')
                    owners[symbol].add(source)


def matched_names(rows):
    """Replace an estimated C++ signature with the symbol that actually linked.

    Keep hand-reviewed names, DLL exports, and original lambda IDs. A
    matched symbol can be one of several aliases for the same address.
    """
    import winsymbols

    pending = {a:r[6] for a,r in rows.items()
               if r[1] == 'match' and r[3] in ('estimate', 'regional estimate', 'archive slot agreement')
               and '__cdecl ' in r[2] and '<lambda_' not in r[2] and '<lambda_' not in r[6]}
    signatures = winsymbols.demangle(set(pending.values()))
    return {a:signatures[n] for a,n in pending.items()
            if '__cdecl ' in signatures.get(n, '') and signatures[n] != rows[a][2]}


def inventory(rows, names, known, units, definitions, selected, objects):
    from wincoverage import REPORT
    import winsymbols
    matched = matched_names(rows)
    dedicated = {r['rva']: r for r in selected}
    # A nonmatching body can be an unrelated folded method from the
    # earlier layout. Prefer the full 2024 signature, including overloads.
    # The lambda IDs in an older DLL label can refer to a different
    # translation unit in the current build.
    candidates = {a for a, row in rows.items() if row[1] != 'match'
                  and row[0] not in dedicated and '__cdecl ' in row[2]
                  and '<lambda_' not in row[2] and '<lambda_' not in row[6]}
    labels = winsymbols.demangle({n for a in candidates for n in names.get(a, ())})
    sources, hints_by_addr = hints(REPORT, units)
    old, callbacks, creators = original_objects()
    owners = {p: obj for obj, members in units.items() for p in members}

    @cache
    def index(obj):
        return index_sources(units[obj])

    result = []
    for a, row in rows.items():
        addr, _, label, how, _, obj, symbol = row[:7]
        if a in matched:
            label, how = matched[a], 'matched symbol'
        if addr in dedicated:
            rec = dedicated[addr]
            obj = owners[rec['output'].removeprefix('src/')]
            result.append(dict(rec, name=label, object=obj, name_evidence=how))
            continue
        if a in candidates and labels.get(symbol) != label:
            exact = unique({n for n in names.get(a, ()) if labels.get(n) == label})
            if exact:
                copies = definitions.get(exact, {})
                if not symbol or len(copies) == 1:
                    symbol = exact
                    obj = unique(copies) or obj
        if not symbol:
            aliases = {s for s in names.get(a, ()) if s.startswith('?')}
            symbol = unique({s for s in aliases if known.get(s) == a}) or unique(aliases)
        source = sources.get(addr, '')
        if not obj:
            obj = (owners.get(source) or unique(definitions.get(symbol, {}))
                   or hints_by_addr.get(addr) or unique(callbacks[a]) or unique(old[symbol]))
            if obj and obj not in units:
                current = obj.removesuffix('.obj').replace(':', '_') + '.cpp.obj'
                if current in units:
                    obj = current
        if obj.startswith('DataVariant:Data_'):
            stem = obj.partition(':')[2].removesuffix('.obj')
            current = 'Host_Windows_' + stem + '.cpp.obj'
            if current in units:
                obj = current
        members = units.get(obj, ())
        if how == 'verified import jump':
            evidence = 'import'
        elif how == 'VS2015 runtime':
            evidence = 'runtime'
        elif source and (not members or source in members):
            evidence = 'review'
        elif len(members) == 1:
            source, = members
            evidence = 'unit'
        elif members:
            source = infer_source(index(obj), symbol, label)
            evidence = 'identifier' if source else 'object'
        else:
            source = ''
            evidence = 'object' if obj else 'name'
        result.append(dict(rva=addr, name=label, name_evidence=how, linkage=symbol,
                           output='src/' + source if source else '', object=obj, evidence=evidence))
    related_sources(result, objects, units, index, creators)
    fill_gaps(result)
    for row in result:
        if not row['output'] and row['object'] in units:
            # When only the combined unit is known, prefer its namesake
            # source over picking an arbitrary included member.
            stem = row['object'].removesuffix('.cpp.obj')
            main = unique([p for p in units[row['object']] if Path(p).stem == stem])
            if main:
                row.update(output='src/' + main, evidence='object estimate')
    return result


def fill_gaps(rows):
    """Use adjacent functions only when both sides agree on the object."""
    ordered = sorted(rows, key=lambda r: int(r['rva'], 16))
    start = None
    for i, row in enumerate(ordered):
        if not row['output']:
            continue
        if start is not None and start + 1 < i:
            left = ordered[start]
            obj = left['object']
            if obj and obj == row['object']:
                for entry in ordered[start+1:i]:
                    if entry['object'] and entry['object'] != obj:
                        break
                else:
                    for entry in ordered[start+1:i]:
                        entry.update(object=obj, evidence='nearby')
                        if left['output'] == row['output']:
                            entry['output'] = row['output']
        start = i
