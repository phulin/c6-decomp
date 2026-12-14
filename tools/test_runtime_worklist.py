from pathlib import Path
import unittest
from unittest.mock import patch
from tempfile import TemporaryDirectory

from effect_coverage import xml_rules
from runtime_worklist import behavior, tier, TIERS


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

    def test_usage_ranking(self):
        files = ["portugal/data/portugal_leaders.xml", "expansion1/data/x.xml",
                 "portugal/data/portugal_gameeffects_mode.xml", "nubiascenario/data/x.xml"]
        self.assertEqual(tuple(map(tier, files)), TIERS[1:])


if __name__ == "__main__":
    unittest.main()
