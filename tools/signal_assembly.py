"""Check XP2 signal slots, their lambda operators, invocation and collectors."""
import argparse
from collections import defaultdict
import re

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import ROOT, require
from template_assembly import indexes, normalize, parse_owner, render
from xp2 import evidence


def canonical(name):
    # ELF spells qualifiers after their types and prints unsigned template suffixes.
    name = re.sub(r'(\d)u\b', r'\1', name)
    name = re.sub(r'const ([\w:]+(?:<[\w:]+>)?)(?= [*&])', r'\1 const', name)
    return name.replace(' ', '')


def group(folder, listings):
    modules = {r['rva']: r['module'] for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv')
               if r['module'] in {'GameCore/Message/Functions', 'GameCore/Message/CollectorOr',
                                  'GameCore/Message/SignalBase/CollectorDefault',
                                  'GameCore/Message/SignalBase/CollectorInvocation', 'GameCore/Player/Signals/Collectors'}
               and r['rva'] != '0x2b4d1d0'}
    owners = {r['owner'] for r in read_tsv(folder / 'classes.tsv')}
    methods = {r['rva']: r for r in read_tsv(folder / 'methods.tsv') if r['rva'] in modules}
    symbols, closures = {}, {}
    for r in read_tsv(folder.parent / 'graph/symbols.tsv'):
        name = r['symbol']
        if r['rva'] in modules:
            symbols[r['rva']] = name
        elif name.startswith('GameCore::Message::Slot<') and '}::operator()(' in name:
            closures[name] = r['rva']

    def assembly(address):
        start, size = listings.index[address]
        raw = listings.data[start:start+size].decode()
        require(raw.startswith(f'    {address}:'), address)
        return raw

    groups = defaultdict(dict)
    adapters = set()
    for a, module in modules.items():
        name = symbols[a]
        raw = assembly(a)
        if module == 'GameCore/Message/Functions':
            # Namespace functions have no class DIE. Match the ELF signature to
            # the factory's exact std::function constructor and lambda symbol.
            cb, slot = name.split(' GameCore::Message::Slot<')
            ts, owner, mode, result, member, args = re.fullmatch(
                r'(.+?)>\((.+?)([&*]), (.+?) \((.+?)::\*\)\((.*)\)\)', slot).groups()
            require(owner == member and owner in owners, name)
            expected = [owner, result] if mode == '*' else [owner, member, result]
            if args:
                expected.append(args)
            require(ts.strip() == ', '.join(expected) and cb == f'std::__1::function<{result} ({args})>', name)
            closure = f'GameCore::Message::Slot<{slot}::{{lambda({args})#1}}'
            ctor = f'{cb}::function<{closure}, void>({closure})@plt'
            require(f'<{ctor}>' in raw and raw.count(': call ') == 1, name)
            op = 'SlotPointer' if mode == '*' else 'SlotReference'
            groups['Message', op, normalize(raw, lambda n: n.replace(ctor, '$construct'))][a] = name
            callback = f'{closure}::operator()({args}) const'
            addr = closures.pop(callback)
            body = normalize(assembly(addr), lambda n: n)
            require('+0x8]' in body and '+0x10]' in body and ',0x1' in body
                    and '*1-0x1]' in body and re.search(r' (?:call|jmp) r\w+\b', body), callback)
            groups['Message', op + 'Callback', body][addr] = callback
            continue

        row = methods[a]
        require(row['owner'] in owners and canonical(name).startswith(canonical(row['owner']) + '::'), name)
        if not module.endswith('CollectorInvocation'):
            adapters.add(a)
            family = row['owner'].split('<', 1)[0].split('::')[-1]
            method = 'Collect' if row['method'] == 'operator()' else row['method']
            groups[family, method, normalize(raw, lambda n: n)][a] = name + ' ' + row['declaration']
            continue

        owner, (collector, signature), method = parse_owner(name, 'GameCore::Message::SignalBase::CollectorInvocation')
        result, args = signature.split(' (', 1)
        args = args[:-1]
        cb = f'std::__1::function<{signature}>'
        tail = ', ' + args if args else ''
        require(method == f'Invoke({collector}&, {cb} const&{tail})' and row['method'] == 'Invoke'
                and row['line'] == ('65' if result == 'void' else '56'), name)
        call = f'{cb}::operator()({args}) const@plt'
        collect = f'{collector}::operator()({"" if result == "void" else result})@plt'
        require(raw.count(f'<{call}>') == raw.count(f'<{collect}>') == 1 and raw.index(call) < raw.index(collect), name)

        def substitute(n):
            return n.replace(call, '$callback').replace(collect, '$collector')

        groups['CollectorInvocation', 'Invoke', normalize(raw, substitute)][a] = owner
    require(not closures and len(adapters) == 15 and len(modules) == 530, 'unexpected signal inventory')
    return groups, adapters


def review(folder, listings, write=False):
    groups, adapters = group(folder, listings)
    folder = ROOT / 'docs/templates/signals'
    for name, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, adapters)):
        path = folder / name
        if write:
            folder.mkdir(exist_ok=True)
            path.write_text(data)
        else:
            require(path.read_text() == data, f'{path}: signal evidence changed')
    return groups


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    groups = review(evidence(), Listings(evidence()), args.write)
    output = ROOT / 'target/templates/signals'
    output.mkdir(parents=True, exist_ok=True)
    for name, data in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(groups)):
        (output / name).write_text(data)
    print(f'{sum(map(len, groups.values()))} signal addresses, {len(groups)} variants')
