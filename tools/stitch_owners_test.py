"""Repository checks for final class ownership assignments."""
import unittest

import stitch_owners as owners


class StitchOwners(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.classes = list(owners.read_tsv(owners.CLASS_ROWS))
        cls.methods = list(owners.read_tsv(owners.METHOD_ROWS))
        cls.mapping = owners.plan()

    def test_every_owner_has_final_module(self):
        expected = {row["owner"] for row in self.classes}
        self.assertEqual(set(self.mapping), expected)
        for module in self.mapping.values():
            self.assertTrue(module)
            self.assertNotIn("unmapped", module.split("/"))
            self.assertFalse(module.endswith((".hpp", ".in", ".cpp")))
            self.assertNotIn("scaffold", module.split("/"))
            self.assertNotIn("\\", module)

    def test_exact_rva_votes_choose_existing_logical_file(self):
        evidence = owners._live_definition_votes()
        by_owner = {}
        for method in self.methods:
            if method["rva"]:
                by_owner.setdefault(method["owner"], set()).add(method["rva"].lower())
        checked = 0
        for owner, rvas in by_owner.items():
            if "::" in owner and owner.rsplit("::", 1)[0] in self.mapping:
                # Nested classes without their own exact definition inherit
                # their parent's final module after family partitioning.
                if not any(evidence.get(rva) for rva in rvas):
                    continue
            votes = {}
            for rva in rvas:
                for module, count in evidence.get(rva, {}).items():
                    votes[module] = votes.get(module, 0) + count
            if votes:
                expected = sorted(votes, key=lambda module: (-votes[module], module))[0]
                self.assertEqual(self.mapping[owner], expected)
                checked += 1
        self.assertGreater(checked, 0)

    def test_nested_types_stay_with_parent_without_own_definition(self):
        evidence = owners._live_definition_votes()
        by_owner = {}
        for method in self.methods:
            if method["rva"]:
                by_owner.setdefault(method["owner"], set()).add(method["rva"].lower())
        checked = 0
        for owner, module in self.mapping.items():
            if "::" not in owner:
                continue
            parent = owner.rsplit("::", 1)[0]
            if parent in self.mapping and not any(evidence.get(rva) for rva in by_owner.get(owner, ())):
                self.assertEqual(module, self.mapping[parent])
                checked += 1
        self.assertGreater(checked, 0)


if __name__ == "__main__":
    unittest.main()
