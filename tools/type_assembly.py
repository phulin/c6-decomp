"""Check XP2 GameCore::Types namespace functions against ELF, DWARF and GNU objdump."""
import argparse
from collections import defaultdict
import json
import re

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import ROOT, require
from template_assembly import indexes, normalize, render
from xp2 import evidence


def group(folder, listings):
    addresses = {r['rva'] for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv')
                 if r['module'] == 'GameCore/Types/Functions'}
    # Namespace functions lack a class DIE. Use the demangled overload and
    # verify its parameter and callee owners against the class and enum cache.
    enums = {r['name'] for r in map(json.loads, (folder / 'enums.jsonl').read_text().splitlines())
             if r['size'] == 4}
    members = {(r['owner'], r['method']) for r in read_tsv(folder / 'methods.tsv') if r['rva']}
    symbols = {r['rva']: r['symbol'] for r in read_tsv(folder.parent / 'graph/symbols.tsv')
               if 'GameCore::Types::' in r['symbol']}
    # Some enum overloads were first modeled in simulator subsystems before
    # the namespace inventory was built. Include their ELF entries as well.
    overloads = {a for a, symbol in symbols.items()
                 if re.fullmatch(r'GameCore::Types::Get(Hash|Index|Name)\(GameCore::[\w:]+\)', symbol)}
    addresses.update(overloads)
    source = (ROOT / 'src/GameCore/Types/Functions.cpp').read_text()
    rows = {}
    for symbol in symbols.values():
        match = re.search(r'GetTypeHashT<.*?Definition::(\w+)>, (GameCore::[\w:]+)>', symbol)
        if match:
            row, enum = match.groups()
            require(enum in enums and enum not in rows, enum)
            rows[enum] = row
    groups = defaultdict(dict)
    for a in sorted(addresses):
        symbol = symbols[a]
        start, size = listings.index[a]
        raw = listings.data[start:start+size].decode()
        require(raw.startswith(f'    {a}:'), a)
        method = re.search(r'GameCore::Types::(\w+)', symbol)[1]
        if symbol.endswith('(GameCore::HashID)'):
            enum = re.search(r'<(GameCore::[\w:]+)>\(', symbol)[1]
        else:
            enum = re.search(r'(GameCore::[\w:]+)\)$', symbol)[1]
        row = rows[enum]
        owner = 'GameCore::Definition::' + row
        collection = 'GameCore::Definition::DefinitionCollectionWithTypeIndex<' + owner + '>'
        if method.startswith('GetType'):
            require(symbol.endswith(f'{method}<{collection}, {enum}>({collection} const&, {enum})'), symbol)
            getter = {'GetTypeHashT': 'GetTypeHash', 'GetTypeIndexT': 'GetCollectionIndex',
                      'GetTypeNameT': 'GetTypeName', 'GetTypeDisplayNameT': 'GetName',
                      'GetTypeDisplayDescriptionT': 'GetDescription'}[method]
            require((owner, getter) in members and f'{owner}::{getter}() const@plt' in raw, symbol)
            for member in ('GetCount', 'At', 'Find'):
                if member == 'Find' and method == 'GetTypeHashT':
                    continue
                if member == 'At' and method == 'GetTypeIndexT':
                    continue
                require((collection, member) in members and f'{collection}::{member}(' in raw, symbol)
        elif method.endswith('T'):
            require(f'GameCore::Types::{method[:-1]}({enum})@plt' in raw, symbol)
        else:
            callee = method.replace('Get', 'GetType') + 'T'
            require(f'GameCore::Definitions::Get{row}Definitions()@plt' in raw and
                    f'{callee}<{collection}, {enum}>' in raw, symbol)
            require(('GameCore::Definition::Repository', f'Get{row}Definitions') in members, symbol)
            key = enum.removeprefix('GameCore::')
            result = {'GetHash': 'std::uint32_t', 'GetIndex': key, 'GetName': 'const char*'}[method]
            binding = (f'// Linux XP2 RVA {a}\n{result} {method}({key} type) {{\n'
                       f'    return {callee}(Definitions::Get{row}Definitions(), type);\n}}')
            require(binding in source, symbol)

        def substitute(name):
            return name.replace(owner, '$Row').replace(enum, '$Enum').replace(f'Get{row}Definitions', 'Get$RowDefinitions')

        groups['Types', method, normalize(raw, substitute)][a] = symbol
    return groups, overloads


def review(folder, listings, write=False):
    groups, overloads = group(folder, listings)
    folder = ROOT / 'docs/templates/types'
    for name, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, overloads)):
        path = folder / name
        if write:
            folder.mkdir(exist_ok=True)
            path.write_text(data)
        else:
            require(path.read_text() == data, f'{path}: type lookup evidence changed')
    return groups


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    groups = review(evidence(), Listings(evidence()), args.write)
    output = ROOT / 'target/templates/types'
    output.mkdir(parents=True, exist_ok=True)
    for name, data in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(groups)):
        (output / name).write_text(data)
    print(f'{sum(map(len, groups.values()))} type lookup addresses, {len(groups)} variants')


if __name__ == '__main__':
    main()
