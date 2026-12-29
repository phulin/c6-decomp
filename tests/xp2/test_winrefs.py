from pathlib import Path
import struct
from tempfile import TemporaryDirectory
import unittest

from winrefs import check_body, imports


class ReferenceTests(unittest.TestCase):
    def setUp(self):
        self.image = bytearray(128)
        self.image[32:38] = b'\xe8\x00\x00\x00\x00\xc3'
        self.code = bytes(self.image[32:38])

    def check(self, targets, literals=None, kind=4, addend=0):
        code = bytearray(self.code)
        struct.pack_into('<i', code, 1, addend)
        return check_body(self.image, 32, code, [(1, kind, 'symbol', 0, False)],
                          literals or {}, {'symbol': targets})

    def test_literal_includes_terminator(self):
        struct.pack_into('<i', self.image, 33, 80 - 37)
        self.image[80:84] = b'abc\0'
        self.assertEqual(self.check(set(), {'symbol': b'abc\0'}), [])
        self.image[83] = 33
        self.assertEqual(self.check(set(), {'symbol': b'abc\0'}), [('literal', 'symbol')])

    def test_backward_reference_with_signed_addend(self):
        # Displacement of -34 from the next instruction at 38 addresses 8 - 4.
        struct.pack_into('<i', self.image, 33, -34)
        self.assertEqual(self.check({8}, kind=5, addend=-4), [])
        self.assertEqual(self.check({9}, kind=5, addend=-4), [('target', 'symbol')])

    def test_ambiguous_or_unknown_target(self):
        for targets in [set(), {37, 39}]:
            self.assertEqual(self.check(targets), [('unresolved', 'symbol')])

    def test_unsupported_relocation(self):
        self.assertEqual(self.check({37}, kind=3), [('unsupported', 'symbol')])

    def test_invalid_ranges(self):
        self.assertEqual(check_body(self.image, -1, self.code, [], {}, {}), [('code', '')])
        self.assertEqual(check_body(self.image, 127, self.code, [], {}, {}), [('code', '')])
        bad = [(3, 4, 'bad', 0, False)]
        self.assertEqual(check_body(self.image, 32, self.code, bad, {}, {}), [('unsupported', 'bad')])

    def test_named_import_and_ordinal(self):
        header = bytearray(512)
        struct.pack_into('<I', header, 0x3c, 0x80)
        struct.pack_into('<I', header, 0x80 + 24 + 112 + 8, 16)
        struct.pack_into('<5I', self.image, 16, 64, 0, 0, 108, 96)
        struct.pack_into('<3Q', self.image, 64, (1 << 63) + 1, 112, 0)
        self.image[114:119] = b'func\0'
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / 'header'
            path.write_bytes(header)
            self.assertEqual(imports(path, self.image), {'__imp_func': {104}})

    def test_unrelocated_bytes(self):
        self.assertEqual(check_body(self.image, 32, self.code, [], {}, {}), [])
        self.assertEqual(self.check({37}), [])
        self.image[32] = 0xe9
        self.assertEqual(self.check({37}), [('code', '')])


if __name__ == '__main__':
    unittest.main()
