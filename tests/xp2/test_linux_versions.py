"""Resolve renamed save versions independently of the instruction being checked."""
from types import SimpleNamespace
import unittest

import linmatch  # Configure the reconstruction module path like the Linux build.
import match_elf as elf


class VersionTests(unittest.TestCase):
    def setUp(self):
        name = '_ZN13SerializationL26CurrentVersion_Trade_GraphE'
        self.peer = '_ZN13SerializationL14CurrentVersionE'
        self.original = elf.Symbol(self.peer, 1, 0, 256, 4)
        local = elf.Symbol(name, 1, 0, 0, 4)
        section = SimpleNamespace(name='.rodata.' + name, kind=1, offset=0, size=4)
        self.obj = SimpleNamespace(constants={name: [local]}, sections=[section],
                                   data=bytes(4), relocations={}, locals={0: [local]})
        self.image = SimpleNamespace(constants={self.peer: [self.original]},
                                     sections=[SimpleNamespace(name='.rodata')],
                                     local_files={self.original: 'Trade_Graph.cpp'},
                                     unit_file=lambda address: 'Trade_Graph.cpp',
                                     literal_matches=lambda address, data: data == bytes(4))
        self.rel = elf.Relocation(0, elf.PC32, elf.Symbol(section.name, 3, 0, 0, 0), -4)

    def resolve(self):
        return elf.local_target(self.image, self.obj, self.rel, {}, 0, 128)

    def test_file_and_contents_must_match_even_with_only_one_candidate(self):
        address, proof = self.resolve()
        self.assertEqual(address, 256)
        self.assertEqual(proof['peer'], self.peer)
        self.assertEqual(proof['unit'], 'Trade_Graph.cpp')
        self.obj.data = bytes([1, 0, 0, 0])
        self.assertIsNone(self.resolve())
        self.obj.data = bytes(4)
        self.image.unit_file = lambda address: 'Trade_Manager.cpp'
        self.assertIsNone(self.resolve())

    def test_reject_ambiguous_owner_and_other_namespace(self):
        other = self.original._replace(value=512)
        self.image.constants[self.peer].append(other)
        self.image.local_files[other] = 'Trade_Manager.cpp'
        self.assertEqual(self.resolve()[0], 256)
        self.image.local_files[other] = 'Trade_Graph.cpp'
        self.assertIsNone(self.resolve())
        self.image.constants = {'_ZN8GameCoreL14CurrentVersionE': [self.original]}
        self.assertIsNone(self.resolve())
