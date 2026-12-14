"""Audit the cache trade and Lua effects ExecuteGameCore instantiations."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re
import subprocess

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import ROOT, require
from template_assembly import indexes
from xp2 import evidence


def review(folder, listings, write=False):
    owners = ('GameCore::Cache::Trade::Manager', 'GameCore::Lua::IGameEffects')
    methods = {r['rva']: r for r in read_tsv(folder / 'methods.tsv') if r['owner'] in owners}
    symbols = {r['symbol']: r['rva'] for r in read_tsv(folder.parent / 'graph/symbols.tsv')
               if any(owner in r['symbol'] for owner in owners)}

    def instructions(a):
        start, size = listings.index[a]
        raw = listings.data[start:start + size].decode()
        require(raw.startswith(f'    {a}:'), a)
        return [line.split(': ', 1)[1] for line in raw.splitlines()]

    groups = defaultdict(dict)
    bindings = {}
    variants = Counter()
    utility = ['call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>',
               'mov    rcx,QWORD PTR [rax]', 'mov    rdi,rax']
    shapes = {
        'stack': (['push   rax'], 'lea    rdi,[rsp+0x10]', 'pop    rax'),
        'one': (['push   rax', 'mov    QWORD PTR [rsp],rdi'], 'mov    rdi,rsp', 'pop    rax'),
        'two': (['sub    rsp,0x18', 'mov    QWORD PTR [rsp+0x8],rdi',
                 'mov    QWORD PTR [rsp+0x10],rsi'], 'lea    rdi,[rsp+0x8]', 'add    rsp,0x18'),
    }
    for symbol, a in symbols.items():
        if 'ExecuteGameCore<' not in symbol:
            continue
        closure = symbol.split('ExecuteGameCore<')[1].split('>(')[0]
        parent = symbols[closure.split('::$_')[0]]
        method = methods[parent]
        require(symbol.endswith(f'>({closure})'), symbol)
        require(instructions(parent).count(f'call   {a[2:]} <{symbol}>') == 1, parent)
        target = closure + '::operator()() const'
        op = symbols[target]
        code = instructions(a)
        bindings[a] = (parent, op, method['owner'], method['method'], symbol)
        for name, (setup, arg, restore) in shapes.items():
            if code == [*setup, *utility, 'call   QWORD PTR [rcx+0x40]', arg,
                        f'call   {op[2:]} <{target}>', *utility, restore, 'jmp    QWORD PTR [rcx+0x38]']:
                variants[method['owner'], name] += 1
                body = '\n'.join(code).replace(f'{op[2:]} <{target}>', '<operator()>')
                groups['GameCore', 'ExecuteGameCore', body][a] = (
                    f"{parent} {method['declaration']} {symbol} {op}")
                break
        else:
            raise ValueError(f'{a}: unexpected instructions {code}')
    require(variants == {(owners[0], 'stack'): 23, (owners[1], 'stack'): 6,
                         (owners[1], 'one'): 6, (owners[1], 'two'): 27}, str(variants))
    base = ROOT / 'docs/templates/execute_game_core'
    if write:
        base.mkdir(exist_ok=True)
    for name, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, set())):
        path = base / name
        if write:
            path.write_text(data)
        require(path.read_text() == data, str(path))
    return bindings


def verify_dwarf(bindings, image):
    # Pinned compile-unit DIE offsets avoid a whole-image DWARF dump.
    remaining = {a: row[-1] for a, row in bindings.items()}
    for offset in ('0x05baff8e', '0x0a7d9950'):
        dump = subprocess.check_output(['llvm-dwarfdump-18', f'--debug-info={offset}',
                                        '--show-children', image], text=True)
        for die in re.split(r'0x[0-9a-f]+: +DW_TAG_subprogram\n', dump):
            if 'DW_AT_name\t("ExecuteGameCore<' not in die:
                continue
            head, _, param = die.partition('DW_TAG_template_type_parameter')
            a = hex(int(re.search(r'DW_AT_low_pc\s+\((0x\w+)\)', head)[1], 16))
            name = re.search(r'DW_AT_linkage_name\s+\("(.+)"', head)[1]
            symbol = subprocess.check_output(['c++filt', name], text=True).strip()
            closure = re.search(r'DW_AT_type\s+\((0x\w+) "class "', head)[1]
            require(remaining.pop(a) == symbol and '("func")' in head and
                    closure in param.split('DW_AT_name')[0], a)
    require(not remaining, str(remaining))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    parser.add_argument('--image', type=Path, help='also check the by-value closure DWARF types')
    args = parser.parse_args()
    bindings = review(evidence(), Listings(evidence()), args.write)
    if args.image:
        verify_dwarf(bindings, args.image)
