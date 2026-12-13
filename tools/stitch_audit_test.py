"""Synthetic end-to-end checks for stitch_audit."""
import tempfile
import unittest
from pathlib import Path

from stitch_audit import audit
from library_symbols import library_owner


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

    def test_library_ownership(self):
        self.assertEqual(library_owner("std::__1::vector<GameCore::City>::size() const"), "std")
        self.assertEqual(library_owner("GameCore::Definition::TurnPhase const** eastl::move_backward<int>(int)"), "eastl")
        self.assertEqual(library_owner("std::pair<int, int> GameCore::Select<std::vector<int>>(int)"), "")
        self.assertEqual(library_owner("GameCore::Map::MergeRegion(eastl::vector<int> const&)"), "")
        self.assertEqual(library_owner("GameEffects::Factory<std::shared_ptr<int>>::Get()"), "")

    def test_library_decision_rejects_pending_body(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.setup_tree(root)
            tsv(root / "docs/scaffold_import.tsv", ["review", "owner_or_rva", "other_evidence"],
                [["outside-scaffold", "0x10", "catalog-lookup int eastl::sort<int>()"]])
            tsv(root / "target/graph/symbols.tsv", ["rva", "symbol"], [["0x10", "int eastl::sort<int>()"]])
            tsv(root / "docs/scaffold_outside.tsv", ["rva", "disposition", "owner"],
                [["0x10", "library", "eastl"]])
            errors = "\n".join(audit(root, root / "target/classes")["problems"])
            self.assertIn("library function in pending scaffold", errors)

    def test_import_decisions_and_aliases(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.setup_tree(root)
            tsv(root / "docs/scaffold_import.tsv", ["review", "owner_or_rva", "other_evidence"],
                [["multiple-tags", "0x50", ""], ["outside-scaffold", "0x60", "Native::Call(int)::$_0"],
                 ["outside-scaffold", "0x70", "free function"]])
            tsv(root / "target/graph/symbols.tsv", ["rva", "symbol"],
                [["0x10", "Native::Call(int)"], ["0x20", "Native::Call()"],
                 ["0x60", "Native::Call(int)::$_0::operator()()"]])
            tsv(root / "docs/scaffold_tags.tsv", ["rva", "primary", "other_sites", "primary_occurrence"],
                [["0x50", "src/a.cpp", "src/a.cpp src/b.cpp", "2"]])
            tsv(root / "docs/scaffold_outside.tsv", ["rva", "disposition", "home"],
                [["0x60", "lambda", "src/a.cpp#0x10"], ["0x70", "scaffold", "src/a.cpp"]])
            for folder, suffix, role in [("include/c6", "hpp", "declaration"), ("tests", "cpp", "test"),
                                         ("src", "cpp", "pending")]:
                (root / folder / ("a." + suffix)).write_text(
                    "".join(f"// XP2 {role} {a}\n" for a in ("0x10", "0x20", "0x30", "0x70")))
            with (root / "src/a.cpp").open("a") as stream:
                stream.write("// Linux XP2 RVA 0x40 and 0x50\n// Linux XP2 RVA 0x50\n")
            (root / "src/b.cpp").write_text("// Linux XP2 RVA 0x50\n")
            report = root / "homes.tsv"
            result = audit(root, root / "target/classes", report)
            self.assertEqual(result["problems"], [])
            self.assertEqual(result["expected"], 6)
            self.assertIn("0x60\tsrc/a.cpp:1\t\t\tfolded\t0x10", report.read_text())
            self.assertIn("0x50\tsrc/a.cpp:6 src/a.cpp:5 src/b.cpp:1", report.read_text())
            (root / "src/b.cpp").write_text("")
            tsv(root / "docs/scaffold_outside.tsv", ["rva", "disposition", "home"],
                [["0x60", "lambda", "src/a.cpp#0x20"]])
            errors = "\n".join(audit(root, root / "target/classes")["problems"])
            self.assertIn("implementation sites differ", errors)
            self.assertIn("missing ['0x70']", errors)
            self.assertIn("lambda parent", errors)

    def test_native_owner_must_match_actual_class(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.setup_tree(root)
            tsv(root / "docs/scaffold_import.tsv", ["review", "owner_or_rva"], [["split-owner", "Native"]])
            tsv(root / "docs/scaffold_owners.tsv", ["owner", "module", "target", "dwarf"],
                [["Native", "a", "Good", "Type.h:9"]])
            tsv(root / "target/classes/classes.tsv", ["owner", "file", "line"], [["Native", "Type.h", "9"]])
            tsv(root / "target/classes/methods.tsv", ["owner", "rva"], [["Native", "0x10"]])
            (root / "include/c6/a.hpp").write_text(
                "struct Good {};\nstruct Wrong {\n#if 0 // XP2 scaffold\n// Native\n"
                "// XP2 declaration 0x10\n#endif // XP2 scaffold\n};\n")
            errors = "\n".join(audit(root, root / "target/classes")["problems"])
            self.assertIn("declaration outside Good", errors)


if __name__ == "__main__":
    unittest.main()
