"""Negative tests for the assembly and caller gates. No native library required."""
import unittest

from allocator_assembly import CALLERS, MALLOC, META, REFERENCE, allocation_width
from effect_lifetimes import check_lifetime_tag
from handler_assembly import check_bases, check_slots
from inventory import ROOT
from special_members import Native, compare_callers, compile_probe, relocated_body, require_return


class LifetimeGate(unittest.TestCase):
    def test_defaulted_attachment_destructor_tags(self):
        owner = "AttachModifierEffect"
        addresses = ("0x2433af0", "0x2433b20")
        source = ("    // Linux XP2 RVA 0x2433af0 0x2433b20\n"
                  "    ~AttachModifierEffect() override = default;")
        for address in addresses:
            check_lifetime_tag(owner, address, source)
            for wrong in (source.replace(address, ""), source.replace(address, address + "0"),
                          source.replace("~AttachModifierEffect()", "AttachModifierEffect()")):
                with self.subTest(address=address, source=wrong), self.assertRaises(ValueError):
                    check_lifetime_tag(owner, address, wrong)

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

    def test_direct_relocation(self):
        data = b"\xe8" + bytes(4)
        instruction = "call 5 <body+0x5> 1: R_X86_64_PLT32 cleanup-0x4"
        self.assertEqual(relocated_body([(data, instruction)], {"cleanup": 2}), bytes.fromhex("e8fdffffff"))
        for old, new in [("cleanup", "wrong"), ("1:", "2:"), ("-0x4", "-0x8"), ("PLT32", "PC32")]:
            with self.subTest(new=new), self.assertRaises(ValueError):
                relocated_body([(data, instruction.replace(old, new))], {"cleanup": 2})

    def test_virtual_slots(self):
        rows = [dict(table="t", owner="A", rtti="A", subobject="0", slot=s, target=t)
                for s, t in [("0x0", "complete"), ("0x8", "deleting")]]
        check_slots(rows, "complete", "deleting")
        for change in [dict(table="other"), dict(target="complete"), dict(subobject="8"), dict(slot="0x10")]:
            with self.subTest(change=change), self.assertRaises(ValueError):
                check_slots([rows[0], rows[1] | change], "complete", "deleting")

    def test_adjustment(self):
        base = dict(name="Base", decl="public Base", offset=0)
        types = {"A": {"bases": [base]}, "Base": {"bases": []}}
        check_bases(types, "A", "Base")
        for bases in [[base, base], [base | dict(offset=8)], [base | dict(decl="public virtual Base")]]:
            with self.subTest(bases=bases), self.assertRaises(ValueError):
                check_bases(types | {"A": {"bases": bases}}, "A", "Base")

    def test_allocate(self):
        body = ("shl rsi,0x3", "lea rdi,[rsi+rsi*4]", "lea rsi,[rip+0x4] # 2e16ebe <file>", *META, MALLOC)
        self.assertEqual(allocation_width(body), 40)
        for index, bad in [(0, "shl rdi,0x3"), (1, "mov rdi,rsi"), (2, "lea rsi,[rip+0x4] # 2e16ebf <file>"),
                           (4, "mov ecx,0x32"), (6, "jmp 0")]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                allocation_width(body[:index] + (bad,) + body[index + 1:])


if __name__ == "__main__":
    unittest.main()
