import tempfile
import unittest
from pathlib import Path

import stitch_headers


class StitchHeadersTest(unittest.TestCase):
    def test_masks_comments_literals_and_finds_nested_inline_classes(self):
        source = r'''namespace outer {
// struct False { }
struct Real {
  const char *s = "} struct Fake {";
  const char *raw = R"tag( } class Nope { )tag";
  struct Nested { void f() {} };
};
}
'''
        got = list(stitch_headers._classes(source, "include/c6/a.hpp"))
        self.assertEqual([x[0] for x in got], ["outer::Real", "outer::Real::Nested"])
        self.assertEqual(source[got[0][2]], "}")

    def test_exact_rva_mapping_and_ambiguous_definition_omission(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            for folder in ("target/classes", "docs/functions", "include/c6", "src"):
                (root / folder).mkdir(parents=True, exist_ok=True)
            (root / "target/classes/methods.tsv").write_text(
                "rva\towner\tmethod\n0x10\tNative::Old\tRun\n0x11\tNative::Other\tGo\n")
            (root / "docs/functions/a.tsv").write_text(
                "rva\timplementation\ttest\tstatus\tlimits\n"
                "0x10\tc6::Thing::Run()\tt\timplemented\t-\n"
                "0x11\tc6::Clash::Go()\tt\timplemented\t-\n")
            header = root / "include/c6/a.hpp"
            header.write_text("namespace c6 { struct Thing { int x; }; struct Clash {}; }\n")
            (root / "src/a.cpp").write_text("namespace c6 { struct Clash {}; }\n")
            result = stitch_headers.locate(root)
            self.assertIn("Native::Old", result)
            self.assertEqual(result["Native::Old"][0], "include/c6/a.hpp")
            self.assertEqual(header.read_text()[result["Native::Old"][1]], "}")
            self.assertNotIn("Native::Other", result)


if __name__ == "__main__":
    unittest.main()
