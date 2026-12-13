"""Offline unit tests and end-to-end checks for generated XP2 reference files."""
import io
import json
import re
import unittest
from collections import defaultdict

from classes import OUT, addresses, bindings, escape, lambda_related, path_for, read_tsv, status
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

    def test_lambda_filter(self):
        for text in ("f()::$_42::operator()", "f()::{lambda(int)#1}", "Run<(lambda at a.cpp:12)>"):
            self.assertTrue(lambda_related(text))
        self.assertFalse(lambda_related("Foo::LambdaValue() const"))

    def test_comments_and_paths(self):
        text = escape("*/  /*\nabc\\\n")
        for bad in ("*/", "/*", "\\\n"):
            self.assertNotIn(bad, text)
        self.assertNotEqual(path_for(dict(name="a::B<int>", namespace="a")),
                            path_for(dict(name="a::B::int", namespace="a")))


@unittest.skipUnless((OUT / "summary.json").exists(), "run tools/classes.py to check generated files")
class Generated(unittest.TestCase):
    def test_method_links(self):
        records = bindings()
        headers = defaultdict(list)
        for row in read_tsv(OUT / "methods.tsv"):
            headers[row["header"]].append(row)
        seen = set()
        asm = Assembly()
        self.addCleanup(asm.file.close)
        for path, entries in headers.items():
            text = (OUT / path).read_text()
            lines = text.splitlines()
            blocks = {int(m[1], 16): m[2] for m in re.finditer(
                r"    /\* Linux XP2 RVA (0x[0-9a-f]+)  [a-z]+\n(.*?)    \*/", text, re.S)}
            for row in entries:
                self.assertIn(row["declaration"], lines[int(row["line"]) - 1])
                if not row["rva"]:
                    self.assertEqual(row["status"], "no-body")
                    continue
                a = int(row["rva"], 16)
                seen.add(a)
                self.assertEqual(row["status"], status(records.get(a, [])))
                self.assertTrue(blocks[a].endswith(escape(asm.body(a))), row["rva"])
        unbound = set()
        for row in read_tsv(OUT / "unbound.tsv"):
            a = int(row["rva"], 16)
            self.assertNotIn(a, seen)
            self.assertIn(escape(asm.body(a)), (OUT / row["header"]).read_text())
            unbound.add(a)
        self.assertEqual(unbound, set(records) - seen)
        self.assertEqual({int(p.stem, 16) for p in (OUT / "reference/unbound").glob("0x*.hpp")}, unbound)
        for path in (OUT / "scaffolds").rglob("*.in"):
            self.assertFalse(lambda_related(path.read_text()), str(path))
        self.assertEqual(len(seen), json.loads((OUT / "summary.json").read_text())["distinct_bodies"])

    def test_nested_record_cpp(self):
        # Compile a real generated nested definition in a minimal host.
        import subprocess
        owner = "GameCore::Map::Territory::OceanSplitter::MarkData"
        path = next(row["header"] for row in read_tsv(OUT / "classes.tsv") if row["owner"] == owner)
        preamble = """using uint8 = unsigned char;
namespace GameCore::Map::Territory { struct OceanSplitter { struct MarkData; }; }
"""
        source = preamble + f'#include "{path}"\nstatic_assert(sizeof({owner}) == 1);\n'
        subprocess.run(["c++", "-std=c++20", "-x", "c++", "-fsyntax-only", "-"], cwd=OUT,
                       input=source, text=True, check=True)


if __name__ == "__main__":
    unittest.main()
