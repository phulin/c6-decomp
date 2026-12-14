"""Verify Linux XP2 definition export slots, catalog bindings and lookup templates."""
import argparse
from collections import defaultdict
import json
import re
import subprocess

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import MODULE, ROOT, digest, require
from template_assembly import indexes, normalize
from xp2 import evidence


OWNER = 'GameCore::Exports::Definitions'
PREFIX = 'GameCore::Exports::'
COLLECTION = 'GameCore::Definition::DefinitionCollectionWithTypeIndex'
FIELDS = {'GetTypeNameT': 'GetTypeName', 'GetTypeDisplayNameT': 'GetName',
          'GetTypeDisplayDescriptionT': 'GetDescription'}


def slots(folder, symbols, raw):
    # The two address points are installed at 0x2c7ea60. Read the relocations
    # because the shared object's on-disk vtable entries lack resolved pointers.
    image = folder.parents[2] / 'c6-assets-linux/libGameCore_XP2.so'
    require(digest(image) == MODULE, 'wrong XP2 module')
    first, second = 0x3aebf30, 0x3aec520
    targets = {}
    with subprocess.Popen(['readelf', '-Wr', image], stdout=subprocess.PIPE, text=True) as proc:
        for line in proc.stdout:
            if line.startswith(('0000000003aeb', '0000000003aec')) and 'R_X86_64_64' in line:
                offset, _, _, value, *_ = line.split()
                targets[int(offset, 16)] = symbols.get(hex(int(value, 16)))
    require(proc.returncode == 0, 'cannot read XP2 relocations')
    with (folder / 'types.jsonl').open() as stream:
        layout = next(json.loads(line) for line in stream if f'"name":"{OWNER}"' in line
                      and json.loads(line)['name'] == OWNER)
    require([(base['name'], base['offset']) for base in layout['bases']] ==
            [('GameCore::Interfaces::IDefinitions1', 0), ('GameCore::Interfaces::IDefinitions2', 8)], OWNER)
    by_name = {s: a for a, s in symbols.items()}
    for i, (start, size) in enumerate(((first, 183), (second, 8)), 1):
        name = f'IDefinitions{i}'
        header = (ROOT / f'include/GameCore/Interfaces/{name}.hpp').read_text()
        methods = re.findall(r'virtual .*? (\w+\([^)]*\)) = 0;', header)
        require(len(methods) == size - 2, name)
        for slot, method in enumerate(methods, 2):
            sym = OWNER + '::' + method
            target = targets[start + 8 * slot]
            if i == 1:
                require(target == sym, sym)
            else:
                require(target == 'non-virtual thunk to ' + sym, sym)
                if method.startswith('GetType'):
                    require(f'<{sym}@plt>' in raw(by_name[target]), sym)
                else:
                    require('xor    eax,eax' in raw(by_name[target]), sym)
                if not method.startswith('GetDefinition'):
                    require(targets[first + 8 * (183 + slot - 2)] == sym, sym)


def review(folder, listings, write=False, check_slots=False):
    def raw(a):
        start, size = listings.index[a]
        body = listings.data[start:start+size].decode()
        require(body.startswith(f'    {a}:'), a)
        return body

    symbols = {r['rva']: r['symbol'] for r in read_tsv(folder.parent / 'graph/symbols.tsv')
               if PREFIX + 'GetType' in r['symbol'] or OWNER + '::' in r['symbol']}
    members = set()
    declarations = {}
    for r in read_tsv(folder / 'methods.tsv'):
        if r['rva']:
            members.add((r['owner'], r['method']))
            if r['owner'] == OWNER:
                declarations[r['rva']] = r['declaration'].replace('uint ', 'unsigned int ').replace(' * ', '* ')
    enums = {r['name'] for r in map(json.loads, (folder / 'enums.jsonl').read_text().splitlines())
             if r['size'] == 4}
    source = (ROOT / 'src/GameCore/Exports/Definitions.cpp').read_text()
    groups = defaultdict(dict)
    helpers = {}
    for a, sym in symbols.items():
        if PREFIX + 'GetType' not in sym:
            continue
        method, row, enum = re.search(r'Exports::(\w+)<.*?Definition::(\w+)>, (GameCore::[\w:]+)>', sym).groups()
        owner = 'GameCore::Definition::' + row
        collection = f'{COLLECTION}<{owner}>'
        result = 'char const*' if method in FIELDS else 'unsigned int'
        require(enum in enums and sym == f'{result} {PREFIX}{method}<{collection}, {enum}>'
                f'({collection} const&, {enum})', sym)
        field = FIELDS.get(method, 'GetTypeHash')
        body = raw(a)
        require((owner, field) in members and f'<{owner}::{field}() const@plt>' in body, sym)
        for callee in ['GetCount', 'At'] + (['Find'] if method in FIELDS else
                                           ['size'] if method == 'GetTypeIndexT' else []):
            require((collection, callee) in members and f'<{collection}::{callee}(' in body, sym)
        require('GameCore::HashID::IsHash() const@plt' in body, sym)
        if method in FIELDS:
            require('# 2dfcd52 ' in body, sym)
        groups['Exports', method, normalize(body, lambda x: x.replace(owner, '$Row'))][a] = sym
        helpers[sym] = method, row, enum

    wrappers = set()
    for a, sym in symbols.items():
        if not sym.startswith(OWNER + '::Get'):
            continue
        method, enum = sym.removeprefix(OWNER + '::').split('(')
        enum = enum[:-1]
        body = raw(a)
        if method == 'GetDefinition':
            require('xor    eax,eax' in body, sym)
            continue
        calls = re.findall('<(.*)@plt>', body)
        require(len(calls) == 3 and calls[0] == 'GameCore::Context::Globals::GetDefinitions()', sym)
        row = re.fullmatch(r'GameCore::Definitions::Get(\w+)Definitions\(\)', calls[1])[1]
        require(('GameCore::Definition::Repository', 'Get' + row + 'Definitions') in members, sym)
        getter = calls[1]
        if enum:
            helper, target, key = helpers[calls[2]]
            require((row, enum) == (target, key), sym)
            expr = f'{helper}({getter}, eType)'
            miss = 'UINT32_MAX' if method in ('GetTypeIndex', 'GetTypeHash') else 'nullptr'
        else:
            require(calls[2] == f'{COLLECTION}<GameCore::Definition::{row}>::GetCount() const', sym)
            expr, miss = getter + '.GetCount()', '0'
        result = 'const char*' if miss == 'nullptr' else 'unsigned int'
        param = enum + ' eType' if enum else ''
        binding = (f'// Linux XP2 RVA {a}\n{result} Definitions::{method}({param}) {{\n'
                   f'    if (!GameCore::Context::Globals::GetDefinitions()) return {miss};\n'
                   f'    return {expr};\n}}')
        require(binding in source and declarations[a] == f'virtual {result} {method}({param});', sym)

        def substitute(x):
            x = x.replace('GameCore::Definition::' + row, '$Row').replace(getter, '$Getter')
            return x.replace(enum, '$Enum') if enum else x
        groups['Definitions', method.split('_')[0], normalize(body, substitute)][a] = sym
        wrappers.add(a)
    require((len(helpers), len(wrappers)) == (146, 185), 'incomplete catalog exports')
    if check_slots:
        slots(folder, symbols, raw)
        print('Both definition interface vtables verified')
    output = ROOT / 'docs/templates/exports'
    for filename, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, wrappers)):
        path = output / filename
        if write:
            output.mkdir(exist_ok=True)
            path.write_text(data)
        else:
            require(path.read_text() == data, f'{path}: changed export assembly')
    print(f'{len(wrappers)} export bindings, {len(helpers)} lookup templates verified')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    review(evidence(), Listings(evidence()), parser.parse_args().write, check_slots=True)
