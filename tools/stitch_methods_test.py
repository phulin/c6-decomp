"""Exhaustive checks for compact method template stitching."""

import csv
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import stitch_methods


ROOT = Path(__file__).resolve().parents[1]


class StitchMethodsTest(unittest.TestCase):
    def test_real_index_exhaustively_matches_absent_review_addresses(self):
        with (ROOT / "target/classes/methods.tsv").open(newline="", encoding="utf-8") as f:
            index = list(csv.DictReader(f, delimiter="\t"))
        expected = {
            int(row["rva"], 16)
            for row in index
            if row["status"] == "absent" and row["scaffold"] == "review"
        }
        result = list(stitch_methods.templates(ROOT))
        addresses = [int(item[1], 16) for item in result]
        self.assertEqual(set(addresses), expected)
        self.assertEqual(len(addresses), len(expected))
        for owner, rva, source, test in result:
            self.assertTrue(owner)
            self.assertTrue(source.startswith(f"// XP2 pending {rva}\n"))
            self.assertTrue(test.startswith(f"// XP2 test {rva}\n"))
            self.assertNotIn("Linux XP2 RVA", source + test)
            self.assertNotIn("TODO: verify", source)
            self.assertNotIn("TODO: reconstruct", test)
            self.assertNotRegex(source + test, r"\b(?:call|jmp)\s+0x")
            self.assertNotIn("lambda", source + test)
            self.assertNotIn("*/", source + test)
            self.assertNotIn("\\\n", source + test)

    def test_synthetic_dedup_filter_and_review_fallback(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            index_dir = root / "target/classes"
            scaffold_dir = index_dir / "scaffolds/Widget"
            scaffold_dir.mkdir(parents=True)
            with (index_dir / "methods.tsv").open("w", newline="", encoding="utf-8") as f:
                writer = csv.writer(f, delimiter="\t", lineterminator="\n")
                writer.writerow(("rva", "owner", "method", "header", "line", "status",
                                 "declaration", "scaffold"))
                writer.writerows((
                    ("0x10", "Widget", "Run", "reference/Widget/W.hpp", "3", "absent", "void Run();", "review"),
                    ("0x10", "Widget", "Run", "reference/Widget/W.hpp", "3", "absent", "void Run();", "review"),
                    ("0x11", "Widget", "Skip", "reference/Widget/W.hpp", "4", "absent", "void Skip();", "skip"),
                    ("0x12", "Widget", "Done", "reference/Widget/W.hpp", "5", "implemented", "void Done();", "review"),
                    ("0x13", "Widget", "Odd", "reference/Widget/W.hpp", "6", "absent", "void Odd();\\\n", "review"),
                ))
            (scaffold_dir / "W.cpp.in").write_text(
                "// 0x99 call 0x100\n// Linux XP2 RVA 0x10\n"
                "void Widget::Run() { throw \"TODO\"; }\n",
                encoding="utf-8")
            output = list(stitch_methods.templates(root))
            self.assertEqual([row[1] for row in output], ["0x10", "0x13"])
            self.assertIn("void Widget::Run()", output[0][2])
            self.assertNotIn("0x99", output[0][2])
            self.assertIn("Signature review required", output[1][2])
            self.assertNotIn("\\\n", output[1][2])
            self.assertTrue(output[1][3].startswith("// XP2 test 0x13\n"))


if __name__ == "__main__":
    unittest.main()
