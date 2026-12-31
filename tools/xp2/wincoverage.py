"""Compare one actual compiled body per in-scope XP2 2024 function address."""
import argparse
from collections import ChainMap, Counter, defaultdict
import hashlib
from pathlib import Path
import sqlite3
import sys

import cmp
import track
import ports
import xp2scope
import winbindings
import winevidence
import winimports
import winreplay
import winreviewed
import winruntime
import winsymbols
import wintypes
from winreview import load_objects, read, save

REPORT = Path('matches/current-report')
# Additional exclusions in mixed objects. Keep shared helpers like operator new
# when an excluded caller happens to reference the same implementation.
EXCLUDED = {
    'HavokScript': xp2scope.WINDOWS,
    'UI': {0x1c5a0, 0x7b030, 0xa1000, 0xa3170, 0xa9680, 0xaaf40, 0xad610,
           0xcaf90, 0x6d6460, 0x5ab9c0, 0x70d3c0, 0x3ce400},
    'AI': {
        0x201e90, 0x201ec0, 0x201f10, 0x685150, 0x685ac0, 0x6c56f0,
        # PlayerAi and AiGrandStrategic cache event streams, including cleanup.
        0x12a0, 0x1500, 0x69bc0, 0x69c80, 0x69db0, 0x69f20, 0x69fa0,
        0x6a0a0, 0x6a0b0, 0x6a160, 0x6a1c0, 0x6a1d0, 0x6a1f0, 0x6a2e0,
        0x6a360, 0x6a400, 0xb0ec0, 0xb0fe0, 0xb10a0, 0xb10b0, 0xb1160,
        0xb11c0, 0x9b1960, 0x9b26c0,
        # Lua interfaces for CityBuild, Diplomacy and GrandStrategic.
        0x6847c0, 0x684920, 0x6849d0, 0x684a40, 0x684b80, 0x684ba0,
        0x684db0, 0x684f10, 0x6850e0, 0x6853a0, 0x685410, 0x685480,
        0x6854f0, 0x685580, 0x6855f0, 0x685680, 0x6857e0, 0x685890,
        0x685900, 0x685e80, 0x687800, 0x6a41c0, 0x6a45b0, 0x6c53f0,
        0x6c5550, 0x6c5690, 0x6c5940, 0x6c59b0, 0x6c5a40, 0x6c5a90, 0x6e8280,
    },
    # 0x72d1d0 is the shared Edit/GetRiverAtEdge implementation. Only the
    # editor at 0x60e020 calls it. Keep it excluded after it gains a name.
    'World Builder': {0x5f9440, 0x9943d0, 0x5ee1d0, 0x5f9360, 0x5f93d0, 0x72d1d0},
}


def inventory():
    regions = {a:area for area, addresses in EXCLUDED.items() for a in addresses}
    rows = {}
    for rva, name, evidence, area, size in read(REPORT, 'mapping.csv'):
        a = int(rva, 16)
        if a in rows:
            raise ValueError(f'duplicate 2024 address {rva}')
        rows[a] = name, evidence, area or regions.get(a, ''), int(size)
    if not regions.keys() <= rows.keys():
        raise ValueError('review exclusions after boundary changes')
    return rows


def check_body(image, a, size, end, name, code, relocs, pool, known, tls):
    # The last instruction may itself end in CC. Remaining bytes must be padding.
    if not size <= len(code) <= end-a:
        return 'different code', ''
    if cmp.mask(code, relocs) != cmp.mask(image[a:a+len(code)], relocs):
        return 'different code', ''
    targets = {name:a}
    for r in relocs:
        op = winsymbols.decode(image, a, code, r, tls)
        if op.local is not None:
            continue
        data = winsymbols.literal(op.name, pool)
        if data is not None:
            # Strings may be pooled in several locations. Require the complete
            # literal (including its terminator) at the referenced destination.
            status = winsymbols.literal_status(image, op.address, op.name, data)
            if status != 'literal':
                return status, op.name
            targets[op.name] = op.address
        elif op.name != name:
            if op.name not in known:
                return 'unknown target', op.name
            targets[op.name] = known[op.name]
        if targets[op.name] != op.address:
            return 'different target', op.name
    linked = winreplay.bind(code, relocs, a, tls, targets)
    if linked != image[a:a+len(code)]:
        return 'different target', ''
    return 'match', ''


def inputs():
    dll = Path(cmp.DLL['new'])
    digest = hashlib.sha256(dll.read_bytes()).hexdigest()
    cache = track.read(Path('matches/windows.cache.gz'))
    paths = winevidence.objects()
    if (track.digest(paths[:-1]) != cache['key']['objects'] or
            track.match_linux.sha(winsymbols.DATABASE) != cache['symbol_map']):
        raise ValueError('rebuild with track.py --platform windows first')
    return dll, digest, paths


def bindings(digest, funcs, tables, aliases, image, tls, mapping, literals):
    layout = set()
    known = defaultdict(set)
    names = defaultdict(set)
    supplemental = winbindings.additional(REPORT, digest, funcs, tables)
    supplemental.update(winbindings.direction_tables(image))
    supplemental.update(winbindings.adjacent_plot_index(image, funcs))
    for path, query in [
        (winevidence.DB, 'SELECT symbol,rva,evidence FROM fixed'),
        (winsymbols.DATABASE, """SELECT decorated,rva,evidence FROM symbol_map
            WHERE evidence NOT IN ('candidate','observed','literal')""")]:
        with sqlite3.connect(path.resolve().as_uri()+'?mode=ro', uri=True) as db:
            if dict(db.execute('SELECT * FROM metadata'))['sha256'] != digest:
                raise ValueError(f'different DLL in {path}')
            for n,a,how in db.execute(query):
                if how == 'layout' and (n in supplemental or known[n]):
                    continue
                if how == 'layout':
                    layout.add(n)
                known[n].add(a)
                names[a].add(n)
    for n,a in supplemental.items():
        if not known[n] or a in known[n]:
            known[n].add(a)
            names[a].add(n)
    for n,other in aliases.items():
        if n in known:
            known[other].update(known[n])
    for directory, file in [(REPORT, 'evidence.csv'), (Path('matches/updated-report'), 'names.csv')]:
        for addr, *_, n in read(directory, file):
            names[int(addr,16)].add(n)
    # A proposed name is a candidate only. Never use its address to fill
    # unknown call targets or global references.
    known = winbindings.unique(known)
    winbindings.reviewed_methods(mapping,funcs,names)
    winbindings.body_addresses(image, tls, mapping, funcs, literals, names, known, layout)
    winbindings.shared_references(image, tls, mapping, funcs, literals, names, known)
    winbindings.body_addresses(image, tls, mapping, funcs, literals, names, known, layout)
    return names, known, layout


def reviewed():
    sys.path.insert(0, str(Path('tests').resolve()))
    import check_windows_json
    import check_windows_new_types
    methods = {}
    for check in (check_windows_json.check, check_windows_new_types.check,
                  winreviewed.check, winreviewed.check_helpers):
        methods.update(check())
    return methods


def representative(best, candidate, registered):
    """Choose the registered C++ name only between equally verified matches.

    Several names can share one DLL address. Preserve the verified source
    identity in coverage.csv, which is also the input to focused comparisons.
    """
    if best[0] == candidate[0] == 0 and registered:
        if (best[3] == registered) != (candidate[3] == registered):
            return best if best[3] == registered else candidate
    return min(best, candidate)


def measure(focus=None):
    dll, digest, paths = inputs()
    image, _, sections = winevidence.reg.pd.load(dll)
    stop = next(a + size for name, a, size, *_ in sections if name == b'.text')
    _, base, tls, _, _ = winsymbols.pe_symbols(dll, image)
    funcs, literals, tables = load_objects()
    aliases = winbindings.fallbacks(paths, funcs)
    mapping = inventory()
    names, known, layout = bindings(digest, funcs, tables, aliases, image, tls, mapping, literals)
    known.update(winbindings.xml_tables(image,base,tables,aliases,names))
    known.update(winbindings.xml_parsers(image,funcs,names))
    methods, targets = winreviewed.context_methods(image, funcs, literals)
    for n,a in methods.items():
        names[a].add(n)
        known[n] = a
    for n,a in targets.items():
        if not n.startswith('??_C'):
            known[n] = a
    slots = winbindings.reviewed_slots(read(REPORT,'evidence.csv'),image,base,tls,mapping,
                                        funcs,literals,tables,known,layout,check_body)
    print('Order estimates corrected through compiled tables and linked code',len(slots))
    known.update(slots)
    layout.difference_update(slots)
    winbindings.key_initializers(mapping, funcs, literals, names)
    component_ids = set()
    private = {}
    globals_ = winbindings.globals_by_section(paths, known, sections, component_ids, private)
    print('Global addresses predicted from COFF sections',len(globals_))
    known.update(globals_)
    rdata = next((a,a+size) for name,a,size,*_ in sections if name == b'.rdata')
    blocks = winbindings.control_blocks(image, base, tls, rdata, mapping, funcs, tables, aliases, known)
    print('Shared pointer tables with all four compiled slots verified', len(blocks))
    known.update(blocks)
    definitions = winbindings.definition_tables(image, base, tls, sections, mapping, funcs,
                                                tables, aliases, names, known)
    print('Definition tables verified through deleting destructors',len(definitions))
    known.update(definitions)
    history = winbindings.history_registrations(image, base, tls, sections, mapping, funcs, tables,
                                                 literals, names, known)
    print('Historic moment registrations verified from startup',sum(n.startswith('??__E') for n in history))
    known.update(history)
    known.update(winbindings.callable_bases(image, base, tls, mapping, funcs, tables, known))
    listeners = winbindings.history_listeners(image, base, tls, sections, mapping, funcs, literals,
                                                tables, names, known, history, check_body)
    print('Historic moment subscriptions checked through callback tables',len(listeners)//2)
    known.update(listeners)
    import wincross
    fields = wincross.decoded(dll,image,digest)
    located = winbindings.named_references(fields, mapping, funcs, names, known, layout)
    known.update(located)
    layout.difference_update(located)
    sequences = winbindings.call_sequences(fields, mapping, funcs, known, layout)
    named = {n:a for n,a in sequences.items() if n in names.get(a,())}
    print('Named functions confirmed by unique sequences of calls',len(named))
    known.update(named)
    layout.difference_update(named)
    callbacks, local_tables = winbindings.callback_tables(image, base, tls, sections, mapping, funcs, tables,
                                             names, known, layout, sequences, literals, fields)
    print('Callback tables identified by five linked methods', len(callbacks))
    known.update(callbacks)
    manual = reviewed()
    jumps = winimports.check()
    runtime = winruntime.verified(image, tls, mapping, names, known, check_body)
    guards = winbindings.static_guards(image, tls, sections, mapping, funcs, names, known, runtime)
    print('Private static guards checked against the runtime',sum(n.startswith('?$TSS') for n in guards))
    known.update(guards)
    winbindings.archive_methods(image,tls,mapping,funcs,names,known,layout,tables,base,sections)
    components = winbindings.component_storage(image,tls,sections,mapping,funcs,names,known,component_ids)
    print('Component registrations checked against archive storage',len(components)//2)
    known.update(components)
    locals_ = winbindings.local_cleanups(image, tls, sections, mapping, funcs, literals,
                                         names, known, guards, check_body)
    print('Local static and cleanup bindings verified together',len(locals_))
    known.update(locals_)
    winbindings.closure_candidates(mapping, funcs, names, known, layout)
    winbindings.body_addresses(image, tls, mapping, funcs, literals, names, known, layout)
    pools = winbindings.notification_pools(image, tls, mapping, paths, names, known, literals, check_body, layout)
    known.update(winbindings.folded_stubs(image,mapping,funcs,names,known,layout))
    getters = {a for a,(_,_,_,size) in mapping.items() if size in (4,7)
               and any(known.get(n)==a and n not in layout and (image[a:a+size],()) in funcs.get(n,{})
                       for n in names.get(a,()))}
    known.update(winbindings.getter_aliases(image,mapping,funcs,known,getters))
    forwarders = winbindings.forwarding_aliases(image, mapping, funcs, names, known, layout)
    known.update(forwarders)
    layout.difference_update(forwarders)
    known.update(winbindings.lua_tables(image, base, sections, tables, known))
    interfaces = winbindings.interface_tables(image, base, tls, sections, mapping, funcs, literals,
                                               tables, aliases, names, known, layout, check_body)
    print('Additional complete virtual tables',len(interfaces))
    known.update(interfaces)
    winbindings.compiled_slots(image, base, sections, mapping, tables, names, known, layout)
    winbindings.folded_destructors(image, tls, mapping, funcs, literals, names, known, layout, check_body)
    # Include the actual COFF definitions of weak aliases when following
    # calls from virtual methods, just as in the final comparison below.
    for candidates in names.values():
        candidates.update({aliases[n] for n in candidates if n in aliases})
    # Newly identified tables and globals can disambiguate callees that
    # were indistinguishable before the table pass.
    winbindings.shared_references(image, tls, mapping, funcs, literals, names, known)
    winbindings.body_addresses(image, tls, mapping, funcs, literals, names, known, layout)
    known.update(winbindings.control_blocks(image, base, tls, rdata, mapping, funcs, tables,
                                            aliases, known, names, layout))
    # An otherwise different callee can still have a unique outgoing call
    # sequence. Require separate name evidence before checking its callers.
    added = 0
    while True:
        sequences = winbindings.call_sequences(fields, mapping, funcs, known, layout, allow_unknown=True)
        named = {n: a for n, a in sequences.items() if n not in known and n in names.get(a, ())}
        if not named:
            break
        added += len(named)
        known.update(named)
    print('Additional named callees confirmed by ordered calls', added)
    winbindings.shared_references(image, tls, mapping, funcs, literals, names, known)
    winbindings.body_addresses(image, tls, mapping, funcs, literals, names, known, layout)
    winbindings.host_caches(image, fields, sections, paths, mapping, funcs, literals, known, layout,
                            local_tables, check_body)
    winbindings.other_references(image, fields, mapping, funcs, literals, names, known, layout, local_tables)
    winbindings.body_addresses(image, tls, mapping, funcs, literals, names, known, layout, verify_layout=True)
    unchanged = winbindings.unchanged_methods(image, mapping, names, known, layout)
    known.update(unchanged)
    layout.difference_update(unchanged)
    winbindings.mutual_calls(image, tls, mapping, funcs, literals, names, known, layout, check_body)
    # The destructor may depend on an allocator or a folded method
    # that was unresolved when we first visited the initializer.
    known.update(winbindings.local_cleanups(image, tls, sections, mapping, funcs, literals,
                                            names, known, guards, check_body))
    winbindings.guarded_constants(image, tls, sections, mapping, fields, funcs, literals,
                                   known, layout, guards, local_tables, check_body)
    confirmed = winbindings.private_references(image, tls, sections, mapping, funcs, literals,
                                              names, known, layout, private, local_tables, check_body)
    teardown = winbindings.private_cleanups(image, tls, mapping, paths, literals, known, layout,
                                            confirmed, check_body)
    predicted = wintypes.predict(image, sections, base, mapping, fields, known, layout, local_tables)
    table_bindings = {}
    typed = wintypes.resolve(image, tls, mapping, funcs, literals, tables, known, layout,
                             local_tables, predicted, check_body, table_bindings)
    known.update(table_bindings)
    print('Closure type references resolved', len(typed))
    save(REPORT, 'closure-types.csv', wintypes.HEADER, list(wintypes.records(typed)))
    initializers = winbindings.scoped_initializers(image, tls, mapping, funcs, literals, names, known)
    cleanups = winbindings.cleanup_registrations(image,tls,mapping,funcs,literals,names,known,check_body)
    print('Additional verified cleanup registrations',len(cleanups.keys()-initializers.keys()))
    rows = []
    registered = {int(r['rva'], 16):r['linkage'] for r in ports.read(ports.WINDOWS)
                  if r['evidence'] in ports.SOURCE_ROWS}
    ranks = ['match', 'unknown target', 'source path differs', 'different target',
             'different literal', 'generated type name', 'different code', 'no compiled candidate']
    for a, end in zip(mapping, list(mapping)[1:]+[stop]):
        label, source, area, size = mapping[a]
        if image[a:end].rstrip(b'\xcc') != image[a:a+size] or a >= end:
            raise ValueError(f'bad inventory extent at {a:#x}')
        if area:
            continue
        best = (len(ranks)-1, '', '', '', 0, 0)
        for n in sorted(names[a]):
            n = aliases.get(n, n)
            if n in xp2scope.WINDOWS_SYMBOLS or known.get(n,a) != a:
                continue
            targets = known
            if (a,n) in local_tables:
                targets = ChainMap(known,local_tables[a,n])
            for (code,rs), obj in funcs.get(n, {}).items():
                status, reason = check_body(image, a, size, end, n, code, rs, literals[obj], targets, tls)
                candidate = ranks.index(status), reason, obj, n, len(code), len(rs)
                best = representative(best, candidate, registered.get(a))
        rank, issue, obj, n, length, fields = best
        if rank and a in typed:
            obj, n, length, fields = typed[a][:4]
            rank, issue, source = 0, '', 'original closure symbol'
        if rank and a in runtime:
            obj, n, length, fields = runtime[a]
            rank, issue, source = 0, '', 'VS2015 runtime'
        if a in initializers:
            obj, n, length, fields = initializers[a]
            rank, issue, source = 0, '', 'Lua initializer cleanup'
        if a in cleanups and rank:
            obj, n, length, fields = cleanups[a]
            rank, issue, source = 0, '', 'verified cleanup registration'
        if rank and a in teardown:
            obj, n, length, fields = teardown[a]
            rank, issue, source = 0, '', 'file-local cleanup'
        if a in pools:
            obj, n, length, fields = pools[a]
            rank, issue, source = 0, '', 'file-local notification pool'
        if source == 'import jump' and a in jumps and size == 6:
            rank, issue, obj, n, length, fields = 0, '', 'link.exe', jumps[a], 6, 1
            source = 'verified import jump'
        if a in manual:
            length, fields = manual[a]
            if not size <= length <= end-a:
                raise ValueError(f'reviewed method crosses a boundary at {a:#x}')
            if rank:
                obj, n = '', ''
            rank, issue, source = 0, '', 'reviewed targets'
        rows.append((hex(a), ranks[rank], label, source, size, obj, n, length, fields, issue))
    if not manual.keys() <= {int(r[0],16) for r in rows}:
        raise ValueError('reviewed method missing from coverage')
    print('Excluded', dict(Counter(area for _,_,area,_ in mapping.values() if area)))
    if focus is not None:
        focus.update(dll=digest, names={hex(a):sorted(v) for a,v in names.items() if v},
                     known=known, layout=sorted(layout),
                     local=[(hex(a),n,v) for (a,n),v in local_tables.items()],
                     binding_correction_version=1)
    return digest, rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--save', type=Path, help='save a new baseline')
    parser.add_argument('--baseline', type=Path, help='fail if any matched address is lost')
    parser.add_argument('--prepare-focus', action='store_true',
                        help='save resolved symbols for winfocus.py')
    args = parser.parse_args()
    focus = {} if args.prepare_focus else None
    digest, rows = measure(focus)
    save(REPORT, 'coverage.csv', ['2024 RVA','Status','Name','Name evidence','DLL bytes before padding',
         'Object','MSVC symbol','Object bytes','Address fields','First unresolved symbol'], rows)
    if focus is not None:
        focus['reports'] = winevidence.digest([REPORT/'mapping.csv', REPORT/'coverage.csv'])
        track.save(REPORT/'focus.json.gz', focus, replace=True)
    hits = {r[0] for r in rows if r[1]=='match'}
    print(f'{len(hits):,} of {len(rows):,} in scope ({len(hits)/len(rows):.2%}), {len(rows)-len(hits):,} remaining')
    imports = sum(row[3]=='verified import jump' for row in rows)
    runtime = sum(row[3]=='VS2015 runtime' for row in rows)
    print(f'{len(hits)-imports-runtime:,} C++ bodies, {runtime:,} runtime functions '
          f'and {imports:,} linker-generated jumps')
    print(dict(Counter(row[1] for row in rows)))
    snapshot = dict(dll=digest, scope=[r[0] for r in rows], matches=sorted(hits))
    ports.record_windows(snapshot, rows, {})
    if args.baseline:
        before = track.read(args.baseline)
        if before['dll'] != digest or before['scope'] != snapshot['scope']:
            raise ValueError('changed DLL or scope, review before comparing')
        _, reg_lost = ports.windows_delta(before, snapshot)
        lost = (set(before['matches']) - hits) | reg_lost
        print(f"+{len(hits-set(before['matches']))} -{len(lost)}")
        if lost:
            raise SystemExit('Lost addresses ' + ' '.join(sorted(lost)))
    if args.save:
        track.save(args.save, snapshot)


if __name__ == '__main__':
    main()
