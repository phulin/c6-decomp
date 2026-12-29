from pathlib import Path
import sqlite3
import struct
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import winsymbols as ws


class SymbolTests(unittest.TestCase):
    def test_relative_addends(self):
        for kind in range(4, 10):
            image = bytearray(128)
            struct.pack_into('<i', image, 33, 8 - 4 - (33 + kind))
            code = b'\xe8' + struct.pack('<i', -4)
            operand = ws.decode(image, 32, code, (1, kind, 'name', 0, False), None)
            self.assertEqual((operand.address, operand.addend), (8, -4))

    def test_jump_table_and_thread_local(self):
        image = bytearray(128)
        struct.pack_into('<I', image, 32, 39)
        code = struct.pack('<i', 2) + bytes(6)
        label = ws.decode(image, 32, code, (0, 3, '$LN5', 5, True), None)
        self.assertEqual((label.local, label.address), (37, 37))
        struct.pack_into('<I', image, 32, 6)
        op = ws.decode(image, 32, code, (0, 11, '_Init_thread_epoch', 0, False), 64)
        self.assertEqual(op.address, 68)
        self.assertLess(ws.decode(image, 32, code, (0, 11, 'unknown', 0, False), 64).address, 0)
        with self.assertRaises(ValueError):
            ws.decode(image, 32, code, (7, 3, 'x', 0, False), None)

    def test_literals(self):
        name = '??_R0?AVFoo@@@8'
        data = ws.literal(name, {})
        self.assertEqual(data, b'.?AVFoo@@\0')
        image = bytes(16) + data
        self.assertEqual(ws.literal_status(image, 0, name, data), 'literal')
        self.assertEqual(ws.literal_status(image[:-1], 0, name, data), 'different literal')
        path = b'C:\\build\\src\\a.cpp\0'
        self.assertEqual(ws.literal_status(path, 0, 'file', b'../../Src/a.cpp\0'), 'source path differs')
        self.assertEqual(ws.literal_status(path, 0, 'file', b'../Src/b.cpp\0'), 'different literal')
        self.assertEqual(ws.literal('__xmm@' + bytes(range(16)).hex(), {}), bytes(reversed(range(16))))

    def test_only_distinct_callers_count(self):
        self.assertIsNone(ws.independent_agreement({1: {12}}))
        self.assertIsNone(ws.independent_agreement({1: {12, 13}, 2: {14}}))
        self.assertIsNone(ws.independent_agreement({1: {12, 13}, 2: {13}}))
        self.assertEqual(ws.independent_agreement({1: {12, 13}}), 1)

    def test_distinct_table_slots(self):
        ptrs = {32: [104, 208], 48: [112]}
        read = {104: 32, 208: 32, 112: 48}.get
        positions = {'f': (32,), 'g': (48,), 'copy': (32,)}
        slots = [(8, 'f'), (16, 'g')]
        self.assertEqual(ws.unique_slots(slots, positions, ptrs, read), 96)
        self.assertIsNone(ws.unique_slots(slots[:1], positions, ptrs, read))
        self.assertIsNone(ws.unique_slots([(0, 'f'), (104, 'copy')], positions, ptrs, read))

    def test_correct_swapped_functions(self):
        image = bytearray([0xcc] * 512)
        code = b'\x48\x83\xec\x28\xe8' + bytes(4) + b'\x48\x83\xc4\x28\xc3'
        relocs = [(5, 4, 'helper', 0, False)]
        second = bytes(range(18))
        for a, dest in [(32, 144), (48, 160)]:
            image[a:a+len(code)] = code
            struct.pack_into('<i', image, a+5, dest-(a+9))
        image[80:80+len(second)] = second
        struct.pack_into('<QQ', image, 320, 0x1000 + 48, 0x1000 + 80)
        found = {5: (32, 'save', code, relocs, 'save.obj', 'near')}
        definitions = {'save': {(code, tuple(relocs)): 'save.obj'},
                       'other': {(second, ()): 'save.obj'}}
        with patch.object(ws.cmp, 'loadmap', return_value=({}, {}, {})), \
                patch.object(ws, 'pe_symbols', return_value=({'helper': (160, 'import jump')},
                                                             0x1000, None, 16, 256)):
            resolver = ws.Resolver(dict(found=found, strong={}), bytes(image), None,
                                   {'table': [(0, 'save'), (8, 'other')]}, {}, definitions)
            self.assertEqual(resolver.resolve(), {5: 'anchored'})
        self.assertEqual(resolver.found[5][0], 48)
        self.assertEqual(resolver.refs[5][0].address, 160)
        self.assertEqual(found[5][0], 32)

    def test_annotation_uses_operand_inside_instruction(self):
        lines = ['  18000a1a9: call 0x180393620 <unrelated export+0x123>',
                 '  18000a1ae: mov edx, eax']
        result = list(ws.annotated(lines, {0x18000a1aa: 'GetMemBlockType'}, 0x18000a1b0))
        self.assertEqual(result, ['0x18000a1a9  call 0x180393620  # GetMemBlockType',
                                  '0x18000a1ae  mov edx, eax'])

    def test_string_identifies_one_of_two_getters(self):
        image = bytearray([0xcc] * 512)
        code = bytes.fromhex('488d0500000000c3')
        for a, target, text in [(32, 320, b'first\0'), (80, 400, b'second\0')]:
            image[a:a+8] = code
            struct.pack_into('<i', image, a+3, target-a-7)
            image[target:target+len(text)] = text
        rel = ((3, 4, '??_Cname', 0, False),)
        with patch.object(ws.cmp, 'loadmap', return_value=({}, {}, {})), \
                patch.object(ws, 'pe_symbols', return_value=({}, 4096, None, 16, 256)):
            resolver = ws.Resolver(dict(found={1: (32, 'f', code, rel, 'a.obj', 'near')}, strong={}),
                                   bytes(image), None, {}, {'a.obj': {'??_Cname': b'second\0'}},
                                   {'f': {(code, rel): 'a.obj'}})
            self.assertEqual(resolver.resolve(), {1: 'anchored'})
        self.assertEqual(resolver.known['f'], (80, 'literal accessor'))

    def test_map_keeps_conflicting_targets(self):
        data = SimpleNamespace(base=4096, known={'?func': (96, 'layout')},
                               observed={'?func': {80: {32}}}, identified={1: 'unique code'},
                               found={1: (32, 'caller', bytes(8), [], 'a.obj', 'near')},
                               refs={1: [ws.Operand(2, 4, '?func', 80, -4)]},
                               statuses={1: 'discrepancy'}, issues={(1, 2): ('different target', 'layout')})
        with TemporaryDirectory() as folder, patch.object(ws, 'demangle', return_value={'?func': 'A::f()'}):
            dbfile = Path(folder) / 'out.db'
            ws.save(data, Path(__file__), dbfile)
            db = sqlite3.connect(dbfile)
            db.row_factory = sqlite3.Row
            try:
                hits = list(ws.lookup(db, 'A::f'))
                self.assertEqual([(x['rva'], x['evidence']) for x in hits], [(80, 'observed'), (96, 'layout')])
                row, = ws.lookup(db, '0x1050', 'to', issues=True)
                self.assertEqual((row['operand_rva'], row['addend'], row['expected']), (34, -4, 96))
                self.assertEqual(list(ws.lookup(db, 'caller', 'from')), [row])
                self.assertEqual(list(ws.lookup(db, '?func', 'to')), [row])
                self.assertEqual(list(db.execute('PRAGMA foreign_key_check')), [])
            finally:
                db.close()


if __name__ == '__main__':
    unittest.main()
