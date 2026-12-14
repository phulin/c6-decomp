"""Verify row property dispatch against XP2 DWARF, GNU listings and ELF literals."""
from collections import Counter
import json
import re

from class_assembly import read_tsv
from definition_builder_assembly import NS, listing
from inline_assembly import Listings
from inventory import MODULE, ROOT, digest, require
from xp2 import evidence


def review():
    folder = evidence()
    listings = Listings(folder)
    modules = {r['rva']: r['module'] for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv')}
    with (folder / 'types.jsonl').open() as lines:
        classes = {row['name']: row for row in map(json.loads, lines) if row['namespace'] == NS[:-2]}
    counts = Counter()
    for method in read_tsv(folder / 'methods.tsv'):
        owner, addr = method['owner'], method['rva']
        if method['method'] != 'ResolveProperties' or owner not in classes:
            continue
        code = re.sub(r'^    0x\w+: ', '', listing(listings, addr), flags=re.M).strip()
        module = modules[addr]
        source = (ROOT / 'src' / (module + '.cpp')).read_text()
        body = source.split('// Linux XP2 RVA ' + addr + '\n')[1].split('{', 1)[1].split('}', 1)[0].strip()
        if code == 'ret':
            require(not body, owner)
            counts['ret'] += 1
            continue
        bases = classes[owner]['bases']
        require(bases[0]['name'] == NS + 'IProperties' and bases[0]['offset'] == 0, owner)
        normalized = re.sub(r'call   [0-9a-f]+ <', 'call   <', code)
        require(normalized == f"""push   r14
push   rbx
push   rax
mov    r14,rsi
mov    rbx,rdi
call   <{owner}::GetTypeName() const@plt>
mov    rdi,rbx
mov    rsi,r14
mov    rdx,rax
add    rsp,0x8
pop    rbx
pop    r14
jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>""", owner)
        call = ('_ResolveProperties(' if module.startswith('GameCore/Definition/')
                else 'GameCore::Definition::ResolveViewProperties(definition_properties, ')
        require(body == call + 'query, GetTypeName());', owner)
        counts['forward'] += 1
    require(counts == {'ret': 152, 'forward': 172}, str(counts))

    image = folder.parents[2] / 'c6-assets-linux/libGameCore_XP2.so'
    require(digest(image) == MODULE, 'wrong Linux XP2 module')
    builder = (ROOT / 'include/GameCore/Definition/DefinitionCollectionBuilder.hpp').read_text()
    resolver = (ROOT / 'src/GameCore/Definition/IProperties.cpp').read_text()
    addresses = re.findall(r'lea +rsi,\[rip[^]]+\] +# (\w+)', listing(listings, '0x2641270'))
    require(addresses == ['2e9cf3a', '2e990f0'], 'Boolean literal references')
    with image.open('rb') as f:
        for addr, source in [('2e540a3', builder), *[(a, resolver) for a in addresses]]:
            f.seek(int(addr, 16))
            value = f.read(128).split(b'\0')[0].decode()
            require('"' + value + '"' in source, addr)
    print('324 row property dispatches and 3 ELF literals verified')


if __name__ == '__main__':
    review()
