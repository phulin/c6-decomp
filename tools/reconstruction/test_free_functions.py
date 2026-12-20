"""Test namespace grouping and the pinned free-function declarations."""
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

import generate

OUT = generate.ROOT / "target/reconstruction/generated"


def function(name, linkage, address, parameter="int"):
    ns, _, short = name.rpartition("::")
    return dict(name=name, namespace=ns, short_name=short, linkage=linkage,
                rvas=[address], decl=f"void {short}({parameter});")


class FreeFunctionsTest(unittest.TestCase):
    def test_overloads_and_omissions(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            owner = dict(name="A::Functions", short_name="Functions", kind="class",
                         namespace="A", members=[], bases=[])
            tree = generate.Tree([owner], [], [], [], [], [], root / "host")
            rows = [function("B::save", "_ZN1B4saveEi", 16),
                    function("B::save", "_ZN1B4saveEb", 32, "bool"),
                    function("A::read", "_ZN1A4readEi", 48),
                    dict(function("load", "_Z4loadIiEvT_", 64), template=True)]
            tree.emit(root, rows)
            text = (root / "include/B/Functions.hpp").read_text()
            self.assertIn("namespace B {", text)
            self.assertIn("// XP2 declaration 0x10\nvoid save(int);", text)
            self.assertIn("// XP2 declaration 0x20\nvoid save(bool);", text)
            self.assertIn("occupied", rows[2]["reason"])
            self.assertIn("class Functions", (root / "include/A/Functions.hpp").read_text())
            self.assertEqual(rows[3]["reason"], "template instance")
            self.assertFalse((root / "include/Functions.hpp").exists())

    @unittest.skipUnless((OUT / "free-functions.jsonl").exists(), "requires XP2 DWARF index")
    def test_pinned_declarations(self):
        headers = {}
        getters = set()
        operators = set()
        with (OUT / "free-functions.jsonl").open() as stream:
            for row in map(json.loads, stream):
                path = row["header"]
                if not path:
                    self.assertTrue(row["reason"])
                    continue
                if path not in headers:
                    headers[path] = (OUT / "include" / path).read_text()
                for address in row["rvas"]:
                    self.assertIn(f"// XP2 declaration {address:#x}\n", headers[path])
                if path == "GameCore/Definitions/Functions.hpp":
                    getters.add(row["name"])
                if path == "Serialization/Functions.hpp":
                    operators.add(row["short_name"])
        self.assertIn("GameCore::Definitions::GetUnitDefinitions", getters)
        self.assertTrue({"operator<<", "operator>>"} <= operators)
