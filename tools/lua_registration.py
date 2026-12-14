"""Derive the Lua registration oracle from the pinned XP2 ELF and DWARF."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
import struct

from class_assembly import read_tsv
from inventory import IMAGE, MODULE, ROOT, digest, require
from xp2 import evidence


def relocations(image):
    """Resolve GOT loads and vtable entries independent of objdump's annotations."""
    section_table = struct.unpack_from('<Q', image, 40)[0]
    count = struct.unpack_from('<H', image, 60)[0]
    sections = [struct.unpack_from('<IIQQQQIIQQ', image, section_table + i * 64)
                for i in range(count)]
    for _, kind, _, _, offset, size, link, *_ in sections:
        if kind != 4:  # SHT_RELA
            continue
        symbols = sections[link][4]
        for site, info, addend in struct.iter_unpack('<QQq', image[offset:offset + size]):
            if info & 0xffffffff in (1, 6):  # R_X86_64_64, GLOB_DAT
                symbol = symbols + (info >> 32) * 24
                yield site, struct.unpack_from('<Q', image, symbol + 8)[0] + addend


def generate(path):
    folder = evidence()
    require(digest(path) == MODULE, 'wrong XP2 image')
    image = path.read_bytes()
    refs = dict(relocations(image))
    meta = json.loads((folder / 'assembly.json').read_text())
    asm = folder / 'assembly.txt'
    require(meta['sha256'] == MODULE and meta['listing'] == digest(asm), 'wrong XP2 cache')
    dwarf = {r['rva']: r for r in read_tsv(folder / 'methods.tsv')}
    records = {r['rva'] for r in read_tsv(ROOT / 'docs/functions/lua_registration.tsv')}
    rows = {a: dwarf[a] for a in records}
    methods = {(r['owner'], r['method']): a for a, r in rows.items()}

    def strings(body, reg):
        for value in re.findall(r'lea +' + reg + r',\[rip.*?# (\w+) ', body):
            start = int(value, 16)
            yield image[start:image.index(b'\0', start)].decode()

    bindings = {}
    callbacks = set()
    families = Counter()
    with asm.open('rb') as stream:
        for a, r in sorted(rows.items()):
            owner, name = r['owner'], r['method']
            pos, size = meta['index'][a]
            stream.seek(pos)
            body = stream.read(size).decode()
            family = 'constructor' if owner.endswith('::' + name) else name
            families[family] += 1
            if family == 'constructor':
                got = int(re.search(r'# (\w+) <vtable for ', body)[1], 16)
                slot = refs[refs[got] + 16]
                require(hex(slot) in {methods.get((owner, n)) for n in ('PushMethods', 'RegisterMembers')}, a)
            if name == 'IsGameCoreState':
                require(list(strings(body, 'rsi')) == ['GameCoreState'], a)
            if name == 'RegisterMethod':
                require(list(strings(body, 'rcx')) == ['func'] and 'esi,0xfffffffe' in body, a)
            if name in ('Register', 'RegisterMethods') and 'CCallWithErrorHandling' in body:
                got = int(re.search(r'rsi,QWORD PTR \[rip.*?# (\w+) ', body)[1], 16)
                target = dwarf[hex(refs[got])]
                require(target['method'] == 'pRegister' and target['owner'] == owner, a)
            if name not in ('PushMethods', 'RegisterMembers', 'pRegister'):
                continue
            base = re.search(r'call +\w+ <([\w:]+)::' + name + r'\(', body)
            if a == '0x2cc6bf0':
                # IMapPlot retains all three IsCoastalLand operands in
                # callee-saved registers and installs the same field twice.
                for reg, dst in [('r14', 'rsi'), ('r15', 'rcx'), ('r12', 'rdx')]:
                    origin = re.search(r'(mov|lea) +' + reg + r',(.*?\[rip.*)', body)
                    move = 'mov    ' + dst + ',' + reg
                    require(body.count(move) == 2, a)
                    body = body.replace(move, origin[1].ljust(7) + dst + ',' + origin[2])
            fields = []
            closure = None
            core = False
            for chunk in re.split(r'(?=    0x\w+: mov    rsi,QWORD PTR \[rip)', body):
                load = re.search(r'rsi,QWORD PTR \[rip.*?# (\w+) ', chunk)
                if load:
                    target = hex(refs[int(load[1], 16)])
                    callbacks.add(target)
                    entry = dwarf[target]
                    callback = entry['method']
                    require(entry['owner'] + '::' + callback + '(lua_State*)' in chunk, target)
                    require('static int' in entry['declaration'], target)
                    if name != 'RegisterMembers':
                        require(list(strings(chunk, 'rcx')) == [callback], a)
                        require(('mov    edx,0x1' in chunk) == bool(closure), a)
                    if 'lua_setfield' in chunk or '::RegisterMethod(' in chunk:
                        field, = strings(chunk, 'rdx')
                        fields.append((field, callback, closure, core))
                        closure = None
                    else:
                        require('hks_pushnamedcclosure' in chunk and not closure, a)
                        closure = callback
                core |= '::IsGameCoreState' in chunk
            require(not closure and len(fields) == body.count('lua_setfield(') + body.count('::RegisterMethod('), a)
            key = next(strings(body, 'rsi')) if name == 'pRegister' else None
            bindings[owner] = (name, base[1] if base else None, fields, key)
    print(dict(families), len(callbacks), 'distinct callbacks')
    work = {r['rva'] for r in read_tsv(ROOT / 'docs/runtime_worklist.tsv')}
    print(len(work & records), 'registrations and', len(work & callbacks), 'callbacks in runtime worklist')
    require(families['PushMethods'] == 154 and families['RegisterMembers'] == 51, 'incomplete coverage')

    def probe(owner):
        return owner.replace('GameCore::', '').replace('::', '_')

    lines = ['// Generated by tools/lua_registration.py from Linux XP2.']
    for owner in sorted(bindings):
        lines.append('#include "' + owner.replace('::', '/') + '.hpp"')
    lines += ['', 'namespace {']
    checks = []
    for owner in sorted(bindings):
        name, base, fields, key = bindings[owner]
        test = probe(owner)
        lines += ['', f'struct {test} : {owner} {{', '    static void expected() {']
        if base:
            lines.append(f'        {probe(base)}::expected();')
        for field, callback, closure, core in fields:
            extra = ', ' + closure if closure else ''
            guard = 'if (gameCore) ' if core else ''
            lines.append(f'        {guard}expect("{field}", {callback}{extra});')
        lines += ['    }', '};']
        root = re.sub('::XP[12]::', '::', owner)
        if key:
            checks.append(f'    checkGlobal<{test}>(L, "{key}");')
        elif name == 'RegisterMembers':
            checks.append(f'    checkMembers<{test}, {owner}, {root}>(L);')
        else:
            register = ', true' if (owner, 'Register') in methods else ''
            checks.append(f'    checkScoped<{test}, {owner}, {root}{register}>(L);')
    lines += ['', 'void registrations(lua_State* L) {', *checks, '}', '} // namespace']
    return '\n'.join(lines) + '\n'


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', type=Path, default=IMAGE)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    expected = generate(args.image)
    fixture = ROOT / 'tests/GameCore/Lua/Registration.inc'
    if args.write:
        fixture.write_text(expected)
    require(fixture.read_text() == expected, 'Lua fixture differs from XP2')
