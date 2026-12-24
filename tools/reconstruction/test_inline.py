"""Verify inline methods retain their provenance, owner and ELF linkage."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from check import verify_symbols
from generate import apply_inline, default_members, inline_definitions
from progress import register


class InlineTest(unittest.TestCase):
    def test_value_initialization_uses_first_declaration_and_builder_object(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            table = root / "data/ports.tsv"
            table.parent.mkdir()
            source = "src/Definition/OwnerCollectionBuilder.cpp"
            name = "_ZN5OwnerC2Ev"
            table.write_text("rva\toutput\tevidence\tlinkage\n"
                             f"0x21\t{source}\tdefaulted\t{name}\n")
            body = default_members(root)["Definition/Owner.hpp"]["Owner()"]
            decl = "    // XP2 declaration 0x21\n    Owner();\n"
            self.assertEqual(apply_inline(decl, body), decl.replace("();", "() = default;"))
            args = (root, {"0x21": source}, {"0x21": {name}})
            self.assertEqual(register(*args, set(), False, {name}), 0)
            with self.assertRaises(ValueError):
                register(*args, {name}, False)
            table.write_text(table.read_text().replace("OwnerC2Ev", "OtherC2Ev"))
            with self.assertRaises(ValueError):
                default_members(root)

    def test_default_destructor_on_first_declaration(self):
        decl = "    // XP2 declaration 0xab\n    virtual ~Owner();\n"
        body = "// Linux XP2 RVA 0xab\nvirtual ~Owner() = default;\n"
        self.assertEqual(apply_inline(decl, body), decl.replace("();", "() = default;"))
        for invalid in (decl * 2, decl.replace("Owner", "Other"), decl.replace("ab", "cd")):
            with self.assertRaises(ValueError):
                apply_inline(invalid, body)
        other = "inline Owner::~Owner() = default;\n"
        self.assertEqual(apply_inline(decl, other), decl + "\n" + other)

    def test_only_registered_inline_functions_accept_weak_copies(self):
        with TemporaryDirectory() as folder:
            archive = Path(folder) / "native.a"
            expected = {"regular": "0x1", "accessor": "0x2"}
            with patch("check.subprocess.check_output", return_value="0 T regular\n0 W accessor\n1 W accessor"):
                verify_symbols(archive, expected, {"accessor"})
                with self.assertRaises(ValueError):
                    verify_symbols(archive, expected)
            for invalid in ["0 T regular", "0 T regular\n1 T accessor", "0 W regular\n1 W accessor"]:
                with patch("check.subprocess.check_output", return_value=invalid):
                    with self.assertRaises(ValueError):
                        verify_symbols(archive, expected, {"accessor"})

    def test_explicit_include_cannot_also_be_pasted_into_generated_header(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "src").mkdir()
            (root / "src/Owner.cpp").write_text('#include "Owner.inl"\n')
            (root / "src/Owner.inl").write_text("#pragma once\n// Linux XP2 RVA 0x1\n")
            table = root / "data/ports.tsv"
            table.parent.mkdir()
            for evidence in ("inline", "source-inline", "included"):
                table.write_text("rva\toutput\tevidence\tlinkage\n"
                                 f"0x1\tsrc/Owner.cpp\t{evidence}\tmethod\n")
                if evidence == "included":
                    self.assertEqual(inline_definitions(root), {})
                else:
                    with self.assertRaisesRegex(ValueError, "use included evidence"):
                        inline_definitions(root)

    def test_missing_marker_or_wrong_linkage_is_rejected(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "src").mkdir()
            table = root / "data/ports.tsv"
            table.parent.mkdir()
            table.write_text("rva\toutput\tevidence\tlinkage\n0x1\tsrc/Owner.cpp\tinline\tmethod\n")
            source = root / "src/Owner.inl"
            source.write_text("// Linux XP2 RVA 0x1\ninline int Owner::get() { return value; }\n")
            self.assertEqual(inline_definitions(root), {"Owner.hpp": source.read_text()})
            args = (root, {"0x1": "src/Owner.inl"}, {"0x1": {"method"}})
            self.assertEqual(register(*args, set(), False, {"method"}), 0)
            with self.assertRaises(ValueError):
                register(*args, {"method"}, False)
            source.write_text("")
            with self.assertRaises(ValueError):
                inline_definitions(root)
