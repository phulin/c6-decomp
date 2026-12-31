"""Check selected VS2015 objects against XP2 without rebuilding the project."""
import argparse
import re
from collections import ChainMap, Counter, defaultdict
from pathlib import Path

import cmp
import cmp2
import track
import ports
import xp2scope
import winbindings as wb
import wincoverage as wc
import winreview as wr
import wincross
import wintypes
import winevidence as we
import winsymbols
from winnames import LAMBDA

ANONYMOUS = re.compile(r'\?A0x[0-9a-f]{8}')
FOCUS_BINDING_CORRECTION_VERSION = 1


def correct_legacy_bindings(state, image, mapping, names):
    """Migrate a pre-correction focus cache once, then persist the result."""
    version = state.get('binding_correction_version')
    if version == FOCUS_BINDING_CORRECTION_VERSION:
        return state['known'], set(state['layout'])
    if version is not None:
        raise ValueError(f'unsupported focus binding correction version: {version}')

    known = dict(state['known'])
    layout = set(state['layout'])
    corrected = wb.unchanged_methods(image, mapping, names, known, layout)
    known.update(corrected)
    layout.difference_update(corrected)
    state.update(known=known, layout=sorted(layout),
                 binding_correction_version=FOCUS_BINDING_CORRECTION_VERSION)
    track.save(wc.REPORT/'focus.json.gz', state, replace=True)
    return known, layout


def load():
    state = track.read(wc.REPORT/'focus.json.gz')
    dll = Path(cmp.DLL['new'])
    reports = [wc.REPORT/name for name in ('mapping.csv','coverage.csv')]
    if state['dll'] != track.match_linux.sha(dll) or state['reports'] != we.digest(reports):
        raise ValueError('DLL or inventory changed. Refresh with wincoverage.py --prepare-focus')
    image = we.reg.pd.load(dll)[0]
    tls = winsymbols.pe_symbols(dll,image)[2]
    names = defaultdict(set, {int(a,16):set(v) for a,v in state['names'].items()})
    local = {(int(a,16),n):v for a,n,v in state['local']}
    mapping = wc.inventory()
    rows = {int(r[0],16):r for r in wc.read(wc.REPORT,'coverage.csv') if not mapping[int(r[0],16)][2]}
    for a,r in rows.items():
        # A cached match for a folded SDK alias cannot prove the game method.
        if r[6] in xp2scope.WINDOWS_SYMBOLS:
            r[1] = 'no compiled candidate'
            r[5:] = ['', '', '0', '0', '']
        if r[6]:
            names[a].add(r[6])
    known, layout = correct_legacy_bindings(state, image, mapping, names)
    return image,tls,mapping,rows,names,known,layout,local


def lambda_ids(before, after):
    """Pair compiler-generated IDs by their complete use in two builds of one object.

    Match complete lambda definitions, including code and every relocation.
    For an enclosing function, require the same named owner and ordered
    references. Other instructions in that function can change independently.
    The ID is only a key for finding candidates, never a substitute for RTTI.
    """
    def index(bodies):
        uses = defaultdict(Counter)
        defined = {key for n, *_ in bodies for key in LAMBDA.findall(n)}
        for n, code, refs, section in bodies:
            symbols = [n, *(r[2] for r in refs)]
            if not any('<lambda_' in s for s in symbols):
                continue
            # A COFF symbol's offset in a different section can change
            # when other globals move. The linker uses the symbol and the
            # addend in code. Only local offsets belong to this function.
            signature = (section, code, tuple(LAMBDA.sub('<lambda>', s) for s in symbols),
                         tuple((off, kind, value if local else None, local)
                               for off, kind, _, value, local in refs))
            if '<lambda_' not in n and all(key in defined for s in symbols for key in LAMBDA.findall(s)):
                # A changed inline operation can move every subsequent call
                # in the owner. Keep the targets, addends and their order.
                signature = (section, None, signature[2],
                             tuple((code[off:off+4], kind, value if local else None, local)
                                   for off, kind, _, value, local in refs))
            for i, symbol in enumerate(symbols):
                for j, key in enumerate(LAMBDA.findall(symbol)):
                    uses[key][signature, i, j] += 1
        by_use = defaultdict(set)
        for key, counts in uses.items():
            by_use[frozenset(counts.items())].add(key)
        return wb.unique(by_use)

    old, new = index(before), index(after)
    return {old[sig]: new[sig] for sig in old.keys() & new.keys() if old[sig] != new[sig]}


def anonymous_ids(before, after):
    """MSVC encodes the path in the name of an anonymous namespace.

    Require a unique pairing by the complete set of decorated definitions
    and references in one compilation unit. Code and targets are still
    compared separately, including any changed definitions.
    """
    def index(bodies):
        symbols = defaultdict(set)
        for name, _, refs, _ in bodies:
            for symbol in (name, *(r[2] for r in refs)):
                for key in ANONYMOUS.findall(symbol):
                    symbols[key].add(cmp.norm(symbol))
        groups = defaultdict(set)
        for key, names in symbols.items():
            groups[frozenset(names)].add(key)
        return wb.unique(groups)

    old, new = index(before), index(after)
    return {old[s]: new[s] for s in old.keys() & new.keys() if old[s] != new[s]}


def renamed_candidates(objects, names, known, layout, local):
    """Preserve independently known positions when MSVC changes a generated ID."""
    possible = defaultdict(set)
    for path in objects:
        original = Path('obj6') / path.name
        if original.is_file() and not path.samefile(original):
            before, after = cmp.objfuncs(original)[1], cmp.objfuncs(path)[1]
            for pair in (lambda_ids, anonymous_ids):
                for old, new in pair(before, after).items():
                    possible[old].add(new)
    ids = wb.unique(possible)
    counts = Counter(ids.values())
    if not ids:
        return

    def translate(symbol):
        def sub(match):
            new = ids.get(match[0])
            return new if new and counts[new] == 1 else match[0]
        return ANONYMOUS.sub(sub, LAMBDA.sub(sub, symbol))

    for n, a in list(known.items()):
        if ('<lambda_' in n or '?A0x' in n) and not n.startswith('??_R0'):
            new = translate(n)
            if new != n and new not in known:
                known[new] = a
                if n in layout:
                    layout.add(new)
    for a, candidates in names.items():
        for n in list(candidates):
            if '<lambda_' not in n and '?A0x' not in n:
                continue
            new = translate(n)
            if new != n:
                candidates.add(new)
                if (a, n) in local:
                    local.setdefault((a, new), {translate(t): p for t, p in local[a, n].items()})


def check(image, tls, mapping, rows, names, known, layout, local, funcs, pools,
          verified_objects=None, copies=None, preferred=None):
    ends = dict(zip(mapping,list(mapping)[1:]+[len(image)]))

    def matches():
        for a,r in rows.items():
            for n in sorted(names.get(a,())):
                if n in xp2scope.WINDOWS_SYMBOLS or known.get(n,a)!=a:
                    continue
                targets = ChainMap(known,local.get((a,n),{}))
                for (code,rs),obj in funcs.get(n,{}).items():
                    status,_ = wc.check_body(image,a,int(r[4]),ends[a],n,code,rs,pools[obj],targets,tls)
                    if status=='match':
                        yield a,n,code,rs,obj

    verified = {a for a,r in rows.items() if r[1]=='match' and r[6] and r[8]=='0' and r[4]==r[7]}
    wb.reviewed_methods(mapping,funcs,names)
    known.update(wb.getter_aliases(image,mapping,funcs,known,verified))
    forwarders = wb.forwarding_aliases(image, mapping, funcs, names, known, layout)
    known.update(forwarders)
    layout.difference_update(forwarders)
    wb.body_addresses(image,tls,mapping,funcs,pools,names,known,layout)
    # Use the same two-independent-caller check as the whole DLL.
    wb.shared_references(image,tls,mapping,funcs,pools,names,known)
    wb.body_addresses(image,tls,mapping,funcs,pools,names,known,layout)
    # Older objects can also emit an inline method that just changed.
    # Disambiguate only with complete matches, then require the normal
    # unique body search before using that symbol to check any callers.
    duplicates = {n for n,bodies in funcs.items() if len(bodies)>1}
    while duplicates:
        verified = defaultdict(dict)
        for a,n,code,rs,obj in matches():
            if n in duplicates:
                verified[n][code,rs] = obj
        unique = {n:v for n,v in verified.items() if len(v)==1}
        if not unique:
            break
        duplicates.difference_update(unique)
        wb.body_addresses(image,tls,mapping,ChainMap(unique,funcs),pools,names,known,layout)
    cleanups = wb.scoped_initializers(image,tls,mapping,funcs,pools,names,known)
    cleanups.update(wb.cleanup_registrations(image,tls,mapping,funcs,pools,names,known,wc.check_body))
    hits = dict(cleanups)
    retained = {}
    for a,n,code,rs,obj in matches():
        # A new object may also emit an existing template or folded method.
        # Keep the recorded owner only if that exact copy still links.
        prior = (preferred or {}).get((a, n))
        if prior == obj:
            retained[a] = obj, n, len(code), len(rs)
        if verified_objects is not None:
            verified_objects[a, n].add(obj)
            # The evidence index keeps one object per distinct body. Inline
            # copies can have different literal pools, so check those too.
            for other in (copies or {}).get((n, (code, rs)), ()):
                targets = ChainMap(known, local.get((a, n), {}))
                if wc.check_body(image, a, int(rows[a][4]), ends[a], n, code, rs,
                                 pools[other], targets, tls)[0] == 'match':
                    verified_objects[a, n].add(other)
                    if prior == other:
                        retained[a] = other, n, len(code), len(rs)
        # Where the linker merged destructors, prefer the class identified
        # by the DLL map to the first alphabetically identical implementation.
        hit = obj, n, len(code), len(rs)
        label = rows[a][2]
        if n.startswith('??_G') and (' deleting dtor' in label or ' deleting destructor' in label):
            owner = '::'.join(reversed(n[4:].partition('@@')[0].split('@')))
            if ' ' + owner + '::' in label or label == owner + ' deleting destructor':
                hits[a] = hit
        hits.setdefault(a, hit)
    hits.update(retained)
    return hits


def sequence_candidates(original, selected, objects):
    """Keep competing call sequences in untouched files in the search.

    The full index records one owner for each distinct body. Keep a shared
    body as a possible competitor even if its recorded owner was rebuilt.
    A lambda call operator belongs to the file defining that closure.
    """
    combined = {}
    for name, bodies in original.items():
        if name.startswith('??R<lambda_'):
            bodies = {body: obj for body, obj in bodies.items() if obj not in objects}
        if bodies:
            combined[name] = bodies
    for name, bodies in selected.items():
        combined[name] = {**combined.get(name, {}), **bodies}
    return combined


def complete_definitions(original, copies, selected, objects):
    """Replace selected owners in the full body index, retaining other owners."""
    selected_names = {Path(p).name for p in objects}
    result = {}
    for name, bodies in original.items():
        kept = {}
        for body, owner in bodies.items():
            owners = {owner}
            owners.update(copies.get((name, body), ()))
            owners = {obj for obj in owners if Path(obj).name not in selected_names}
            if owners:
                kept[body] = min(owners)
        if kept:
            result[name] = kept
    for name, bodies in selected.items():
        result.setdefault(name, {}).update(bodies)
    return result


def unique_object_basenames(paths, label):
    names = [Path(p).name for p in paths]
    if len(set(names)) != len(names):
        raise ValueError(f'duplicate {label} object basenames')


def complete_tables(full_owners, selected_owners, objects):
    """Rebuild unique tables after replacing only selected object owners."""
    selected_names = {Path(p).name for p in objects}
    rows_by_name = defaultdict(set)
    for (name, rows), owners in full_owners.items():
        if any(Path(owner).name not in selected_names for owner in owners):
            rows_by_name[name].add(rows)
    for (name, rows), owners in selected_owners.items():
        if owners:
            rows_by_name[name].add(rows)
    return {name: next(iter(variants)) for name, variants in rows_by_name.items()
            if len(variants) == 1}


def changed_object_deltas(image, tls, mapping, rows, known, local, previous,
                          object_name, baseline, selected, body_check=wc.check_body):
    """Check only changed bodies in one built object against the mapped image."""
    ends = dict(zip(mapping, list(mapping)[1:] + [len(image)]))
    gains, losses, uncertain = {}, {}, {}
    checked = unchanged = 0
    for address, row in rows.items():
        if row[5] != object_name:
            continue
        symbol = row[6]
        had_match = address in previous
        current = selected.get(symbol, ())
        if len(current) != 1:
            if had_match:
                uncertain[address] = ('missing or ambiguous linkage', symbol)
            continue
        code, refs, pool = current[0]
        old = baseline.get(symbol, ())
        if had_match and len(old) == 1 and old[0][:2] == (code, refs):
            unchanged += 1
            continue
        if not had_match and not old and not current:
            continue
        checked += 1
        status, why = body_check(
            image, address, int(row[4]), ends[address], symbol, code, refs, pool,
            ChainMap(known, local.get((address, symbol), {})), tls)
        if status == 'match':
            if not had_match:
                gains[address] = (object_name, symbol, len(code), len(refs))
        elif status.startswith(('unknown target', 'unresolved')):
            uncertain[address] = (status, why)
        elif had_match:
            losses[address] = (status, why)
    return dict(gains=gains, losses=losses, uncertain=uncertain,
                checked=checked, unchanged=unchanged)


def object_body_index(path):
    pool = cmp2.lits(path)
    result = defaultdict(list)
    for name, code, refs, _ in cmp.objfuncs(path)[1]:
        result[name].append((code, tuple(refs), pool))
    return result


def delta_only(objects, baseline_snapshot=None, baseline_objects=None):
    image, tls, mapping, rows, names, known, layout, local = load()
    previous = ({int(address, 16) for address in track.read(baseline_snapshot)['matches']}
                if baseline_snapshot else
                {address for address, row in rows.items() if row[1] == 'match'})
    baseline_objects = baseline_objects or {}
    for path in objects:
        baseline_path = baseline_objects.get(path.name, Path('obj6') / path.name)
        if not baseline_path.is_file():
            raise ValueError(f'missing baseline object {baseline_path}')
        result = changed_object_deltas(
            image, tls, mapping, rows, known, local, previous, path.name,
            object_body_index(baseline_path), object_body_index(path))
        print(f'{path.name}: checked={result["checked"]} unchanged={result["unchanged"]} '
              f'gains={len(result["gains"])} losses={len(result["losses"])} '
              f'uncertain={len(result["uncertain"])}')
        for address, (obj, symbol, _, _) in sorted(result['gains'].items()):
            print('+', hex(address), obj, symbol)
        for address, detail in sorted(result['losses'].items()):
            print('-', hex(address), *detail)
        for address, detail in sorted(result['uncertain'].items()):
            print('?', hex(address), *detail)


def snapshot(digest, rows, hits):
    """Keep the last full result for untouched objects and add verified gains."""
    previous = {a for a, row in rows.items() if row[1] == 'match'}
    matches = previous.union(hits)
    if not matches.issubset(rows):
        raise ValueError('address outside the Windows inventory')
    return dict(dll=digest, scope=[hex(a) for a in rows], matches=sorted(map(hex, matches)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('objects',type=Path,nargs='+')
    parser.add_argument('--save', type=Path, help='save new matches and replacement symbols to a CSV')
    parser.add_argument('--snapshot', type=Path,
                        help='save the full count including these objects if no matches were lost')
    parser.add_argument('--delta-only', action='store_true',
                        help='check only these built objects against the mapped image')
    parser.add_argument('--delta-baseline', type=Path,
                        help='previous Windows snapshot for changed-object gain/loss deltas')
    parser.add_argument('--baseline-object', action='append', default=[], metavar='OBJECT=PATH',
                        help='prior object path for one changed object; repeat as needed')
    args = parser.parse_args()
    if len(set(p.name for p in args.objects)) != len(args.objects):
        parser.error('provide only one version of each object')
    if args.delta_only:
        baseline_objects = {}
        for pair in args.baseline_object:
            object_name, separator, object_path = pair.partition('=')
            if not separator or not object_name or not object_path:
                parser.error('--baseline-object must be OBJECT=PATH')
            baseline_objects[object_name] = Path(object_path)
        delta_only(args.objects, args.delta_baseline, baseline_objects)
        return
    data = load()
    image, tls, mapping, rows, names, known, layout, local = data
    dll = Path(cmp.DLL['new'])
    for symbol, address in wb.direction_tables(image).items():
        if known.setdefault(symbol, address) != address:
            raise ValueError(f'conflicting map direction address for {symbol}')
    renamed_candidates(args.objects, names, known, layout, local)
    copies = defaultdict(set)
    funcs,pools = we.definitions(args.objects, copies)
    full_funcs, full_pools, _, all_copies, full_table_owners = \
        wr.load_objects_with_owners()
    all_objects = we.objects()
    unique_object_basenames(all_objects, 'full-index')
    complete_funcs = complete_definitions(full_funcs, all_copies, funcs, args.objects)
    complete_pools = dict(full_pools)
    complete_pools.update(pools)
    import winnames
    selected_table_owners = defaultdict(set)
    winnames.load_tables(args.objects, selected_table_owners)
    complete_table_index = complete_tables(full_table_owners,
                                           selected_table_owners, args.objects)
    base = winsymbols.pe_symbols(dll, image)[1]
    reviewed = wb.reviewed_slots(wc.read(wc.REPORT, 'evidence.csv'), image,
                                 base, tls, mapping, complete_funcs, complete_pools,
                                 complete_table_index, known, layout, wc.check_body)
    known.update(reviewed)
    layout.difference_update(reviewed)
    # A source change can split an old shared destructor. Use the new
    # tables for both ordinary classes and shared_ptr control blocks.
    callbacks = any(n.startswith('?_Target_type@?$_Func_impl@V<lambda_') for n in funcs)
    sections = we.reg.pd.load(dll)[2]
    if callbacks or any(n.startswith(('??_G', '?_Destroy@?$_Ref_count_obj_alloc@')) for n in funcs):
        import winnames
        base = winsymbols.pe_symbols(dll, image)[1]
        rdata = next((a, a+size) for name, a, size, *_ in sections if name == b'.rdata')
        tables = winnames.load_tables(args.objects)
        aliases = wb.fallbacks(args.objects, funcs)
        known.update(wb.interface_tables(image, base, tls, sections, mapping, funcs, pools,
                                         tables, aliases, names, known, layout, wc.check_body))
        known.update(wb.control_blocks(image, base, tls, rdata, mapping, funcs, tables,
                                       aliases, known, names, layout))
    digest = track.match_linux.sha(dll)
    fields = wincross.decoded(dll, image, digest)
    located = wb.named_references(fields, mapping, funcs, names, known, layout)
    known.update(located)
    layout.difference_update(located)
    if callbacks:
        wb.body_addresses(image, tls, mapping, funcs, pools, names, known, layout)
        # A changed lambda gets a new ID even at the same source location.
        # Rediscover its table just as in the full comparison. Require call
        # sequences to be unique across the project, including other objects.
        candidates = sequence_candidates(wc.load_objects()[0], funcs, pools)
        sequences = wb.call_sequences(fields, mapping, candidates, known, layout)
        del candidates
        bindings, installs = wb.callback_tables(image, base, tls, sections, mapping, funcs, tables,
                                                names, known, layout, sequences, pools, fields)
        known.update(bindings)
        local.update(installs)
    wb.host_caches(image, fields, sections, args.objects, mapping, funcs, pools, known, layout,
                   local, wc.check_body)
    wb.other_references(image, fields, mapping, funcs, pools, names, known, layout, local)
    # Recheck the guard and destructor in the selected objects using the
    # same verified CRT implementations as the whole-DLL comparison.
    runtime = {a: (r[5], r[6], int(r[7]), int(r[8])) for a, r in rows.items()
               if r[1] == 'match' and r[3] == 'VS2015 runtime'}
    guards = wb.static_guards(image, tls, sections, mapping, funcs, names, known, runtime)
    known.update(guards)
    known.update(wb.local_cleanups(image, tls, sections, mapping, funcs, pools, names,
                                   known, guards, wc.check_body))
    wb.guarded_constants(image, tls, sections, mapping, fields, funcs, pools, known,
                         layout, guards, local, wc.check_body)
    notifications = wb.notification_pools(image, tls, mapping, args.objects, names, known,
                                          pools, wc.check_body, layout)
    preferred = {(int(r['rva'], 16), r['linkage']):r['object'] for r in ports.read(ports.WINDOWS)}
    verified_objects = defaultdict(set)
    typed = {}
    if callbacks:
        predicted = wintypes.predict(image, sections, base, mapping, fields, known, layout, local)
        table_bindings = {}
        typed = wintypes.resolve(image, tls, mapping, funcs, pools, tables, known, layout,
                                 local, predicted, wc.check_body, table_bindings)
        known.update(table_bindings)
        print(f'{len(typed)} closure type references resolved')
        if args.save:
            wc.save(args.save.parent, args.save.stem + '-types.csv', wintypes.HEADER,
                    list(wintypes.records(typed)))
    hits = check(*data,funcs,pools,verified_objects,copies,preferred)
    for a, hit in notifications.items():
        hits[a] = hit
        verified_objects[a, hit[1]].add(hit[0])
    for a, hit in typed.items():
        hits.setdefault(a, hit[:4])
        verified_objects[a, hit[1]].add(hit[0])
    gains = [(hex(a),*hits[a]) for a in sorted(hits) if rows[a][1]!='match']
    missing = [a for a,r in rows.items() if r[1]=='match' and r[5] in pools and r[6] and a not in hits]
    print(f'{len(hits)} matches in selected objects, {len(gains)} new addresses, '
          f'{len(missing)} previous matches to check')
    for a,obj,n,_,_ in gains:
        print('+',a,obj,n)
    if args.save:
        # A previously folded method may now have a separate body. Retain
        # the address but replace its stale source assignment in the report.
        replacements = [(hex(a), *hits[a]) for a, r in rows.items()
                        if r[1] == 'match' and r[5] in pools and a in hits
                        and (r[6] in funcs or (r[5] == hits[a][0] and
                             '<lambda_' in r[6] and '<lambda_' in hits[a][1]))
                        and r[5] not in verified_objects.get((a, r[6]), ())
                        and (r[6] == hits[a][1] or (a, r[6]) not in verified_objects)]
        wc.save(args.save.parent,args.save.name,
                ['2024 RVA','Object','MSVC symbol','Object bytes','Address fields'],gains + replacements)
    if missing:
        raise SystemExit('Previously matched in these objects: '+' '.join(hex(a) for a in missing))
    if args.snapshot:
        result = snapshot(digest, rows, hits)
        ports.record_windows(result, rows.values(), verified_objects, pools)
        track.save(args.snapshot, result)
        print(f"{len(result['matches']):,} of {len(rows):,} including the selected objects")


if __name__=='__main__':
    main()
