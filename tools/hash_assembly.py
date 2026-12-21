"""Verify the XP2 scalar definition hash templates and their native call targets."""
import argparse
from collections import defaultdict
import json
import re

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import ROOT, require
from template_assembly import adapters, indexes, normalize, render
from xp2 import evidence


SIGNATURES = {
    'ValidateHash': 'unsigned int {}(unsigned int, {} const&)',
    'HashToIndex': 'int {}(unsigned int, {} const&)',
    'IndexToHash': 'unsigned int {}(unsigned int, {} const&)',
    'ReadHashToIndex': 'int {}(Serialization::IStream&, {} const&)',
    'WriteIndexToHash': 'void {}(Serialization::OStream&, unsigned int, {} const&)',
    'ReadHashToIndexVersioned': 'int {}(Serialization::IStream&, {} const&, int, int&&, int&&)',
}
FUNCTION = re.compile(r'Serialization::(' + '|'.join(SIGNATURES) +
                      r')<GameCore::Definition::DefinitionCollectionWithTypeIndex<(GameCore::Definition::\w+)> >')


def group(folder, listings):
    members = {(r['owner'], r['method']) for r in read_tsv(folder / 'methods.tsv') if r['rva']}
    enums = {r['name'] for r in map(json.loads, (folder / 'enums.jsonl').read_text().splitlines())
             if r['size'] == 4}
    operators = {}
    for row in ('Building', 'District', 'Project', 'Unit'):
        enum = f'GameCore::{row}Types'
        require(enum in enums, enum)
        operators[f'Serialization::operator<<(Serialization::OStream&, {enum} const&)'] = row, 'WriteDefinition'
        operators[f'Serialization::operator>>(Serialization::IStream&, {enum}&)'] = row, 'ReadDefinition'
    groups = defaultdict(dict)
    for r in read_tsv(folder.parent / 'graph/symbols.tsv'):
        symbol = r['symbol']
        if symbol in operators:
            row, method = operators.pop(symbol)
            address = r['rva']
            start, size = listings.index[address]
            body = listings.data[start:start+size].decode()
            getter = f'GameCore::Definitions::Get{row}Definitions()'
            owner = f'GameCore::Definition::{row}'
            collection = f'GameCore::Definition::DefinitionCollectionWithTypeIndex<{owner}>'
            helper = 'WriteIndexToHash' if method == 'WriteDefinition' else 'HashToIndex'
            require(getter in body and f'Serialization::{helper}<{collection} >' in body, symbol)
            normalized = normalize(body, lambda name: name.replace(getter, '$Getter').replace(owner, '$Row'))
            groups['Serialization', method, normalized][address] = symbol
            continue
        match = FUNCTION.search(symbol)
        if not match:
            continue
        method, row = match.groups()
        collection = f'GameCore::Definition::DefinitionCollectionWithTypeIndex<{row}>'
        require(symbol == SIGNATURES[method].format(match[0], collection), symbol)
        address = r['rva']
        start, size = listings.index[address]
        body = listings.data[start:start+size].decode()
        require(body.startswith(f'    {address}:'), address)
        if method in ('HashToIndex', 'IndexToHash', 'ValidateHash'):
            getter = 'GetCollectionIndex' if method == 'HashToIndex' else 'GetTypeHash'
            require((row, getter) in members and f'{row}::{getter}() const@plt' in body, symbol)
            for name in (('Find',) if method != 'IndexToHash' else ('GetCount', 'At', 'Find')):
                require((collection, name) in members and f'{collection}::{name}(' in body, symbol)
        else:
            helper = 'IndexToHash' if method == 'WriteIndexToHash' else 'HashToIndex'
            require(f'Serialization::{helper}<{collection} >' in body, symbol)
        normalized = normalize(body, lambda name: name.replace(row, '$Row'))
        groups['Serialization', method, normalized][address] = symbol
    require(not operators, f"missing production stream operators: {operators}")
    return groups


def review(folder, listings, write=False):
    groups = group(folder, listings)
    destination = ROOT / 'docs/templates/serialization/hash'
    if write:
        destination.mkdir(parents=True, exist_ok=True)
    for name, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, adapters(ROOT))):
        path = destination / name
        if write:
            path.write_text(data)
        else:
            require(path.read_text() == data, f'{path}: serialization hash evidence changed')
    return groups


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    groups = review(evidence(), Listings(evidence()), args.write)
    output = ROOT / 'target/templates/serialization/hash'
    output.mkdir(parents=True, exist_ok=True)
    for name, text in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(groups)):
        (output / name).write_text(text)
    print(f'{sum(map(len, groups.values()))} scalar hash addresses, {len(groups)} variants')
