"""Check reconstructed row decoders and text accessors against the XP2 DWARF and GNU listings."""
import json
import re
from collections import Counter

from class_assembly import read_tsv
from definition_builder_assembly import NS, listing
from inline_assembly import Listings
from inventory import ROOT, require
from xp2 import evidence


# Linux host Database::Query vtable at 0x53b3440. ColumnType at 0xd0
# distinguishes a SQL NULL (5) from a present zero or empty string.
SLOTS = {'int': ('0xf8', 'Int'), 'float': ('0x118', 'Float'),
         'bool': ('0xf0', 'Bool'), 'char const*': ('0xe8', 'Text')}


def decoder(name, body, row, source):
    size = row['size']
    prefix, tail = body.split(f'<{NS}{name}::{name}()@plt>')
    require(f'mov    edi,{hex(size)}\n' in prefix and '<operator new(unsigned long)@plt>' in prefix, name)
    segments = re.split(r'call +\w+ <' + NS + name + r'::(Set\w+)\(([^\n]*?)\)@plt>', tail)
    require('ret\n' in segments[-1] and 'operator delete' in segments[-1] and '_Unwind_Resume' in segments[-1], name)
    sql = re.search('SELECT (.*?) FROM ', source.replace('"\n           "', ''))[1].split(', ')
    require(len(segments) == 3 * len(sql) + 1 and sql[0] == 'rowid', name)
    initial = f'{name}::Create()' if name in ('Technology', 'Civic') else ''
    statements = [f'auto row = std::make_unique<{name}>({initial});']
    if name == 'Boost':
        # The native builder zero-fills the row before construction. The simulator
        # represents a null technology reference with an out-of-range index.
        field, = (m for m in row['members'] if m['name'] == 'm_TechnologyReference')
        require(field['type'] == 'const GameCore::Definition::Technology *' and
                field['offset'] == 0x160 and field['offset'] + 8 <= size, name)
        initialization = prefix.split('<operator new(unsigned long)@plt>', 1)[1]
        require(re.findall(r': (.+)', initialization.rstrip()) == [
            'mov    r14,rax', 'xor    esi,esi', f'mov    edx,{size:#x}',
            'mov    rdi,r14', 'call   1f59c70 <memset@plt>',
            'mov    rdi,r14', 'call   1e0a470'], name)
        statements.append('row->technology = Simulation::Research::no_tech;')
    for i, (block, fn, ty) in enumerate(zip(segments[::3], segments[1::3], segments[2::3])):
        expected = 'SetDatabaseRowId' if i == 0 else 'Set' + sql[i]
        kind = ty.removeprefix('GameCore::Optional<').removesuffix('> const&')
        require(fn == expected or (kind == 'bool' and fn == 'SetIs' + sql[i]), name + fn)
        slot, op = SLOTS[kind]
        reads = re.findall(r'call +QWORD PTR \[rax\+(0x\w+)\]', block)
        nullable = reads[0] == '0xd0'
        require(reads == (['0xd0'] if nullable else []) + [slot], name + fn)
        indices = re.findall(r'mov +esi,(0x\w+)', block)
        require(indices == ([hex(i)] * len(reads) if i else []) and
                (i or 'xor    esi,esi' in block), name + fn)
        require(('cmp    eax,0x5\n' in block) == nullable and
                re.findall(r': (j\w+) ', block) == (['jne', 'jmp'] if nullable else []), name + fn)
        # The non-null branch reissues the same indexed read. The null
        # branch jumps directly to the setter or the shared argument moves.
        if nullable:
            present, done = re.findall(r': j(?:ne|mp) +(\w+)', block)
            require(f'0x{present}: mov    rax,QWORD PTR' in block, name + fn)
            require(f'0x{done}: mov    rdi,' in block if kind != 'char const*' else
                    block.endswith(f'0x{done}: '), name + fn)
        arg = f'query->Get{op}({i})'
        if nullable:
            if kind == 'char const*':
                require('xor    esi,esi' in block, name + fn)
                arg = 'nullptr : ' + arg
            else:
                require(f'GameCore::Optional<{kind}>::Optional(decltype(nullptr) const&)' in block and
                        f'GameCore::Optional<{kind}>::Optional({kind} const&)' in block, name + fn)
                arg = 'std::nullopt : std::optional{' + arg + '}'
            arg = f'query->ColumnType({i}) == Database::Null ? ' + arg
        statements.append(f'row->{fn}({arg});')
    return statements + ['return row.release();']


def text_access(owner, method, body, fields):
    # Clang encodes +128 as sub reg,-128 in a few of the larger records.
    offsets = {int(value, 16) if op == 'add' else -int(value, 16) % 2**64
               for op, value in re.findall(r'(add|sub) +r(?:di|bx),(0x\w+)', body)}
    offsets.update(int(value, 16) for value in re.findall(r'lea +rdi,\[r14\+(0x\w+)\]', body))
    require(len(offsets) == 1, owner)
    member = fields[offsets.pop()]
    field = member['name']
    optional = 'GameCore::Optional' in member['type']
    require('String::Basic' in member['type'] and optional == ('GameCore::Optional' in body), owner)
    if method['type'] == 'const char *':
        require('::c_str() const@plt>' in body, owner)
        return [f'return {field} ? {field}->c_str() : nullptr;' if optional else f'return {field}.c_str();']

    require('m_' + method['name'][3:] == field and 'operator=' in body and
            ('::Clear()' if optional else '::Empty()') in body, owner + field)
    value = method['params'][0]['name']
    statements = ([f'if ({value}) {field} = {value};', f'else {field}.reset();'] if optional else
                  [f'{field} = {value} ? {value} : "";'])
    if 'MakeHash' in body:
        offset = re.search(r'DWORD PTR \[r14\+(0x\w+)\],eax', body)[1]
        target = fields[int(offset, 16)]
        require(target['name'] == field + 'Hash' and target['type'] == 'uint32' and
                'xor    eax,eax' in body, owner + field)
        statements.append(f'{field}Hash = {value} ? Simulation::Initialization::MakeHash({value}) : 0;')
    return statements


def review():
    folder = evidence()
    listings = Listings(folder)
    records = {r['rva']: r['implementation'] for r in read_tsv(ROOT / 'docs/functions/builder_rows.tsv')}
    records.update({r['rva']: r['implementation'] for r in read_tsv(ROOT / 'docs/functions/simulator_rows.tsv')
                    if r['implementation'].endswith('::BuildDefinition')})
    research = {r['rva']: r['implementation'] for r in read_tsv(ROOT / 'docs/functions/research_catalog.tsv')
                if r['implementation'].endswith('::BuildDefinition')}
    records.update(research)
    modules = {r['rva']: r['module'] for r in read_tsv(ROOT / 'docs/scaffold_inventory.tsv') if r['rva'] in records}
    for addr, impl in research.items():
        modules[addr] = impl.removesuffix('::BuildDefinition').replace('::', '/')
    classes = {}
    with (folder / 'types.jsonl').open() as lines:
        for line in lines:
            if 'Definition_' in line:
                row = json.loads(line)
                if row['name'].startswith(NS):
                    classes[row['name']] = row
    counts = Counter()
    for addr, impl in records.items():
        owner, _, name = impl.rpartition('::')
        row = classes[owner]
        method = next(m for m in row['members'] if m.get('rva') == int(addr, 16) and m['name'] == name)
        source = (ROOT / 'src' / (modules[addr] + '.cpp')).read_text()
        body = listing(listings, addr)
        if name == 'BuildDefinition':
            item = owner.removesuffix('CollectionBuilder')
            require(method['type'] == item + ' *' and method['static'], impl)
            statements = decoder(item.removeprefix(NS), body, classes[item], source)
            counts['columns'] += sum(stmt.startswith('row->Set') for stmt in statements)
        else:
            fields = {m['offset']: m for m in row['members'] if m['kind'] == 'field'}
            statements = text_access(owner, method, body, fields)
        code = source.split('// Linux XP2 RVA ' + addr + '\n')[1].split('\n}')[0].splitlines()
        actual = [s.strip() for s in code[1:] if not s.strip().startswith('//')]
        require(impl.removeprefix(NS) + '(' in code[0] and actual == statements, impl)
        counts['builders' if name == 'BuildDefinition' else name[:3]] += 1
    require(counts == {'builders': 323, 'columns': 2139, 'Get': 233, 'Set': 851}, str(counts))
    print('323 row builders, 2139 column reads and 1084 text accessors verified')


if __name__ == '__main__':
    review()
