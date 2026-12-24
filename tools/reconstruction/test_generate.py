"""Exercise native dependency selection and archive verification."""
from graphlib import CycleError
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

import check
import generate


def record(name, fields=(), bases=()):
    return dict(kind="struct", name="A::" + name, short_name=name, namespace="A",
                bases=[dict(name=b, decl="public " + b) for b in bases],
                members=[dict(kind="field", name=n, type=t, decl=f"{t} {n};") for n, t in fields])


class GenerateTest(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "native").mkdir()
        (self.root / "native/ports.tsv").write_text("evidence\toutput\tlinkage\trva\n")

    def headers(self, *records):
        tree = generate.Tree(list(records), [], [], [], [], [], self.root / "host")
        # These fixture records have no installed native declarations.
        with patch.object(generate, "ROOT", self.root):
            return {r["name"]: r for r in tree.emit(self.root)}

    def test_dependency_and_incremental_reuse(self):
        records = [record("City", [("parent", "A::Map *")], ["A::Base"]),
                   record("Map", [("first", "A::City")]), record("Base")]
        index = self.headers(*records)
        self.assertEqual(index["A::City"]["requires"], ["A::Base"])
        self.assertEqual(index["A::City"]["forward"], ["A::Map"])
        self.assertEqual(index["A::Map"]["requires"], ["A::City"])
        path = self.root / "include/A/Map.hpp"
        stamp = path.stat().st_mtime_ns
        self.assertEqual(index, self.headers(*reversed(records)))
        self.assertEqual(stamp, path.stat().st_mtime_ns)

    def test_inline_emitted_by_a_different_consumer(self):
        native = self.root / "native"
        src = native / "src/A"
        src.mkdir(parents=True)
        (src / "City.cpp").write_text('#include "A/Map.hpp"\n')
        body = "// Linux XP2 RVA 0x42\ninline int A::Map::count() { return 0; }\n"
        (src / "Map.inl").write_text(body)
        with (native / "ports.tsv").open("a") as stream:
            stream.write("inline\tsrc/A/City.cpp\tcount\t0x42\n")
        self.assertEqual(generate.inline_definitions(native), {"A/Map.hpp": body})
        (src / "Other.inl").write_text(body)
        (src / "City.cpp").write_text('#include "A/Map.hpp"\n#include "A/Other.hpp"\n')
        with self.assertRaisesRegex(ValueError, "unique inline definition"):
            generate.inline_definitions(native)
        (src / "City.cpp").write_text("")
        with self.assertRaisesRegex(ValueError, "unique inline definition"):
            generate.inline_definitions(native)

    def test_vector_map_is_local_to_its_consumers(self):
        self.headers(record("Cache", [("index", "eastl::vector_map<int, int>")]), record("City"))
        include = self.root / "include"
        self.assertNotIn("vector_map.h", (include / "Libraries.hpp").read_text())
        self.assertIn('#include "EastlVectorMap.hpp"', (include / "A/Cache.hpp").read_text())
        self.assertNotIn("EastlVectorMap", (include / "A/City.hpp").read_text())
        self.assertTrue((include / "EastlVectorMap.hpp").is_file())

    def test_friend_template_does_not_require_its_definition(self):
        iterator = record("HashTableForwardIterator")
        table = record("HashTable_Base", [("cursor", "Types::HashTableForwardIterator<VALUE_T>")])
        for item in (iterator, table):
            item.update(namespace="Types", name="Types::" + item["short_name"],
                        template_decl="template<class VALUE_T>")
        index = self.headers(iterator, table)
        self.assertIn(iterator["name"], index[table["name"]]["requires"])
        self.assertNotIn(table["name"], index[iterator["name"]]["requires"])
        header = self.root / "include/Types/HashTableForwardIterator.hpp"
        self.assertIn("template<class> friend struct HashTable_Base;", header.read_text())

    def test_cycle_rejected_before_output(self):
        with self.assertRaises(CycleError):
            self.headers(record("X", [("y", "A::Y")]), record("Y", [("x", "A::X")]))
        self.assertFalse((self.root / "include").exists())

    def test_host_cannot_override(self):
        path = self.root / "host/A/Z.hpp"
        path.parent.mkdir(parents=True)
        path.write_text("struct Z {};")
        with self.assertRaisesRegex(ValueError, "replace a DWARF definition"):
            self.headers(record("Z"))

    @patch("check.subprocess.check_output")
    def test_archive_symbol_multiplicity(self, command):
        archive = self.root / "libxp2.a"
        command.return_value = "a.o:\n0000 T foo\n0001 W additional\n"
        check.verify_symbols(archive, {"foo": "0x10"})
        command.return_value += "0002 T foo\n"
        with self.assertRaisesRegex(ValueError, "2 linkage failures"):
            check.verify_symbols(archive, {"foo": "0x10", "bar": "0x20"})


if __name__ == "__main__":
    unittest.main()
