import struct
import unittest

from match_windows import registered_candidates
from winregistrations import Catalog, Image, Method


class RegistrationTests(unittest.TestCase):
    def setUp(self):
        self.data = bytearray(2048)
        self.image = Image(self.data, 0x180000000, [(b'.text', 16, 992),
                                                   (b'.rdata', 1024, 1024)], {64: 112})

    def pointer(self, offset, target):
        struct.pack_into('<Q', self.data, offset, self.image.base + target)

    def relative(self, offset, target):
        struct.pack_into('<i', self.data, offset, target - offset - 4)

    def test_registration_uses_name_and_factory_slots(self):
        self.pointer(1024, 96)
        for i in range(1, 5):
            self.pointer(1024 + 8*i, 128 + i*16)
        self.data[96] = 0xe9
        self.relative(97, 256)
        self.data[276:287] = bytes.fromhex('488bf84885c0740c488d05')
        self.relative(287, 1408)
        for i, target in enumerate([400, 416, 432, 448]):
            self.pointer(1408+8*i, target)
        self.data[416:424] = bytes.fromhex('488d0500000000c3')
        self.relative(419, 1600)
        name = b'REQUIREMENT_TEST\x00'
        self.data[1600:1600+len(name)] = name
        self.assertEqual(list(self.image.registrations()), [('REQUIREMENT_TEST', 96, 256, 1408, 448)])
        self.pointer(1408 + 24, 1408)
        self.assertEqual(list(self.image.registrations()), [])

    def test_constructor_disambiguates_tables(self):
        functions = {
            'create': (b'\xe8' + bytes(4), [(1, 4, '??0Class', 0, False)]),
            '??0Class': (b'\x48\x8d\x05' + bytes(4) + b'\x48\x8d\x05' + bytes(4),
                         [(3, 4, 'base', 0, False), (10, 4, 'concrete', 0, False)])
        }
        self.data[64] = 0xe8
        self.relative(65, 216)
        self.data[216:230] = functions['??0Class'][0]
        self.relative(219, 1360)
        self.relative(226, 1592)
        self.pointer(1360, 320)
        self.pointer(1592, 384)
        self.assertEqual(self.image.instance_table(64, 'create', 'concrete', functions),
                         (1592, 'constructor'))
        self.data[216] = 0x90
        self.assertEqual(self.image.instance_table(64, 'create', 'concrete', functions),
                         (None, 'unresolved'))

    def test_fallback_requires_unambiguous_store(self):
        for p in (1280, 1440):
            for slot in range(8):
                self.pointer(p+slot*8, 320)
        for start, addr in [(64, 1280), (88, 1440)]:
            self.data[start:start+10] = bytes.fromhex('488d0d00000000488908')
            self.relative(start+3, addr)
            self.assertEqual(self.image.explicit_store(64), 1280 if start == 64 else None)

    def test_real_address_beats_predicted_address(self):
        self.data[100:104] = self.data[180:184] = bytes.fromhex('488bc1c3')
        self.data[224:228] = bytes.fromhex('488bc2c3')
        f = ('f', bytes(self.data[100:104]), [], 'a.obj')
        g = ('g', f[1], [], 'a.obj')
        h = ('h', f[1], [], 'a.obj')
        before = {1: (100, *f, 'near'), 2: (100, *g, 'near')}
        result = dict(img=self.data, found=before, byrva={1: [f], 2: [g], 3: [h], 4: [f, h]})
        catalog = Catalog()
        for i, (name, address) in enumerate([('f', 180), ('g', 224), ('h', 100)]):
            catalog.methods.append(Method('type', 'instance', 'table', 1200, i, name, address, None))
        found = registered_candidates(result, catalog)
        self.assertEqual({k: entry[0] for k, entry in found.items()}, {1: 180, 3: 100})
        self.assertEqual(before[1][0], 100)

    def test_shared_targets_and_conflicting_names(self):
        result = Catalog()
        for name, a in [('f', 80), ('g', 80), ('h', 96), ('h', 112)]:
            result.methods.append(Method('type', 'instance', 'table', 1232, 0, name, a, None))
        self.assertEqual(result.bindings(), {'f': 80, 'g': 80})


if __name__ == '__main__':
    unittest.main()
