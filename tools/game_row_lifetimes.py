"""Check XP2 game row ownership, overloads and member calls without compiling probes."""
from collections import defaultdict
import json
import re

from class_assembly import read_tsv
from inventory import ROOT, digest, require
from row_lifetimes import BASIC, TYPES, trace
from special_members import Native


VECTOR = 'eastl::vector<int, eastl::allocator>'
UTF8 = BASIC.replace('Encoding)0', 'Encoding)1')
Q8 = 'FixedPointT<8u>'
CAP = 'GameCore::Game::Capabilities::'


def container(kind, element):
    return f'std::__1::{kind}<{element}, std::__1::allocator<{element}> >'


# Nontrivial subobjects by DWARF field type and their demangled destructor names.
DESTRUCTORS = {
    'String::Basic': BASIC + '::~BasicT()',
    'String::BasicU8': UTF8 + '::~BasicT()',
    'GameCore::Game::Climate::PlotIndexVector': VECTOR + '::~vector()',
    'Types::Vector<int, Types::LinearAlloc::Default<1, 0> >':
        'Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()',
    container('vector', 'GameCore::AllowanceTypes'):
        container('__vector_base', 'GameCore::AllowanceTypes') + '::~__vector_base()',
    container('vector', CAP + 'Instance'): container('__vector_base', CAP + 'Instance') + '::~__vector_base()',
    CAP + 'Manager::SharedPlayerAllowances': container('__list_imp', CAP + 'PlayerAllowances') + '::~__list_imp()',
}


def member_calls(fields, move, ctor):
    for field in fields:
        kind = field['type']
        if kind == 'GameCore::PlotCoord' and ctor:
            yield 'GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)'
        elif kind == 'GameCore::FixedPoint':
            yield f'{Q8}::operator=({Q8} const&)'
        elif kind in DESTRUCTORS:
            owner = DESTRUCTORS[kind].split('::~')[0]
            method = 'BasicT' if ctor else 'operator='
            yield f'{owner}::{method}({owner}{"&&" if move else " const&"})'


def verify(native):
    records = {r['rva']: r['implementation'] for r in read_tsv(ROOT / 'docs/functions/game_row_lifetimes.tsv')}
    modules = {r['rva']: r['module'] for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv')}
    types = native.folder / 'types.jsonl'
    require(digest(types) == TYPES, 'unexpected DWARF catalog')
    # Existing constructor tags moved to the classes when member defaults
    # took over. Include them here even though they predate the scaffold.
    defaults = {
        '0x264cc20': ('Economic::PlayerCorporation', 'Economic/Manager'),
        '0x2a13760': ('HistoricalEvent', 'RandomEvents'),
        '0x2a12d70': ('PlayerRandomDamageArray', 'RandomEvents'),
        '0x2965ae0': ('Capabilities::PlayerAllowances', 'Capabilities/Manager'),
    }
    for addr, (name, module) in defaults.items():
        records[addr] = 'GameCore::Game::' + name + '::' + name.split('::')[-1] + '()'
        modules[addr] = 'GameCore/Game/' + module
    methods = {}
    owners = {impl.rsplit('::', 1)[0] for impl in records.values()}
    with types.open() as stream:
        for line in stream:
            if 'GameCore::Game::' not in line:
                continue
            row = json.loads(line)
            if row['name'] not in owners:
                continue
            for member in row['members']:
                for entry in member.get('definitions', ()):
                    addr = hex(entry['rva'])
                    if addr in records:
                        methods[addr] = row, member, entry['linkage']
    callers = defaultdict(set)
    for edge in read_tsv(native.folder.parent / 'graph/direct.tsv'):
        if edge['target'] in records:
            callers[edge['target']].add(edge['source'])
    require(len(records) == 26 and methods.keys() == callers.keys() == records.keys(), 'missing method or caller')
    for addr, implementation in records.items():
        row, method, linkage = methods[addr]
        owner = row['name']
        aliases = {linkage}
        if addr == '0x2a12d70':
            aliases.add(linkage.replace('C2Ev', 'C1Ev'))
        require(not row['bases'] and implementation.startswith(owner + '::' + method['name'])
                and {name for name, _ in native.raw[addr]} == aliases, addr)
        fields = [m for m in row['members'] if 'offset' in m]
        body = native.body(addr)
        module = modules[addr]
        header = (ROOT / f'include/{module}.hpp').read_text()
        if addr in defaults:
            require(linkage.endswith('C2Ev'), addr)
            role = 'default constructor'
        elif method['name'].startswith('~'):
            expected = [(m['offset'], DESTRUCTORS[m['type']]) for m in reversed(fields) if m['type'] in DESTRUCTORS]
            require(linkage.endswith('D2Ev') and expected and trace(native, addr, owner, {}) == (expected, []), addr)
            role = 'destructor'
        elif method['name'] == 'GetName':
            require(linkage.endswith('7GetNameEv') and callers[addr] == {'0x296c600'}
                    and fields[-1]['offset'] == 0x38 and fields[-1]['type'] == 'String::Basic'
                    and body == ('add rdi,0x38', 'jmp 1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>'),
                    addr)
            continue
        else:
            move = '&&' in implementation
            ctor = method['name'] == row['short_name']
            suffix = ('C2E' if ctor else 'aSE') + ('O' if move else 'RK') + r'S[12]_$'
            require(re.search(suffix, linkage) and (ctor or method['name'] == 'operator='), addr)
            calls = [m[1] for ins in body if (m := re.fullmatch(r'(?:call|jmp) \w+ <(.*)@plt>', ins))]
            require(calls == list(member_calls(fields, move and addr != "0x2732430", ctor)) and
                    (body[-1].startswith('jmp ') if ctor else body[-1] == 'ret'), addr)
            role = ('move' if move else 'copy') + (' constructor' if ctor else ' assignment')
        if addr == '0x2732430':
            # The native rvalue overload copies both vector and string.
            source = (ROOT / f'src/{module}.cpp').read_text()
            require(f'// Linux XP2 RVA {addr}\nOneOff& OneOff::operator=(OneOff&& rhs)' in source, addr)
        elif addr == '0x2730a40':
            require(f'// Linux XP2 RVA {addr}\n    OneOff& operator=(const OneOff&) = default;' in header, addr)
        else:
            require(f'// Linux XP2 RVA {addr} (implicit {role})' in header, addr)
    require(native.body('0x2730a40') == native.body('0x2732430'), 'OneOff assignment diverged')
    require(native.body('0x2730940') == native.body('0x273a300'), 'resource assignment diverged')
    require(native.body('0x264cc20')[2:4] == ('mov QWORD PTR [rbx],0xffffffffffffffff',
                                             'mov BYTE PTR [rbx+0x8],0x0')
            and 'GameCore::PlotCoord::PlotCoord()' in native.body('0x264cc20')[5]
            and 'EmptyString' in native.body('0x264cc20')[7], 'corporation defaults')
    require(native.body('0x2a13760')[2:6] == ('pcmpeqd xmm0,xmm0', 'movdqu XMMWORD PTR [rbx+0x10],xmm0',
                                             'movdqu XMMWORD PTR [rbx],xmm0', 'mov DWORD PTR [rbx+0x20],0xffffffff')
            and native.body('0x2a13760')[7:9] == ('pxor xmm0,xmm0', 'movdqu XMMWORD PTR [rbx+0x24],xmm0')
            and native.body('0x2a13760')[10] == 'mov BYTE PTR [rbx+0x40],0x0', 'event sentinels and totals')
    damage = native.body('0x2a12d70')
    require('lea rdi,[r14+0x1300]' in damage and 'add rbx,0x4c' in damage and 'xor esi,esi' in damage
            and 'call 1f59c70 <memset@plt>' in damage, 'damage counter initialization')
    require(native.body('0x2965ae0') == ('xorps xmm0,xmm0', 'movups XMMWORD PTR [rdi],xmm0',
                                         'mov QWORD PTR [rdi+0x10],0x0', 'ret'), 'empty allowance vector')
    require(native.body('0x1fcdc00') == ('mov eax,DWORD PTR [rsi]', 'mov DWORD PTR [rdi],eax',
                                         'mov rax,rdi', 'ret'), 'Q8 assignment changed')
    print(f'{len(records)} XP2 methods verified against DWARF, ELF, GNU objdump and native callers.')


if __name__ == '__main__':
    verify(Native())
