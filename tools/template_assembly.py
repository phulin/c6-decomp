"""Consolidate XP2 class-template listings while preserving call identities and control flow."""
import argparse
from collections import Counter, defaultdict
import hashlib
import re

from class_assembly import read_tsv
from inventory import ROOT, require
from xp2 import evidence

# DWARF extraction covers GameCore/GameEffects. The other owners are resolved by
# their actual ELF member qualifier, never by finding a type in an argument.
DWARF = {
    'GameCore::AI::RegionEvaluator', 'GameCore::Definition::DefinitionCollection',
    'GameCore::Definition::DefinitionCollectionWithTypeIndex',
    'GameCore::Definition::DefinitionReferenceCollection', 'GameCore::Game::DiplomaticRelationship',
    'GameCore::AutoRegister', 'GameCore::Optional', 'GameCore::ParentPtr', 'GameCore::StaticRegistry',
    'GameCore::IndexList', 'GameCore::Map::(anonymous namespace in Route_Instance.cpp:0)::SparseAttributeTable',
    'GameCore::Message::Signal', 'GameCore::Message::SignalBase::ProtoSignal', 'GameCore::TPlotCoord2',
    'GameCore::Utilities::Queue', 'GameCore::Utilities::WeightedVector', 'GameEffects::FactoryRepository',
}
ELF = {'CoreComponent', 'CoreComponentContainer', 'FAutoVariable', 'FixedPointT',
       'RecycledIDContainer', 'Types::Vector'}
NESTED = ('::SignalLink', '::WeightedElement')


def parse_owner(symbol, family):
    """Read the class arguments, including function signatures and nested templates."""
    prefix = family.replace('namespace in Route_Instance.cpp:0', 'namespace') + '<'
    start = symbol.index(prefix)
    first = start + len(prefix)
    args = []
    depth = 0
    for i in range(first, len(symbol)):
        c = symbol[i]
        if c in ',>' and depth == 0:
            args.append(symbol[first:i].strip())
            first = i + 1
            if c == '>':
                if symbol[i+1:i+3] != '::':
                    return None
                return symbol[start:i+1], args, symbol[i+3:]
        elif c in '<([':
            depth += 1
        elif c in '>)]':
            depth -= 1
    raise ValueError(symbol)


INDEXED = 'GameCore::Definition::DefinitionCollectionWithTypeIndex'
COMPARISONS = {
    'push_back($T0*)': {'$T0 const*, $T0 const*': 'RowLessRow'},
    'Find(unsigned int) const': {
        '$T0 const*, unsigned int': 'RowLessKey',
        'unsigned int, $T0 const*': 'KeyLessRow',
    },
}


def methods(folder, addresses):
    owners = {}
    indexed_parents = set()
    for r in read_tsv(folder / 'methods.tsv'):
        family = r['owner'].partition('<')[0]
        if r['rva'] in addresses and family in DWARF and r['owner'].endswith(('>', *NESTED)):
            owners[r['rva']] = family
            if family == INDEXED:
                indexed_parents.add((r['owner'], r['method']))
    for r in read_tsv(folder.parent / 'graph/symbols.tsv'):
        a = r['rva']
        if a not in addresses:
            continue
        symbol = r['symbol']
        family = owners.get(a, symbol.partition('<')[0])
        # Comparator call operators have their own ELF symbols. Resolve the
        # enclosing member against DWARF before grouping their full signatures.
        if family == INDEXED and '::{lambda' in symbol:
            parent = symbol.partition('::{lambda')[0]
            owner, _, method = parent.partition('(')[0].rpartition('::')
            require((owner, method) in indexed_parents, symbol)
        elif a not in owners and family not in ELF:
            continue
        parts = parse_owner(symbol, family)
        if not parts:
            require(a not in owners, symbol)
            continue
        owner, args, member = parts
        yield a, family.split('::')[-1], owner, args, member


def parametrize(family, owner, args, member):
    # Do not substitute raw numbers or scalar names globally. An unrelated
    # argument can be spelled identically, e.g. IndexList<int>::operator[](int).
    tokens = {owner: '$Self'}
    for i, arg in enumerate(args):
        if '::' in arg or '<' in arg or '(' in arg:
            tokens[arg.removeprefix('&')] = f'$T{i}'
    regex = re.compile('|'.join(map(re.escape, sorted(tokens, key=len, reverse=True))))
    def substitute(text):
        text = regex.sub(lambda m: tokens[m[0]], text)
        if family in ('WeightedVector', 'Queue'):
            element = '$Self::WeightedElement' if family == 'WeightedVector' else '$T0'
            prefix = f'DefaultInline<{element}, '
            text = text.replace(prefix + args[1] + 'u,', prefix + '$N,')
            if member.startswith('push_back(') and text == f'push_back({args[0]} const&, int)':
                text = 'push_back($T0 const&, int)'
        if family == 'Signal':
            # GNU demangling separates adjacent closing brackets when the
            # collector itself is templated. This disappears after substitution.
            text = text.replace('ProtoSignal<$T0, $T1 >', 'ProtoSignal<$T0, $T1>')
        if family == 'ProtoSignal' and member.startswith('Dispatch('):
            types = member[len('Dispatch('):-1]
            if types and '::Invoke(' in text:
                suffix = ', ' + regex.sub(lambda m: tokens[m[0]], types) + ')@plt'
                if text.endswith(suffix):
                    text = text[:-len(suffix)] + ', $Args...)@plt'
        return text
    return substitute


def normalize(raw, subst):
    lines = [line.strip().split(': ', 1) for line in raw.splitlines()]
    labels = {a[2:]: f'L{i}' for i, (a, _) in enumerate(lines)}
    body = []
    for i, (_, instruction) in enumerate(lines):
        op, _, operands = instruction.partition(' ')
        operands = operands.strip()
        if op.startswith('j') or op == 'call':
            dest, sep, name = operands.partition(' <')
            if dest in labels:
                operands = labels[dest]
            elif sep:
                # Keep names, overloads, thunks and PLT suffix. Indirect calls
                # retain their memory operand and slot offset.
                operands = subst(name[:-1])
        if '[rip' in operands and '#' in operands:
            code, target = operands.split('#', 1)
            target = target.strip()
            if '<vtable for ' + '$Self' in subst(target):
                target = 'vtable($Self)'
            # An address-only data reference may identify a different constant.
            # Preserve the target address even when objdump names a nearby object.
            operands = re.sub(r'\[rip[^]]*\]', '[rip]', code.strip()) + ' # ' + target
        body.append(f'L{i} {op} {operands}'.rstrip())
    return '\n'.join(body)


def overload(family, member, subst):
    # Dispatch consumes the argument pack of the signal signature. Its ABI
    # and collector-dependent branches remain in the listing.
    if family == 'ProtoSignal' and member.startswith('Dispatch('):
        return 'Dispatch(Args...)'
    return subst(member)


def group(folder, addresses, listing):
    groups = defaultdict(dict)
    seen = {}
    for address, family, owner, args, member in methods(folder, addresses):
        offset, size = listing.index[address]
        raw = listing.data[offset:offset+size].decode()
        require(raw.startswith(f'    {address}:'), f'wrong extent at {address}')
        subst = parametrize(family, owner, args, member)
        key = (family, overload(family, member, subst), normalize(raw, subst))
        require(address not in seen or seen[address] == key, f'ambiguous method {address}')
        seen[address] = key
        groups[key][address] = owner
    return groups


def render(groups):
    # One readable, parameterized exemplar per reviewed operation. Also emit
    # every distinct machine variant for inspecting cleanup, layout and ABI.
    instances = ['rva\toperation\tvariant\towner']
    examples = ['variant\toperation\tfamily\tmethod\tcount\texample']
    listing = []
    operations = defaultdict(list)
    for key, addresses in sorted(groups.items()):
        family, method, body = key
        op = operation(family, method)
        code = hashlib.sha256('\n'.join(key).encode()).hexdigest()[:16]
        example = min(addresses)
        examples.append(f'{code}\t{op}\t{family}\t{method}\t{len(addresses)}\t{example}')
        header = f'; {code} {family}::{method} ({len(addresses)} bodies)'
        owner = f'; {example} {addresses[example]}'
        listing.extend([header, owner, body, ''])
        operations[op].append((len(addresses), example, code, owner, body))
        for a, instance in sorted(addresses.items()):
            instances.append(f'{a}\t{op}\t{code}\t{instance}')

    compact = []
    for op, variants in sorted(operations.items()):
        count = sum(v[0] for v in variants)
        _, _, code, owner, body = max(variants)
        compact.extend([f'; {op} ({count} instances, {len(variants)} variants, exemplar {code})',
                        owner, body, ''])
    return ['\n'.join(lines) + '\n' for lines in (instances, examples, compact, listing)]


def universe(root):
    return {r['rva'] for path in [root / 'docs/scaffold_inventory.tsv', *sorted((root / 'docs/functions').glob('*.tsv'))]
            for r in read_tsv(path)}


def operation(family, method):
    # Group ABI variants under one named implementation. Retain overloads
    # when the source operation depends on the kind of argument.
    name, _, args = method.partition('(')
    if family == 'DefinitionCollectionWithTypeIndex' and '::{lambda' in method:
        parent, _, closure = method.partition('::{lambda')
        for params, comparison in COMPARISONS.get(parent, {}).items():
            if closure == f'({params})#1}}::operator()({params}) const':
                return family + '.' + comparison
        raise ValueError(method)
    if family == 'AutoRegister':
        # GameEffects::AutoRegister has a different registry and constructor.
        return 'GameCore.AutoRegister.' + name
    if family == 'StaticRegistry' and name.startswith('Register<'):
        name = 'Register'
    if family in ('Optional', 'ParentPtr'):
        if name == 'operator bool':
            name = 'Bool'
        if name in (family, 'operator=') and args != ')':
            if '$Self' in args:
                name += 'Move' if '&&' in args else 'Copy'
            elif 'nullptr' in args:
                name += 'Null'
            else:
                name += 'Value'
        if name in ('Get', 'operator->', 'operator*') and method.endswith(' const'):
            name += 'Const'
    if name.startswith('DoReset<'):
        name = 'DoReset'
    if name.startswith('operator int'):
        name = 'data'
    if family == 'Queue' and name in {'PushFront', 'PushBack', 'Remove'} and '$Self' in args:
        name += 'Range'
    if family == 'IndexList' and name == 'Reset' and args != ')':
        name = 'ResetValue'
    if name in {'Find', 'FindIndex'} and args.startswith('char const*'):
        name += 'ByName'
    if family == 'RecycledIDContainer' and name == 'Remove' and 'iterator' in args:
        name += 'Iterator'
    if family == 'SparseAttributeTable' and 'PlotCoord' in args:
        name += 'Coord'
    if family == 'SparseAttributeTable' and args.startswith('int, int'):
        name += 'XY'
    if name == family and 'const*' in args:
        name += 'Range'
    return family + '.' + name.replace('::', '.')


def indexes(groups, adapters):
    addresses = ['rva\toperation\tarchetype']
    reviews = ['archetype\tcount\texample\toperation\tvariants\tsha256']
    by_method = defaultdict(dict)
    for (family, method, body), rows in groups.items():
        key = operation(family, method)
        by_method[key][method, body] = rows
    for key, variants in sorted(by_method.items()):
        members = {a for rows in variants.values() for a in rows}
        digest = hashlib.sha256()
        for (method, body), rows in sorted(variants.items()):
            digest.update(f'{method}\n{body}\n'.encode())
            for a, owner in sorted(rows.items()):
                digest.update(f'{a} {owner}\n'.encode())
        site = key if members - adapters else '-'
        reviews.append(f'{key}\t{len(members)}\t{min(members)}\t{site}\t{len(variants)}\t{digest.hexdigest()}')
        for a in sorted(members):
            override = '-' if a in adapters and site != '-' else ''
            addresses.append(f'{a}\t{override}\t{key}')
    return ['\n'.join(lines) + '\n' for lines in (addresses, reviews)]


def adapters(root):
    result = set()
    for folder, glob in [('src', '*.cpp'), ('include', '*.hpp')]:
        for path in (root / folder).rglob(glob):
            for marker in re.findall(r'^\s*// Linux XP2 RVA (.*)', path.read_text(), re.M):
                result.update(re.findall('0x[0-9a-f]+', marker))
    return result


def check_proto_signal(groups):
    """Match the shared template and the three map entries to their native owner."""
    owner = 'GameCore::Message::SignalBase::ProtoSignal'
    expected = {a: owner + '::' + method.partition('(')[0]
                for (family, method, _), rows in groups.items() if family == 'ProtoSignal'
                for a in rows}
    records = {r['rva']: r['implementation']
               for name in ('template_methods.tsv', 'game_components.tsv')
               for r in read_tsv(ROOT / 'docs/functions' / name)
               if r['implementation'].startswith(owner + '::')}
    require(len(expected) == 2255 and records == expected, 'ProtoSignal method records differ from XP2')
    module = owner.replace('::', '/')
    inventory = {r['rva'] for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv')
                 if r['module'] == module}
    require(inventory == expected.keys() - {'0x2667740', '0x268e9d0', '0x2a492b0'},
            'ProtoSignal scaffold module differs from XP2')


def review(groups, write):
    check_proto_signal(groups)
    folder = ROOT / 'docs/templates/core'
    if write:
        folder.mkdir(parents=True, exist_ok=True)
    for name, text in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, adapters(ROOT))):
        path = folder / name
        if write:
            path.write_text(text)
        else:
            require(path.read_text() == text, f'{path}: template evidence or adapter bindings changed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    from inline_assembly import Listings
    groups = group(evidence(), universe(ROOT), Listings(evidence()))
    review(groups, args.write)
    output = ROOT / 'target/templates'
    output.mkdir(parents=True, exist_ok=True)
    for name, text in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(groups)):
        (output / name).write_text(text)
    counts = Counter()
    for (family, method, body), members in groups.items():
        counts[family] += len(members)
    for family in sorted(counts):
        methods = {operation(f, m) for f, m, _ in groups if f == family}
        print(f'{family}: {counts[family]} addresses / {len(methods)} operations')
    print(f'{sum(counts.values())} addresses / {len(groups)} assembly variants / '
          f'{len({operation(f, m) for f, m, _ in groups})} operations')


if __name__ == '__main__':
    main()
