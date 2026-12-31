"""Keep source registration independent of whether a body matches."""
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import compare
import ports
import registered
import track
import winfocus
import winports


class RegistrationTests(unittest.TestCase):
    def setUp(self):
        self.row = dict(rva='0x10', output='src/a.cpp', evidence='native', linkage='f')
        self.units = {'a': ['a.cpp'], 'b': ['b.cpp'], 'c': ['c.cpp']}

    def test_missing_stays_registered_and_weak_copies_use_link_order(self):
        def owner(copies):
            return next(ports.linux_rows([self.row], self.units, {'f': copies}))
        self.assertEqual(owner([]), self.row)
        moved = owner([('W', 'c'), ('W', 'b')])
        self.assertEqual(moved, dict(self.row, output='src/c.cpp', evidence='included'))
        self.assertEqual(owner([('W', 'c'), ('W', 'a')])['output'], 'src/a.cpp')
        self.assertEqual(owner([('W', 'a'), ('T', 'b')])['output'], 'src/b.cpp')
        self.assertEqual(ports.extend([self.row], []), [self.row])
        with self.assertRaises(ValueError):
            ports.extend([self.row], [dict(self.row, linkage='g')])

    def test_nested_inline_caller_and_cycle(self):
        edges = {'a': ['b'], 'b': ['c'], 'c': ['b', 'd']}
        self.assertEqual(ports.caller_sources({'a': 'a.cpp', 'd': 'd.cpp'}, edges),
                         {'a': 'a.cpp', 'b': 'a.cpp', 'c': 'a.cpp', 'd': 'd.cpp'})

    def test_duplicate_names_and_addresses_rejected(self):
        for change in (dict(rva='0x20'), dict(linkage='g')):
            rows = [self.row, dict(self.row, **change)]
            with self.assertRaises(ValueError):
                ports.render(rows)
            with self.assertRaises(ValueError):
                registered.group_rows(self.units, rows)
        with self.assertRaises(ValueError):
            list(track.changes('registered', {'a': ['exact', 'f']}, {'a': ['exact', 'g']}))

    @patch('winsymbols.demangle', return_value={})
    def test_windows_direct_c_export_uses_unique_object_definition(self, _):
        rows = [['0x10', 'no compiled candidate', 'DllCreateGameContext', 'direct', 5,
                 '', '', 0, 0, '']]
        names = {16: {'DllCreateGameContext'}}
        defs = {'DllCreateGameContext': {'a': False}}
        candidates = list(ports.windows_rows(rows, names, {'DllCreateGameContext': 16},
                                             defs, self.units, {}))
        self.assertEqual(candidates, [dict(self.row, linkage='DllCreateGameContext')])
        self.assertFalse(list(ports.windows_rows(rows, {}, {'DllCreateGameContext': 16},
                                                 defs, self.units, {})))

    @patch('winsymbols.demangle', return_value={'f': 'void __cdecl A::f(int)', 'g': 'void __cdecl B::g()'})
    def test_windows_different_code_counts_but_ambiguous_addresses_do_not(self, _):
        rows = [['0x10', 'different code', '', '', '', 'a', 'f']]
        defs = {'f': {'a': False}, 'g': {'b': False}}
        def candidates(names, sources=None):
            return list(ports.windows_rows(rows, names, {}, defs, self.units, sources or {}))
        self.assertEqual(candidates({}), [self.row])
        self.assertFalse(candidates({16: {'g'}}))
        rows.append(['0x20', 'match', '', '', '', 'a', 'f'])
        self.assertFalse(candidates({}))
        rows.pop()
        defs['f']['a'] = True
        self.assertFalse(candidates({}, {'A::f(float)': ['a.cpp']}))
        self.assertEqual(candidates({}, {'A::f(int)': ['a.cpp']})[0]['evidence'], 'inline')

    @patch('winsymbols.demangle', return_value={'f': 'void __cdecl A::f(int)'})
    def test_windows_follows_a_restored_definition_of_the_same_symbol(self, _):
        rows = [['0x10', 'different code', '', '', '', 'b', 'f']]
        def candidates(copies):
            return list(ports.windows_rows(rows, {16: {'f'}}, {}, {'f': copies},
                                           self.units, {'A::f(int)': ['a.cpp']}))
        self.assertEqual(candidates({'a': False}), [self.row])
        self.assertEqual(candidates({'a': False, 'b': True}), [self.row])
        self.assertFalse(candidates({'a': True}))
        rows[0][6] = 'other'
        self.assertFalse(candidates({'a': False}))

    @patch('winsymbols.demangle', return_value={'g': 'void __cdecl B::g()'})
    def test_different_representative_cannot_replace_registration(self, _):
        rows = [['0x10', 'match', '', '', '', 'b', 'g']]
        candidates = list(ports.windows_rows(rows, {}, {}, {'g': {'b': False}},
                                             self.units, {}, [self.row]))
        self.assertEqual(candidates, [])
        self.assertEqual(ports.extend([self.row], candidates), [self.row])
        actual = ports.windows_results(rows, {}, [self.row], self.units)
        self.assertEqual(actual['0x10'], ['f', False])

    @patch('winsymbols.demangle', return_value={'f':'void __cdecl A::f(int)'})
    def test_fix_estimated_signatures_only_after_matching(self, _):
        row = ['0x10', 'match', 'void __cdecl A::g(int)', 'estimate', 8, 'a', 'f']
        self.assertEqual(winports.matched_names({16:row}), {16:'void __cdecl A::f(int)'})
        row[3] = 'two DLLs'
        self.assertEqual(winports.matched_names({16:row}), {16:'void __cdecl A::f(int)'})
        row[1] = 'different code'
        self.assertFalse(winports.matched_names({16:row}))
        row[1], row[3] = 'match', 'manual review'
        self.assertFalse(winports.matched_names({16:row}))
        row[3], row[6] = 'estimate', '?f@<lambda_abc>'
        self.assertFalse(winports.matched_names({16:row}))

    def test_inventory_preserves_repeated_symbols_and_name_only_rows(self):
        row = dict(self.row, name='initializer', object='a', name_evidence='estimate')
        rows = [row, dict(row, rva='0x20'), dict(row, rva='0x30', linkage='', output='')]
        self.assertEqual(len(ports.render(rows, ports.WINDOWS_FIELDS).splitlines()), 4)
        with self.assertRaises(ValueError):
            ports.render(rows + [row], ports.WINDOWS_FIELDS)

    def test_callback_parameters_do_not_identify_the_creator(self):
        index = ({'Player': {'Player.cpp'}, 'AddBelief': {'AddBelief.cpp'}}, {})
        self.assertFalse(winports.infer_source(index, '?_Copy@V<lambda_0000>@@VPlayer@@', ''))
        self.assertEqual(winports.infer_source(index, '?Create@?$Factory@VAddBelief@@', ''),
                         'AddBelief.cpp')

    def test_fill_gaps_requires_agreement_on_both_sides(self):
        rows = [dict(rva='0x10', object='a', output='a.cpp'),
                dict(rva='0x20', object='', output=''),
                dict(rva='0x30', object='b', output='b.cpp')]
        winports.fill_gaps(rows)
        self.assertFalse(rows[1]['object'])
        rows[2].update(object='a', output='a.cpp')
        winports.fill_gaps(rows)
        self.assertEqual(rows[1]['output'], 'a.cpp')
        self.assertEqual(rows[1]['evidence'], 'nearby')

    def test_new_source_registration_preserves_old_checks(self):
        old = {'registered':{'0x10':['f', True]}}
        new = {'registered':{'0x10':['f', False], '0x20':['g', True]}}
        self.assertEqual(ports.windows_delta(old, new), ({'0x20'}, {'0x10'}))
        new['registered']['0x10'][0] = 'h'
        with self.assertRaises(ValueError):
            ports.windows_delta(old, new)

    def test_folded_destructor_and_short_factory_name(self):
        index = ({'GrantSpy':{'GrantSpy.cpp'}, 'Met':{'Met.cpp'}}, {})
        self.assertEqual(winports.infer_source(index, '??_GGrantSpy@Effects@@', ''), 'GrantSpy.cpp')
        self.assertEqual(winports.infer_source(index, '?Create@?$RequirementFactory@VMet@@', ''),
                         'Met.cpp')

    @patch('winsymbols.demangle', return_value={'f':'void __cdecl A::f()', 'g':'void __cdecl B::g()'})
    def test_folded_registration_follows_only_its_own_strong_definition(self, _):
        rows = [['0x10', 'match', '', '', '', 'b', 'f']]
        defs = {'f': {'b': False}, 'g': {'c': False}}
        def candidates(previous):
            return list(ports.windows_rows(rows, {16:{'f', 'g'}}, {}, defs, self.units, {}, previous))
        self.assertFalse(candidates([]))
        self.assertEqual(candidates([self.row]), [dict(self.row, output='src/b.cpp')])
        rows[0][6] = 'g'
        self.assertFalse(candidates([self.row]))

    def test_windows_uses_registered_symbol_and_object(self):
        rows = [['0x10', 'match', '', '', '', 'a', 'f']]
        def matched(hits, selected):
            return ports.windows_results(rows, hits, [self.row], self.units, selected)['0x10'][1]
        self.assertTrue(matched({}, []))
        self.assertTrue(matched({(16, 'g'): {'b'}}, ['b']))
        self.assertFalse(matched({(16, 'g'): {'a'}}, ['a']))
        self.assertFalse(matched({(16, 'f'): {'b'}}, ['a', 'b']))
        self.assertTrue(matched({(16, 'f'): {'a'}}, ['a']))

    def test_registered_loss_detected_even_when_whole_dll_is_unchanged(self):
        old = dict(dll='hash', scope=['0x10'], matches=['0x10'], registered={'0x10': ['f', True]})
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / 'delta.csv'
            new = dict(old, registered={'0x10': ['f', False]})
            self.assertTrue(compare.compare_windows(old, new, None, path))
            self.assertIn('registered loss,0x10', path.read_text())
            with self.assertRaises(ValueError):
                compare.compare_windows(old, dict(old, registered={}), None, path)

    def test_anonymous_namespace_requires_the_same_symbol_set(self):
        def body(name):
            return (name, b'x', [], '.text')
        old, new = '?A0xaabbeeff', '?A0x11223344'
        uses = [body('?f@' + old), body('?g@' + old)]
        after = [body('?f@' + new), body('?g@' + new)]
        self.assertEqual(winfocus.anonymous_ids(uses, after), {old: new})
        self.assertFalse(winfocus.anonymous_ids(uses, after[:1]))
