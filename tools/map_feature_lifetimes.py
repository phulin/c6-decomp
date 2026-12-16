"""Check Linux XP2 map feature special members with DWARF and GNU objdump."""
import json
import re

from inventory import require
from special_members import Native


def verify(native):
    base = 'GameCore::Map::Feature::IVolcano'
    fields = {
        base: (8, [0]),
        'GameCore::Map::Feature::Volcano': (160, [8, 12, 16, 20, 24, 32, 64, 96, 128]),
        'GameCore::Map::Feature::NaturalWonderVolcano': (80, [8, 16, 48]),
        'GameCore::Map::River::Instance': (216, [0, 4, 8, 40, 72, 80, 88, 120, 152, 184]),
    }
    entries = {}
    with (native.folder / 'types.jsonl').open() as stream:
        for line in stream:
            if 'Map::Feature::' not in line and 'Map::River::' not in line:
                continue
            row = json.loads(line)
            owner = row['name']
            if owner not in fields:
                continue
            name = row['short_name']
            bases = ['public ' + base] if name in ('Volcano', 'NaturalWonderVolcano') else []
            require([b['decl'] for b in row['bases']] == bases, owner)
            offsets = [m['offset'] for m in row['members'] if 'offset' in m]
            require((row['size'], offsets) == fields[owner], owner)
            if owner == base:
                require([m['name'] for m in row['members'] if '= 0;' in m['decl']] ==
                        ['IsNaturalWonder', 'IsActive', 'IsErupting', 'GetEruptions'], owner)
            for member in row['members']:
                if member['name'] not in (name, '~' + name, 'operator='):
                    continue
                for entry in member['definitions']:
                    addr = hex(entry['rva'])
                    require(entry['linkage'] in {s for s, _ in native.raw[addr]}, addr)
                    require(member.get('artificial', False) == (member['name'] != '~IVolcano'), addr)
                    entries[addr] = name

    def check(addr, name):
        require(entries.pop(addr) == name, addr)
        return native.body(addr)

    for addr in ['0x2dd9be0', '0x2ddce30']:
        body = check(addr, 'IVolcano')
        require('vtable for ' + base in body[0] and body[1:] ==
                ('add rax,0x10', 'mov QWORD PTR [rdi],rax', 'ret'), addr)
    require(check('0x2ddd2b0', 'IVolcano') == ('mov rax,rdi', 'ret'), 'empty base assignment')
    require(check('0x2dd9c20', 'IVolcano') == ('ret',), 'base destruction')
    require(check('0x2dd9c30', 'IVolcano') == ('ud2',), 'abstract deleting entry')

    def calls(addr, owner):
        return [match[1] for op in check(addr, owner)
                if (match := re.match(r'(?:call|jmp) \w+ <(.*)@plt>', op))]

    string = 'String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>'
    plots = 'eastl::vector<int, eastl::allocator>'
    history = 'eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>'
    fixed = 'eastl::vector<FixedPointT<8u>, eastl::allocator>'
    river = [plots, plots, string, 'eastl::vector<GameCore::PlotCoord, eastl::allocator>',
             'eastl::vector<GameCore::Map::River::Flood, eastl::allocator>', fixed, fixed]
    for name, members, ctor, dtor, deleting, copies, moves in [
            ('Volcano', [base, string, history, plots, fixed, fixed], '0x2dd9250', '0x2dd9430',
             '0x2dd9a20', ('0x2de2bf0', '0x2de2e00'), ('0x2ddcd40', '0x2ddd1c0')),
            ('NaturalWonderVolcano', [base, plots, history], '0x2dd9760', '0x2dd9810',
             '0x2dd9a60', ('0x2de2640', '0x2de22d0'), ('0x2dde5f0', '0x2dde7a0')),
            ('Instance', river, '0x2de9de0', '0x2de9b90', None, (), ())]:
        names = [m.split('<')[0].split('::')[-1] for m in members]
        reverse = [f'{m}::~{n}()' for m, n in zip(members, names)][::-1]
        require(calls(dtor, name) == reverse, dtor)
        unwind = reverse[1:] + ['_Unwind_Resume']
        require(calls(ctor, name) == [f'{m}::{n}()' for m, n in zip(members, names)] + unwind, ctor)
        if deleting:
            require(calls(deleting, name) == [f'GameCore::Map::Feature::{name}::~{name}()',
                                              'operator delete(void*)'], deleting)
            for (construct, assign), moving in [(copies, False), (moves, True)]:
                params = [m + ('&&' if moving and m != base else ' const&') for m in members]
                require(calls(construct, name) == [f'{m}::{n}({p})' for m, n, p in
                        zip(members, names, params)] + unwind, construct)
                require(calls(assign, name) == [f'{m}::operator=({p})' for m, p in
                        zip(members, params)], assign)
    require(not entries, f'unchecked map lifetimes: {entries}')
    print('Verified 21 map special members, including assignment, unwind and deleting variants.')


if __name__ == '__main__':
    verify(Native())
