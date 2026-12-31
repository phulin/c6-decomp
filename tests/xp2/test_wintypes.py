"""Link callback type references independently of the target getter."""
import struct
import unittest

import wincoverage
import winnames
import wintypes


def closure(c):
    return '<lambda_' + c*32 + '>'


class ClosureTests(unittest.TestCase):
    def test_verified_table_binding_accepts_unique_independent_install(self):
        table = winnames.FUNC + closure('a') + '@@6B@'
        self.assertEqual(wintypes.verified_table_bindings(
            {table:{128}}, {table:{128}}, {}, set()), {table:128})

    def test_verified_table_binding_rejects_ambiguous_table_address(self):
        table = winnames.FUNC + closure('a') + '@@6B@'
        self.assertFalse(wintypes.verified_table_bindings(
            {table:{128, 256}}, {table:{128}}, {}, set()))

    def test_verified_table_binding_requires_independent_install(self):
        table = winnames.FUNC + closure('a') + '@@6B@'
        self.assertFalse(wintypes.verified_table_bindings(
            {table:{128}}, {}, {}, set()))

    def test_verified_table_binding_does_not_override_existing_name(self):
        table = winnames.FUNC + closure('a') + '@@6B@'
        self.assertFalse(wintypes.verified_table_bindings(
            {table:{128}}, {table:{128}}, {table:256}, set()))

    def test_verified_table_binding_rejects_layout_only_name(self):
        table = winnames.FUNC + closure('a') + '@@6B@'
        self.assertFalse(wintypes.verified_table_bindings(
            {table:{128}}, {table:{128}}, {}, {table}))

    def test_verified_table_binding_rejects_two_tables_at_one_address(self):
        first, second = (winnames.FUNC + closure(tag) + '@@6B@' for tag in 'ab')
        proposed = {first:{128}, second:{128}}
        installs = {first:{128}, second:{128}}
        self.assertFalse(wintypes.verified_table_bindings(proposed, installs, {}, set()))

    def test_verified_table_binding_rejects_address_owned_by_another_table(self):
        table = winnames.FUNC + closure('a') + '@@6B@'
        known = {winnames.FUNC + closure('b') + '@@6B@':128}
        self.assertFalse(wintypes.verified_table_bindings(
            {table:{128}}, {table:{128}}, known, set()))

    def test_alignment_only_bridges_equal_length_gaps_with_matching_capture(self):
        first, last = ('copy', 'move', 'a'), ('copy', 'move', 'z')
        before = [first, ('x', 'y', 'b'), last]
        after = [first, ('x', 'y', 'c'), last]
        self.assertEqual(list(wintypes.aligned(before, after)), [(0, 0), (1, 1), (2, 2)])
        after[1] = ('x', 'v', 'c')
        self.assertEqual(list(wintypes.aligned(before, after)), [(0, 0), (2, 2)])
        after.insert(1, ('x', 'y', 'd'))
        self.assertEqual(list(wintypes.aligned(before, after)), [(0, 0), (2, 3)])
        self.assertEqual(list(wintypes.aligned(before[1:], after[1:])), [(1, 2)])

    def test_descriptor_run_needs_two_boundaries_and_no_gaps(self):
        slots = {p: (p,) for p in (0, 48, 96, 144)}
        types = {'a': 320, 'b': 256, 'c': 192, 'd': 128}
        anchors = {0: (slots[0], 'a', 320), 144: (slots[144], 'd', 128)}
        self.assertEqual(wintypes.bracketed(slots, types, anchors), {
            48: (slots[48], 'b', 256), 96: (slots[96], 'c', 192),
        })
        self.assertFalse(wintypes.bracketed(slots, types, {0: anchors[0]}))
        self.assertFalse(wintypes.bracketed(slots, types, {**anchors, 144: ((), 'c', 192)}))
        self.assertFalse(wintypes.bracketed(slots, types, {**anchors, 512: ((), 'b', 256)}))
        self.assertFalse(wintypes.bracketed(slots, dict(types, c=193), anchors))
        del slots[96]
        self.assertFalse(wintypes.bracketed(slots, types, anchors))

    def test_competing_runs_cannot_use_the_same_descriptor(self):
        slots = {p: () for p in (0, 48, 96, 240, 288, 336)}
        anchors = {p: ((), 'left', 320) for p in (0, 240)}
        anchors.update({p: ((), 'right', 192) for p in (96, 336)})
        self.assertFalse(wintypes.bracketed(slots, {'shared': 256}, anchors))

    def test_getter_names_sorted_within_each_group_only(self):
        slots = {p: (0, 0, 0, a) for p, a in enumerate((16, 32, 80, 96))}
        types = {'z': 64, 'd': 128, 'c': 192, 'a': 256}
        expected = {p:(slots[p], tag, types[tag]) for p, tag in enumerate('dzac')}
        self.assertEqual(wintypes.ordered_getters(slots, types, {}, set()), expected)
        self.assertFalse(wintypes.ordered_getters(slots, dict(types, extra=320), {}, set()))
        self.assertFalse(wintypes.ordered_getters(slots, dict(types, extra=64), {}, set()))

    def test_type_interval_must_have_exactly_one_partition(self):
        slots = {p: (0, 0, 0, a) for p, a in enumerate((16, 64, 80, 96, 112, 160))}
        types = {'left': 64, 'b': 128, 'a': 192, 'right': 256}
        fixed = {0:(slots[0], 'left', 64), 5:(slots[5], 'right', 256)}
        def resolve(*installed):
            return wintypes.ordered_getters(slots, types, fixed, set(installed))
        self.assertFalse(resolve(2))
        self.assertFalse(resolve(1, 3))
        self.assertEqual(resolve(2, 3), {2:(slots[2], 'a', 192), 3:(slots[3], 'b', 128)})
        slots[6] = slots[3]
        self.assertEqual(resolve(2, 3), {2:(slots[2], 'a', 192)})

    def test_shifted_old_name_requires_agreement_on_both_sides(self):
        types = {tag: 64*i for i, tag in enumerate('abcdef')}
        slots = {p:(0, 0, 0, 16*p) for p in range(6)}
        fixed = {p:(slots[p], tag, types[tag]) for p, tag in enumerate('abdcef')}
        self.assertEqual(wintypes.ordered_getters(slots, types, fixed, set()), {
            2:(slots[2], 'c', 128), 3:(slots[3], 'd', 192)})
        del fixed[0]
        self.assertFalse(wintypes.ordered_getters(slots, types, fixed, set()))
        fixed[6] = ((0, 0, 0, 256), 'b', 64)
        slots[6] = slots[0]
        self.assertFalse(wintypes.ordered_getters(slots, types, fixed, set()))

    def setUp(self):
        self.image = bytearray(512)
        self.slots = (16, 32, 48, 64, 80, 96)
        self.mapping = {a:('', '', '', 8 if a in (32, 64) else 1) for a in self.slots}
        for a in self.slots:
            self.image[a] = 0xc3
        for a, target in ((32, 128), (64, 256)):
            self.image[a:a+8] = b'\x48\x8d\x05' + struct.pack('<i', target-a-7) + b'\xc3'
        struct.pack_into('<6Q', self.image, 128, *self.slots)
        self.predictions = {128:(self.slots, closure('a'), 256)}
        for base, name in ((256, 'a'), (336, 'b')):
            text = b'.?AV' + closure(name).encode() + b'@@\0'
            self.image[base+16:base+16+len(text)] = text
        self.tables = {}
        self.known = {}
        self.funcs = {}
        self.add_type(closure('c'))

    def add_type(self, tag):
        table = winnames.FUNC + tag + '@@6B@'
        self.known[table] = 128
        self.tables[table] = []
        for j, method in enumerate(winnames.METHODS):
            name = '?' + method + '@?$_Func_impl@V' + tag
            self.tables[table].append((8*j, name))
            code, refs = b'\xc3', ()
            if j in (1, 3):
                symbol = table if j == 1 else '??_R0?AV' + tag + '@@@8'
                code = bytes.fromhex('48 8d 05 00 00 00 00 c3')
                refs = ((3, 4, symbol, 0, False),)
            self.funcs[name] = {(code, refs):'x'}

    def resolve(self):
        return wintypes.resolve(bytes(self.image), None, self.mapping, self.funcs, {'x':{}},
                                self.tables, self.known, set(), {}, self.predictions,
                                wincoverage.check_body)

    def test_wrong_descriptor_even_if_well_formed(self):
        self.assertEqual(set(self.resolve()), {64})
        # The instruction now points to a different, valid closure.
        struct.pack_into('<i', self.image, 67, 336-71)
        self.assertFalse(self.resolve())

    def test_reject_wrong_name_or_other_slot(self):
        self.image[272+13] ^= 1
        self.assertFalse(self.resolve())
        self.image[272+13] ^= 1
        for a in self.slots:
            self.image[a] ^= 1
            self.assertFalse(self.resolve())
            self.image[a] ^= 1
        self.assertEqual(set(self.resolve()), {64})

    def test_no_binding_for_ambiguous_or_unidentified_owner(self):
        self.add_type(closure('d'))
        self.assertFalse(self.resolve())
        self.known.clear()
        self.assertFalse(self.resolve())

    def test_reject_conflicting_address_or_shared_getter(self):
        symbol = '??_R0?AV' + closure('c') + '@@@8'
        self.known[symbol] = 336
        self.assertFalse(self.resolve())
        del self.known[symbol]
        self.predictions[176] = (self.slots, closure('b'), 336)
        self.assertFalse(self.resolve())

    def test_opcode_patterns_do_not_depend_on_getter_displacement(self):
        def patterns():
            return wintypes.patterns(bytes(self.image), self.mapping, {}, {128:self.slots})
        before = patterns()
        self.image[67] ^= 1
        self.assertEqual(patterns(), before)
        self.image[48] ^= 1
        self.assertNotEqual(patterns(), before)
