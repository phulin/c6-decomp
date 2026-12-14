"""Check collection loaders against XP2 DWARF, ELF and complete GNU listings."""
import argparse
from collections import defaultdict
import re

from class_assembly import read_tsv
from inventory import ROOT, require
from template_assembly import indexes, normalize
from xp2 import evidence

NS = 'GameCore::Definition::'
FAMILY = 'DefinitionCollectionBuilder'
OWNER = NS + FAMILY
OUTPUT = ROOT / 'docs/templates/definition_builder'


def listing(listings, address):
    start, size = listings.index[address]
    body = listings.data[start:start+size].decode()
    require(body.startswith(f'    {address}:'), address)
    return body


def groups(folder, listings):
    methods = list(r for r in read_tsv(folder / 'methods.tsv')
                   if r['owner'] == OWNER or r['method'] in ('GetBuilderSql', 'GetBuilderCountSql'))
    symbols = {r['rva']: r['symbol'].replace(NS, '') for r in read_tsv(folder.parent / 'graph/symbols.tsv')
               if OWNER + '::' in r['symbol'] or 'CollectionBuilder::GetBuilder' in r['symbol']}
    getters = {(r['owner'].removeprefix(NS), r['method']): r['rva']
               for r in methods if r['owner'] != OWNER}
    result = defaultdict(dict)
    pairs = defaultdict(set)
    for row in methods:
        if row['owner'] != OWNER or row['method'] == FAMILY:
            continue
        address = row['rva']
        method = row['method'].replace(NS, '')
        match = re.fullmatch(r'(BuildCollection|ResolveProperties)<(\w+CollectionBuilder), '
                             r'(DefinitionCollection(?:WithTypeIndex)?<(\w+)>) >', method)
        require(match, address)
        operation, builder, collection, item = match.groups()
        signature = f'void {FAMILY}::{method}({collection}&)'
        require(symbols[address] == signature and builder == item + 'CollectionBuilder', address)
        pairs[operation].add((builder, collection))
        body = listing(listings, address)
        data = re.findall(r'lea +rsi,\[rip[^]]*\] +# (\w+)', body)
        if operation == 'BuildCollection':
            require(len(data) == 2, address)
            for target, name in zip(data, ('GetBuilderCountSql', 'GetBuilderSql')):
                getter = getters[builder, name]
                require(symbols[getter] == f'{builder}::{name}()', getter)
                require(re.fullmatch(r'    ' + getter + r': lea +rax,\[rip[^]]*\] +# ' + target +
                                     r' [^\n]+\n    0x[0-9a-f]+: ret\n', listing(listings, getter)), getter)
                body = re.sub(f'# {target} .*', '# ' + name, body)
            calls = {
                f'{collection}::reserve(unsigned int)': 'Collection::reserve(unsigned int)',
                f'{builder}::BuildDefinition(Database::IDatabaseQuery1*)': 'Builder::BuildDefinition(Query*)',
                f'{collection}::size() const': 'Collection::size() const',
                f'{item}::SetCollectionIndex(unsigned int)': 'Item::SetCollectionIndex(unsigned int)',
                f'{collection}::push_back({item}*)': 'Collection::push_back(Item*)',
            }
        else:
            require(data == ['2e540a3'], address)
            calls = {
                f'{collection}::begin()': 'Collection::begin()',
                f'{collection}::end()': 'Collection::end()',
                f'{item}::ResolveProperties(Database::IDatabaseQuery1*)': 'Item::ResolveProperties(Query*)',
            }
        names = {k + '@plt': v + '@plt' for k, v in calls.items()}
        code = normalize(body, lambda name: names.get(name.replace(NS, ''), name))
        require(all(v in code for v in names.values()), address + '\n' + code)
        result[FAMILY, operation, code][address] = signature + ' ' + ' '.join(data)
    require(len(pairs['BuildCollection']) == 324 and pairs['BuildCollection'] == pairs['ResolveProperties'],
            'builder and collection pairs differ')
    return result


def review(folder, listings, write=False):
    checked = groups(folder, listings)
    counts = sorted((op, len(rows)) for (_, op, _), rows in checked.items())
    require(counts == [('BuildCollection', 324), ('ResolveProperties', 152), ('ResolveProperties', 172)],
            f'unexpected variants {counts}')
    for name, text in zip(('addresses.tsv', 'archetypes.tsv'), indexes(checked, set())):
        path = OUTPUT / name
        if write:
            path.write_text(text)
        else:
            require(path.read_text() == text, f'{path}: collection builder evidence changed')
    print('648 definition collection builder listings verified')


if __name__ == '__main__':
    from inline_assembly import Listings
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    review(evidence(), Listings(evidence()), args.write)
