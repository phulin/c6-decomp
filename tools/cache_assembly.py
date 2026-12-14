"""Audit event stream block specializations against XP2 DWARF and GNU objdump."""
import argparse
from collections import defaultdict
import re

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, compare_callers, compile_probe, require_return
from template_assembly import indexes, normalize, render

NODE = 'BlockAllocatorEventStreamNodePolicy'
KEYED = 'KeyedBlockContainer'
POLICY = 'EventStreamPolicy'
NS = 'GameCore::Cache::'
DIR = 'GameCore/Cache/'
TEST = 'tests/GameCore/Cache/Containers.cpp'


def groups(native):
    expected = {row['rva']: row['module'].split('/')[-1]
                for row in read_tsv(ROOT / 'docs/scaffold_inventory.tsv')
                if row['module'] in {DIR + f for f in (NODE, KEYED, POLICY)}}
    classes = {row['owner']: int(row['size']) for row in read_tsv(native.folder / 'classes.tsv')
               if row['owner'].startswith(NS)}
    elements = {s: a for a, symbols in native.symbols.items() for s in symbols
                if s.startswith('Types::CustomBlockAllocator<' + NS + NODE + '<')
                and s.endswith('::ElementsPerBlock()')}
    variants = defaultdict(dict)
    payloads = {}
    empty = {}
    records = {}
    for row in read_tsv(native.folder / 'methods.tsv'):
        a, owner, method = row['rva'], row['owner'], row['method']
        if a not in expected:
            continue
        family = expected[a]
        require(a not in records and len(native.symbols[a]) == 1, f'{a}: ambiguous ownership')
        symbol, = native.symbols[a]
        require(owner.partition('<')[0] == NS + family and owner + '::' + method + '(' in symbol, symbol)
        match = re.search(NS + NODE + r'<(GameCore::Cache::[\w:]+::EventStream::\w*Entry)>', symbol)
        require(match, symbol)
        node, payload = match[0], match[1]
        size = classes[node]
        require(size == (classes[payload] + 7) // 8 * 8 + 16, node)
        count = 2 if payload == NS + 'GameEras::EventStream::Entry' else 16
        budget = count * size
        container = f'{NS}{KEYED}<{node}, {budget}>'
        if family == POLICY:
            require(method == f'FreeNode<{container} >', method)
        else:
            require(owner == (node if family == NODE else container), owner)
        if family == KEYED and payload not in payloads:
            allocator = (f'Types::CustomBlockAllocator<{node}, {budget+8}, '
                         'Platform::StaticHeapAllocator<51, 1005375309>, 8>')
            require(native.body(elements[allocator + '::ElementsPerBlock()']) ==
                    (f'mov eax,{count:#x}', 'ret'), allocator)
            payloads[payload] = budget, size
        start, length = native.index[a]
        raw = native.data[start:start + length].decode()
        require(raw.startswith(f'    {a}:'), a)
        op = method.split('<')[0]
        if op == NODE:
            op = {'252': 'default', '253': 'copyData', '254': 'moveData', '0': 'move'}[row['line']]
            if native.body(a) == ('ret',):
                require(native.variant(a) == ('C2',) and op in ('default', 'copyData'), a)
                empty[a] = payload, op, native.raw[a][0][0]
        elif op == KEYED:
            op = 'constructor'
        elif op.startswith('~'):
            op = 'destructor'
        elif op == 'operator[]':
            op = 'index'
        elif op == 'Alloc' and row['line'] == '67':
            op = 'AllocMove'
        elif op == 'entry_size':
            require(native.body(a) == (f'mov eax,{size:#x}', 'ret'), a)
            raw = raw.replace(f'eax,{size:#x}', 'eax,$NodeSize')
        if op.startswith('ALLOC_') or op == 'move':
            raw = raw.replace(f'+{size-16:#x}]', '+$Next]').replace(f'+{size-8:#x}]', '+$Deleted]')
        def substitute(name):
            return (name.replace(container, '$Container').replace(node, '$Node')
                    .replace(payload + '::~' + payload.split('::')[-1], '$Payload::~$Payload')
                    .replace(payload + '::' + payload.split('::')[-1], '$Payload::$Payload')
                    .replace(payload, '$Payload')
                    .replace(f'<$Node, {budget+8}, Platform::', '<$Node, $Budget+8, Platform::'))
        body = normalize(raw, substitute)
        key = ('CacheNode' if family == NODE else family, op, body)
        variants[key][a] = symbol + ' ' + row['declaration']
        test, limit = {NODE: ('nodes', 'Payload lifetimes delegated.'),
                       KEYED: ('blocks', 'Host block storage and sorted index.'),
                       POLICY: ('reserve', 'Dispatcher reserve only.')}[family]
        records[a] = (NS + family + '::' + method.split('<')[0], test, limit)
    require(records.keys() == expected.keys() and len(expected) == 1333 and len(payloads) == 58,
            'incomplete event stream inventory')
    require(len(empty) == 6, 'unexpected return-only constructor set')
    return variants, payloads, empty, records


def probes(payloads, empty):
    source = '#include "XP2/Types.hpp"\n#include <new>\n'
    reference = source + f"""
namespace GameCore::Cache {{
template<class T> struct {NODE} {{
    {NODE}() {{}}
    {NODE}(const T& x) : data(x) {{}}
    T data;
    {NODE}* pNext;
    bool bDeleted;
}};
}}
"""
    candidate = source + '#include "GameCore/Cache/KeyedBlockContainer.hpp"\n'
    callers = ''
    sizes = []
    for i, (payload, (budget, size)) in enumerate(sorted(payloads.items())):
        header = payload.replace('::', '/') + '.hpp'
        if (ROOT / 'include' / header).exists():
            candidate += f'#include "{header}"\n'
        candidate += f'using C{i} = {NS}{KEYED}<{NS}{NODE}<{payload}>, {budget}>;\n'
        candidate += f'static_assert(sizeof(C{i}) && sizeof({NS}{NODE}<{payload}>));\n'
        sizes.append(f'size{i}')
        candidate += f'extern "C" unsigned size{i}(const C{i}& x) {{ return x.entry_size(); }}\n'
        reference += f'extern "C" unsigned size{i}(const void*) {{ return {size}; }}\n'
    for i, (payload, op, symbol) in enumerate(empty.values()):
        arg = f'const {payload}&' if op == 'copyData' else ''
        init = '(x)' if arg else ''
        callers += f"""
using N{i} = {NS}{NODE}<{payload}>;
template N{i}::{NODE}({arg});
extern "C" void init{i}(void* p, const {payload}& x) {{ ::new (p) N{i}{init}; }}
"""
    ref = compile_probe(reference + callers, ROOT / 'include')
    actual = compile_probe(candidate + callers, ROOT / 'include')
    compare_callers(ref, actual, sizes)
    for i, (_, _, symbol) in enumerate(empty.values()):
        names = [f'init{i}', symbol, symbol.replace('C2E', 'C1E')]
        compare_callers(ref, actual, names)
        for name in names:
            require_return(actual[name], name)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    variants, payloads, empty, records = groups(Native())
    probes(payloads, empty)
    data = dict(zip(('templates/cache/addresses.tsv', 'templates/cache/archetypes.tsv'), indexes(variants, set())))
    for i, name in enumerate(('GetMaxIdleReserveBytes', 'SetMaxIdleReserveBytes', 'GetMaxIdleReserveEntries')):
        records[hex(0x2723f00 + 16*i)] = NS + 'Dispatcher::' + name, 'reserve', 'XP2 initial reserve.'
    data['functions/cache_containers.tsv'] = 'rva\timplementation\ttest\tstatus\tlimits\n' + ''.join(
        f'{a}\t{name}\t{TEST} {test}\timplemented\t{limit}\n' for a, (name, test, limit) in sorted(records.items()))
    for path, text in data.items():
        path = ROOT / 'docs' / path
        if args.write:
            path.parent.mkdir(exist_ok=True)
            path.write_text(text)
        require(path.read_text() == text, f'stale evidence in {path}')
    out = ROOT / 'target/templates/cache'
    out.mkdir(parents=True, exist_ok=True)
    for name, text in zip(('instances.tsv', 'variants.tsv', 'assembly.txt', 'variants.txt'), render(variants)):
        (out / name).write_text(text)
    print(f'{len(records)-3} cache template RVAs, {len(payloads)} payloads, {len(variants)} variants, '
          f'{len(empty)} empty constructors checked against emitted entries and callers')


if __name__ == '__main__':
    main()
