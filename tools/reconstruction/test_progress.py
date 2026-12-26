"""Check native coverage for single-specialization template adapters."""
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import progress


class NativeSitesTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.folder = self.root / "docs/templates/hash"
        self.folder.mkdir(parents=True)
        (self.folder / "addresses.tsv").write_text("rva\tarchetype\n0x10\tHash\n")
        (self.folder / "archetypes.tsv").write_text(
            "archetype\tcount\texample\toperation\nHash\t1\t0x10\t-\n")
        self.source = self.root / "src/Hash.inl"
        self.source.parent.mkdir(parents=True)
        self.source.write_text("// Linux XP2 RVA 0x10\n// Linux XP2 template Hash\n")

    def test_catalog_uses_all_image_addresses_even_without_source_or_scope(self):
        from match_catalog import catalog
        folder = self.root / "docs/functions"
        (folder / "native").mkdir(parents=True)
        (folder / "older.tsv").write_text("rva\tstatus\n0x20\timplemented\n")
        (folder / "native/new.tsv").write_text("rva\tstatus\n0x10\timplemented\n")
        aliases = {16: ["Hash()", "HashAlias()"], 32: ["Other()"], 48: ["std::swap<int>()"],
                   64: ["New()"], 80: ["_init"]}
        sizes = {a: 1 for a in aliases}
        with patch("graph.image_symbols", return_value=(aliases, sizes, {}, {})) as read:
            groups, details = catalog(self.root, SimpleNamespace(path="image.so"))
        read.assert_called_once_with("image.so")
        self.assertEqual(list(groups), [hex(a) for a in aliases])
        self.assertEqual(groups["0x10"], "direct")
        self.assertEqual(groups["0x20"], "unmapped")
        self.assertEqual(details["0x10"]["symbols"], aliases[16])
        self.assertEqual(details["0x20"]["scope"], "in")
        self.assertEqual(details["0x30"]["scope"], "library")
        self.assertEqual(details["0x40"]["scope"], "unknown")
        self.assertEqual(details["0x50"]["scope"], "out")

    def test_single_specialization(self):
        direct, shared, count = progress.sites(self.root)
        self.assertEqual(direct, {"0x10": "src/Hash.inl"})
        self.assertEqual(shared, direct)
        self.assertEqual(count, 1)
        self.assertEqual(progress.template_sites.bindings(self.root, []), {"-": ["0x10"]})

    def test_requires_same_source_and_address(self):
        self.source.write_text("// Linux XP2 RVA 0x11\n// Linux XP2 template Hash\n")
        self.source.with_suffix(".cpp").write_text("// Linux XP2 RVA 0x10\n")
        with self.assertRaisesRegex(ValueError, "unknown native operations"):
            progress.sites(self.root)

    def test_duplicate_still_rejected(self):
        self.source.with_suffix(".cpp").write_text("// Linux XP2 template Hash\n")
        with self.assertRaisesRegex(ValueError, "duplicate native marker"):
            progress.sites(self.root)

    def test_definition_and_explicit_instantiation(self):
        instance = "// Linux XP2 RVA 0x10\ntemplate void Hash<int>();\n"
        definition = "// Linux XP2 RVA 0x10\n// Linux XP2 template Hash\ntemplate<class T>\nvoid Hash() {}\n"
        self.source.write_text(definition)
        self.source.with_suffix(".cpp").write_text(instance)
        direct, _, _ = progress.sites(self.root)
        self.assertEqual(direct, {"0x10": "src/Hash.inl"})
        self.source.with_suffix(".cpp").write_text(instance * 2)
        with self.assertRaisesRegex(ValueError, "duplicate native marker"):
            progress.sites(self.root)


if __name__ == "__main__":
    unittest.main()
