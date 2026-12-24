"""Focused tests for the libclang AST index."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

from ast_index import production
from eastl_flags import INCLUDE as EASTL_INCLUDE


class ASTIndexTest(unittest.TestCase):
    def index(self, text, success=True):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / 'index.cpp'
            path.write_text(text)
            tool = Path(__file__).with_name('ast_index.py')
            result = subprocess.run([sys.executable, '-B', str(tool), '--umbrella', str(path),
                                     '--out', temp], capture_output=True, text=True)
            self.assertEqual(result.returncode, 0 if success else 1, result.stderr)
            return {file.stem: [json.loads(line) for line in file.read_text().splitlines()]
                    for file in Path(temp).glob('*.jsonl')}

    def test_archive_sources_include_batches_and_exclude_tests(self):
        build = Path('target/cpp').resolve()
        source = Path('src/GameCore/City/Growth.cpp').resolve()
        commands = [
            dict(directory=str(build), file=str(source), output='reconstruction/src/GameCore/City/Growth.o'),
            *(dict(directory=str(build), file=f'reconstruction/{name}.cpp', output=f'reconstruction/{name}.o')
              for name in ('batch_0', 'EffectFactory_0', 'candidate_0', 'eastl/string',
                           'test_support/Data/TypedVariant', 'tests/bin/GameCore/Player/PlayerGrants')),
        ]
        with patch('ast_index.subprocess.check_output', return_value=json.dumps(commands)):
            self.assertEqual(list(production()), [source, build / 'reconstruction/batch_0.cpp',
                                                  build / 'reconstruction/EffectFactory_0.cpp'])

    def test_anonymous_union(self):
        data = self.index("struct X { int tag; union { int x; unsigned y; }; int tail; };")
        record = next(r for r in data["classes"] if r["name"] == "X")
        self.assertEqual([(f["name"], f["offset_bits"]) for f in record["fields"]],
                         [("tag", 0), ("", 32), ("tail", 64)])

    def test_definitions(self):
        text = """// UTF-8 byte offsets é
namespace Simulation {
struct Hidden {};
int Compute();
}
using Alias = Simulation::Hidden;
using Simulation::Compute;
struct Parent { int x; };
struct Child : protected Parent {
    static int counter;
    Alias* ptr;
    unsigned flags : 2;
    // XP2 declaration 0x10
    virtual int Foo(Alias*) const volatile &;
    // Linux XP2 RVA 0xff
    Child() = default;
    // Linux XP2 RVA 0x22
    static int Helper();
};
// Linux XP2 RVA 0x10, 0x11
// Linux XP2 RVA 0x12
int Child::Foo(Alias* a) const volatile & { return Compute(); }
// XP2 pending 0x13
int Child::Helper() { return 1; }
// Linux XP2 template Sample.Run
template<class T>
// Linux XP2 RVA 0x16
void Run(T) {}
// Linux XP2 RVA 0x17
struct Implicit {};
"""
        data = self.index(text)
        rows = {r['rva']: r for r in data['functions']}
        self.assertEqual(len(data['functions']), 6)
        self.assertEqual(set(rows), {None, 0x10, 0x11, 0x12, 0xff, 0x16})
        self.assertTrue(rows[None]['static'])
        self.assertEqual(rows[0xff]['kind'], 'ctor')
        self.assertEqual(rows[0x16]['operation'], 'Sample.Run')
        foo = rows[0x10]
        self.assertTrue(foo['const'] and foo['volatile'] and foo['virtual'])
        self.assertEqual(foo['ref'], '&')
        self.assertEqual(foo['owner'], 'Child')
        self.assertEqual(foo['params'][0]['canonical'], 'Simulation::Hidden *')
        self.assertIn('Simulation::Hidden *', foo['simulation'])
        self.assertIn('Simulation::Compute', foo['body_simulation'])
        self.assertEqual(text.encode()[foo['body_start_byte']:foo['body_end_byte']],
                         b'{ return Compute(); }')
        self.assertTrue(all(r['rva'] is None for r in data['declarations']))
        decl = next(r for r in data['declarations'] if r['name'] == 'Foo')
        self.assertEqual(decl['declaration_rvas'], [0x10])
        classes = {r['name']: r for r in data['classes']}
        self.assertEqual(classes['Implicit']['rvas'], [0x17])
        child = classes['Child']
        self.assertEqual(child['bases'][0]['access'], 'protected')
        self.assertEqual(child['bases'][0]['canonical'], 'Parent')
        self.assertEqual(len(child['fields']), 2)
        self.assertGreater(child['fields'][0]['offset_bits'], 0)
        self.assertEqual(child['fields'][1]['bit_size'], 2)
        self.assertIn('Simulation::Hidden *', child['simulation'])
        self.assertGreaterEqual(child['size'], child['align'])

    @unittest.skipUnless(os.environ.get('C6_CLANG6_ROOT') and
                         Path('target/cpp/eastl-probe-flags.txt').is_file() and EASTL_INCLUDE.is_dir(),
                         'requires the isolated Clang 6 sysroot and configured EASTL')
    def test_umbrella_layout(self):
        data = self.index("""#include <string>
#include <EASTL/vector.h>
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/hash_map.h>
static_assert(__cplusplus == 201703L);
static_assert(_LIBCPP_VERSION == 6000);
static_assert(sizeof(eastl::allocator) == 1);
static_assert(sizeof(eastl_size_t) == 4);
static_assert(sizeof(eastl::vector<int>) == 32);
static_assert(sizeof(eastl::string) == 32);
static_assert(sizeof(eastl::list<int>) == 24);
static_assert(sizeof(eastl::hash_map<unsigned, unsigned>) == 40);
struct Sample { std::string name; eastl::vector<int> values; };
""")
        self.assertIn(dict(name='std::__1', inline=True), data['namespaces'])
        sample, = data['classes']
        self.assertEqual(sample['name'], 'Sample')
        self.assertEqual(sample['fields'][1]['offset_bits'], 24 * 8)

    def test_return_function_parameters(self):
        data = self.index('''template<class T> class Signal;
struct X { Signal<void(int, bool)>& Changed(float amount); };
''')
        fn, = data['declarations']
        self.assertEqual([p['type'] for p in fn['params']], ['float'])
        self.assertEqual(data['namespaces'], [])

    def test_parse_error(self):
        data = self.index('struct Incomplete {', success=False)
        self.assertTrue(any(d['severity'] >= 3 for d in data['diagnostics']))
        self.assertFalse(data['classes'])


if __name__ == '__main__':
    unittest.main()
