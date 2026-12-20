"""Check the hand-recovered host bases against XP2's complete derived types."""

import json
import os
from pathlib import Path
import re
import unittest


HOST = Path(__file__).with_name("host")
TYPES = Path(os.environ.get("C6_RECONSTRUCTION_TYPES",
                            HOST.parents[2] / "target/reconstruction/types.jsonl"))


def header(name):
    return (HOST / (name.replace("::", "/") + ".hpp")).read_text()


def asserted_size(name):
    short = name.split("::")[-1]
    match = re.search(rf"static_assert\(sizeof\({short}\) == (0x[0-9a-f]+)\);", header(name))
    return int(match[1], 16)


@unittest.skipUnless(TYPES.is_file(), "requires class_types output in target/reconstruction")
class HostTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.records = {}
        with TYPES.open() as rows:
            for row in rows:
                if "FAutoArchiveClassContainer" in row or "FAutoVariable<Data::" in row or "Platform::Job" in row:
                    record = json.loads(row)
                    cls.records[record["name"]] = record

    def test_base_extents(self):
        for base in ("FAutoArchive", "FAutoVariableBase", "Platform::Job"):
            offsets = [member["offset"] for record in self.records.values()
                       if any(b["name"] == base for b in record["bases"])
                       for member in record["members"] if "offset" in member]
            self.assertEqual(asserted_size(base), min(offsets), base)

    def test_map_extents(self):
        for name in ("Data::TypedVariantMap", "Data::VariantMap"):
            record = self.records[f"FAutoVariable<{name}, GameCore::City::IInstance>"]
            value = next(m for m in record["members"] if m["name"] == "m_value")
            self.assertEqual(asserted_size(name), record["size"] - value["offset"])

    def test_virtual_order(self):
        owner = "GameCore::AI::BehaviorTree::BehaviorTree"
        cases = {
            "FAutoArchive": [f"FAutoArchiveClassContainerBase<{owner}>",
                             f"FAutoArchiveClassContainer<{owner}>"],
            "FAutoVariableBase": ["FAutoVariable<Data::TypedVariantMap, GameCore::City::IInstance>"],
            "Platform::Job": ["GameCore::AI::ActionEvalVector"],
        }
        for base, derived in cases.items():
            slots = {member["slot"]: member["name"] for name in derived
                     for member in self.records[name]["members"] if member.get("virtual")}
            # Itanium complete and deleting destructors share one declaration.
            slots[0] = "~" + base.split("::")[-1]
            methods = re.findall(r"^    virtual [^()]*?(~?\w+)\(", header(base), re.M)
            self.assertEqual(methods, [slots[i] for i in sorted(slots)], base)


if __name__ == "__main__":
    unittest.main()
