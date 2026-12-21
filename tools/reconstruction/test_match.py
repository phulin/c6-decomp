"""Focused checks for XP2 relocation semantics and disassembly diagnostics."""
import struct
from types import SimpleNamespace
import unittest

from match import identify, summarize
from match_diff import difference
from match_elf import (GOTPCREL, PC32, PLT32, Elf, Object, Relocation, Symbol, compare)


class MatcherTest(unittest.TestCase):
    def setUp(self):
        self.rva = 0x2000
        self.sym = Symbol("method", 18, 1, self.rva, 6)
        self.candidate = Symbol("method", 18, 2, 0x10, 6)
        self.external = Symbol("target", 16, 0, 0, 0)
        self.image = SimpleNamespace(plt={"target": 0x1000}, got={"target": 0x4000},
                                     functions={"method": [self.sym]}, code=lambda s: self.original)
        self.obj = SimpleNamespace(functions={"method": [self.candidate]}, code=lambda s: self.code,
                                   relocations={2: []})
        self.original = self.code = b"\xb8\x01\x00\x00\x00\xc3"

    def resolve(self, kind, dest, opcode=b"\xe8", addend=-4):
        self.original = opcode + struct.pack("<i", dest - self.rva - len(opcode) - 4) + b"\xc3"
        self.code = opcode + bytes(4) + b"\xc3"
        self.obj.relocations[2] = [Relocation(0x10 + len(opcode), kind, self.external, addend)]
        return self.check()

    def check(self):
        return compare(self.image, self.sym, self.obj, self.candidate)

    def test_strict_bytes_and_size(self):
        self.assertEqual(self.check().status, "exact")
        self.code += b"\x90"
        self.assertEqual(self.check().status, "different")
        self.code = self.original.replace(b"\x01", b"\x02")
        self.assertEqual(self.check().status, "different")
        self.assertIn("+mov eax,0x2", difference(self.check(), self.rva, {}))

    def test_resolve_only_the_named_call(self):
        self.assertEqual(self.resolve(PLT32, 0x1000).status, "relocated")
        self.assertEqual(self.resolve(PLT32, 0x1100).status, "different")
        self.assertEqual(self.resolve(PLT32, 0x1000, addend=-3).status, "different")
        self.assertEqual(self.resolve(GOTPCREL, 0x4000, b"\x48\x8b\x05").status, "relocated")
        self.assertEqual(self.resolve(GOTPCREL, 0x1000, b"\x48\x8b\x05").status, "different")

    def test_unresolved_not_a_match_even_with_zero_displacement(self):
        self.image.plt.clear()
        result = self.resolve(PLT32, self.rva + 5)
        self.assertEqual(result.status, "unresolved")
        self.assertIn("target", difference(result, self.rva, {}))
        self.assertEqual(self.resolve(99, 0x1000).status, "unresolved")
        self.code = b"\xe9" + self.code[1:]
        self.assertEqual(self.check().status, "different")

    def test_pool_reference_requires_literal_bytes(self):
        self.obj.literal = lambda s: b"x\0"
        self.image.literal_matches = lambda a, data: a == 0x5000 and data == b"x\0"
        self.assertEqual(self.resolve(PC32, 0x5000, b"\x48\x8d\x05").status, "relocated")
        self.obj.literal = lambda s: b"y\0"
        self.assertNotIn(self.check().status, ("exact", "relocated"))

    def test_address_and_linkage_both_required(self):
        self.assertEqual(identify(self.image, self.obj, self.rva, ""), (self.sym, self.candidate))
        with self.assertRaises(ValueError):
            identify(self.image, self.obj, self.rva + 1, "method")
        with self.assertRaises(ValueError):
            identify(self.image, self.obj, self.rva, "other")
        self.obj.functions["method"].append(self.candidate)
        with self.assertRaises(ValueError):
            identify(self.image, self.obj, self.rva, "method")

    def test_local_bss_section_needs_a_unique_matching_object(self):
        section = Symbol("", 3, 1, 0, 0)
        obj = Object.__new__(Object)
        obj.sections = [None, SimpleNamespace(name=".bss.state", kind=8, size=8)]
        obj.bss = {"state": [Symbol("state", 1, 1, 0, 8)]}
        self.image.sections = [None, SimpleNamespace(name=".bss")]
        target = Symbol("state", 1, 1, 0x4000, 8)
        self.image.bss = {"state": [target]}
        self.assertEqual(obj.bss_target(self.image, section), target.value)
        for candidates in ([], [target, target], [target._replace(size=4)]):
            self.image.bss["state"] = candidates
            self.assertIsNone(obj.bss_target(self.image, section))

    def test_wrong_file_type(self):
        with self.assertRaises(ValueError):
            Elf(b"not an object", 1)

    def test_summary_includes_failures_in_denominator(self):
        counts = summarize([dict(status=s) for s in ("different", "unresolved", "exact", "relocated")])
        self.assertEqual((counts["matches"], counts["total"]), (2, 4))
