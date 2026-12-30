"""Guard XP2 whole-DLL comparisons against short aliases and circular evidence."""
from pathlib import Path
import os
import pickle
import struct
import tempfile
import unittest
from unittest.mock import Mock, patch

import winbindings as wb
import wincoverage as wc
import winfocus
import winreview


def call(target, start):
    return b'\xe8'+struct.pack('<i', target-start-5)+b'\xc3'


class CoverageTests(unittest.TestCase):
    def test_complete_definitions_replaces_selected_stale_owner_and_keeps_other_owner(self):
        body_a = (b'a', ())
        body_b = (b'b', ())
        original = {'f': {body_a: 'selected.obj', body_b: 'selected.obj'}}
        copies = {('f', body_a): {'untouched.obj'}}
        selected = {'f': {body_b: 'selected.obj'}}
        complete = winfocus.complete_definitions(
            original, copies, selected, [Path('/build/selected.obj')])
        self.assertEqual(complete, {'f': {body_a: 'untouched.obj',
                                          body_b: 'selected.obj'}})

    def test_complete_definitions_rejects_duplicate_full_object_basenames(self):
        with self.assertRaisesRegex(ValueError, 'duplicate full-index object basenames'):
            winfocus.unique_object_basenames(
                [Path('/a/same.obj'), Path('/b/same.obj')], 'full-index')

    def test_complete_tables_keeps_conflicting_untouched_owner_ambiguous(self):
        full = {('vtable', ((0, 'old'),)): {'selected.obj'},
                ('vtable', ((0, 'other'),)): {'untouched.obj'}}
        selected = {('vtable', ((0, 'new'),)): {'selected.obj'}}
        self.assertNotIn('vtable', winfocus.complete_tables(
            full, selected, [Path('/build/selected.obj')]))

    def test_complete_tables_replaces_selected_stale_rows_when_no_other_owner(self):
        full = {('vtable', ((0, 'old'),)): {'selected.obj'}}
        selected = {('vtable', ((0, 'new'),)): {'selected.obj'}}
        self.assertEqual(winfocus.complete_tables(
            full, selected, [Path('/build/selected.obj')]),
            {'vtable': ((0, 'new'),)})

    def test_old_review_cache_is_rebuilt_with_versioned_body_owners(self):
        with tempfile.TemporaryDirectory() as temp:
            previous = Path.cwd()
            try:
                os.chdir(temp)
                Path('matches').mkdir()
                objects = [Path('one.obj')]
                cache_key = ('objects', 'decoder')
                with Path('matches/review-cache.pkl').open('wb') as f:
                    pickle.dump((cache_key, {}, {}, {}), f)

                def digest(paths):
                    return 'objects' if list(paths) == objects else 'decoder'

                def definitions(paths, copies):
                    copies['f', (b'a', ())].add('other.obj')
                    return {'f': {(b'a', ()): 'one.obj'}}, {'one.obj': {}}

                with patch.object(winreview.we, 'objects', return_value=objects), \
                        patch.object(winreview.we, 'digest', side_effect=digest), \
                        patch.object(winreview.we, 'definitions', side_effect=definitions) as read, \
                        patch.object(winreview.wn, 'load_tables', return_value={}):
                    self.assertEqual(winreview.load_object_copies(),
                                     {('f', (b'a', ())): {'other.obj'}})
                    read.assert_called_once()
                with Path('matches/review-cache.pkl').open('rb') as f:
                    record = pickle.load(f)
                self.assertEqual(record[0], winreview.REVIEW_CACHE_VERSION)
                self.assertEqual(len(record), 7)
            finally:
                os.chdir(previous)

    def test_legacy_focus_binding_correction_is_persisted_once(self):
        state = {'known': {'method': 0x6c940}, 'layout': ['method']}
        corrected = {'method': 0x6c950}
        with patch.object(winfocus.wb, 'unchanged_methods', return_value=corrected) as resolve, \
                patch.object(winfocus.track, 'save') as save:
            known, layout = winfocus.correct_legacy_bindings(state, b'image', {}, {})
            self.assertEqual((known, layout), ({'method': 0x6c950}, set()))
            resolve.assert_called_once()
            save.assert_called_once_with(wc.REPORT/'focus.json.gz', state, replace=True)
            self.assertEqual(state['binding_correction_version'], 1)

            known, layout = winfocus.correct_legacy_bindings(state, b'image', {}, {})
            self.assertEqual((known, layout), ({'method': 0x6c950}, set()))
            resolve.assert_called_once()
            save.assert_called_once()

    def test_layout_correction_needs_a_unique_body_between_independent_neighbours(self):
        # An extra function before the group displaced the layout estimate
        # by one entry. The two releases still share the middle function.
        code = bytes(range(24))
        old = bytes(16) + code + bytes(8)
        image = bytes(32) + code + bytes(8)
        mapping = {a:('', '', '', 8) for a in (0, 24, 32, 56)}
        mapping[32] = ('middle', 'manual review', '', 24)
        records = {a:[(n, 'x.obj')] for a, n in zip((8, 16, 40), 'abc')}
        addresses = {n:{a} for a, n in zip((8, 16, 40), 'abc')}
        strong = {8:8, 16:16, 40:40}
        known = {'a':24, 'b':24, 'c':56}

        def resolve(current=image, previous=old, starts=(8,16,40), layout=('b',)):
            with patch('cmp.locate', return_value=([],strong,{},previous,list(starts))), \
                    patch('cmp.loadmap', return_value=(addresses,{},records)):
                return wb.unchanged_methods(current, mapping, {32:{'b'}}, known, set(layout))

        self.assertEqual(resolve(), {'b':32})
        self.assertEqual(known['b'], 24)
        self.assertFalse(resolve(layout=()))
        self.assertFalse(resolve(layout=('a','b')))
        self.assertFalse(resolve(current=image + code))
        self.assertFalse(resolve(previous=old + code))
        self.assertFalse(resolve(previous=old[:20] + b'X' + old[21:]))
        self.assertFalse(resolve(starts=(8,16,32,40)))
        mapping[48] = ('', '', 'UI', 8)
        self.assertFalse(resolve())
        del mapping[48]
        records[16].append(('alias','x.obj'))
        self.assertFalse(resolve())

    def test_direction_tables_need_both_the_offsets_and_their_use(self):
        image = bytearray(0xb616a0)
        struct.pack_into('<12i', image, 0xb61670, 0, 1, 1, 0, -1, -1, 1, 0, -1, -1, 0, 1)
        self.assertEqual(wb.direction_tables(image), {})
        pos = 0x60d810 + 90
        loads = bytes.fromhex('44 8b 84 8a 70 16 b6 00 8b 8c 8a 88 16 b6 00')
        image[pos:pos+len(loads)] = loads
        self.assertEqual(wb.direction_tables(image), {
            '?ms_iHexDirectionX@Direction@Hexspace@Map@GameCore@@0PAHA': 0xb61670,
            '?ms_iHexDirectionY@Direction@Hexspace@Map@GameCore@@0PAHA': 0xb61688,
        })
        image[pos+11] ^= 1
        self.assertEqual(wb.direction_tables(image), {})
        image[pos+11] ^= 1
        image[0xb61688] ^= 1
        self.assertEqual(wb.direction_tables(image), {})

    def test_competing_lambda_tables(self):
        first = wb.winnames.FUNC + 'a'*32 + '>'
        other = wb.winnames.FUNC + 'b'*32 + '>'
        tables = {n:[(0, 'invoke')] for n in (first, other, 'ordinary')}
        rows = [(128, n, 0, 'invoke', 32) for n in tables]
        self.assertEqual(list(wb.unambiguous_tables(rows, tables)), rows[2:])
        del tables[other]
        self.assertEqual(list(wb.unambiguous_tables(rows[:1], tables)), rows[:1])

    def test_compiled_slots_require_relocated_table_and_independent_address(self):
        image = bytes(128) + struct.pack('<QQ', 32, 48)
        mapping = {32:('', '', '', 8), 48:('', '', '', 8)}
        tables = {'table':[(0, 'f'), (8, 'g')]}
        known = {'table':128}

        def find(layout):
            names = {32:set(), 48:set()}
            with patch.object(wb, 'relocated_pointers', return_value={32:{128}}):
                wb.compiled_slots(image, 0, [], mapping, tables, names, known, layout)
            return names
        self.assertEqual(find(set()), {32:{'f'}, 48:set()})
        self.assertEqual(known, {'table':128})
        self.assertEqual(find({'table'})[32], set())
        known['f'] = 48
        self.assertEqual(find(set())[32], set())

    def test_folded_destructor_checks_every_destination_and_excluded_duplicate(self):
        n = '??_G?$FAutoVariable@H'
        prefix = bytes([0x90])*12
        code = prefix + call(5, 0)
        refs = ((13, 4, 'callee', 0, False),)
        funcs = {n:{(code, refs):'obj'}}
        mapping = {0:('FAutoVariable<int>::deleting destructor', '', '', len(code)),
                   32:('', '', 'UI', len(code))}

        def find(target=96, other=80, layout=()):
            image = (prefix + call(96, 12)).ljust(32, bytes([0xcc])) + prefix + call(other, 44)
            names = {0:set()}
            wb.folded_destructors(image, None, mapping, funcs, {'obj':{}}, names,
                                  {'callee':target}, set(layout), wc.check_body)
            return names[0]

        self.assertEqual(find(), {n})
        self.assertFalse(find(target=97))
        self.assertFalse(find(other=96))
        self.assertFalse(find(layout=['callee']))

    def test_complete_table_needs_unique_relocated_slots(self):
        image = bytearray(256)
        table = '??_7Instance@Cache@@6B@'
        code = bytes.fromhex('48 8d 05 00 00 00 00 c3')
        refs = ((3,4,table,0,False),)
        image[:8] = bytes.fromhex('48 8d 05 79 00 00 00 c3')
        image[32:38] = call(96,32)
        mapping = {0:('','','',8),32:('','','',6),64:('','','',8),96:('','','',8)}
        funcs = {'ctor':{(code,refs):'obj'}, 'f':{(call(5,0),((1,4,'g',0,False),)):'obj'}}
        tables = {table:[(0,'f'),(8,'h')]}
        sites = {32:{128,160},64:{136}}

        def find(*layout):
            with patch.object(wb,'relocated_pointers',return_value=sites):
                return wb.interface_tables(bytes(image),0,None,[],mapping,funcs,{'obj':{}},
                                           tables,{}, {0:{'ctor'}},{'g':96,'h':64},
                                           set(layout),wc.check_body)
        self.assertEqual(find(),{table:128})
        self.assertFalse(find('g'))
        self.assertFalse(find('h'))
        sites[64].add(168)
        self.assertFalse(find())
        sites[64].remove(168)
        image[33] ^= 1
        self.assertFalse(find())

    def test_known_destructor_slot_is_independent_of_its_own_body(self):
        table, method = '??_7Base@@6B@', '??_GBase@@UEAAPEAXI@Z'
        code = bytes.fromhex('48 8d 05 00 00 00 00 e9 00 00 00 00')
        refs = ((3, 4, table, 0, False), (8, 4, 'helper', 0, False))
        image = code[:3]+struct.pack('<i', 121)+code[7:8]+struct.pack('<i', 52)+bytes(116)
        image += struct.pack('<QQ', 0, 64)
        mapping = {0:('', '', '', 12), 64:('', '', '', 8)}
        known = {method:0, 'g':64}
        def find(layout):
            with patch.object(wb, 'relocated_pointers', return_value={0:{128}, 64:{136}}):
                return wb.interface_tables(image, 0, None, [], mapping, {method:{(code,refs):'obj'}},
                                           {'obj':{}}, {table:[(0,method), (8,'g')]}, {},
                                           {0:{method}}, known, layout, wc.check_body)
        self.assertFalse(find({method}))
        self.assertFalse(find({'g'}))
        found = find(set())
        self.assertEqual(found, {table:128})
        self.assertEqual(wc.check_body(image, 0, 12, 64, method, code, refs, {}, found, None),
                         ('unknown target', 'helper'))

    def test_deleting_destructor_links_back_to_its_unique_table(self):
        table = '??_7Base@Game@@6B@'
        method = '??_GBase@Game@@UEAAPEAXI@Z'
        image = bytearray(256)
        code = bytes.fromhex('48 8d 05 00 00 00 00 48 89 01 c3')
        refs = ((3, 4, table, 0, False),)
        mapping = {a:('', '', '', len(code)) for a in (16, 32, 64)}
        tables = {table:[(0, method), (8, 'g')]}
        sites = {16:{128}, 64:{136}}
        funcs = {method:{(code, refs):'obj'}}

        def insert(a, p):
            image[a:a+len(code)] = code
            struct.pack_into('<i', image, a+3, p-a-7)
            struct.pack_into('<QQ', image, p, a, 64)

        def find():
            known, layout = {method:32, 'g':64}, {method}
            with patch.object(wb, 'relocated_pointers', return_value=sites):
                result = wb.interface_tables(bytes(image), 0, None, [], mapping, funcs,
                                             {'obj':{}}, tables, {}, {16:{method}},
                                             known, layout, wc.check_body)
            return result, known[method], method in layout

        insert(16, 128)
        self.assertEqual(find(), ({table:128}, 16, False))
        image[19] ^= 1
        self.assertEqual(find(), ({}, 32, True))
        image[19] ^= 1
        sites[64].clear()
        self.assertEqual(find(), ({}, 32, True))
        insert(32, 160)
        sites.update({32:{160}, 64:{136, 168}})
        self.assertEqual(find(), ({}, 32, True))
        mapping[16] = ('Game::Base deleting destructor', 'reviewed helper', '', len(code))
        self.assertEqual(find(), ({table:128}, 16, False))

    def test_folded_source_identity_is_only_a_tiebreaker_for_matches(self):
        alias = (0, '', 'a.obj', 'alias', 12, 1)
        source = (0, '', 'b.obj', 'source', 12, 1)
        unknown = (1, 'unresolved', *source[2:])
        for a, b in ((alias, source), (source, alias)):
            self.assertEqual(wc.representative(a, b, 'source'), source)
            self.assertEqual(wc.representative(a, b, None), alias)
        self.assertEqual(wc.representative(alias, unknown, 'source'), alias)
        self.assertEqual(wc.representative(unknown, alias, 'source'), alias)

    def test_full_extent(self):
        check = lambda n,code: wc.check_body(
            b'\x90\xc3\xcc\xcc',0,n,4,'f',code,[],{}, {}, None)[0]
        self.assertEqual(check(2,b'\x90'), 'different code')
        self.assertEqual(check(2,b'\x90\xc3'), 'match')
        self.assertEqual(check(2,b'\x90\xc3\xcc'), 'match')
        self.assertEqual(check(2,b'\x90\xc3\x90'), 'different code')

    def test_require_call_destination(self):
        def check(known):
            return wc.check_body(call(16,0)+bytes(16),0,6,8,'f',call(5,0),
                                 [(1,4,'g',0,False)],{},known,None)[0]
        self.assertEqual(check({}),'unknown target')
        self.assertEqual(check({'g':17}),'different target')
        self.assertEqual(check({'g':16}),'match')

    def test_literal_content_and_terminator(self):
        def check(value):
            return wc.check_body(call(8,0)+bytes(2)+b'ABC\0',0,6,8,'f',call(5,0),
                                 [(1,4,'s',0,False)],{'s':value},{},None)[0]
        self.assertEqual(check(b'ABC\0'),'match')
        self.assertEqual(check(b'AB\0'),'different literal')
        self.assertEqual(check(b'ABD\0'),'different literal')

    def test_local_label_is_section_relative(self):
        rs = [(1,4,'$L',5,True)]
        self.assertEqual(wc.check_body(call(5,0),0,6,6,'f',call(5,0),rs,{}, {},None)[0],'match')
        self.assertEqual(wc.check_body(call(4,0),0,6,6,'f',call(5,0),rs,{}, {},None)[0],'different target')

    def test_two_references_in_one_caller_are_not_independent(self):
        c = call(5,0)*2
        rs = ((1,4,'value',0,False),(7,4,'value',0,False))
        funcs = {n:{(c,rs):'x'} for n in ('f','g','alias')}
        mapping = {a:('', '', '', 12) for a in (0,12)}
        names = {0:{'f','alias'},12:{'g'}}
        def resolve(second=None,dest=32):
            known = {'f':0,'alias':0}
            if second:
                known['g'] = 12
            image = call(32,0)+call(32,6)+call(dest,12)+call(dest,18)+bytes(32)
            wb.shared_references(image,None,mapping,funcs,{'x':{}},names,known)
            return known.get('value')
        self.assertIsNone(resolve())
        self.assertIsNone(resolve(True,40))
        self.assertEqual(resolve(True),32)

    def test_only_an_unambiguous_caller_variant_supplies_a_reference(self):
        code = call(5, 0)
        refs = ((1, 4, 'value', 0, False),)
        mapping = {a: ('', '', '', 6) for a in (0, 6)}
        names = {0: {'f'}, 6: {'g'}}
        image = call(20, 0) + call(20, 6) + bytes(12)

        def resolve(other):
            known = {'f': 0, 'g': 6}
            funcs = {'f': {(code, refs): 'x'}, 'g': {(code, refs): 'x', other: 'y'}}
            wb.shared_references(image, None, mapping, funcs, {'x': {}, 'y': {}}, names, known)
            return known.get('value')

        self.assertEqual(resolve((code[:-1] + b'\x90', refs)), 20)
        self.assertIsNone(resolve((code, ((1, 4, 'other', 0, False),))))
        self.assertIsNone(resolve((image[6:12], ())))

    def test_closure_member_names_require_a_unique_independent_pair(self):
        x, y, z = ('<lambda_' + ch*32 + '>' for ch in 'abc')
        def propose(layout=False, other=None, signature='??R'):
            mapping = {0: (x+'::operator()', '', '', 8), 8: (x+'::invoke', '', '', 8),
                       16: (x+'::copy', '', '', 8)}
            known = {'??R'+y: 0}
            if other:
                known['?copy@'+other] = 16
            funcs = set(known) | {'?invoke@'+y, '?invoke@'+z}
            names = {0: {signature+x}, 8: {'?invoke@'+x, '?unrelated@'+x}, 16: {'?copy@'+x}}
            before = dict(known)
            wb.closure_candidates(mapping, funcs, names, known, set(known) if layout else set())
            self.assertEqual(known, before)
            return names[8] & funcs

        self.assertEqual(propose(), {'?invoke@'+y})
        self.assertFalse(propose(layout=True))
        self.assertFalse(propose(other=z))
        self.assertFalse(propose(signature='?different@'))

    def test_disambiguate_getters_with_same_size(self):
        g = bytes.fromhex('8b81fc160000c3')
        h = bytes.fromhex('8b81f8160000c3')
        funcs = {'owner':{(call(5,0),((1,4,'observer',0,False),)):'x'},
                 'observer':{(g,()):'x'}}
        known = {'observer':0}
        names = {0:{'owner'},7:{'observer'}}
        mapping = {a:('', '', '', 7) for a in (0,7)}
        wb.body_addresses(h+g,None,mapping,funcs,{'x':{}},names,known,{'observer'})
        self.assertEqual(known['observer'],7)
        known = {}
        wb.body_addresses(g+g,None,mapping,funcs,{'x':{}},names,known,set())
        self.assertNotIn('observer',known)

    def test_layout_only_method_needs_unique_body_and_independent_targets(self):
        # No direct calls to this method. Only its second copy calls the
        # known helper. An identical excluded copy must rule out uniqueness.
        code = bytes.fromhex('48 83 ec 28 48 89 ca e8 00 00 00 00 48 83 c4 28 c3')
        funcs = {'method': {(code, ((8, 4, 'helper', 0, False),)): 'obj'}}
        def body(start, target):
            return code[:8] + struct.pack('<i', target-start-12) + code[12:]

        def resolve(first=88, helper=96, predicted=False):
            mapping = {0: ('', '', 'UI', 17), 17: ('', '', '', 17)}
            image = body(0, first) + body(17, 96) + bytes(80)
            known = {'method': 0}
            layout = {'method'}
            if helper is not None:
                known['helper'] = helper
            if predicted:
                layout.add('helper')
            names = {0: {'method'}, 17: set()}
            wb.body_addresses(image, None, mapping, funcs, {'obj': {}}, names,
                              known, layout, verify_layout=True)
            return known['method'], 'method' in names[17], 'method' in layout

        self.assertEqual(resolve(), (17, True, False))
        self.assertEqual(resolve(first=96), (0, False, True))
        self.assertEqual(resolve(helper=None), (0, False, True))
        self.assertEqual(resolve(predicted=True), (0, False, True))
        self.assertEqual(resolve(helper=72), (0, False, True))

    def test_only_one_emitted_variant_can_fit_anywhere_in_the_dll(self):
        code = bytes.fromhex('48 83 ec 28 48 89 ca e8 00 00 00 00 48 83 c4 28 c3')
        refs = ((8, 4, 'helper', 0, False),)
        alt = code.replace(b'\xca', b'\xcb')
        mapping = {0: ('', '', '', 17), 17: ('', '', 'UI', 17)}

        def resolve(second, other=alt, target=48):
            image = code[:8] + struct.pack('<i', 36) + code[12:] + second + bytes(32)
            funcs = {'f': {(code, refs): 'a', (other, refs): 'b'}}
            known = {'helper': target}
            wb.body_addresses(image, None, mapping, funcs, {'a': {}, 'b': {}},
                              {0: {'f'}, 17: set()}, known, set(), verify_layout=True)
            return known.get('f')

        self.assertEqual(resolve(bytes(17)), 0)
        self.assertIsNone(resolve(alt))
        self.assertIsNone(resolve(bytes(17), target=40))
        self.assertIsNone(resolve(bytes(17), other=b'\xc3'))

    def test_reciprocal_calls_identify_a_same_object_variant(self):
        def find(second=64, dest=16, layout=(), owner='a', helper=64):
            image = call(dest, 0)+bytes(10)+call(0, 16)+call(helper, 22)+bytes(4)+call(second, 32)+call(64, 38)
            mapping = {0: ('', '', '', 6), 16: ('', '', '', 12), 32: ('', '', 'UI', 12)}
            refs = ((1, 4, 'caller', 0, False), (7, 4, 'helper', 0, False))
            funcs = {'caller':{(call(5, 0), ((1, 4, 'f', 0, False),)):owner},
                     'f':{(call(5, 0)*2, refs):'a', (bytes(12), ()):'b'}}
            known = {'caller':0, 'helper':64}
            wb.mutual_calls(image, None, mapping, funcs, {'a':{}, 'b':{}}, {16:{'f'}},
                            known, set(layout), wc.check_body)
            return known.get('f')
        self.assertEqual(find(), 16)
        self.assertIsNone(find(second=0))
        self.assertIsNone(find(dest=32))
        self.assertIsNone(find(layout=['caller']))
        self.assertIsNone(find(owner='b'))
        self.assertIsNone(find(helper=72))

    def test_getter_with_many_candidates_needs_a_unique_full_literal(self):
        data = b'Ability modifiers\0'
        end = 257 * 8
        mapping = {a:('', '', '', 8) for a in range(0, end, 8)}
        code = bytes.fromhex('48 8d 05 00 00 00 00 c3')
        funcs = {'owner':{(call(5, 0), ((1, 4, 'getter', 0, False),)):'x'},
                 'getter':{(code, ((3, 4, 'sql', 0, False),)):'x'}}

        def find(sites):
            image = b''.join(code[:3] + struct.pack('<i', end + (0 if a in sites else len(data))
                              - a - 7) + code[-1:] for a in mapping)
            image += data + data[:-1] + b'!\0'
            names = {0:{'owner'}, 8:{'getter'}}
            known = {}
            wb.body_addresses(image, None, mapping, funcs, {'x':{'sql':data}}, names, known, set())
            return known

        self.assertEqual(find({8}), {'getter':8})
        self.assertFalse(find({8, 16}))
        self.assertFalse(find(set()))

    def test_follow_dependencies_of_an_unnamed_template(self):
        head = b'\x90'*12
        wrapper = head+call(5,0)
        leaf = head+b'\xc3'
        owner = call(5,0)
        funcs = {'owner':{(owner,((1,4,'wrapper',0,False),)):'obj'},
                 'wrapper':{(wrapper,((13,4,'leaf',0,False),)):'obj'},
                 'leaf':{(leaf,()):'obj'}}
        names = {0:{'owner'},6:set(),24:set()}
        mapping = {a:('','','',length) for a,length in ((0,6),(6,18),(24,13))}
        known = {}
        image = call(6,0)+head+call(24,18)+leaf
        wb.body_addresses(image,None,mapping,funcs,{'obj':{}},names,known,set())
        self.assertEqual(known,{'wrapper':6,'leaf':24})

    def test_coff_fallback_both_formats(self):
        for big,header,width in [(False,20,18),(True,56,20)]:
            data = bytearray(header+3*width)
            if big:
                data[:4] = b'\0\0\xff\xff'
            struct.pack_into('<II',data,48 if big else 8,header,3)
            data[header:header+4] = b'??_E'
            data[header+width-2:header+width] = bytes([105,1])
            struct.pack_into('<II',data,header+width,2,2)
            data[header+2*width:header+2*width+4] = b'??_G'
            p = Mock(spec=Path)
            p.read_bytes.return_value = bytes(data)
            self.assertEqual(wb.fallbacks([p],{'??_G':{}}),{'??_E':'??_G'})
            self.assertFalse(wb.fallbacks([p],{'??_E':{},'??_G':{}}))

    def test_version_constant_in_shared_read_only_section(self):
        import cmp2
        from tempfile import TemporaryDirectory

        data = bytearray(200)
        struct.pack_into('<HHIIIHH',data,0,0x8664,1,0,96,1,0,0)
        struct.pack_into('<8sIIIIIIHHI',data,20,b'.rdata',0,0,16,60,76,0,1,0,0x40000040)
        struct.pack_into('<I',data,64,51)
        struct.pack_into('<IIH',data,76,8,0,1)
        struct.pack_into('<IIIhHBB',data,96,0,4,4,1,0,3,0)
        with TemporaryDirectory() as folder:
            path = Path(folder)/'test.obj'

            def extract(name, contents=data):
                path.write_bytes(contents[:118] + name.encode() + b'\0')
                return cmp2.lits(path)

            for name in ('?CurrentVersion@Serialization@@3HB',
                         '?UnitContainer_CurrentVersion@Serialization@@3HB',
                         '?RouteManager_CurrentVersion@Route@Map@GameCore@@3IB'):
                self.assertEqual(extract(name), {name:struct.pack('<I',51)})
            self.assertEqual(extract('?CurrentVersion@@3IA'), {})
            for reason, offset, value in (
                    ('overlapping relocation', 76, 3),
                    ('past section end', 104, 13),
                    ('external symbol', 112, 2),
                    ('writable section', 59, 0xc0)):
                with self.subTest(reason=reason):
                    changed = data.copy()
                    changed[offset] = value
                    self.assertEqual(extract('?CurrentVersion@@3HB', changed), {})

    def test_replay_uses_the_defining_objects_integer_and_requires_a_unique_address(self):
        from winreplay import Inputs

        target = '?InstanceCurrentVersion@Serialization@@3HB'
        code = bytes.fromhex('48 8d 15 00 00 00 00 c3')
        refs = ((3, 4, target, 0, False),)
        version = struct.pack('<I', 10)
        inputs = Inputs.__new__(Inputs)
        inputs.direct = inputs.fixed = {}
        inputs.tls = None
        inputs.rdata = (16, 24)
        inputs.literals = {'a': {target: version}, 'b': {target: struct.pack('<I', 3)}}
        inputs.funcs = {obj: {(code, refs): obj} for obj in inputs.literals}
        inputs.index = Mock()
        inputs.index.locations.return_value = (0,)
        for other, expected in ((bytes(4), {'a'}), (version, set())):
            inputs.image = bytes.fromhex('48 8d 15 09 00 00 00 c3') + bytes(8) + version + other
            inputs.values = {}
            inputs.replayed = {}
            inputs.replay()
            self.assertEqual(set(inputs.replayed), expected)

    def test_control_table_needs_unique_four_slot_fit(self):
        image = bytearray(256)
        base = 0x180000000
        getter = '?_Get_deleter@_Ref_count_base@std@@UEBAPEAXAEBVtype_info@@@Z'
        table = '??_7?$_Ref_count_obj_alloc@VExample'
        methods = ['destroy','delete','scalar',getter]
        tables = {table: [(0,'destroy'),(8,'delete'),(16,'vector'),(24,getter)]}
        funcs = {}
        mapping = {}
        for i,n in enumerate(methods):
            c = bytes([0xb0,i,0xc3])
            image[16*i:16*i+3] = c
            funcs[n] = {(c,()):'x'}
            mapping[16*i] = ('','','',3)
            struct.pack_into('<Q',image,128+i*8,base+16*i)
        def find():
            return wb.control_blocks(image,base,None,(128,256),mapping,funcs,tables,
                                     {'vector':'scalar'},{getter:48})
        self.assertEqual(find(),{table:128})
        image[1] = 1
        self.assertEqual(find(),{})
        image[1] = 0
        image[192:224] = image[128:160]
        self.assertEqual(find(),{})

    def test_control_slot_can_split_from_a_previously_folded_destructor(self):
        image = bytearray(256)
        base = 0x180000000
        getter = '?_Get_deleter@_Ref_count_base@std@@UEBAPEAXAEBVtype_info@@@Z'
        table = '??_7?$_Ref_count_obj_alloc@VExample@Objects@GameEffects@@'
        destroy = '?_Destroy@?$_Ref_count_obj_alloc@VExample@Objects@GameEffects@@'
        methods = [destroy, 'delete', 'scalar', getter]
        tables = {table: [(8*i, n) for i, n in enumerate(methods)]}
        funcs, mapping, names = {}, {}, {}
        for i, n in enumerate(methods):
            c = bytes([0xb0, i, 0xc3])
            image[16*i:16*i+3] = c
            funcs[n] = {(c, ()): 'x'}
            mapping[16*i] = ('', '', '', 3)
            struct.pack_into('<Q', image, 128+i*8, base+16*i)
        known = {getter: 48, table: 192, destroy: 80}
        layout = {destroy}
        def find():
            return wb.control_blocks(image, base, None, (128, 256), mapping, funcs, tables,
                                     {}, known, names, layout)
        self.assertFalse(find())
        mapping[0] = ('std::_Ref_count_obj_alloc<GameEffects::Objects::Example>::_Destroy', '', '', 3)
        image[17] ^= 1
        self.assertFalse(find())
        self.assertEqual(known[destroy], 80)
        self.assertFalse(names)
        image[17] ^= 1
        self.assertEqual(find(), {table: 128})
        self.assertEqual(known[destroy], 0)
        self.assertEqual(names[0], {destroy})
        self.assertNotIn(destroy, layout)

    def test_pure_virtual_table_requires_deleting_method_and_all_slots(self):
        image = bytearray(512)
        base = 0x180000000
        table = '??_7?$_Func_base@XH@std@@6B@'
        method = '?_Delete_this@?$_Func_impl@VExample'
        abstract = tuple((8*i,'_purecall') for i in range(6))
        image[16:22] = call(128,16)
        for p in (128,256):
            image[p:p+48] = struct.pack('<Q',base+64)*6
        c = call(5,0)
        rs = ((1,4,table,0,False),)
        known = {method:16,'_purecall':64}
        def find():
            return wb.callable_bases(image,base,None,{16:('','','',6)},
                                     {method:{(c,rs):'x'}},{table:abstract},known)
        self.assertEqual(find(),{table:128})
        image[168] ^= 8
        self.assertFalse(find())
        image[168] ^= 8
        del known[method]
        self.assertFalse(find())

    def test_definition_table_needs_unique_pointer_and_linked_destructor(self):
        image = bytearray(256)
        base = 0x180000000
        table = '??_7Item@Definition@GameCore@@6B@'
        sections = [(b'.rdata',128,64),(b'.reloc',192,64)]
        c = b'\x48\x89\xcb'+call(5,0)
        image[16:25] = c[:3]+call(96,19)
        funcs = {'??_GItem':{(c,((4,4,'delete',0,False),)):'obj'}}
        for p in (128,144):
            struct.pack_into('<Q',image,p,base+16)
        def find(fixups, target):
            with patch('winstartup.base_relocations',return_value=fixups):
                return wb.definition_tables(image,base,None,sections,{16:('','','',9)},
                    funcs,{table:[(0,'??_EItem')]},{'??_EItem':'??_GItem'},
                    {16:set()},{'delete':target})
        self.assertEqual(find([128],96),{table:128})
        self.assertFalse(find([128],97))
        self.assertFalse(find([128,144],96))
        self.assertFalse(find([],96))

    def test_getter_alias_needs_one_verified_location_and_no_relocations(self):
        c = bytes.fromhex('8b 41 08 c3')
        mapping = {4:('','','',4)}
        funcs = {'?GetX':{(c,()):'x'}, '?GetY':{(c,((0,4,'addr',0,False),)):'y'}}
        def check(verified,known=None):
            return wb.getter_aliases(bytes(4)+c+c,mapping,funcs,known or {},verified)
        self.assertEqual(check(set()),{})
        self.assertEqual(check({4}),{'?GetX':4})
        self.assertEqual(check({4},{'?GetX':12}),{})
        mapping[8] = ('','','UI',4)
        self.assertEqual(check({4}),{})

    def test_folded_forwarder_requires_known_target_and_unique_jump(self):
        c = b'\xe9'+bytes(4)
        funcs = {n:{(c,((1,4,'alloc',0,False),)):'file'} for n in ('one','two')}
        names = {0:{'one'}}
        mapping = {a:('','','',5) for a in (0,8)}
        def find(dest,known):
            image = b'\xe9'+struct.pack('<i',27)+bytes(3)+b'\xe9'+struct.pack('<i',dest-13)
            return wb.forwarding_aliases(image,mapping,funcs,names,known)
        self.assertEqual(find(64,{'alloc':32,'one':0}),{'two':0})
        self.assertFalse(find(64,{'alloc':64}))
        self.assertFalse(find(32,{'alloc':32}))
        self.assertFalse(find(64,{}))

    def test_forwarder_can_replace_only_a_layout_prediction(self):
        image = b'\xe9' + struct.pack('<i', 27) + bytes(11)
        mapping = {0: ('', '', '', 5), 8: ('', '', '', 8)}
        body = (b'\xe9' + bytes(4), ((1, 4, 'target', 0, False),))
        funcs = {n: {body: n} for n in ('wrapper', 'alias')}
        names = {0: {'wrapper'}, 8: {'alias'}}
        known = {'target': 32, 'wrapper': 0, 'alias': 8}

        def find(*predictions):
            return wb.forwarding_aliases(image, mapping, funcs, names, known, set(predictions))

        self.assertEqual(find('alias'), {'alias': 0})
        self.assertFalse(find())
        self.assertFalse(find('alias', 'target'))
        self.assertFalse(find('alias', 'wrapper'))
        del known['wrapper']
        self.assertFalse(find('alias'))

    def test_reviewed_method_is_only_a_candidate_for_its_own_class(self):
        methods = ['?Read@Foo@GameCore@@QEAAHXZ','?Read@Foo@GameCore@@QEAAHH@Z',
                   '?Read@Bar@GameCore@@QEAAHXZ','??1Foo@GameCore@@QEAA@XZ']
        names = {a:set() for a in (0,8,16)}
        mapping = {0:('GameCore::Foo::Read(int)','manual review','',8),
                   8:('GameCore::Foo::~Foo','manual review','',8),
                   16:('GameCore::Bar::Read','manual review','UI',8)}
        wb.reviewed_methods(mapping,methods,names)
        self.assertEqual(names,{0:set(methods[:2]),8:{methods[-1]},16:set()})

    def test_component_storage_needs_agreement_with_archive_and_accessor(self):
        import winreplay
        owner = 'Items@GameCore'
        index = '?ms_uiComponentIndex@'+owner+'@@1IA'
        ident = '?ms_uiComponentID@'+owner+'@@1IA'
        hash_name = '?MakeHash@Utilities@GameCore@@YAIPEBD@Z'
        archive = '?$FAutoArchiveClassContainerBase@V'+owner+'@@@@'
        guard = '?$TSS0@?1??getNames@'+archive
        unit = '?sNameMapID@?1??getNames@'+archive
        known = {unit:164,guard:168,hash_name:124,'game':120}
        names,mapping,funcs = {},{},{}
        image = bytearray(256)
        image[128:132] = b'\xff'*4
        def install(a,method,targets):
            c = call(5,0)*len(targets)
            refs = tuple((1+6*i,4,t,0,False) for i,t in enumerate(targets))
            image[a:a+len(c)] = winreplay.bind(c,refs,a,None,{**known,index:128,ident:160})
            funcs[method] = {(c,refs):'obj'}
            names[a] = {method}
            mapping[a] = ('','','',len(c))
        install(0,'?getVariableName@'+archive,[unit,guard])
        install(24,'?setVariableName@'+archive,[unit,guard])
        install(48,'?Get@'+owner+'@@XZ',[index,'game'])
        install(72,'?RegisterComponent@'+owner+'@@XZ',[index,hash_name,ident])
        def find():
            return wb.component_storage(image,None,[(b'.data',128,128)],mapping,
                                        funcs,names,known,{ident})
        self.assertEqual(find(),{ident:160,index:128})
        image[85] ^= 4
        self.assertFalse(find())
        image[85] ^= 4
        image[49] ^= 4
        self.assertFalse(find())
        image[49] ^= 4
        image[25] ^= 4
        self.assertFalse(find())

    def test_archive_requires_both_slots_and_the_same_storage(self):
        import winreplay
        owner = '?$FAutoArchiveClassContainerBase@VItems@GameCore@@@@'
        get = '?getVariableName@'+owner+'signature'
        put = '?setVariableName@'+owner+'signature'
        guard = '?$TSS0@?1??getNames@'+owner
        unit = '?sNameMapID@?1??getNames@'+owner
        tables = {'??_7'+owner+'6B@':[(8,get),(16,put)]}
        c = call(5,0)*6
        rs = tuple((1+6*i,4,n,0,False) for i,n in enumerate([guard,unit,guard,guard,guard,unit]))
        funcs = {n:{(c,rs):'obj'} for n in (get,put)}
        mapping = {16:('FAutoArchiveClassContainerBase<GameCore::Items>::getVariableName',
                       'archive constructor','',36),64:('','','',36)}
        image = bytearray(256)
        struct.pack_into('<QQ',image,128,16,64)
        def find(other):
            for a,p in [(16,160),(64,other)]:
                image[a:a+36] = winreplay.bind(c,rs,a,None,{unit:p,guard:p+4})
            known = {}
            with patch.object(wb,'relocated_pointers',return_value={16:{128},64:{136}}):
                wb.archive_methods(image,None,mapping,funcs,{16:set(),64:set()},known,set(),tables,0,[])
            return known
        self.assertEqual(find(160),{get:16,put:64,guard:164,unit:160})
        self.assertFalse(find(168))
        tables['??_7'+owner+'6B@'].reverse()
        self.assertEqual(find(160)[put],64)
        struct.pack_into('<QQ',image,128,64,16)
        self.assertFalse(find(160))

    def test_table_order_between_calls_and_independent_owner(self):
        table = wb.winnames.FUNC+'test>'
        known = {'owner':0, 'start':32, 'subscribe':48, 'finish':64}
        mapping = {a:('','','',22) for a in known.values()}
        fields = {0:(1,5,'call',32),5:(8,12,'rip',128),
                  12:(13,17,'call',48),17:(18,22,'jmp',64)}
        code = bytes.fromhex('e800000000 488d0500000000 e800000000 e900000000')
        refs = ((1,4,'start',0,False),(8,4,table,0,False),
                (13,4,'subscribe',0,False),(18,4,'finish',0,False))
        funcs = {'owner':{(code,refs):'obj'}}

        def find(*layout):
            return wb.callback_sequences(fields,mapping,funcs,{0:{'owner'}},
                                         known,set(layout),{128,160})
        self.assertEqual(find(),{table:128})
        self.assertFalse(find('owner'))
        self.assertFalse(find('subscribe'))
        fields[12],fields[5] = fields[5],fields[12]
        self.assertFalse(find())
        fields[12],fields[5] = fields[5],fields[12]
        fields[16] = (17,21,'rip',160)
        self.assertFalse(find())
        del fields[16]
        known[table] = 160
        self.assertFalse(find())

    def test_callback_group_identifies_only_unique_consistent_owners(self):
        left, right = [wb.winnames.FUNC + k for k in ('left>', 'right>')]
        known = {n:i*64 for i,n in enumerate('abcde', 1)}
        mapping = {a:('','','',49) for a in range(0, 512, 64)}
        fields = {}
        code = bytearray()
        rs = []
        for n in ('a', left, 'b', 'unknown', 'c', right, 'd', 'unknown', 'e'):
            start = len(code)
            table = n in (left, right)
            code.extend(bytes.fromhex('488d05' if table else 'e8') + bytes(4))
            rs.append((len(code)-4,4,n,0,False))
            dest = {left:512,right:560,'unknown':384}.get(n,known.get(n))
            fields[start] = (len(code)-4,len(code),'rip' if table else 'call',dest)
        funcs = {'owner':{(bytes(code),tuple(rs)):'object'}}

        def find(*layout):
            return wb.callback_groups(fields,mapping,funcs,{0:{'owner'}},
                                      known,set(layout),{512,560})
        self.assertEqual(find(),{left:512,right:560})
        self.assertFalse(find('e'))
        funcs['duplicate'] = funcs['owner']
        self.assertFalse(find())
        del funcs['duplicate']
        original = fields[17]
        fields[17] = (*original[:3],448)
        self.assertFalse(find())
        fields[17] = original
        known[left] = 560
        self.assertNotIn(left,find())
        del known[left]
        fields.update({k+448:(x+448,y+448,op,p) for k,(x,y,op,p) in fields.items()})
        self.assertFalse(find())

    def test_separate_callback_constructor_only_nominates_table(self):
        n = '??$?0V<lambda_one>'
        t = wb.winnames.FUNC+'one>'
        code = bytes.fromhex('48 8d 05 00 00 00 00')+b'\x90'*12+b'\xc3'
        image = code[:3]+struct.pack('<i',128-7)+code[7:]
        funcs = {n:{(code,((3,4,t,0,False),)):'obj'}}
        names = {0:set()}
        known = {}
        mapping = {0:('','','',len(code))}

        def resolve(data,addresses):
            return wb.callback_constructors(data,None,mapping,funcs,names,known,{n:0},addresses)

        self.assertFalse(resolve(image,{160}))
        self.assertFalse(resolve(image[:-1]+b'\xcc',{128}))
        self.assertFalse(names[0])
        self.assertEqual(resolve(image,{128}),{t:128})
        self.assertEqual(names[0],{n})
        self.assertFalse(known)
        known[t] = 160
        self.assertFalse(resolve(image,{128,160}))

    def test_folded_deleter_needs_two_named_signatures(self):
        base = 0x180000000
        image = bytearray(256)
        image[16:22] = call(128,16)
        image[128:176] = struct.pack('<Q',base+64)*6
        tables,funcs,known = {},{}, {'_purecall':64}
        for key in 'ABC':
            t = '??_7?$_Func_base@'+key
            n = '?_Delete_this@?$_Func_impl@'+key
            tables[t] = tuple((i*8,'_purecall') for i in range(6))
            funcs[n] = {(call(5,0),((1,4,t,0,False),)):'obj'}
            if key!='C':
                known[n] = 16

        def find():
            return wb.callable_bases(image,base,None,{16:('','','',6)},funcs,tables,known)
        self.assertEqual(find().get(t),128)
        del known['?_Delete_this@?$_Func_impl@B']
        self.assertNotIn(t,find())

    def test_callback_owner_requires_one_identity_and_all_other_addresses(self):
        table = wb.winnames.FUNC+'123>'
        code = b'\x90'*12+call(5,0)+call(5,0)
        def find(second,known):
            image = b'\x90'*12+call(56,12)+call(60,18)
            image += b'\x90'*12+call(56,36)+call(60,42)
            funcs = {n:{(code,((13,4,t,0,False),(19,4,'listen',0,False))):'obj'}
                     for n,t in [('owner',table),('other',second)]}
            return wb.callback_owners(image,None,{a:('','','',24) for a in (0,24)},
                                      funcs,{0:{'owner'},24:{'other'}},known)
        known = {'owner':0,'other':24,'listen':60}
        self.assertEqual(find(table,known),{table:56})
        self.assertFalse(find(table+'other',known))
        self.assertFalse(find(table,dict(known,listen=61)))
        self.assertFalse(find(table,{'owner':0}))

    def test_lua_table_requires_a_unique_method_pointer(self):
        image = bytearray(384)
        base = 0x180000000
        table = '??_7IFoo@Lua@GameCore@@6B@'
        method = '?PushMethods@IFoo@Lua@GameCore@@UEAAXPEAUlua_State@@H@Z'
        sections = [(b'.rdata',128,128),(b'.reloc',256,64)]
        for p in (128,160):
            struct.pack_into('<Q',image,p,base+32)
        def find(fixups):
            with patch('winstartup.base_relocations',return_value=fixups):
                return wb.lua_tables(image,base,sections,{table:[(0,method)]},{method:32})
        self.assertFalse(find([]))
        self.assertEqual(find([128]),{table:128})
        self.assertFalse(find([128,160]))

    def test_global_offsets_need_two_distinct_consistent_anchors(self):
        groups = {'obj':[('a',0),('b',4),('c',12),('alias',0),('local',16)],
                  'other':[('local',0)]}
        def find(**known):
            return wb.section_addresses(groups,known,(128,256))
        self.assertFalse(find(a=160))
        self.assertFalse(find(a=160,alias=160))
        self.assertFalse(find(a=160,b=172))
        self.assertFalse(find(a=240,b=244))
        self.assertEqual(find(a=160,b=164),{'c':172,'alias':160})

    def test_private_storage_needs_independent_callers_in_the_same_object(self):
        code = bytes.fromhex('48 8d 05 00 00 00 00 c3')
        refs = ((3, 4, 's', 0, False),)
        def resolve(second=64, layout=(), owners='aabb'):
            sites = [64, second, 80, 80]
            mapping = {8*i: ('', '', '', 8) for i in range(4)}
            image = b''.join(code[:3]+struct.pack('<i', t-a-7)+code[7:]
                             for a, t in zip(mapping, sites)) + bytes(64)
            funcs = {str(a): {(code, refs): obj} for a, obj in zip(mapping, owners)}
            names = {a: {str(a)} for a in mapping}
            known = {str(a): a for a in mapping}
            local = {}
            wb.private_references(image, None, [(b'.data', 64, 32)], mapping, funcs,
                                  {'a': {}, 'b': {}}, names, known, set(layout),
                                  {'a': {'s'}, 'b': {'s'}}, local, wc.check_body)
            self.assertNotIn('s', known)
            return {a: v['s'] for (a, n), v in local.items()}

        self.assertEqual(resolve(), {0:64, 8:64, 16:80, 24:80})
        self.assertEqual(resolve(second=72), {16:80, 24:80})
        self.assertEqual(resolve(layout=['8']), {16:80, 24:80})
        self.assertFalse(resolve(owners='abab'))

    def test_notification_pool_corrects_order_only_with_complete_lifetime(self):
        pool = '?ms_InstancePool@Notification@Reporting@GameCore@@3VPoolType@123@A'
        cleanup = '??__Fms_InstancePool@Notification@Reporting@GameCore@@YAXXZ'
        init = '??__Ems_InstancePool@Notification@Reporting@GameCore@@YAXXZ'
        factory = '?Create@Example@Notification@Reporting@GameCore@@'
        clear = '?Unregister@Example@Notification@Reporting@GameCore@@'
        path = Path('Notification_Example.cpp.obj')
        code = bytes.fromhex('488d0d 00000000 e8 00000000 c3')
        def body(name, first, second):
            return name, code, ((3,4,first,0,False), (8,4,second,0,False)), 0
        methods = [body(factory, pool, 'allocate'), body(clear, pool, 'clear'),
                   body(cleanup, pool, 'release'), body(init, cleanup, 'atexit')]
        names = {0:{factory}, 16:{factory}, 32:{clear}, 48:{clear}}
        mapping = {a:('', '', '', len(code)) for a in range(0,96,16)}

        def resolve(allocated=160, cleared=128, destroyed=128, registered=64, estimate=True):
            image = bytearray(192)
            for a, first, second in [(0,136,168), (16,128,allocated), (32,136,172),
                                     (48,cleared,172), (64,destroyed,176), (80,registered,180)]:
                image[a:a+len(code)] = code
                struct.pack_into('<i', image, a+3, first-a-7)
                struct.pack_into('<i', image, a+8, second-a-12)
            known = {factory:0, clear:32, 'allocate':160, 'clear':172, 'release':176, 'atexit':180}
            layout = {factory,clear} if estimate else set()
            with patch('cmp.objfuncs', return_value=(None, methods)):
                hits = wb.notification_pools(image, None, mapping, [path], names, known,
                                             {path.name:{}}, wc.check_body, layout)
            self.assertFalse({pool, cleanup, init}.intersection(known))
            if hits:
                self.assertEqual((known[factory], known[clear], layout), (16,48,set()))
            return set(hits)

        self.assertEqual(resolve(), {16,48,64,80})
        self.assertFalse(resolve(allocated=168))
        self.assertFalse(resolve(cleared=136))
        self.assertFalse(resolve(destroyed=136))
        self.assertFalse(resolve(registered=48))
        self.assertFalse(resolve(estimate=False))

    def test_host_cache_requires_private_storage_and_all_uses(self):
        lookup = '?GetProcAddress@Platform@@YAP6AXXZPEBD@Z'
        code = bytes.fromhex('488b05 00000000 488d0d 00000000 e8 00000000 488905 00000000 c3')
        refs = ((3,4,'slot',0,False), (10,4,'string',0,False),
                (15,4,lookup,0,False), (22,4,'slot',0,False))
        path = Mock()
        path.name = 'wrapper.obj'
        funcs = {'wrapper': {(code, refs): path.name}}
        sections = [(b'.data', 64, 32, 0, 8)]
        mapping = {0: ('wrapper', 'direct', '', len(code))}
        known = {'wrapper': 0, lookup: 32}

        def resolve(store=72, read=72, extra=False, private=True, layout=(), label=b'EXP_Test\0',
                    duplicate=False):
            image = bytearray(96)
            image[:len(code)] = code
            for (off, *rest), dest in zip(refs, (read, 40, 32, store)):
                struct.pack_into('<i', image, off, dest-off-4)
            image[40:49] = b'EXP_Test\0'
            fields = {0:(3,7,'rip',read), 7:(10,14,'rip',40), 19:(22,26,'rip',store)}
            if duplicate:
                fields[28] = (31,35,'rip',40)
            if extra:
                fields[32] = (35,39,'rip',read)
            local = {}
            def symbols(data, names):
                if private:
                    names.add('slot')
                return []
            with patch.object(wb, 'bss_symbols', symbols):
                wb.host_caches(image, fields, sections, [path], mapping, funcs,
                               {path.name: {'string':label}}, known, layout, local, wc.check_body)
            self.assertNotIn('slot', known)
            return local

        self.assertEqual(resolve(), {(0,'wrapper'): {'slot':72}})
        self.assertEqual(resolve(layout={'wrapper'}), {(0,'wrapper'): {'slot':72}})
        self.assertFalse(resolve(layout={'wrapper'}, duplicate=True))
        self.assertFalse(resolve(store=80))
        self.assertFalse(resolve(read=64, store=64))
        self.assertFalse(resolve(extra=True))
        self.assertFalse(resolve(private=False))
        self.assertFalse(resolve(layout={lookup}))
        self.assertFalse(resolve(label=b'EXP_Fake\0'))

    def test_private_cleanup_requires_both_bodies_in_the_defining_object(self):
        code = bytes.fromhex('48 8d 0d 00 00 00 00 e9 00 00 00 00')
        def body(a, var, target):
            return code[:3]+struct.pack('<i', var-a-7)+code[7:8]+struct.pack('<i', target-a-12)

        def record(name, var, target):
            return name, code, [(3, 4, var, 0, False), (8, 4, target, 0, False)], 1

        init = record('??__Ex', '??__Fx', 'atexit')
        cleanup = record('??__Fx', 'x', 'destroy')
        mapping = {a: ('', '', 'UI' if a == 24 else '', 12) for a in (0, 12, 24)}
        known = {'destroy': 48, 'atexit': 56}

        def find(dest=0, other=80, records=(init, cleanup), layout=()):
            image = body(0, 64, 48)+body(12, dest, 56)+body(24, other, 48)+bytes(64)
            with patch('cmp.objfuncs', return_value=(None, records)):
                return wb.private_cleanups(image, None, mapping, [Path('file')], {'file': {}},
                                           known, set(layout), {'file': {'x':64}}, wc.check_body)

        self.assertEqual(find(), {0:('file', '??__Fx', 12, 2), 12:('file', '??__Ex', 12, 2)})
        self.assertFalse(find(dest=24))
        self.assertFalse(find(other=64))
        self.assertFalse(find(records=(cleanup,)))
        self.assertFalse(find(layout=('destroy',)))
        self.assertNotIn('x', known)

    def test_independent_comdats_have_no_shared_offset(self):
        for big,header,width in [(False,20,18),(True,56,20)]:
            start = header+40
            data = bytearray(start+width+16)
            if big:
                data[:4] = b'\0\0\xff\xff'
                struct.pack_into('<III',data,44,1,start,1)
            else:
                struct.pack_into('<HHIII',data,0,0x8664,1,0,start,1)
            data[header:header+4] = b'.bss'
            struct.pack_into('<I',data,header+36,0xc0000080)
            struct.pack_into('<IIIH',data,start,0,4,20,1)
            data[start+width-2] = 2
            data[start+width+4:start+width+12] = b'?example'
            private = set()
            self.assertEqual(list(wb.bss_symbols(data, private)),[(1,'?example',20)])
            self.assertFalse(private)
            data[start+width-2] = 3
            self.assertEqual(list(wb.bss_symbols(data, private)),[(1,'?example',20)])
            self.assertEqual(private, {'?example'})
            struct.pack_into('<I',data,header+36,0xc0001080)
            self.assertFalse(list(wb.bss_symbols(data)))

    def test_cleanup_block_number_needs_matching_guard_storage_and_owner(self):
        import winreplay
        guard = '?$TSS0@?1??Lookup@Game@@YAXXZ@4HA'
        var = '?items@?1??Lookup@Game@@YAXXZ@4HA'
        cleanup = '??__Fitems@?1??Lookup@Game@@YAXXZ@YAXXZ'
        old = cleanup.replace('?1??', '?DH@??')
        code = bytes.fromhex('488d05 00000000 488d15 00000000 488d0d 00000000 e8 00000000 c3')
        refs = ((3,4,guard,0,False), (10,4,var,0,False),
                (17,4,cleanup,0,False), (22,4,'atexit',0,False))
        final = bytes.fromhex('488d0d 00000000 c3')
        reads = ((3,4,var,0,False),)
        mapping = {0:('', '', '', len(code)), 32:('', '', '', len(final))}
        known = {'Lookup':0, 'atexit':48, guard:72}
        funcs = {'Lookup':{(code,refs):'game'}, cleanup:{(final,reads):'game'}}

        def resolve(label=old, target=64, state=guard, owner=True):
            image = bytearray(96)
            targets = {**known, var:64, cleanup:32}
            image[:len(code)] = winreplay.bind(code, refs, 0, None, targets)
            image[32:40] = winreplay.bind(final, reads, 32, None, {var:target})
            names = {0:{'Lookup'}, 32:{label}}
            fixed = dict(known)
            if not owner:
                del fixed['Lookup']
            result = wb.local_cleanups(image, None, [(b'.data',64,32)], mapping,
                                       funcs, {'game':{}}, names, fixed, {state:72}, wc.check_body)
            self.assertEqual(cleanup in names[32], bool(result))
            return result

        self.assertEqual(resolve(), {var:64, cleanup:32})
        self.assertFalse(resolve(old.replace('Lookup','Other')))
        self.assertFalse(resolve(old.replace('items','other')))
        self.assertFalse(resolve(target=68))
        self.assertFalse(resolve(state=guard.replace('?1??','?2??')))
        self.assertFalse(resolve(owner=False))

    def test_guarded_constant_is_private_and_must_precede_the_guard(self):
        import winreplay
        guard = '?$TSS0@?1??Lookup@@YA_NXZ@4HA'
        var = '?value@?1??Lookup@@YA_NXZ@4IB'
        code = bytes.fromhex('3b05 00000000 488d0d 00000000 8905 00000000 c3')
        refs = ((2,4,var,0,False), (9,4,guard,0,False), (15,4,var,0,False))
        mapping = {0:('', '', '', len(code))}
        funcs = {'Lookup':{(code,refs):'game'}}
        sections = [(b'.data',32,64,0,16)]
        known = {'Lookup':0, guard:68}
        def resolve(slot=64, extra=False, verified=True, layout=()):
            image = bytearray(96)
            image[:len(code)] = winreplay.bind(code, refs, 0, None, {**known, var:slot})
            fields = {i:(i,4,'rip',slot) for i in (2,15)}
            if extra:
                fields[25] = (25,4,'rip',slot+1)
            local = {}
            wb.guarded_constants(image, None, sections, mapping, fields, funcs, {'game':{}},
                                 known, layout, {guard:68} if verified else {}, local, wc.check_body)
            self.assertNotIn(var, known)
            return local

        self.assertEqual(resolve(), {(0,'Lookup'):{var:64}})
        self.assertFalse(resolve(slot=60))
        self.assertFalse(resolve(extra=True))
        self.assertFalse(resolve(verified=False))
        self.assertFalse(resolve(layout={'Lookup'}))

    def test_guard_requires_verified_crt_and_consistent_state_transition(self):
        import winreplay
        header = '_Init_thread_header'
        footer = '_Init_thread_footer'
        guard = '?$TSS0@?1??Example'
        epoch = '_Init_thread_epoch'
        code = bytes.fromhex(
            'ba00000000 390500000000 488d0d00000000 e800000000 '
            '833d00000000ff 488d0d00000000 e800000000 c3')
        rs = tuple((off,kind,n,0,False) for off,kind,n in [
            (1,11,epoch),(7,4,guard),(14,4,guard),(19,4,header),
            (25,5,guard),(33,4,guard),(38,4,footer)])
        targets = {epoch:260,guard:320,header:96,footer:128}
        image = bytearray(400)
        image[:len(code)] = winreplay.bind(code,rs,0,256,targets)
        runtime = {96:('crt',header,0,0),128:('crt',footer,0,0)}
        def find():
            return wb.static_guards(image,256,[(b'.data',300,100)],
                                    {0:('','','',len(code))},{'owner':{(code,rs):'file'}},
                                    {0:{'owner'}},{epoch:260},runtime).get(guard)
        self.assertEqual(find(),320)
        image[33] ^= 4
        self.assertIsNone(find())
        image[33] ^= 4
        del runtime[96]
        self.assertIsNone(find())

    def test_call_trace_is_whole_unique_and_independent_of_layout(self):
        code = b'\xe8\0\0\0\0'*3
        rs = tuple((5*i+1,4,n,0,False) for i,n in enumerate('abc'))
        mapping = {a:('','','',15) for a in (0,16,32,48,64)}
        known = dict(a=32,b=48,c=64)
        funcs = {'owner':{(code,rs):'obj'}}
        fields = {5*i:(5*i+1,5*i+5,'call',known[n]) for i,n in enumerate('abc')}

        def find(*layout):
            return wb.call_sequences(fields,mapping,funcs,known,set(layout))
        self.assertEqual(find(),{'owner':0})
        self.assertFalse(find('a'))
        funcs['alias'] = funcs['owner']
        self.assertFalse(find())
        del funcs['alias']
        fields.update({a+16:(x+16,y+16,op,t) for a,(x,y,op,t) in fields.items()})
        self.assertFalse(find())
        fields[0] = (1,5,'jmp',32)
        self.assertEqual(find(),{'owner':16})
        del known['c']
        self.assertFalse(find())

    def test_named_callee_uses_entire_reference_sequence_with_data_offsets(self):
        mapping = {a:('', '', '', 20) for a in (0, 32, 64, 96)}
        code = call(5, 0) + bytes.fromhex('48 8d 05 10 00 00 00') + call(5, 0)
        refs = ((1, 4, 'a', 0, False), (9, 4, 'data', 0, False), (14, 4, 'b', 0, False))
        funcs = {'owner':{(code, refs):'obj'}}
        fields = {0:(1, 5, 'call', 64), 6:(9, 13, 'rip', 144), 13:(14, 18, 'call', 96)}
        known = dict(a=64, b=96, data=128)

        def find(*layout):
            return wb.named_references(fields, mapping, funcs, {0:{'owner'}}, known, set(layout))
        self.assertEqual(find(), {'owner':0})
        self.assertFalse(find('data'))
        self.assertFalse(wb.named_references(fields, mapping, funcs, {}, known, set()))
        known['data'] -= 1
        self.assertFalse(find())
        known['data'] += 1
        fields.update({a+32:(x+32, y+32, op, t) for a,(x,y,op,t) in fields.items()})
        self.assertFalse(find())

    def test_only_another_caller_can_supply_a_reference(self):
        code = b'\xe8\0\0\0\0' * 3 + bytes.fromhex('48 8d 05 10 00 00 00')
        refs = tuple((1+5*i, 4, n, 0, False) for i, n in enumerate('abc'))
        refs += ((18, 4, 'data', 0, False),)
        mapping = {a:('', '', '', 22) for a in (0, 32, 64, 96, 128)}
        names = {0:{'owner'}, 32:{'reader'}}
        known = dict(owner=0, a=64, b=96, c=128)
        funcs = {'owner':{(code, refs):'obj'}, 'reader':{(code, refs):'obj'}}
        fields = {5*i:(5*i+1, 5*i+5, 'call', known[n]) for i, n in enumerate('abc')}
        fields[15] = (18, 22, 'rip', 176)

        def find(*layout):
            local = {}
            wb.other_references(bytes(256), fields, mapping, funcs, {'obj':{}}, names,
                                known, set(layout), local)
            return local

        self.assertEqual(find(), {(32, 'reader'):{'data':160}})
        self.assertFalse(find('b'))
        self.assertFalse(find('owner'))
        fields[5] = (6, 10, 'jmp', 96)
        self.assertFalse(find())
        fields[5] = (6, 10, 'call', 96)
        fields.update({a+32:(x+32, y+32, op, t) for a,(x,y,op,t) in fields.items()})
        known['reader'] = 32
        self.assertEqual(find(), {(0, 'owner'):{'data':160}, (32, 'reader'):{'data':160}})
        fields[47] = (50, 54, 'rip', 184)
        self.assertFalse(find())

    def test_unknown_calls_keep_order_and_identity_without_proving_themselves(self):
        code = b'\xe8\0\0\0\0' * 5
        rs = tuple((5*i+1, 4, n, 0, False) for i, n in enumerate('axbcx'))
        funcs = {'owner': {(code, rs): 'obj'}}
        mapping = {a: ('', '', '', 25) for a in range(0, 224, 32)}
        known = dict(a=32, b=64, c=96)
        fields = {5*i: (5*i+1, 5*i+5, 'call', addr)
                  for i, addr in enumerate([32, 128, 64, 96, 128])}
        def find():
            return wb.call_sequences(fields, mapping, funcs, known, set(), allow_unknown=True)
        self.assertEqual(find(), {'owner': 0})
        self.assertNotIn('x', known)
        fields[20] = (21, 25, 'call', 160)
        self.assertFalse(find())
        fields[20] = (21, 25, 'call', 128)
        fields[5], fields[10] = fields[10], fields[5]
        self.assertFalse(find())
        fields[5], fields[10] = fields[10], fields[5]
        funcs['another'] = funcs['owner']
        self.assertFalse(find())
        del funcs['another']
        del known['b']
        self.assertFalse(find())

    def test_callback_jump_requires_unambiguous_independent_destination(self):
        target = '?OnUnitDestroyed@EmergencyUnits@Collections@GameEffects@@AEAAXXZ'
        code = b'\x90\xe9\0\0\0\0'
        rs = [(2,4,target,0,False)]
        mapping = {
            32:('GameEffects::Requirements::CityHasCounterspy::OnUnitDestroyed()', '', '', 130),
            64:('GameEffects::Collections::EmergencyUnits::OnUnitDestroyed()', '', '', 196)}
        names = {32:{target},64:{target}}
        def find(layout, sequences):
            return wb.callback_handler(code,rs,{target:32},layout,
                                       wb.handler_candidates(mapping,names),sequences)
        self.assertEqual(find({target},{}),(target,64))
        self.assertIsNone(find(set(),{}))
        self.assertIsNone(find({target},{target:32}))
        mapping[32] = mapping[64]
        self.assertIsNone(find({target},{}))
        self.assertEqual(find({target},{target:64}),(target,64))
        code = b'\x90\xe8\0\0\0\0'
        self.assertIsNone(find({target},{target:64}))

    def test_folded_constructor_needs_unique_body_and_two_independent_names(self):
        code = bytes.fromhex('488bc1c3')
        funcs = {n:{(code,()):'obj'} for n in ('first','second','alias')}
        known = {'first':0,'second':0}
        names = {0:set(known)}
        mapping = {0:('','','',4)}
        def find(*layout):
            return wb.folded_stubs(code*2,mapping,funcs,names,known,set(layout))
        self.assertEqual(find(),{'alias':0})
        self.assertFalse(find('second'))
        mapping[4] = ('','','excluded',4)
        self.assertFalse(find())

    def test_callback_owner_checks_contents_of_pooled_literals(self):
        table = wb.winnames.FUNC+'123>'
        code = b'\x90'*12+call(5,0)+call(5,0)
        rs = ((13,4,table,0,False),(19,4,'literal',0,False))
        image = b'\x90'*12+call(36,12)+call(24,18)+b'hello\0'+bytes(16)
        def find(literal):
            return wb.callback_owners(image,None,{0:('','','',24)},
                                      {'owner':{(code,rs):'obj'}},{0:{'owner'}},
                                      {'owner':0},{'obj':{'literal':literal}})
        self.assertEqual(find(b'hello\0'),{table:36})
        self.assertFalse(find(b'hello!\0'))

    def test_table_beats_order_only_with_complete_body_and_correct_target(self):
        proof = 'table at 0x10 + 0x8, 1 matching entries'
        rows = [('0x0','','compiled vtable',proof,'','getter')]
        funcs = {'getter':{(call(5,0), ((1,4,'counter',0,False),)):'obj'}}

        def resolve(slot=0, target=12, guessed=True, name='getter'):
            image = call(target,0)+bytes(18)+struct.pack('<Q',0x1000+slot)
            return wb.reviewed_slots(rows,image,0x1000,None,{0:('','','',6)},
                funcs,{'obj':{}},{'table':[(8,name)]},{'counter':12,'getter':6},
                {'getter'} if guessed else set(),wc.check_body)

        self.assertEqual(resolve(),{'getter':0})
        self.assertFalse(resolve(slot=6))
        self.assertFalse(resolve(target=13))
        self.assertFalse(resolve(guessed=False))
        self.assertFalse(resolve(name='neighbor'))

    def test_cleanup_needs_the_right_object_and_a_verified_destructor(self):
        n = '??__F?static'
        mapping = {0:('register cleanup for '+n,'atexit','',12),16:('cleanup','','',6)}
        wrapper = b'\x48\x8d\x0d'+bytes(4)+b'\xe9'+bytes(4)
        refs = ((3,4,n,0,False),(8,4,'atexit',0,False))
        def resolve(owner='file', callee=28, target=16):
            funcs = {n:{(wrapper,refs):owner,(call(5,0),((1,4,'free',0,False),)):'file'}}
            image = (wrapper[:3]+struct.pack('<i',target-7)+wrapper[7:8]+struct.pack('<i',20)
                     +bytes(4)+call(callee,16)+bytes(16))
            return wb.cleanup_registrations(image,None,mapping,funcs,{'file':{}},
                {16:{n}},{'free':28,'atexit':32},wc.check_body)
        self.assertEqual(resolve(),{0:('file',n,12,2)})
        self.assertFalse(resolve(owner='other'))
        self.assertFalse(resolve(callee=27))
        self.assertFalse(resolve(target=0))
