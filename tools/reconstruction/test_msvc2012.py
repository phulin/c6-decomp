"""Check the ASL hash-table declarations against the pinned XP2 layout."""
import unittest

import generate
import layout


DUMP = layout.ROOT / "target/cpp/xp2-layout/dump.txt"


class ContainerTest(unittest.TestCase):
    def test_distinct_namespaces(self):
        spell = generate.Spellings([])
        for name in ("unordered_map", "unordered_multimap", "unordered_set", "hash"):
            self.assertEqual(spell("std::MSVC2012::" + name), "std::MSVC2012::" + name)
            self.assertEqual(spell("std::__1::" + name), "std::" + name)

    @unittest.skipUnless(DUMP.is_file(), "requires layout.py output")
    def test_hash_storage(self):
        # XP2 DIEs 0x6c9fe and 0x6e3bfd4. Check every instantiated _Hash,
        # including custom hashers, independently of the enclosing records.
        prefix = " | class std::MSVC2012::Detail::_Hash<"
        with DUMP.open() as stream:
            names = {line.split(" | class ", 1)[1].strip() for line in stream if prefix in line}
            stream.seek(0)
            measured = layout.layouts(stream, names)
        for family in ("_Umap_traits", "_Uset_traits"):
            self.assertTrue(any(family in name for name in measured), family)
        for name, table in measured.items():
            with self.subTest(table=name):
                self.assertEqual(table["size"], 72)
                self.assertEqual([(field["name"], field["bits"]) for field in table["fields"]],
                                 [("_List", 0), ("_Vec", 192), ("_Mask", 384),
                                  ("_Maxidx", 448), ("_Max_bucket_size", 512)])
