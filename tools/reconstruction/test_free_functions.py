"""Test namespace grouping and the pinned free-function declarations."""
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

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
            (root / "native").mkdir()
            (root / "native/ports.tsv").write_text("evidence\toutput\tlinkage\trva\n")
            with patch.object(generate, "ROOT", root):
                tree.emit(root, rows)
            text = (root / "include/B/Functions.hpp").read_text()
            self.assertIn("namespace B {", text)
            self.assertIn("// XP2 declaration 0x10\nvoid save(int);", text)
            self.assertIn("// XP2 declaration 0x20\nvoid save(bool);", text)
            self.assertIn("occupied", rows[2]["reason"])
            self.assertIn("class Functions", (root / "include/A/Functions.hpp").read_text())
            self.assertEqual(rows[3]["reason"], "template instance")
            self.assertFalse((root / "include/Functions.hpp").exists())

    @unittest.skipUnless((OUT / "include/Lua/Details/Functions.hpp").exists(), "requires XP2 declarations")
    def test_lua_get_specializations_and_global_stream_friends(self):
        header = (OUT / "include/Lua/Details/Functions.hpp").read_text()
        self.assertEqual(header.count("template<class T> T Get("), 1)
        for name in ("GameCore::PlotCoord", "GameCore::Player::ComponentID"):
            self.assertIn(f"template<> {name} Get<{name}>(", header)
        self.assertNotIn("Get<int>(", header)
        for name in ("GameAttribute", "TrackedValue"):
            text = (OUT / f"include/{name}.hpp").read_text()
            self.assertIn(f"friend ::Serialization::OStream & operator<<(::Serialization::OStream &, const {name} &);", text)
            self.assertIn(f"friend ::Serialization::IStream & operator>>(::Serialization::IStream &, {name} &);", text)

    @unittest.skipUnless((OUT / "free-functions.jsonl").exists(), "requires XP2 DWARF index")
    def test_nested_stream_operators_follow_their_types(self):
        common = (OUT / "include/Serialization/Functions.hpp").read_text()
        for owner, nested in (("GameCore/Game/GreatPeople", "TimelineEntry"),
                              ("GameCore/Game/Eras", "PlayerChoices"),
                              ("GameCore/AI/MilitaryDefense", "Assignment")):
            self.assertNotIn(f'#include "{owner}.hpp"', common)
            body = (OUT / "include" / (owner + ".hpp")).read_text()
            operators = body.rsplit("namespace Serialization {", 1)[1]
            name = owner.replace("/", "::") + "::" + nested
            for op in ("operator<<", "operator>>"):
                self.assertTrue(any(op in line and name in line for line in operators.splitlines()))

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

    @unittest.skipUnless((OUT / "free-functions.jsonl").exists(), "requires XP2 DWARF index")
    def test_shared_pointer_stream_friends(self):
        objects = OUT / "include/GameEffects/Objects"
        for name, operators in (("ArtifactExtraction", {"<<"}), ("UnitDeath", {"<<", ">>"})):
            header = (objects / (name + ".hpp")).read_text()
            friends = [line for line in header.splitlines() if "friend " in line
                       and f"std::shared_ptr<GameEffects::Objects::{name}>" in line]
            self.assertEqual({line.split("::operator")[1][:2] for line in friends}, operators)

    @unittest.skipUnless((OUT / "free-functions.jsonl").exists(), "requires XP2 DWARF index")
    def test_configuration_game_input_friend(self):
        header = (OUT / "include/GameCore/Configuration/Game/Instance.hpp").read_text()
        self.assertIn("friend ::Serialization::IStream & operator>>(::Serialization::IStream &, "
                      "GameCore::Configuration::Game::Instance &);", header)

    @unittest.skipUnless((OUT / "free-functions.jsonl").exists(), "requires XP2 DWARF index")
    def test_player_reader_can_load_the_embedded_starting_location(self):
        header = (OUT / "include/GameCore/Player/StartingValues.hpp").read_text()
        self.assertIn("friend ::Serialization::IStream & ::Serialization::operator>>("
                      "::Serialization::IStream &, GameCore::Player::Instance &);", header)
        self.assertNotIn("operator<<", header)
