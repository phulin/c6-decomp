from pathlib import Path
import unittest
from unittest.mock import patch
from tempfile import TemporaryDirectory

from effect_coverage import xml_rules
from runtime_worklist import behavior, enclosing, expand, homes, split_method, tier, TIERS


class RuntimeWorklist(unittest.TestCase):
    def test_behavior_filter(self):
        owner = "GameEffects::Requirements::PlotWonderEra"
        for method in ("PlotRequirement_OnInitialize", "OnBuildingPillageChanged", "TestPlot"):
            self.assertEqual(behavior(f"{owner}::{method}()"), (owner, method))
        for method in ("PlotWonderEra", "~PlotWonderEra", "GetEffectNameTextKey", "GetTypeName",
                       "OnInitialize()::$_4::operator"):
            self.assertIsNone(behavior(f"{owner}::{method}()"))
        self.assertIsNone(behavior("GameEffects::Effects::DiplomacyAgendaHorseLord::Apply()"))

    def test_xml_evidence(self):
        with TemporaryDirectory() as d:
            path = Path(d) / "DLC/p/data"
            path.mkdir(parents=True)
            (path / "test.xml").write_text("""<GameInfo>
                <Requirements><Row RequirementId="R" RequirementType="CHECK"/></Requirements>
                <RequirementArguments><Row RequirementId="R" Name="CollectionType" Value="PLAYERS"/>
                    <Row RequirementId="R" Name="Other" Value="SKIP"/></RequirementArguments>
                <DynamicModifiers><Row ModifierType="T"><EffectType>GRANT</EffectType></Row>
                    <Row ModifierType="unused" EffectType="SKIP"/></DynamicModifiers>
                <Modifiers><Row ModifierId="M" ModifierType="T"/></Modifiers>
            </GameInfo>""")
            with patch("effect_coverage.IMAGE", Path(d) / "test.so"):
                self.assertEqual({r[:3] for r in xml_rules()},
                                 {("CHECK", "R", ""), ("PLAYERS", "R", ""), ("GRANT", "M", "T")})

    def test_dlc_uses_base_modifier(self):
        with TemporaryDirectory() as d:
            base = Path(d) / "Base/assets/gameplay/data"
            dlc = Path(d) / "DLC/test/data"
            base.mkdir(parents=True)
            dlc.mkdir(parents=True)
            (base / "modifiers.xml").write_text("""<GameInfo>
                <DynamicModifiers><Row ModifierType="T" EffectType="E"/></DynamicModifiers>
                <Modifiers><Row ModifierId="base" ModifierType="T"/></Modifiers></GameInfo>""")
            (dlc / "use.xml").write_text("""<GameInfo><Modifiers>
                <Row ModifierID="dlc" ModifierType="T"/></Modifiers></GameInfo>""")
            with patch("effect_coverage.IMAGE", Path(d) / "test.so"):
                self.assertEqual(list(xml_rules()),
                                 [("E", "dlc", "T", "test/data/use.xml", "Base/assets/gameplay/data/modifiers.xml")])

    def test_enclosing_requires_unique_overload(self):
        scope = {"a": {"symbol": "C::f(int) const::$_0::operator()()"},
                 "b": {"symbol": "C::f(float)::{lambda(int)#1}::operator()(int)"},
                 "c": {"symbol": "C::g()::Local::Local()"}}
        symbols = [{"symbol": "C::f(int) const", "rva": "x"},
                   {"symbol": "C::f(float)", "rva": "y"}, {"symbol": "C::f(float)", "rva": "z"},
                   {"symbol": "C::g()", "rva": "p"}]
        self.assertEqual(enclosing(scope, set(scope), [], symbols), {"a": "x", "c": "p"})

    def test_distinct_paths_and_folded_evidence(self):
        scope = {"a": {"symbol": "AI::Tree::Update()"},
                 "b": {"symbol": "AI::Tree::Update()::$_0::operator()()"},
                 "c": {"symbol": "C::g()"}, "d": {"symbol": "C::f()"},
                 "e": {"symbol": "C::h()"}, "f": {"symbol": "C::k()"}}
        def edge(a, scenario, tier):
            return dict(rva=a, scenario=scenario, tier=tier, screened="1", role="other-body",
                        root="r", path="r " + a, depth="1")
        inputs = {
            "symbols": [dict(rva="a", **scope["a"])],
            "npc_policy": [edge("a", "combined", "stack"), edge("a", "city-state", "stack"),
                           edge("b", "combined", "direct"), edge("b", "barbarian", "direct"),
                           edge("c", "listeners", "virtual"), edge("e", "listeners", "direct")],
            "npc_roots": [dict(rva="r", scenario=k, evidence="root") for k in ("combined", "listeners")],
            "lua_review": [dict(rva="a", mode="all", role="other-body", path="r a", depth="1")],
            "sampling": [dict(rva="d", candidate="1", finding="check"),
                         dict(rva="f", candidate="0", skip="1")],
            "unvisited": [dict(rva="f", role="other-body", category="behavior-review")],
        }
        work = {}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            details = expand(work, scope, {"e"})
        self.assertEqual({a: row[0] for a, row in work.items()},
                         {"a": "npc-direct", "c": "listeners", "d": "sample"})
        self.assertEqual(details["a"][:4], ("direct", "stack", "", "all"))
        self.assertEqual(details["a"][6], "b")
        self.assertEqual(len(audit.call_args.args[-1]), 6)

    def test_npc_logging_can_mutate_state(self):
        scope = {"0x20f5870": {"symbol": "GameCore::AI::MayhemTracker::LogCapture()"},
                 "0x20601d0": {"symbol": "GameCore::AI::LogIt()"}}
        inputs = {
            "npc_policy": [dict(rva=a, scenario="listeners", tier="virtual", screened="1",
                                role="other-body", root="r", path="r " + a, depth="1") for a in scope],
            "npc_roots": [dict(rva="r", scenario="listeners", evidence="root")],
        }
        work = {}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            expand(work, scope, set())
        self.assertEqual(set(work), {"0x20f5870"})
        self.assertEqual(audit.call_args.args[-1][0][2], "npc-diagnostic")

    def test_template_names(self):
        self.assertEqual(split_method("unsigned long A::B::Get<T::Container<T::Item> >(int) const"),
                         ("A::B", "Get<T::Container<T::Item> >"))
        self.assertEqual(split_method("A::Vector<T::Item>& A::Queue<T::Item, 4>::Pop()"),
                         ("A::Queue<T::Item, 4>", "Pop"))

    def test_expansion_strength_overlap_and_helpers(self):
        scope = {"a": {"symbol": "A::f()"}, "b": {"symbol": "A::f()::$_1::operator()()"},
                 "c": {"symbol": "B::f()"}, "d": {"symbol": "B::g()"},
                 "e": {"symbol": "B::h()"}}
        def path(a, family, confidence):
            return dict(rva=a, root="r", depth="1", path="r " + a, role="other-body",
                        family=family, confidence=confidence, evidence="direct", cause="outside")
        inputs = {
            "symbols": [dict(rva="a", **scope["a"])],
            "sampling_expansion": [path("a", "team", "review"), path("b", "city", "conditional"),
                                   path("c", "team", "review"), path("d", "player", "review"),
                                   path("e", "queue", "stock-path")],
            "unvisited": [dict(rva="a", role="other-body", category="behavior-review")],
            "lua_review": [dict(rva="c", mode="all", path="c", depth="0", role="game-access")],
        }
        work = {"d": ("dlc",)}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            details = expand(work, scope, set())
        self.assertEqual({a: row[0] for a, row in work.items()},
                         {"a": "class-conditional", "c": "class-review", "d": "dlc",
                          "e": "class-stock-path"})
        self.assertEqual(work["a"][6], "direct / r b")
        self.assertEqual(details["a"][8:10], ("city,team", "conditional"))
        self.assertEqual(details["c"][3], "all")
        self.assertEqual(details["d"][8], "player")
        self.assertEqual(sum(r[-1] for r in audit.call_args.args[-1]), 5)

    def test_nested_homes(self):
        with TemporaryDirectory() as d, patch("runtime_worklist.ROOT", Path(d)):
            for folder, kind in (("src", "pending"), ("tests", "test")):
                path = Path(d) / folder / "npc/tree.cpp"
                path.parent.mkdir(parents=True)
                path.write_text(f"  // XP2 {kind} 0xa\n")
            self.assertEqual(homes({"0xa"}, {}), {"0xa": ("src/npc/tree.cpp", "tests/npc/tree.cpp", "pending")})
            with self.assertRaisesRegex(ValueError, "mixed scaffold"):
                homes({"0xa"}, {"0xa": set()})
            path.write_text("")
            with self.assertRaisesRegex(ValueError, "incomplete"):
                homes({"0xa"}, {})

    def test_partial_homes(self):
        with TemporaryDirectory() as d, patch("runtime_worklist.ROOT", Path(d)):
            for folder in ("src", "include", "tests"):
                (Path(d) / folder).mkdir()
            (Path(d) / "src/control.cpp").write_text("// Linux XP2 RVA 0xA, 0xb\nvoid control() {}\n")
            (Path(d) / "include/tree.hpp").write_text("// Linux XP2 RVA 0xc\ninline void update() {}\n")
            (Path(d) / "tests/tree.cpp").write_text("void Control() {}\n")
            partials = {"0xa": {"tests/tree.cpp Control"}, "0xc": {"tests/missing.cpp Update"},
                        "0xd": {"tests/tree.cpp Control"}}
            # The tag alone (b) and the record alone (d) cannot establish a partial home.
            self.assertEqual(homes({"0xa", "0xb", "0xc", "0xd"}, partials), {
                "0xa": ("src/control.cpp", "tests/tree.cpp", "partial"),
                "0xc": ("include/tree.hpp", "", "partial"),
            })
            (Path(d) / "src/other.cpp").write_text("// Linux XP2 RVA 0xa\nvoid other() {}\n")
            with self.assertRaisesRegex(ValueError, "ambiguous partial definition"):
                homes({"0xa"}, partials)

    def test_usage_ranking(self):
        files = ["portugal/data/portugal_leaders.xml", "expansion1/data/x.xml",
                 "portugal/data/portugal_gameeffects_mode.xml", "nubiascenario/data/x.xml"]
        self.assertEqual(tuple(map(tier, files)), TIERS[1:])


if __name__ == "__main__":
    unittest.main()
