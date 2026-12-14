"""Compare NPC team copy and teardown calls against Linux XP2 and DWARF."""
import json
import os
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, eastl_flags, objdump

# Entries and representative direct callers. The native vector wrappers and
# std::vector have different allocators. Compare member actions in order.
CALLERS = {
    '0x21676d0': '0x2169d50', '0x215e2f0': '0x2169d20',
    '0x21591e0': '0x2159180', '0x21592b0': '0x2159250',
    '0x2166c80': '0x215d910', '0x2168240': '0x2166c90', '0x21682e0': '0x2168160',
    '0x20e2ed0': '0x2166b60', '0x20e30d0': '0x20e2f20',
}

PROBE = """
#include "GameCore/AI/Operation/OperationTeam.cpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include <new>

using namespace GameCore::AI::Operation;
using Pair = OperationTeam::FormationPairs;
using Target = GameCore::AI::AiTarget;

extern "C" {
void team(void* p, const OperationTeam& x) { new (p) OperationTeam(x); }
void release(OperationTeam* p) { p->~OperationTeam(); }
void definition(OperationDef* p) { p->~OperationDef(); }
void requirements(TeamDefinition* p) { p->~TeamDefinition(); }
void pairDefault(void* p) { new (p) Pair; }
void pairCopy(void* p, const Pair& x) { new (p) Pair(x); }
void pairMove(void* p, Pair& x) { new (p) Pair(static_cast<Pair&&>(x)); }
void targetCopy(void* p, const Target& x) { new (p) Target(x); }
void targetMove(void* p, Target& x) { new (p) Target(static_cast<Target&&>(x)); }
}
"""


def emitted(source):
    with TemporaryDirectory() as tmp:
        path = Path(tmp) / 'probe.o'
        subprocess.run([os.environ.get('CXX', 'c++'), '-std=c++20', '-O0', '-ffunction-sections',
                        '-I', ROOT / 'include', '-I', ROOT / 'src', *eastl_flags(),
                        '-x', 'c++', '-c', '-o', path, '-'], input=source, text=True, check=True)
        dump = objdump(path, '-drC', '-Mintel')
    return dict(re.findall(r'^0+ <([^\n]+)>:\n(.*?)(?=\n\n)', dump + '\n\n', re.M | re.S))


def actions(body):
    result = []
    for line in body.splitlines():
        if '::~BasicT(' in line or '::~basic_string(' in line:
            result.append('string')
        elif re.search(r'::~?[Vv]ector\(', line):
            if 'FormationPairs' in line:
                kind = 'pairs'
            elif 'AiTarget' in line:
                kind = 'targets'
            elif 'TeamDefinition' in line:
                kind = 'definitions'
            elif 'TeamRequirement' in line:
                kind = 'requirements'
            elif 'PlotCoord' in line:
                kind = 'coordinates'
            elif re.search(r'[Vv]ector<(?:std|Types)::', line):
                kind = 'lists'
            else:
                require('int,' in line, line)
                kind = 'ids' if 'unsigned' in line else 'counts'
            result.append(('destroy ' if '::~' in line else 'copy ') + kind)
    return result


def main():
    native = Native()
    edges = {(r['source'], r['target']) for r in read_tsv(native.folder.parent / 'graph/direct.tsv')
             if r['target'] in CALLERS}
    source = PROBE
    artificial = set()
    for line in (native.folder / 'types.jsonl').open():
        if 'OperationTeam' not in line and 'AiTarget' not in line and 'TeamDefinition' not in line:
            continue
        row = json.loads(line)
        if row['name'] == 'GameCore::AI::Operation::OperationTeam':
            source += f"static_assert(sizeof(OperationTeam) == {row['size']});\n"
            for field in row['members']:
                if 'offset' in field:
                    source += f"static_assert(offsetof(OperationTeam, {field['name']}) == {field['offset']});\n"
        for member in row['members']:
            if member.get('artificial') and member.get('rva'):
                artificial.add(hex(member['rva']))
    require(set(CALLERS) - artificial == {'0x215e2f0'}, 'changed artificial lifetimes')
    bodies = emitted(source)
    for addr, caller in CALLERS.items():
        require((caller, addr) in edges, f'{caller}: missing native edge to {addr}')
    for addr, caller in [('0x21676d0', 'team'), ('0x215e2f0', 'release'),
                         ('0x21591e0', 'definition'), ('0x21592b0', 'requirements')]:
        name = native.symbols[addr][0]
        require(name in bodies[caller], f'{caller}: missing emitted call to {name}')
        expected = actions('\n'.join(native.body(addr)))
        actual = actions(bodies[name])
        require(expected and actual == expected, f'{addr}: {actual} != {expected}')
    require('PlotCoord::PlotCoord()' in native.body('0x2166c80')[-1] and
            'FormationPairs::FormationPairs()' in bodies['pairDefault'] and
            '::Default()' in bodies[native.symbols['0x2166c80'][0]], 'pair initialization')
    for kind, copy, move in [('pair', '0x2168240', '0x21682e0'), ('target', '0x20e2ed0', '0x20e30d0')]:
        require(native.body(copy) == native.body(move), f'{kind}: native move differs from copy')
        # Both trivial copies are inlined. Ignore objdump's caller labels.
        left, right = (bodies[kind + op].replace(kind + op, kind) for op in ('Copy', 'Move'))
        require('PTR [' in left and left == right, f'{kind}: emitted move differs from copy')
    print('Verified eight implicit lifetimes, team teardown, member offsets and nine native callers')


if __name__ == '__main__':
    main()
