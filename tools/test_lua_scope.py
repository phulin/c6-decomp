import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from lua_scope import BINDING, matches, script_calls


class LuaScope(unittest.TestCase):
    def test_live_interfaces(self):
        for prefix in ("", "XP1::", "XP2::"):
            name = "GameCore::Lua::" + prefix + "IPlayer::lGetID(lua_State*)"
            self.assertEqual(BINDING.fullmatch(name).groups(), ("Player", "GetID"))
        self.assertIsNone(BINDING.fullmatch("GameCore::Cache::Lua::IPlayer::lGetID(lua_State*)"))

    def test_chained_and_ambiguous_names(self):
        with TemporaryDirectory() as d:
            f = Path(d) / "example.lua"
            f.write_text("Game.GetEras():GetCurrentEra() -- p:GetID()\nPlot.GetX()")
            calls = list(script_calls([f]))
        self.assertEqual(calls, [(f, 1, "Game", "GetEras"), (f, 1, "", "GetCurrentEra"), (f, 2, "Plot", "GetX")])
        methods = {"a": ("Game", "GetEras"), "b": ("MapPlot", "GetX"), "c": ("City", "GetX")}
        self.assertEqual(matches(methods, {(o, n) for _, _, o, n in calls}), {"a", "b"})
        self.assertEqual(matches(methods, {("", "GetX")}), {"b", "c"})


if __name__ == "__main__":
    unittest.main()
