"""Checks for partial Windows object comparisons."""
from collections import defaultdict
import struct
import unittest

import winfocus


class FocusTests(unittest.TestCase):
    def test_snapshot_counts_each_address_once_and_keeps_scope_order(self):
        rows = {8:['0x8', 'match'], 16:['0x10', 'different code'], 24:['0x18', 'match']}
        result = winfocus.snapshot('dll', rows, {16, 24})
        self.assertEqual(result['scope'], ['0x8', '0x10', '0x18'])
        self.assertEqual(result['matches'], ['0x10', '0x18', '0x8'])
        with self.assertRaises(ValueError):
            winfocus.snapshot('dll', rows, {32})

    def test_changed_object_deltas_skips_unchanged_matches_and_reports_exact_gain(self):
        image = bytes(64)
        mapping = {0: ('', '', '', 8), 16: ('', '', '', 8), 32: ('', '', '', 32)}
        rows = {0: ['', '', '', '', 8, 'unit.cpp.obj', 'old'],
                16: ['', '', '', '', 8, 'unit.cpp.obj', 'new']}
        body = (b'old', ())
        calls = []

        def check(*args):
            calls.append(args[4])
            return 'match', ''

        result = winfocus.changed_object_deltas(
            image, None, mapping, rows, {}, {}, {0}, 'unit.cpp.obj',
            {'old': [(body[0], body[1], {})]},
            {'old': [(body[0], body[1], {})], 'new': [(b'new', (), {})]}, check)
        self.assertEqual(result['unchanged'], 1)
        self.assertEqual(result['checked'], 1)
        self.assertEqual(set(result['gains']), {16})
        self.assertFalse(result['losses'])
        self.assertFalse(result['uncertain'])
        self.assertEqual(calls, ['new'])

    def test_changed_object_deltas_separates_losses_from_unresolved_targets(self):
        image = bytes(64)
        mapping = {0: ('', '', '', 8), 16: ('', '', '', 8), 32: ('', '', '', 32)}
        rows = {0: ['', '', '', '', 8, 'unit.cpp.obj', 'old'],
                16: ['', '', '', '', 8, 'unit.cpp.obj', 'new']}

        def check(*args):
            return ('different code', 'bytes differ') if args[4] == 'old' else ('unknown target X', '')

        result = winfocus.changed_object_deltas(
            image, None, mapping, rows, {}, {}, {0}, 'unit.cpp.obj',
            {'old': [(b'old', (), {})]},
            {'old': [(b'changed', (), {})], 'new': [(b'new', (), {})]}, check)
        self.assertEqual(set(result['losses']), {0})
        self.assertEqual(set(result['uncertain']), {16})

    def test_focus_keeps_competing_callback_calls_in_other_files(self):
        old, new, other = ('??R<lambda_' + x*32 + '>' for x in 'abc')
        code = b'\xe8\0\0\0\0' * 3
        refs = tuple((i*5+1, 4, n, 0, False) for i, n in enumerate('xyz'))
        mapping = {a:('', '', '', 15) for a in (0, 32, 64, 96)}
        known = dict(x=32, y=64, z=96)
        fields = {5*i:(5*i+1, 5*i+5, 'call', known[n]) for i, n in enumerate('xyz')}
        body = code, refs
        original = {old:{body:'a.obj'}}
        selected = {new:{body:'a.obj'}}

        def sequences():
            candidates = winfocus.sequence_candidates(original, selected, {'a.obj'})
            return winfocus.wb.call_sequences(fields, mapping, candidates, known, set())

        self.assertEqual(sequences(), {new:0})
        original[other] = {body:'b.obj'}
        self.assertFalse(sequences())
        self.assertIn(old, original)
        del original[other]
        original['?shared'] = {body:'a.obj'}
        self.assertFalse(sequences())

    def test_lambda_renaming_requires_unique_unchanged_uses(self):
        a, b, c = ('<lambda_' + x*32 + '>' for x in 'abc')

        def use(key, code=b'code', kind=4):
            return ('?call@'+key, code, [(0, kind, '?invoke@'+key, 0, False)], '.text')

        before = [use(a)]
        self.assertEqual(winfocus.lambda_ids(before, [use(b)]), {a:b})
        self.assertFalse(winfocus.lambda_ids(before, [use(b, b'changed')]))
        self.assertFalse(winfocus.lambda_ids(before, [use(b, kind=5)]))
        self.assertFalse(winfocus.lambda_ids(before, [use(b), use(b)]))
        self.assertFalse(winfocus.lambda_ids(before, [use(b), use(c)]))

    def test_moved_call_keeps_the_same_lambda_definition(self):
        a, b = ('<lambda_' + x*32 + '>' for x in 'ab')

        def use(key, prefix, owner='init', extra='f', addend=0):
            refs = [(len(prefix), 4, key, 0, False), (len(prefix)+4, 4, extra, 0, False)]
            return [(key, b'body', [], '.text'),
                    (owner, prefix+struct.pack('<ii', addend, 0), refs, '.text')]

        before = use(a, b'old')
        self.assertEqual(winfocus.lambda_ids(before, use(b, b'longer')), {a:b})
        self.assertFalse(winfocus.lambda_ids(before, use(b, b'longer', owner='other')))
        self.assertFalse(winfocus.lambda_ids(before, use(b, b'longer', extra='g')))
        self.assertFalse(winfocus.lambda_ids(before, use(b, b'longer', addend=1)))

    def test_lambda_renaming_tracks_external_globals_by_name(self):
        a, b = ('<lambda_' + x*32 + '>' for x in 'ab')

        def use(key, offset, name='global', local=False):
            return [('??R'+key, b'code', [(0, 5, name, offset, local)], '.text')]

        self.assertEqual(winfocus.lambda_ids(use(a, 0), use(b, 8)), {a:b})
        self.assertFalse(winfocus.lambda_ids(use(a, 0), use(b, 8, 'other')))
        self.assertFalse(winfocus.lambda_ids(use(a, 0, local=True), use(b, 8, local=True)))

    def check(self, target, duplicate=False):
        def call(address):
            return b'\x48\x83\xec\x28\xe8'+struct.pack('<i',address-9)+b'\x48\x83\xc4\x28\xc3'
        body = bytes.fromhex('48 8b 41 10 48 03 41 18 48 83 c0 01 c3')
        image = call(target).ljust(16,b'\xcc')+body.ljust(16,b'\xcc')
        image += body if duplicate else b'\xc3'
        mapping = {0:('','','',13),16:('','','',13),32:('','','',len(image)-32)}
        names = defaultdict(set,{0:{'f'},16:{'g'}})
        rows = {a:['','','','',m[-1]] for a,m in mapping.items()}
        funcs = {'f':{(call(9),((5,4,'g',0,False),)):'new'},
                 'g':{(body,()):'new',(b'\x90'*12+b'\xc3',()):'old'}}
        return winfocus.check(image,None,mapping,rows,names,{},set(),{},funcs,{'new':{},'old':{}})

    def test_record_all_matching_copies_of_inline_function(self):
        image = bytes.fromhex('48 8b 41 10 48 03 41 18 48 83 c0 01 c3')
        mapping = {0:('', '', '', len(image))}
        rows = {0:['', '', '', '', len(image)]}
        copies = {('get', (image, ())):{'second'}}
        verified = defaultdict(set)
        result = winfocus.check(image, None, mapping, rows, {0:{'get', 'alias'}}, {}, set(), {},
                                {'get':{(image, ()):'first'}, 'alias':{(image, ()):'first'}},
                                {'first':{}, 'second':{}}, verified, copies, {(0,'get'):'second'})
        self.assertEqual(result[0], ('second', 'get', len(image), 0))
        self.assertEqual(verified[0, 'get'], {'first', 'second'})

    def test_recompiled_inline_body_resolves_its_caller(self):
        self.assertEqual(set(self.check(16)),{0,16})

    def test_global_cleanup_requires_independent_storage_addresses(self):
        init = '??__Eevents@Cache@@YAXXZ'
        destroy = '??__Fevents@Cache@@YAXXZ'
        mapping = {0:('initialize Cache::events','startup cleanup','',6),
                   8:('destroy Cache::events','manual review','',20),
                   32:('','','',20)}
        rows = {a:['','','','',m[-1]] for a,m in mapping.items()}

        def access(a,where,opcode):
            return opcode+struct.pack('<i',where-a-7)+b'\x90'*12+b'\xc3'

        def startup(target):
            return b'\xe8'+struct.pack('<i',target-5)+b'\xc3'

        read = bytes.fromhex('48 8b 05')
        write = bytes.fromhex('48 89 05')
        data = ((3,4,'events',0,False),)
        funcs = {init:{(startup(5),((1,4,destroy,0,False),)):'x'},
                 destroy:{(access(0,7,write),data):'x'},
                 'get':{(access(0,7,read),data):'x'}}

        def run(target,table):
            image = startup(target).ljust(8,b'\xcc')+access(8,64,write)
            image = image.ljust(32,b'\xcc')+access(32,table,read)+bytes(32)
            names = defaultdict(set,{32:{'get'}})
            return set(winfocus.check(image,None,mapping,rows,names,{'get':32},set(),{},
                                      funcs,{'x':{}}))

        self.assertEqual(run(8,64),{0,8,32})
        self.assertNotIn(0,run(16,64))
        # The startup call still reaches the correct destructor. Neither
        # body using the disputed storage address should pass.
        self.assertEqual(run(8,72),{0})

    def test_wrong_call_and_ambiguous_callee(self):
        self.assertEqual(set(self.check(32)),{16})
        self.assertEqual(set(self.check(16,True)),{16})
