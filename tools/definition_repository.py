"""Check the XP2 repository layout, caller paths and ordered catalog passes."""
import json
import re

from class_assembly import read_tsv
from definition_builder_assembly import listing, NS
from inline_assembly import Listings
from inventory import ROOT, require
from xp2 import evidence


def code(cache, addr):
    text = re.sub(r'^    0x\w+: ', '', listing(cache, addr), flags=re.M)
    return re.sub(r'^(call|jmp) +[0-9a-f]+ <', r'\1 <', text.strip().replace(NS, ''), flags=re.M)


def layout(folder, cache):
    owners = {'GameCore::Context::Instance', 'GameCore::Context::Globals', NS + 'Repository'}
    with (folder / 'types.jsonl').open() as stream:
        candidates = (json.loads(line) for line in stream if 'm_pkDefinitions' in line or
                      'm_Adjacency_YieldChangeDefinitions' in line or 'ms_pkCurrentContext' in line)
        rows = {r['name']: r for r in candidates if r['name'] in owners}
    context = rows['GameCore::Context::Instance']
    current = rows['GameCore::Context::Globals']
    header = (ROOT / 'include/GameCore/Context/Globals.hpp').read_text()
    public, protected = header.split('protected:')
    for m in current['members']:
        if m['kind'] == 'field':
            section = {'public': public, 'protected': protected}[m['access']]
            require(m['static'] and m['name'] + ' = nullptr;' in section, m['name'])
    slots = [
        ('m_pConfigurationDatabase', 0x18, 'Database::IDatabaseConnection1', '0x290c920'),
        ('m_pGameplayDatabase', 0x20, 'Database::IDatabaseConnection1', '0x290c930'),
        ('m_pkDefinitions', 0x30, NS + 'Repository', '0x290c9b0'),
        ('m_pkCapabilities', 0x38, 'GameCore::Game::Capabilities::Manager', '0x290c9c0'),
        ('m_pkTags', 0x40, 'GameCore::Tag::Repository', '0x290c9e0'),
    ]
    members = {m['name']: m for m in context['members'] if m['kind'] == 'field'}
    for name, offset, target, addr in slots:
        member = members[name]
        require(member['offset'] == offset and member['type'].startswith(f'std::__1::unique_ptr<{target},'),
                'context ownership ' + name)
        require(code(cache, addr) == f'mov    rax,QWORD PTR [rdi+{offset:#x}]\nret', name)
    require(code(cache, '0x290c9d0') == code(cache, '0x290c9c0'), 'editable capabilities')
    repo = rows[NS + 'Repository']
    require(repo['size'] == 0x2e80 and not repo['bases'], 'repository size or inheritance')
    fields = {}
    header = (ROOT / 'include/GameCore/Definition/Repository.hpp').read_text()
    types = (ROOT / 'include/xp2/types.hpp').read_text()
    aliases = dict(re.findall(r'using (\w+)Collection = (DefinitionCollection(?:WithTypeIndex)?)<\1>;', types))
    for m in repo['members']:
        if m['kind'] != 'field':
            continue
        name = re.fullmatch('m_(\\w+)Definitions', m['name'])[1]
        require(m['type'] == NS + name + 'Collection' and m['decl'] in header, name)
        fields[name] = m['offset']
    require(len(fields) == 324 and re.findall(r' m_(\w+)Definitions;', header) == list(fields), 'member order')
    return fields, aliases


def lifetime(cache, fields, aliases, release):
    expected = ['push   rbx', 'mov    rbx,rdi']
    for i, (name, offset) in enumerate(reversed(fields.items()) if release else fields.items()):
        if i == len(fields) - 1:
            if offset:
                expected.append(f'add    rbx,{offset:#x}')
            expected.extend(['mov    rdi,rbx', 'pop    rbx'])
            op = 'jmp'
        else:
            if offset:
                expected.append(f'lea    rdi,[rbx+{offset:#x}]')
            op = 'call'
        cls = aliases[name]
        expected.append(f'{op} <{cls}<{name}>::{"~" if release else ""}{cls}()@plt>')
    addr = '0x220b180' if release else '0x220a250'
    require(code(cache, addr).splitlines() == expected, addr)


def access(cache, symbols, fields):
    for addr in ('0x206d4f0', '0x263d880'):
        require(re.fullmatch(r'mov    rax,QWORD PTR \[rip\+0x\w+\] +# 3b06688 '
                             r'<GameCore::Context::Globals::ms_pkCurrentContext-0xfeb18>\n'
                             r'mov    rax,QWORD PTR \[rax\]\nret', code(cache, addr)), addr)
    require(code(cache, '0x290b900') == """push   rax
call <GameCore::Context::Globals::GetContext()@plt>
mov    rdi,rax
pop    rax
jmp <GameCore::Context::Instance::GetDefinitions() const@plt>""", 'current repository')
    for name, offset in fields.items():
        method = 'Get' + name + 'Definitions()'
        member = 'Repository::' + method + ' const'
        address = symbols[member]
        expect = f'lea    rax,[rdi+{offset:#x}]' if offset else 'mov    rax,rdi'
        require(code(cache, address) == expect + '\nret', member)
        require(code(cache, symbols['GameCore::Definitions::' + method]) == f"""push   rax
call <GameCore::Context::Globals::GetDefinitions()@plt>
mov    rdi,rax
call <{member}@plt>
pop    rcx
ret""", method)
    site = code(cache, '0x2192520')
    require(re.findall(r'GameCore::Definitions::Get(\w+)Definitions\(\)', site)
            == ['Resource', 'Feature', 'Yield'], 'AI site lookup order')


def ownership(cache):
    startup = code(cache, '0x290cda0')
    indices = code(cache, '0x2d341d0')
    require(indices.count('call <GameCore::Types::GetIndex(GameCore::YieldTypes)@plt>') == 6
            and re.findall(r'<GameCore::YIELD_([A-Z]+)-', indices)
            == ['FAITH', 'CULTURE', 'FOOD', 'GOLD', 'PRODUCTION', 'SCIENCE']
            and indices.rindex('GameCore::Types::GetIndex') < indices.index('GameCore::Definitions::GetYieldDefinitions'),
            'yield index dispatch')
    init = code(cache, '0x290c320')
    require(re.findall(r'mov    QWORD PTR \[rbx\+(0x\w+)\],rax', init)[:2] == ['0x18', '0x20']
            and init.index('ms_pkCurrentContext') < init.index('Database::CreateConnection')
            < init.index('ms_pkConfiguration') < init.index('mov    BYTE PTR [rbx+0x8],0x1'), 'context initialization')
    steps = ['mov    QWORD PTR [rbx+' + slot + '],r15' for slot in ('0x30', '0x38', '0x40')]
    steps.extend(['call <Repository::Initialize(', 'call <GameCore::IndexSerializer::Initialize()',
                  'cmp    QWORD PTR [rbx+0x28],0x0'])
    positions = [startup.index(step) for step in steps]
    require(positions == sorted(positions), 'startup catalog and index order')
    for address, slots in [('0x290c200', ['40', '38', '30', '20', '18']),
                           ('0x290d380', ['30', '38', '40']), ('0x290c460', ['20', '18'])]:
        require(re.findall(r'mov    QWORD PTR \[rbx\+0x(18|20|30|38|40)\],0x0', code(cache, address)) == slots,
                'context release order ' + address)
    require('mov    edi,0x2e80' in startup and """mov    r15,rax
mov    rdi,r15
call <Repository::Repository()@plt>
mov    rbp,QWORD PTR [rbx+0x30]
mov    QWORD PTR [rbx+0x30],r15
test   rbp,rbp
je     290cdfc
mov    rdi,rbp
call <Repository::~Repository()@plt>
mov    rdi,rbp
call <operator delete(void*)@plt>""" in startup, 'replace repository before releasing old rows')
    require("""mov    rsi,QWORD PTR [rbx+0x20]
mov    rdi,QWORD PTR [rbx+0x30]
call <Repository::Initialize(Database::IDatabaseConnection1*)@plt>""" in startup, 'startup database')
    for addr, end in [('0x290c200', '290c2a5'), ('0x290d380', '290d4b8')]:
        require(f"""mov    r14,QWORD PTR [rbx+0x30]
mov    QWORD PTR [rbx+0x30],0x0
test   r14,r14
je     {end}
mov    rdi,r14
call <Repository::~Repository()@plt>
mov    rdi,r14
call <operator delete(void*)@plt>""" in code(cache, addr), addr + ' release')


def calls(cache, fields):
    """Track the repository pointers saved in registers and stack slots across PLT calls."""
    code_lines = code(cache, '0x220c0b0').splitlines()
    require(code_lines[:7] == ['push   ' + r for r in ('rbp', 'r15', 'r14', 'r13', 'r12', 'rbx')]
            + ['sub    rsp,0xa28'], 'Initialize prologue')
    require(code_lines[-8:] == ['add    rsp,0xa28'] + ['pop    ' + r for r in
            ('rbx', 'r12', 'r13', 'r14', 'r15', 'rbp')] + ['ret'], 'Initialize epilogue')
    offsets = {offset: name for name, offset in fields.items()}
    state = {'rdi': offsets[0], 'rsi': 'db'}
    for line in code_lines[7:-8]:
        if line.startswith('mov    '):
            dest, source = line[7:].split(',')
            state[dest] = state[source]
        elif line.startswith('lea    '):
            dest, source = line[7:].split(',')
            if source == '[rsp+0xa20]':
                state[dest] = 'builder'
            else:
                match = re.fullmatch(r'\[r15\+(0x\w+)\]', source)
                require(match and state['r15'] == offsets[0], line)
                state[dest] = offsets[int(match[1], 16)]
        else:
            match = re.fullmatch(r'call <(.+)@plt>', line)
            require(match, line)
            yield match[1], state['rdi'], state['rsi'], state.get('rdx')
            for reg in ('rax', 'rdi', 'rsi', 'rdx'):
                state.pop(reg, None)


def initialize(cache, symbols, fields, aliases):
    folder = ROOT / 'src/GameCore/Definition/repository'
    source = (folder / 'initialize.cpp').read_text()
    groups = {p.stem: p.read_text() for p in folder.glob('*To*.cpp')}
    native = list(calls(cache, fields))
    require(native.pop(0) == ('DefinitionCollectionBuilder::DefinitionCollectionBuilder('
                             'Database::IDatabaseConnection1*)', 'builder', 'db', None), 'builder')
    require(len(native) == 1175, 'call count')

    def collection(name):
        return f'{aliases[name]}<{name}>'

    def check_pass(name, op, sequence):
        names = []
        for part in re.findall(r'^    ' + name + r'(\w+)\(builder\);', source, re.M):
            methods = groups[part].split('void Repository::' + name + part + '(')[1].split('}')[0]
            names.extend(re.findall(r'builder\.' + op + r'<(\w+)CollectionBuilder>\(m_\1Definitions\);', methods))
        require(names == list(fields), op + ' source order')
        for row, (symbol, receiver, arg, _) in zip(names, sequence, strict=True):
            coll = collection(row)
            expected = f'void DefinitionCollectionBuilder::{op}<{row}CollectionBuilder, {coll} >({coll}&)'
            require((symbol, receiver, arg) == (expected, 'builder', row), row + ' ' + op)

    check_pass('Build', 'BuildCollection', native[:324])
    check_pass('Resolve', 'ResolveProperties', native[-324:])
    wrappers = '\n'.join(groups.values())
    queries = re.findall(r'(ResolveReferences_\w+)\(db, m_(\w+)Definitions, m_(\w+)Definitions\);', source)
    require(len(set(queries)) == 527, 'link count')
    for (method, base, target), args in zip(queries, native[324:-324], strict=True):
        a, b = collection(base), collection(target)
        params = f'(Database::IDatabaseConnection1*, {a}&, {b} const&)'
        require(args == (method + params, 'db', base, target), method + ' call or arguments')
        address = symbols[method + params]
        builder = method.removeprefix('ResolveReferences_') + 'PropertyBuilder'
        header = (ROOT / 'include/GameCore/Definition' / (builder + '.hpp')).read_text()
        if 'public ScalerPropertyBuilder<' in header:
            owner = f'ScalerPropertyBuilder<{builder}>'
        else:
            owner = f'CollectionPropertyBuilder<{builder}, DefinitionReferenceCollection<{target}> >'
        expected = f'jmp <void {owner}::ResolveReferences<{a}, {b} >{params}@plt>'
        require(code(cache, address) == expected, method + ' PLT target')
        body = wrappers.split('// Linux XP2 RVA ' + address + '\n')[1].split('}')[0]
        require(body.startswith('void ' + method + '(') and body.split('{')[1].strip()
                == builder + '::ResolveReferences(db, rows, targets);', method + ' forwarding')
    print('324 builders, 527 typed relationship calls and forwarding targets, 324 property loads verified')


def review():
    folder = evidence()
    cache = Listings(folder)
    fields, aliases = layout(folder, cache)
    symbols = {r['symbol'].replace(NS, ''): r['rva'] for r in read_tsv(folder.parent / 'graph/symbols.tsv')
               if 'GameCore::Definitions::Get' in r['symbol'] or NS + 'Repository::Get' in r['symbol']
               or NS + 'ResolveReferences_' in r['symbol']}
    lifetime(cache, fields, aliases, False)
    lifetime(cache, fields, aliases, True)
    access(cache, symbols, fields)
    ownership(cache)
    initialize(cache, symbols, fields, aliases)
    print('324 XP2 member lifetimes, 648 getters, context binding and AI site lookup order verified')


if __name__ == '__main__':
    review()
