"""Run with python3 tools/accessor_test.py. No graph or XP2 image needed."""
import unittest
from unittest.mock import patch
from tempfile import TemporaryDirectory
from pathlib import Path

import accessors as a


class Accessors(unittest.TestCase):
    def test_instructions(self):
        for code, mode, offset, width in [
            ("8b07c3", "get", 0, 4), ("89770cc3", "set", 12, 4),
            ("8b8700010000c3", "get", 256, 4), ("8a47 18 c3", "get", 24, 1),
            ("0fb607c3", "get", 0, 1), ("408837c3", "set", 0, 1),
        ]:
            self.assertEqual(a.decode(bytes.fromhex(code)), (mode, offset, width))

    def test_reject_non_leaf_or_unmodeled(self):
        for code in [
            "", "8b07", "8b07c390", "8b07e800000000c3", "8b078937c3", "8b07eb00c3",
            "8b47ffc3", "8b0fc3", "8b06c3", "8bc7c3", "8b0407c3", "8917c3",
            "8837c3", "488b07c3", "668937c3", "0fbe07c3", "8b470000c3",
        ]:
            self.assertIsNone(a.decode(bytes.fromhex(code)), code)

    def test_require_exact_evidence(self):
        name = "Sample::GetValue() const"
        row = {"symbol": name, "bytes": "4"}
        access = a.Access("get", 4, 4)
        sig = ("4", "Sample", name, "1", "i32", "void")
        fields = {("Sample", 4): {("m_value", "i32")}}
        self.assertEqual(a.verify(row, access, {sig}, fields).scalar, "i32")
        for members in [set(), {("m_value", "u32")}, {("m_value", "?")},
                        {("m_value", "i32"), ("other", "i32")}]:
            self.assertIsNone(a.verify(row, access, {sig}, {("Sample", 4): members}))
        self.assertIsNone(a.verify(row, a.Access("get", 4, 1), {sig}, fields))
        for i, wrong in enumerate(("5", "Other", "Other::GetValue() const", "0", "u32", "i32")):
            changed = sig[:i] + (wrong,) + sig[i + 1:]
            self.assertIsNone(a.verify(row, access, {changed}, fields))
            self.assertIsNone(a.verify(row, access, {sig, changed}, fields))

    def test_missing_binding_is_review_only(self):
        row = {"symbol": "Sample::GetValue() const", "group": "unclassified",
               "reach": "direct", "status": "absent"}
        candidate = a.Candidate("Sample", "m_value", 4, "i32", "get", "GetValue")
        scan = ({"0x1": candidate}, {"0x1": row}, {}, {"0x1": []})
        with TemporaryDirectory() as tmp, patch.object(a, "OUT", Path(tmp)), \
                patch.object(a, "scan", return_value=scan):
            self.assertEqual(a.generate({"0x1"}, {}), set())
            self.assertNotIn("GetValue", (a.OUT / "accessors.cpp").read_text())
            self.assertIn("missing explicit field mapping", (a.OUT / "review.md").read_text())
            self.assertEqual(next(a.read(a.OUT / "partial.tsv"))["status"], "partial")


if __name__ == "__main__":
    unittest.main()
