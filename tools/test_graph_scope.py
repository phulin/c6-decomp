"""Run with python3 tools/test_graph_scope.py."""
import unittest
from unittest.mock import patch

import graph_scope


class ImplementationWork(unittest.TestCase):
    def test_presentation_only_bodies(self):
        espionage = "GameCore::Rules::Espionage::Instance::"
        for symbol in ("GameCore::Tuner::Manager::Initialize()",
                       espionage + "BuildOperationConfirmationText(GameCore::UnitOperationTypes)"):
            self.assertEqual(graph_scope.role(symbol, 96, "review"), "output")
            self.assertFalse(graph_scope.boundary(symbol))
        self.assertEqual(graph_scope.role(espionage + "GetResultsArray()", 96, "review"), "other-body")

    def test_closures_and_overloads(self):
        names = dict(a="F(int)", b="F(float)", c="F(int)::$_0::operator()()",
                     d="F(int)::{lambda()#2}::operator()()", e="F(float)::$_1",
                     f="G()", g="G()", h="G()::$_0", i="known helper", j="library")
        roles = dict.fromkeys(names, "behavior")
        roles["j"] = "library"
        data = {
            "scaffold_outside": [dict(rva="i", home="src/test.cpp#b", disposition="lambda")],
            "symbols": [dict(rva=a, symbol=s) for a, s in names.items()],
        }
        with patch.object(graph_scope, "read", side_effect=lambda name, *args: data[name]), \
                patch.object(graph_scope, "table") as table:
            result = graph_scope.implementation_work(
                names, roles, {"b": "partial"}, set("acij"), set("de"), set("hj"))
        self.assertEqual(result["stock"], dict(selected=3, closures=2, pending=1, partial_parents=1))
        self.assertEqual(result["broader"], dict(selected=6, closures=4, pending=2, partial_parents=1))
        owners = {row[1]: row[3] for row in table.call_args.args[2]}
        self.assertEqual(owners, dict(a="a", c="a", d="a", e="b", h="h", i="b"))


if __name__ == "__main__":
    unittest.main()
