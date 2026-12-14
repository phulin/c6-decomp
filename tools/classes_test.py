"""Offline unit tests and end-to-end checks for XP2 DWARF indexes."""
import io
import json
import unittest

from classes import OUT, addresses, bindings, read_tsv, status
from class_assembly import Assembly, listing


class Generator(unittest.TestCase):
    def test_extents(self):
        data = b"\0\xeb\xfe\x90\xc3"
        stream = [" 1:\teb fe \tjmp  1 <a>\n", " 3:\t90\tnop\n", " 4:\tc3\tret\n"]
        out = io.BytesIO()
        result = list(listing(stream, {1: 2, 4: 1}, data, out))
        self.assertEqual([a for a, _, _ in result], [1, 4])
        self.assertEqual(out.getvalue(), b"    0x1: jmp  1\n    0x4: ret\n")
        for wrong in (stream[1:], stream[:-1], [stream[0].replace("eb fe", "eb ff")]):
            with self.assertRaises(ValueError):
                list(listing(wrong, {1: 2, 4: 1}, data, io.BytesIO()))

    def test_ambiguous(self):
        links = {"one": {11}, "two": {11, 22}}
        names = {11: "f", 22: "g"}
        self.assertEqual(addresses({"linkage": "two"}, links, names), [])
        self.assertEqual(addresses({"linkage": "one", "rvas": [11, 22, 33]}, links, names), [11, 22])
        self.assertEqual(status([("implemented",), ("partial",)]), "partial")

@unittest.skipUnless((OUT / "summary.json").exists(), "run tools/classes.py to check generated files")
class Generated(unittest.TestCase):
    def test_method_links(self):
        records = bindings()
        asm = Assembly()
        self.addCleanup(asm.file.close)
        seen = set()
        for row in read_tsv(OUT / "methods.tsv"):
            if not row["rva"]:
                self.assertEqual(row["status"], "no-body")
                continue
            a = int(row["rva"], 16)
            self.assertEqual(row["status"], status(records.get(a, [])))
            self.assertTrue(asm.body(a).startswith(f"    {a:#x}:"))
            seen.add(a)
        unbound = {int(row["rva"], 16) for row in read_tsv(OUT / "unbound.tsv")}
        self.assertEqual(unbound, set(records) - seen)
        self.assertEqual(len(seen), json.loads((OUT / "summary.json").read_text())["distinct_bodies"])


if __name__ == "__main__":
    unittest.main()
