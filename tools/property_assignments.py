"""Check XP2 property queries and assignment targets, including the delegated field offsets."""
import json
import re

from definition_accessors import matches
from inventory import ROOT, digest, require
from property_assembly import NS
from row_lifetimes import TYPES
from special_members import Native


def properties(native):
    path = native.folder / 'types.jsonl'
    require(digest(path) == TYPES, 'wrong XP2 DWARF')
    types = {}
    with path.open() as rows:
        for line in rows:
            if NS in line:
                row = json.loads(line)
                if row['name'].startswith(NS) and row['name'][len(NS):].isidentifier():
                    types[row['name']] = row

    def address(method):
        addr, = method['rvas']
        rva = hex(addr)
        symbol, = native.raw[rva]
        require(symbol[0] == method['linkage'], rva)
        return rva

    with native.image.open('rb') as image:
        for name, row in sorted(types.items()):
            if not name.endswith('PropertyBuilder'):
                continue
            methods = {m['name']: m for m in row['members'] if m['kind'] == 'method'}
            get, assign = methods['GetPropertySql'], methods['AssignProperty']
            sql, call = address(get), address(assign)
            require(get['static'] and get['type'] == 'const char *' and not get['params'], sql)
            require(assign['static'] and assign['type'] == 'void', call)
            base, value = (p['type'] for p in assign['params'])
            owner = base.removesuffix(' *')
            collection = value.endswith(' &&')
            if collection:
                target = value.removesuffix('ReferenceCollection &&')
                arg = NS + 'DefinitionReferenceCollection<' + target + '>&&'
                parent = NS + 'CollectionPropertyBuilder<' + name + ', ' + arg[:-2] + ' >'
            else:
                target = value.removeprefix('const ').removesuffix(' *')
                arg = target + ' const*'
                parent = NS + 'ScalerPropertyBuilder<' + name + '>'
            require([b['name'] for b in row['bases']] == [parent], name)
            load, ret = native.body(sql)
            match = re.fullmatch(r'lea rax,\[rip\+(0x\w+)\] # (\w+) <.*>', load)
            require(match and ret == 'ret', sql)
            offset = int(match[2], 16)
            require(offset == int(sql, 16) + 7 + int(match[1], 16), sql)
            image.seek(offset)
            query, end, _ = image.read(2048).partition(b'\0')
            query = query.decode('ascii')
            require(end and query.endswith('ORDER BY T1.rowid ASC' + ('' if collection else ' LIMIT 1')), sql)
            jump, = native.body(call)
            match = re.fullmatch(r'jmp \w+ <' + owner + r'::(Set\w+)\(' + re.escape(arg) + r'\)@plt>', jump)
            require(match, jump)
            members = types[owner]['members']
            setter, = (m for m in members if m['kind'] == 'method' and m['name'] == match[1])
            require(not setter['static'] and setter['type'] == 'void' and
                    [p['type'] for p in setter['params']] == [value], jump)
            store = address(setter)
            body = '; '.join(native.body(store))
            field, = (m for m in members if m['kind'] == 'field' and m['type'] == value.removesuffix(' &&')
                      and matches(m, body, b'', True))
            yield name[len(NS):], sql, query, call, owner[len(NS):], target[len(NS):], setter['name'], store, field['name']


def main():
    count = 0
    for builder, sql, query, call, owner, target, setter, store, field in properties(Native()):
        source = (ROOT / 'src/GameCore/Definition' / (builder + '.cpp')).read_text()
        require(f'// Linux XP2 RVA {sql}\n' in source and
                ('return "' + query + '";') in source.replace('"\n           "', ''), sql)
        if f'// XP2 pending {call}\n' in source:
            continue
        require(f'// Linux XP2 RVA {call}\n' in source and '->' + setter + '(' in source, call)
        count += 1
    print(f'Checked {count} completed XP2 property assignments and their queries')


if __name__ == '__main__':
    main()
