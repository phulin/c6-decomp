"""Check XP2 array template instantiations and their collection and stream calls."""
import argparse
from collections import defaultdict
import re

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import ROOT, require
from template_assembly import adapters, indexes, normalize, render
from xp2 import evidence


FUNCTION = re.compile(r'^(?:bool|int) Serialization::(WriteIndexHashArray|ReadIndexHashArray'
                      r'|ReadIndexHashArrayVersioned|ReadArrayVersioned)<')
COLLECTION = re.compile(r'GameCore::Definition::DefinitionCollectionWithTypeIndex<'
                        r'(GameCore::Definition::\w+)>')


def group(folder, listings):
    members = {(r['owner'], r['method']) for r in read_tsv(folder / 'methods.tsv') if r['rva']}
    groups = defaultdict(dict)
    for record in read_tsv(folder.parent / 'graph/symbols.tsv'):
        symbol = record['symbol']
        match = FUNCTION.match(symbol)
        if not match:
            continue
        method = match[1]
        address = record['rva']
        start, size = listings.index[address]
        body = listings.data[start:start+size].decode()
        require(body.startswith(f'    {address}:'), address)
        if method.endswith('Versioned'):
            require('cmp    DWORD PTR [r8],ecx' in body and 'jle ' in body, symbol)
        if method == 'ReadArrayVersioned':
            require('*, unsigned long, int, int&&,' in symbol and 'jae ' in body and
                    'Serialization::operator>>' in body, symbol)
            normalized = normalize(body, lambda name: name)
        else:
            # Nested IndexList values have their own collection before the outer one.
            collection = list(COLLECTION.finditer(symbol.partition('(')[0]))[-1]
            owner, row = collection[0], collection[1]
            require('mov    al,0x1' in body, symbol)
            if method == 'ReadIndexHashArray':
                require(f'Serialization::HashToIndex<{owner} >' in body and 'js ' in body and
                        body.count('operator>><unsigned int>') >= 2, symbol)
            else:
                write = method == 'WriteIndexHashArray'
                getter = 'GetTypeHash' if write else 'GetCollectionIndex'
                require((row, getter) in members and f'{row}::{getter}() const@plt' in body, symbol)
                for name in (('GetCount', 'At') if write else ('begin', 'end')):
                    require((owner, name) in members and f'{owner}::{name}(' in body, symbol)
                if write:
                    require(body.count('operator<< <unsigned int>') >= 2, symbol)
                else:
                    require('Serialization::ReadIndexHashArray<' in body and f'{owner} const&)@plt' in body,
                            symbol)
            normalized = normalize(body, lambda name: name.replace(owner, '$Collection')
                                   .replace(row + '::', '$Row::'))
        groups['Serialization', method, normalized][address] = symbol
    return groups


def review(folder, listings, write=False):
    groups = group(folder, listings)
    destination = ROOT / 'docs/templates/serialization/array'
    for name, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, adapters(ROOT))):
        path = destination / name
        if write:
            path.write_text(data)
        else:
            require(path.read_text() == data, f'{path}: array evidence changed')
    return groups


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    groups = review(evidence(), Listings(evidence()), args.write)
    output = ROOT / 'target/templates/serialization/array'
    output.mkdir(parents=True, exist_ok=True)
    for name, text in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(groups)):
        (output / name).write_text(text)
    print(f'{sum(map(len, groups.values()))} array addresses, {len(groups)} variants')
