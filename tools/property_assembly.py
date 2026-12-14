"""Verify the concrete names and complete XP2 listings of both property resolvers."""
import argparse
from collections import defaultdict
import re

from class_assembly import read_tsv
from inventory import ROOT, require
from template_assembly import indexes, normalize
from xp2 import evidence

NS = 'GameCore::Definition::'
FAMILIES = (NS + 'ScalerPropertyBuilder', NS + 'CollectionPropertyBuilder')


def resolvers(folder):
    owners = {r['rva']: r for r in read_tsv(folder / 'methods.tsv')
              if r['owner'].partition('<')[0] in FAMILIES}
    symbols = {r['rva']: r['symbol'] for r in read_tsv(folder.parent / 'graph/symbols.tsv')
               if any(f + '<' in r['symbol'] for f in FAMILIES)}
    require(owners.keys() == symbols.keys(), 'property builder ELF and DWARF addresses differ')
    for address, row in owners.items():
        family, _, args = row['owner'].removeprefix(NS).partition('<')
        builder = args.rstrip('>').split(', ')[0].removeprefix(NS)
        match = re.fullmatch(r'ResolveReferences<(DefinitionCollection(?:WithTypeIndex)?<(\w+)>), '
                             r'(DefinitionCollection(?:WithTypeIndex)?<(\w+)>) >',
                             row['method'].replace(NS, ''))
        require(match, address)
        base, source, refs, target = match.groups()
        collection = f'DefinitionReferenceCollection<{target}>'
        multiple = family == 'CollectionPropertyBuilder'
        extra = f', {collection} ' if multiple else ''
        owner = f'{family}<{builder}{extra}>'
        method = f'ResolveReferences<{base}, {refs} >'
        signature = f'void {owner}::{method}(Database::IDatabaseConnection1*, {base}&, {refs} const&)'
        require(symbols[address].replace(NS, '') == signature, address + ' ' + symbols[address])
        require(row['owner'].replace(NS, '') == owner, address)
        calls = {
            f'{builder}::GetPropertySql()': 'Builder::GetPropertySql()',
            f'{base}::begin()': 'Bases::begin()',
            f'{base}::end()': 'Bases::end()',
            f'{source}::GetDatabaseRowId() const': 'Base::GetDatabaseRowId() const',
            f'{refs}::AtRow(int) const': 'References::AtRow(int) const',
        }
        if multiple:
            calls.update({
                f'{collection}::DefinitionReferenceCollection()': 'Collection::Collection()',
                f'{collection}::~DefinitionReferenceCollection()': 'Collection::~Collection()',
                f'{collection}::push_back({target} const*)': 'Collection::push_back(Target const*)',
                f'{builder}::AssignProperty({source}*, {collection}&&)': 'Builder::AssignProperty(Base*, Collection&&)',
            })
        else:
            calls[f'{builder}::AssignProperty({source}*, {target} const*)'] = 'Builder::AssignProperty(Base*, Target const*)'
        yield address, family, signature, {k + '@plt': v + '@plt' for k, v in calls.items()}


def groups(folder, listings):
    result = defaultdict(dict)
    for address, family, signature, calls in resolvers(folder):
        start, size = listings.index[address]
        body = listings.data[start:start+size].decode()
        require(body.startswith(f'    {address}:'), address)
        normalized = normalize(body, lambda name: calls.get(name.replace(NS, ''), name))
        require(all(v in normalized for v in calls.values()), address + '\n' + normalized)
        result[family, 'ResolveReferences', normalized][address] = signature
    return result


def review(folder, listings, write=False):
    checked = groups(folder, listings)
    require(sorted(NS + family for family, _, _ in checked) == sorted(FAMILIES),
            'expected one normalized listing per resolver')
    for name, text in zip(('addresses.tsv', 'archetypes.tsv'), indexes(checked, set())):
        path = ROOT / 'docs/templates/property' / name
        if write:
            path.write_text(text)
        else:
            require(path.read_text() == text, f'{path}: property builder evidence changed')
    print(f'{sum(map(len, checked.values()))} property builder listings verified')


if __name__ == '__main__':
    from inline_assembly import Listings
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    review(evidence(), Listings(evidence()), args.write)
