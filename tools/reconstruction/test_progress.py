"""Check native coverage for single-specialization template adapters."""
import tempfile
import unittest
from pathlib import Path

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
        self.source = self.root / "native/src/Hash.inl"
        self.source.parent.mkdir(parents=True)
        self.source.write_text("// Linux XP2 RVA 0x10\n// Linux XP2 template Hash\n")

    def test_native_catalog_includes_records_without_simulator_implementations(self):
        from match_catalog import catalog
        folder = self.root / "docs/functions"
        (folder / "native").mkdir(parents=True)
        (folder / "older.tsv").write_text("rva\tstatus\n0x20\timplemented\n")
        (folder / "native/new.tsv").write_text("rva\tstatus\n0x10\timplemented\n")
        self.assertEqual(catalog(self.root), {"0x10": "direct", "0x20": "unmapped"})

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


if __name__ == "__main__":
    unittest.main()
