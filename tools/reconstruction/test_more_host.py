"""Compare the additional host layouts and stream RVAs to XP2 DWARF."""

import json
import re
import unittest

if __package__:
    from .test_host import TYPES, asserted_size, header
else:
    from test_host import TYPES, asserted_size, header


@unittest.skipUnless(TYPES.is_file(), "requires XP2 type records")
class AdditionalHostTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        names = ("GameCore::Configuration::Game::Instance", "Database::XMLSerializer",
                 "Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024>")
        cls.records = {}
        with TYPES.open() as rows:
            for row in rows:
                if any(f'"{name}"' in row for name in names):
                    record = json.loads(row)
                    cls.records[record["name"]] = record

    def test_member_extents(self):
        for owner, member, next_member, dependency in (
            ("GameCore::Configuration::Game::Instance", "m_kVariantManager",
             "m_pkRootVariants", "Data::TypedVariantManager"),
            ("Database::XMLSerializer", "m_kXmlDocument", "m_szErrorMessage", "XML::Document"),
        ):
            fields = {m["name"]: m["offset"] for m in self.records[owner]["members"] if "offset" in m}
            self.assertEqual(fields[next_member] - fields[member], asserted_size(dependency))

    def test_stream_base(self):
        record = self.records["Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024>"]
        base = record["bases"][0]
        self.assertEqual(base["name"], "Serialization::MemoryOStream")
        allocator = next(m for m in record["members"] if m["name"] == "m_memoryAlloc")
        self.assertEqual(allocator["offset"] - base["offset"], asserted_size(base["name"]))

    @unittest.skipUnless(TYPES.with_name("incomplete.jsonl").is_file(), "requires incomplete records")
    def test_stream_addresses_and_slots(self):
        owners = {"Serialization::MemoryOStream", "Serialization::OStream"}
        with TYPES.with_name("incomplete.jsonl").open() as rows:
            records = {r["name"]: r for r in map(json.loads, rows) if r["name"] in owners}
        virtuals = re.findall(r"^    virtual [^()]*?(~?\w+)\(", header("Serialization::OStream"), re.M)
        for owner in owners:
            members = records[owner]["members"]
            actual = re.findall(r"// XP2 declaration (0x[0-9a-f]+)", header(owner))
            self.assertCountEqual(actual, [hex(m["rva"]) for m in members])
            for m in members:
                if m.get("virtual") and m["slot"] > 1:
                    # Two destructor slots share the first declaration.
                    self.assertEqual(virtuals[m["slot"] - 1], m["name"])


if __name__ == "__main__":
    unittest.main()
