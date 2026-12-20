"""Offline unit tests and end-to-end checks for XP2 DWARF indexes."""
import io
import json
import unittest

from classes import OUT, addresses, bindings, read_tsv, status
from class_assembly import Assembly, listing


class Generator(unittest.TestCase):
    def test_extents(self):
        data = b"\0\xeb\xfe\x90\xc3"
        stream = [" 1:\teb fe \tjmp  1 <a>\n", " 3:\t90\tnop\n", " 4:\tc3\tret\n"]
        out = io.BytesIO()
        result = list(listing(stream, {1: 2, 4: 1}, data, out))
        self.assertEqual([a for a, _, _ in result], [1, 4])
        self.assertEqual(out.getvalue(), b"    0x1: jmp  1\n    0x4: ret\n")
        for wrong in (stream[1:], stream[:-1], [stream[0].replace("eb fe", "eb ff")]):
            with self.assertRaises(ValueError):
                list(listing(wrong, {1: 2, 4: 1}, data, io.BytesIO()))

    def test_ambiguous(self):
        links = {"one": {11}, "two": {11, 22}}
        names = {11: "f", 22: "g"}
        self.assertEqual(addresses({"linkage": "two"}, links, names), [])
        self.assertEqual(addresses({"linkage": "one", "rvas": [11, 22, 33]}, links, names), [11, 22])
        self.assertEqual(status([("implemented",), ("partial",)]), "partial")

@unittest.skipUnless((OUT / "summary.json").exists(), "run tools/classes.py to check generated files")
class Generated(unittest.TestCase):
    def test_method_links(self):
        records = bindings()
        asm = Assembly()
        self.addCleanup(asm.file.close)
        seen = set()
        for row in read_tsv(OUT / "methods.tsv"):
            if not row["rva"]:
                self.assertEqual(row["status"], "no-body")
                continue
            a = int(row["rva"], 16)
            self.assertEqual(row["status"], status(records.get(a, [])))
            self.assertTrue(asm.body(a).startswith(f"    {a:#x}:"))
            seen.add(a)
        unbound = {int(row["rva"], 16) for row in read_tsv(OUT / "unbound.tsv")}
        self.assertEqual(unbound, set(records) - seen)
        self.assertEqual(len(seen), json.loads((OUT / "summary.json").read_text())["distinct_bodies"])


RECONSTRUCTION = OUT.parent / "reconstruction"


@unittest.skipUnless((RECONSTRUCTION / "types.jsonl").exists(), "run tools/classes.py --reconstruction")
class Reconstruction(unittest.TestCase):
    def rows(self, name):
        with (RECONSTRUCTION / (name + ".jsonl")).open() as stream:
            for line in stream:
                yield json.loads(line)

    def test_scope(self):
        aliases = {r["name"]: r for r in self.rows("aliases")}
        self.assertEqual(aliases["GameCore::FixedPoint"]["decl"], "using FixedPoint = FixedPointT<8>;")
        self.assertEqual(aliases["RawValueType"]["namespace"], "")
        self.assertTrue(any(not r["namespace"] for r in self.rows("enums")))
        forward = next(r for r in self.rows("incomplete") if r["name"] == "FAutoArchive")
        self.assertNotIn("size", forward)
        self.assertIn("getHeader", {m["name"] for m in forward["members"]})

    def test_anonymous_type_links(self):
        alias = next(r for r in self.rows("aliases") if r["name"] == "hks::StructSlotType")
        enum = next(r for r in self.rows("enums") if r["name"] == alias["type_name"])
        self.assertIn("HKS_SLOT_META = 1", enum["decl"])

        owners = {"GameCore::Map::Route::Manager", "Localization::ParameterArgument"}
        types = {r["name"]: r for r in self.rows("types")
                 if r["name"] in owners or "(anonymous " in r["name"]}
        fields = {m["name"]: m for owner in owners for m in types[owner]["members"]}
        union = types[fields["m_value"]["type_name"]]
        self.assertEqual(union["kind"], "union")
        self.assertEqual({m["name"]: m["type"] for m in union["members"]},
                         {"i": "int", "i64": "int64_t", "f": "float", "d": "double"})
        table = types[fields["m_kMapAreaPortals"]["type_name"]]
        self.assertIn("Route_Instance.cpp", table["namespace"])
        self.assertTrue(table["short_name"].startswith("SparseAttributeTable<"))

    def test_template_dependencies(self):
        callbacks = set()
        owners = set()
        for record in self.rows("types"):
            self.assertNotIn(record["namespace"].split("::")[0], ("std", "eastl"))
            args = [m for m in record["members"] if m["kind"] == "template"]
            if record["name"] == "FixedPointT<8>":
                self.assertEqual(args[0]["value"], "8")
                self.assertEqual(args[0]["parameter_kind"], "value")
                owners.add("FixedPointT")
            if record["short_name"].startswith("ProtoSignal<"):
                self.assertEqual([a["parameter_kind"] for a in args], ["type", "type"])
                owners.add("ProtoSignal")
            for arg in args:
                if arg["parameter_kind"] == "value" and arg["expression"].startswith("&"):
                    callbacks.add(arg["expression"][1:])
        self.assertEqual(owners, {"FixedPointT", "ProtoSignal"})
        functions = {r["name"]: r for r in self.rows("functions")}
        self.assertEqual(set(functions), callbacks)
        get_yields = functions["GameCore::Definitions::GetYieldDefinitions"]
        self.assertEqual(get_yields["decl"], "const GameCore::Definition::DefinitionCollectionWithTypeIndex"
                         "<GameCore::Definition::Yield> & GetYieldDefinitions();")
        self.assertEqual(get_yields["evidence"], "template_argument")


if __name__ == "__main__":
    unittest.main()
