"""Score a specific manifest of MSVC objects against one Windows XP2 DLL."""
from pathlib import Path

import cmp
import cmp2
import winsymbols
import winregistrations


def registered_candidates(result, catalog):
    """Check the actual slot even when the order-based search found no match."""
    found = result['found'].copy()
    image = result['img']
    targets = catalog.bindings()
    for key, variants in result['byrva'].items():
        old = found.get(key)
        if old:
            address, name, code, relocs, obj, how = old
            if name not in targets or address == targets[name]:
                continue
            # Never use a different class's implementation as a candidate.
            del found[key]
            actual = targets[name]
            if cmp.mask(code, relocs) == cmp.mask(image[actual:actual+len(code)], relocs):
                found[key] = actual, name, code, relocs, obj, 'registered method'
                continue
        choices = {}
        for name, code, relocs, obj in variants:
            if not code or name not in targets:
                continue
            a = targets[name]
            if cmp.mask(code, relocs) == cmp.mask(image[a:a+len(code)], relocs):
                choices.setdefault(a, (a, name, code, relocs, obj, 'registered method'))
        # A folded map entry can correspond to more than one current method.
        if len(choices) == 1:
            found[key] = next(iter(choices.values()))
    return found


def measure(paths, which):
    evidence = {}
    result = cmp2.main(which, None, paths, evidence)
    dll = Path(cmp.DLL[which])
    effects = next((p for p in paths if Path(p).name == '_unit_all.cpp.obj'), None)
    if effects and which == 'new':
        catalog = winregistrations.collect(dll, effects)
        catalog.report()
        evidence['registrations'] = catalog
        result['found'] = registered_candidates(result, catalog)
    resolver = winsymbols.Resolver(result, result['img'], dll, **evidence)
    statuses = resolver.resolve()
    rows = {}
    for rva in result['M']:
        key = f'{rva:08x}'
        if rva in result['found']:
            address, name, _, _, path, how = resolver.found[rva]
            rows[key] = [statuses[rva], name, Path(path).name, how, address, rva in result['bad']]
        elif result['byrva'].get(rva):
            name, _, _, path = result['byrva'][rva][0]
            rows[key] = ['different', name, Path(path).name]
        else:
            aliases = result['info'].get(rva)
            rows[key] = ['missing', aliases[0][0] if aliases else '', '']
    if len(rows) != len(result['M']) or not result['found'].keys() <= set(result['M']):
        raise ValueError('inconsistent Windows map addresses')
    winsymbols.save(resolver, dll)
    return rows
