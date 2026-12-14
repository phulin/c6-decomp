"""Negative tests for the assembly and caller gates. No native library required."""
import unittest

from allocator_assembly import CALLERS, MALLOC, META, REFERENCE, allocation_width
from inventory import ROOT
from special_members import Native, compare_callers, compile_probe, require_return


class LifetimeGate(unittest.TestCase):
    def test_variants(self):
        native = Native.__new__(Native)
        native.raw = {"x": [("_ZN1AD1Ev", 1), ("_ZN1AD2Ev", 1)]}
        native.body = lambda address: ("ret",)
        self.assertEqual(native.variant("x"), ("D1", "D2"))
        for extra in ("_ZN1AD0Ev", "_ZN1AC2Ev", "_ZThn8_N1AD1Ev", "_ZN1A1fEv"):
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                native.raw["x"] = [("_ZN1AD2Ev", 1), (extra, 1)]
                native.variant("x")

    def test_ordinary_pair(self):
        native = Native.__new__(Native)
        native.body = lambda address: ("ret",)
        aliases = ["_ZN1A1BC1Ev", "_ZN1A1BC2Ev"]
        native.raw = {"x": [(sym, 1) for sym in aliases]}
        self.assertEqual(native.ordinary_pair("x", "A::B", "B"), aliases)
        for wrong in ("_ZN1A1BC1Ei", "_ZN1A1CC1Ev", "_ZN1A1BC2Ev"):
            with self.subTest(wrong=wrong), self.assertRaises(ValueError):
                native.raw["x"][0] = (wrong, 1)
                native.ordinary_pair("x", "A::B", "B")

    def test_unknown_code(self):
        ret = ((b"\xc3", "ret"),)
        require_return(ret, "empty")
        for extra in ((), ((b"\x89\x07", "mov DWORD PTR [rdi],eax"),),
                      ((b"\xeb\x00", "jmp 2"),), ((b"\xc3", "ret R_X86_64_PLT32 symbol"),)):
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                require_return(extra + ret if extra else (), "changed")

    def test_omitting_empty_lifetimes_changes_callers(self):
        reference = compile_probe(REFERENCE + CALLERS, ROOT / "include")
        # Keep the converting constructor so both probes compile. Implicit
        # copy and destruction make this empty class trivial for calls.
        trivial = REFERENCE.replace("Allocator(const Allocator&) noexcept {}", "")
        trivial = trivial.replace("~Allocator() {}", "")
        candidate = compile_probe(trivial + CALLERS, ROOT / "include")
        compare_callers(reference, candidate, ("init", "copy_init", "destruct"))
        for caller in ("pass", "give"):
            with self.subTest(caller=caller), self.assertRaises(ValueError):
                compare_callers(reference, candidate, (caller,))

    def test_relocations(self):
        code = 'extern "C" void original(); extern "C" void test() { original(); }'
        original = compile_probe(code, ROOT / "include")
        changed = compile_probe(code.replace("original", "other"), ROOT / "include")
        with self.assertRaises(ValueError):
            compare_callers(original, changed, ("test",))
        with self.assertRaises(ValueError):
            compare_callers(original, {}, ("test",))

    def test_allocate(self):
        body = ("shl rsi,0x3", "lea rdi,[rsi+rsi*4]", "lea rsi,[rip+0x4] # 2e16ebe <file>", *META, MALLOC)
        self.assertEqual(allocation_width(body), 40)
        for index, bad in [(0, "shl rdi,0x3"), (1, "mov rdi,rsi"), (2, "lea rsi,[rip+0x4] # 2e16ebf <file>"),
                           (4, "mov ecx,0x32"), (6, "jmp 0")]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                allocation_width(body[:index] + (bad,) + body[index + 1:])


if __name__ == "__main__":
    unittest.main()
