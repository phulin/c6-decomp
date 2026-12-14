"""Verify Lua template sites against DWARF, ELF and the pinned instruction cache."""
import argparse
from collections import defaultdict
import re

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import ROOT, require
from template_assembly import indexes, normalize, parametrize, parse_owner, render
from xp2 import evidence


def check_method(row, raw):
    """Check the conversions in call order against the DWARF member pointer."""
    a = row['rva']
    signature = row['declaration'].partition('(lua_State * L, ')[2]
    result, parameters = signature.split('::* func)(')
    result = result.rsplit('(', 1)[0].strip()
    params = parameters.split(')')[0]
    arguments = params.split(', ') if params else []

    def canonical(t):
        if t.endswith(' const'):
            t = 'const ' + t[:-6]
        return t.replace('8u>', '8>').replace('char const*', 'const char *').strip()

    calls = re.findall(r'Args::toValue<(.+?)>\(lua_State', raw)
    returns = re.findall(r'Args::pushValue<(.+?)>\(lua_State', raw)
    require(list(map(canonical, calls)) == arguments, f'{a}: {calls} != {arguments}')
    require(list(map(canonical, returns)) == ([] if result == 'void' else [result]),
            f'{a}: {returns} != {result}')
    require(len(re.findall(r'call +(?:r\w+|QWORD PTR \[rsp\+0x1[08]\])\n', raw)) == 1, f'{a}: expected one member call')
    require(raw.count('_Unwind_Resume') == int('basic_string' in result), a)


def group(folder, listings):
    families = {'MethodWrapper', 'ScopedInstance', 'ScopedVirtualInstance',
                'StaticInstance', 'StaticVirtualInstance', 'Args/Functions'}
    addresses = {r['rva']: r['module'].removeprefix('GameCore/Lua/')
                 for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv')
                 if r['module'].removeprefix('GameCore/Lua/') in families}
    dwarf = {r['rva']: r for r in read_tsv(folder / 'methods.tsv') if r['rva'] in addresses}
    groups = defaultdict(dict)
    for row in read_tsv(folder.parent / 'graph/symbols.tsv'):
        a, symbol = row['rva'], row['symbol']
        if a not in addresses:
            continue
        family = addresses.pop(a)
        pos, size = listings.index[a]
        raw = listings.data[pos:pos+size].decode()
        require(raw.startswith(f'    {a}:'), a)
        if family == 'Args/Functions':
            # Namespace function templates have ELF signatures, no class DIE.
            family = 'Args'
            method = symbol.split('GameCore::Lua::Args::')[1].partition('<')[0]
            require(method in {'toValue', 'pushValue'}, symbol)
            owner = symbol
            body = normalize(raw, str)
        else:
            r = dwarf[a]
            owner, args, member = parse_owner(symbol, 'GameCore::Lua::' + family)
            method = member.partition('(')[0].partition('<')[0]
            require(owner == r['owner'] and method == r['method'].partition('<')[0], symbol)
            if method in {'Register', 'RegisterMethods', 'RegisterMethod'}:
                continue  # Verified as individual specializations by lua_registration.py
            subst = parametrize(family, owner, args, member)
            body = normalize(raw, subst)
            if method == 'BasicLuaMethod':
                check_method(r, raw)
                # The line selects the native overload and its arity.
                line = int(r['line'])
                base = 94 if line >= 94 else 60 if line >= 60 else 42
                arity = (line - base) // 2
                require(body.count('Args::toValue<') == arity and
                        body.count('GetStartingArgIndex()') == int(arity > 0) and
                        body.count('::GetInstance(') == 1 and
                        body.count('Args::pushValue<') == int(base != 94), a)
                require(('func)(' in r['declaration']) and
                        r['declaration'].endswith(' const);') == (base == 42), a)
                method += 'Const' if base == 42 else ''
            owner += ' ' + r['declaration']
        groups[family, method, body][a] = owner
    require(not addresses, str(addresses))
    return groups


def review(folder, listings, write=False):
    groups = group(folder, listings)
    folder = ROOT / 'docs/templates/lua'
    for name, data in zip(('addresses.tsv', 'archetypes.tsv'), indexes(groups, set())):
        path = folder / name
        if write:
            folder.mkdir(exist_ok=True)
            path.write_text(data)
        else:
            require(path.read_text() == data, f'{path}: Lua evidence changed')
    return groups


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    groups = review(evidence(), Listings(evidence()), args.write)
    output = ROOT / 'target/templates/lua'
    output.mkdir(parents=True, exist_ok=True)
    for name, data in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(groups)):
        (output / name).write_text(data)
    print(f'{sum(map(len, groups.values()))} Lua template addresses, {len(groups)} variants')


if __name__ == '__main__':
    main()
