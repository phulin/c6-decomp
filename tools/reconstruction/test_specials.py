from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

if __package__:
    from . import specials
else:
    import specials


class SpecialMembers(unittest.TestCase):
    def test_filter_records(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "docs/functions").mkdir(parents=True)
            (root / "docs/functions/a.tsv").write_text(
                "rva\tstatus\n0x1\timplemented\n0x2\tpartial\n0x3\timplemented\n"
                "0x4\timplemented\n0x5\timplemented\n0x5\timplemented\n")
            (root / "data").mkdir()
            (root / "data/ports.tsv").write_text("rva\n0x3\n")
            (root / "src").mkdir()
            (root / "src/manual.cpp").write_text("// Linux XP2 RVA 0x4\n")
            self.assertEqual(specials.implemented(root), {"0x1"})

    def test_variants(self):
        for abi in ("D0", "D1", "D2"):
            self.assertEqual(specials.variant("Ns::A", "~A", "_ZN2Ns1A" + abi + "Ev"), abi)
        self.assertIsNone(specials.variant("Ns::A", "~A", "_ZN2Ns1BD2Ev"))
        self.assertIsNone(specials.variant("Ns::A", "A", "_ZN2Ns1AC2Ei"))
        self.assertEqual(specials.variant("Ns::A", "A", "_ZN2Ns1AC2ERKS0_"), "C2")
        self.assertEqual(specials.probe_mask("C2", "_ZN2Ns1AC2ERKS0_"), 2)
        self.assertEqual(specials.probe_mask("aS", "_ZN2Ns1AaSEOS0_"), 16)

    def test_aliases_and_probe(self):
        entries = [dict(rva="0x1", linkage=s) for s in ("D2", "D1", "D2")]
        entries.extend([dict(rva="0x2", linkage="D0"), dict(rva="0x3", linkage="C2")])
        a, b, c = specials.classify(entries, {"D2"}, {"D1", "D0"})
        self.assertEqual((a["status"], a["linkage"]), ("archive", "D2"))
        self.assertEqual((b["status"], b["archive"]), ("probe", []))
        self.assertEqual(c["status"], "absent")

    def test_deleting(self):
        row = dict(variant="D0", linkage="del",
                   assembly=("call 12 <A::~A()@plt>", "jmp 13 <operator delete(void*)@plt>"))
        originals = ({0x12: "_ZN1AD2Ev", 0x13: "_ZdlPv"}, {})
        refs = (("_ZN1AD2Ev", "_ZdlPv"), ())
        self.assertTrue(specials.compare(row, originals, {"del": {refs}}))
        self.assertFalse(specials.compare(row, originals, {"del": {refs, None}}))
        self.assertFalse(specials.compare(row, originals, {"del": {(("_ZN1AD1Ev", "_ZdlPv"), ())}}))
        originals[0][0x13] = "_ZdaPv"
        self.assertFalse(specials.compare(row, originals, {"del": {(("_ZN1AD2Ev", "_ZdaPv"), ())}}))

    def test_tables_and_unsupported_transfers(self):
        code = ("mov rax,QWORD PTR [rip+0x1] # 42 <vtable for A>", "ret")
        self.assertEqual(specials.references(code, {}, {0x42: "_ZTV1A"}), ((), ("_ZTV1A",)))
        self.assertIsNone(specials.references(code, {}, {}))
        for op in ("jne 123", "call rax", "ret", "jmp 12 <A@plt>"):
            self.assertIsNone(specials.references((op,) + code, {0x12: "A"}, {0x42: "_ZTV1A"}))
