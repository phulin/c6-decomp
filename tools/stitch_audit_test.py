"""Synthetic end-to-end checks for stitch_audit."""
import tempfile
import unittest
from pathlib import Path

from stitch_audit import audit


def tsv(path, fields, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\t".join(fields) + "\n" + "\n".join("\t".join(row) for row in rows) + "\n")


class StitchAudit(unittest.TestCase):
    def setup_tree(self, root):
        (root / "src").mkdir(parents=True)
        (root / "include/c6").mkdir(parents=True)
        (root / "tests").mkdir(parents=True)
        tsv(root / "target/classes/layout/docs/functions/a.tsv",
            ["rva", "source_template", "test_template"], [
                ["0x10", "src/a.cpp.in:1", "tests/a.cpp.in:1"],
                ["0x20", "src/a.cpp.in:2", "tests/a.cpp.in:2"],
                ["0x30", "src/a.cpp.in:3", "tests/a.cpp.in:3"]])
        tsv(root / "docs/functions/a.tsv", ["rva", "status"], [
            ["0x40", "partial"], ["0x50", "implemented"]])

    def test_pending_multi_address_and_promoted_documented_homes(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.setup_tree(root)
            (root / "src/a.cpp").write_text("// XP2 pending 0x10\n// XP2 pending 0x20\n// XP2 pending 0x30\n// Linux XP2 RVA 0x40 and 0x50\n")
            (root / "include/c6/a.hpp").write_text("  // XP2 declaration 0x10 field\n// XP2 declaration 0x20\n// XP2 declaration 0x30\n")
            (root / "tests/a.cpp").write_text(" // XP2 test 0x10 test case\n// XP2 test 0x20\n// XP2 test 0x30\n")
            result = audit(root, root / "target/classes", root / "target/classes/homes.tsv")
            self.assertEqual(result["problems"], [])
            self.assertEqual(result["expected"], 5)
            self.assertEqual(result["pending"], 3)
            report = (root / "target/classes/homes.tsv").read_text()
            self.assertIn("0x40\tsrc/a.cpp:4\t\t\tpartial", report)
            self.assertIn("0x50\tsrc/a.cpp:4\t\t\timplemented", report)

    def test_missing_duplicate_and_module_mismatch_fail(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.setup_tree(root)
            (root / "src/a.cpp").write_text("// XP2 pending 0x10\n// XP2 pending 0x10\n// Linux XP2 RVA 0x40\n")
            (root / "include/c6/b.hpp").write_text("// XP2 declaration 0x10\n")
            (root / "tests/a.cpp").write_text("// XP2 test 0x10\n")
            result = audit(root, root / "target/classes")
            joined = "\n".join(result["problems"])
            self.assertIn("duplicate pending", joined)
            self.assertIn("modules differ", joined)
            self.assertIn("missing implementation", joined)  # 0x50
            self.assertIn("missing pending", joined)  # 0x20 and 0x30


if __name__ == "__main__":
    unittest.main()
