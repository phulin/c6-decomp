"""Offline class layout checks. Run python3 tools/class_layout_test.py."""
import tempfile
import unittest
from pathlib import Path

from class_layout import generate, read_tsv, table


class Layout(unittest.TestCase):
    def test_join(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            out = root / "target/classes"
            layout = out / "layout"
            for folder in ("include/c6", "src", "tests", "target/classes/reference",
                           "target/classes/scaffolds"):
                (root / folder).mkdir(parents=True)
            live = root / "src/b.cpp"
            source = "// Linux XP2 RVA 0x1 and 0x2\nint combined() { return 1; }\n"
            live.write_text(source)
            (root / "include/c6/a.hpp").write_text("// Linux XP2 RVA 0x1\nvoid other() {}\n")
            (root / "tests/b.cpp").write_text("void check() {}\n")
            table(root / "docs/functions/mixed.tsv", "rva implementation test status limits", [
                ("0x1", "combined", "tests/b.cpp check", "implemented", "-"),
                ("0x1", "other", "tests/b.cpp check", "partial", "gap"),
                ("0x2", "combined", "tests/b.cpp check", "implemented", "-"),
                ("0x4", "unknown", "tests/b.cpp check", "implemented", "-"),
            ])
            header = "reference/Example.hpp"
            table(out / "classes.tsv", "owner header file", [
                ("Example", header, "Example.h"), ("Empty", "reference/Empty.hpp", "Container.h")])
            table(out / "methods.tsv", "header rva line status declaration scaffold", [
                (header, "0x1", 2, "partial", "void f();"),
                (header, "0x2", 4, "implemented", "void f(int);"),
                (header, "0x3", 6, "absent", "void g();"),
                (header, "", 8, "no-body", "void g(int);", ""),
                (header, "0x5", 9, "absent", "void skip();", "skip"),
            ])
            table(out / "unbound.tsv", "header rva line status symbol", [
                ("reference/free.hpp", "0x4", 1, "implemented", "free()")])
            (out / "reference/free.hpp").write_text("/* Linux XP2 RVA 0x4  implemented\n*/\n")
            (out / "reference/Empty.hpp").write_text("class Empty {};\n")
            (out / header).write_text("""class Example {
void f();
/* Linux XP2 RVA 0x1  partial
*/ void f(int);
/* Linux XP2 RVA 0x2  implemented
*/ void g();
/* Linux XP2 RVA 0x3  absent
*/ void g(int);
void skip();
/* Linux XP2 RVA 0x5  absent
*/
};
""")
            (out / "scaffolds/Example.cpp.in").write_text(
                "// 0x1 already partial.\n// Linux XP2 RVA 0x3\nvoid Example::g() {\n}\n")
            (out / "scaffolds/Example.test.cpp.in").write_text(
                "// Tests\n\n// f\nvoid test_0x1() {\n}\n\n// g\nvoid test_0x3() {\n}\n")
            counts = generate(root, out, layout)
            self.assertEqual(counts["multi_module_classes"], 1)
            self.assertEqual(counts["scaffold_pairs"], 1)
            self.assertEqual(counts["no_body"], 1)
            self.assertEqual(live.read_text(), source)
            self.assertTrue((layout / "include/c6/unmapped/Container.hpp").exists())
            self.assertEqual(next(read_tsv(layout / "gaps.tsv"))["rva"], "0x4")
            self.assertNotIn("test_0x1", (layout / "tests/b.cpp.in").read_text())
            self.assertIn("void check()", (layout / "tests/b.cpp").read_text())
            rows = list(read_tsv(layout / "docs/functions/b.tsv"))
            self.assertEqual(len(rows), 6)
            self.assertEqual(rows[-1]["scaffold_policy"], "skip")
            self.assertFalse(rows[-1]["test_template"])
            self.assertEqual(rows[:2], list(read_tsv(layout / "docs/functions/a.tsv")))
            self.assertEqual(rows[0]["status"], "partial")
            self.assertEqual(rows[1]["limits"], "gap")
            self.assertEqual(rows[0]["definitions"], "src/b.cpp:2 include/c6/a.hpp:2")
            self.assertIn("See include/c6/b.hpp:5", (layout / "src/b.cpp").read_text())
            for row in rows:
                for key in ("reference", "test_template", "source_template"):
                    if row[key]:
                        path, line = row[key].split(":")
                        expected = row["declaration"] if key == "reference" else row["rva"]
                        self.assertIn(expected, (layout / path).read_text().splitlines()[int(line)-1])


if __name__ == "__main__":
    unittest.main()
