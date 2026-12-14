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


def layout(folder):
    owners = {'GameCore::Context::Instance', 'GameCore::Context::Globals', NS + 'Repository'}
    with (folder / 'types.jsonl').open() as stream:
        rows = {r['name']: r for r in map(json.loads, stream) if r['name'] in owners}
    context = rows['GameCore::Context::Instance']
    current = rows['GameCore::Context::Globals']
    require(any(m['name'] == 'ms_pkCurrentContext' and m['static'] and m['access'] == 'public'
                for m in current['members']), 'current context binding')
    require(any(m['name'] == 'm_pkDefinitions' and m['offset'] == 0x30 and
                m['type'].startswith('std::__1::unique_ptr<GameCore::Definition::Repository,')
                for m in context['members']), 'context ownership')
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
    require(code(cache, '0x290c9b0') == 'mov    rax,QWORD PTR [rdi+0x30]\nret', 'context slot')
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


def review():
    folder = evidence()
    cache = Listings(folder)
    fields, aliases = layout(folder)
    symbols = {r['symbol'].replace(NS, ''): r['rva'] for r in read_tsv(folder.parent / 'graph/symbols.tsv')
               if 'GameCore::Definitions::Get' in r['symbol'] or NS + 'Repository::Get' in r['symbol']
               or NS + 'ResolveReferences_' in r['symbol']}
    lifetime(cache, fields, aliases, False)
    lifetime(cache, fields, aliases, True)
    access(cache, symbols, fields)
    print('324 XP2 member lifetimes, 648 getters, context binding and AI site lookup order verified')


if __name__ == '__main__':
    review()
