"""Rebuild the XP2 behavior tree storage groups from DWARF and pinned GNU listings."""
import argparse
from collections import defaultdict
import re

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import ROOT, require
from template_assembly import indexes, normalize, render
from xp2 import evidence

NAMESPACE = 'GameCore::AI::BehaviorTree::'
FAMILIES = ('BlackboardData', 'BlackboardVector', 'SharedData', 'Blackboard', 'BehaviorTreePriority', 'NodeDefinition')


def operation(row):
    family = row['owner'].removeprefix(NAMESPACE).partition('<')[0]
    method, decl = row['method'], row['declaration']
    if family not in FAMILIES:
        return
    if family == 'NodeDefinition':
        require(method.startswith('Get<') and row['line'] == '259' and
                decl == f'{NAMESPACE}SharedData{method[3:]} & {method}(unsigned int i);',
                f"unexpected NodeDefinition accessor at {row['rva']}")
        return family, 'Get'
    if family == 'Blackboard':
        if not method.startswith(('GetList<', 'Get<')):
            return
        method = method.partition('<')[0]
    if method == 'BlackboardData':
        method = 'default' if '()' in decl else 'copy'
    elif method == 'BehaviorTreePriority':
        method = 'default' if '()' in decl else 'value'
    elif method == 'operator<':
        return family, 'less'
    elif method == 'emplace' and '()' not in decl:
        method = 'insert'
    if decl.endswith(' const;'):
        method += 'Const'
    return family, method


def review(folder, listings, write=False):
    modules = {'GameCore/AI/BehaviorTree/' + family for family in FAMILIES}
    addresses = {r['rva'] for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv') if r['module'] in modules}
    methods = {r['rva']: r for r in read_tsv(folder / 'methods.tsv') if r['rva'] in addresses}
    require(methods.keys() == addresses, 'missing blackboard DWARF')
    entries = {a: operation(row) for a, row in methods.items()}
    groups = defaultdict(dict)
    for row in read_tsv(folder.parent / 'graph/symbols.tsv'):
        a, symbol = row['rva'], row['symbol']
        pair = entries.get(a)
        if symbol.startswith(('Serialization::operator<<(Serialization::OStream&, ' + NAMESPACE + 'BehaviorTreePriority<',
                              'Serialization::operator>>(Serialization::IStream&, ' + NAMESPACE + 'BehaviorTreePriority<')):
            pair = ('BehaviorTreePriority', 'write' if 'operator<<' in symbol else 'read')
        if not pair:
            continue
        family, method = pair
        require(NAMESPACE + family in symbol, symbol)
        start, size = listings.index[a]
        raw = listings.data[start:start+size].decode()
        require(raw.startswith(f'    {a}:'), a)

        def substitute(name):
            return re.sub(r'BehaviorTreePriority<(GameCore::\w+Types|unsigned int)>',
                          'BehaviorTreePriority<$Item>', name)

        groups[family, method, normalize(raw, substitute)][a] = symbol
    require(sum(map(len, groups.values())) == 620, 'unexpected storage group coverage')
    base = ROOT / 'docs/templates/blackboard'
    for name, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, set())):
        path = base / name
        if write:
            base.mkdir(exist_ok=True)
            path.write_text(data)
        else:
            require(path.read_text() == data, f'{path}: blackboard evidence changed')
    return groups


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    groups = review(evidence(), Listings(evidence()), args.write)
    output = ROOT / 'target/templates/blackboard'
    output.mkdir(parents=True, exist_ok=True)
    for name, data in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(groups)):
        (output / name).write_text(data)
    print(f'{sum(map(len, groups.values()))} storage addresses, {len(groups)} variants')
