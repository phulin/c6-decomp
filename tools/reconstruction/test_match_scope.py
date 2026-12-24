"""Scope decisions use XP2 evidence independently of the compiled project."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from match_scope import annotations, exclusions


class MatchScopeTest(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)

    def table(self, path, rows):
        path = self.root / path
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(rows)
        return path

    def test_missing_evidence_and_duplicate_addresses(self):
        self.assertEqual(annotations(self.root, []), {})
        rows = annotations(self.root, iter(["0x1", "0x2", "0x1"]))
        self.assertEqual(list(rows), ["0x1", "0x2"])
        for row in rows.values():
            self.assertEqual((row["scope"], row["implementation"]), ("unknown", "unknown"))

    def test_current_records_override_stale_family_and_implementation_labels(self):
        self.table("docs/functions/Game.tsv", "rva\tstatus\n0x1\timplemented\n0x2\tpartial\n")
        self.table("docs/functions/native/Game.tsv", "rva\tstatus\n0x2\timplemented\n")
        self.table("docs/scaffold_inventory.tsv", "rva\n0x1\n0x3\n")
        self.table("target/graph/classification.tsv",
                   "rva\tstatus\treason\tsymbol\n"
                   "0x1\tout-of-scope\tmap editor\tGameCore::WorldBuilder::Read()\n"
                   "0x2\timplemented\tsource\tGameCore::Read()\n"
                   "0x4\tlibrary code\truntime\tRuntime()\n"
                   "0x5\tout-of-scope\tcompiler startup\t_init\n")
        rows = annotations(self.root, ["0x1", "0x2", "0x3", "0x4", "0x5"])
        self.assertEqual([(r["scope"], r["implementation"]) for r in rows.values()],
                         [("in", "implemented"), ("in", "partial"), ("unknown", "pending"),
                          ("library", "unknown"), ("out", "unknown")])

    def test_defining_family_and_game_owned_specialization(self):
        aliases = {
            "0x1": ["std::__1::__function::__func<GameCore::Read()::$_1>::operator()()"],
            "0x2": ["Types::Vector<GameCore::Plot>::size() const"],
            "0x3": ["void ASL::StdLib::Sort::sort<GameCore::Plot*>(GameCore::Plot*)"],
            "0x4": ["FAutoVariable<GameCore::Plot>::Reset()"],
            "0x5": ["eastl::hash<GameCore::Trade::Vertex>::operator()(GameCore::Trade::Vertex const&) const"],
            "0x6": ["std::__1::vector<int> GameCore::Read(Types::Vector<int> const&)"],
            "0x7": ["std::swap<int>(int&, int&)", "GameCore::Swap(int&, int&)"],
        }
        self.table("docs/functions/Game.tsv", "rva\tstatus\n" +
                   "".join(f"{a}\timplemented\n" for a in aliases))
        self.table("docs/runtime_worklist.tsv", "rva\ttier\n0x1\tnpc-direct\n")
        rows = annotations(self.root, aliases)
        self.assertEqual([r["scope"] for r in rows.values()], ["library"] * 4 + ["in"] * 3)
        self.assertEqual({r["implementation"] for r in rows.values()}, {"implemented"})

    def test_enclosing_signature_and_recorded_parent(self):
        self.table("docs/functions/Game.tsv", "rva\tstatus\n0x1\timplemented\n0x5\tpartial\n")
        self.table("docs/scaffold_outside.tsv",
                   "rva\tdisposition\thome\n0x4\tlambda\tsrc/Game.cpp#0x1\n")
        self.table("docs/runtime_exclusions.tsv", "rva\tcategory\n0x7\tmajor-only\n")
        outer = "GameCore::AI::Tactical::Plan(int) const"
        rows = annotations(self.root, {
            "0x1": [outer],
            "0x2": [outer + "::$_1::operator()() const::{lambda(int)#1}::operator()(int) const"],
            "0x3": [outer + "::AttackInfo::AttackInfo(int)"],
            "0x4": [],
            "0x5": ["GameCore::Other()"],
            "0x6": ["GameCore::Other()"],
            "0x7": [outer + "::$_2::operator()() const"],
            "0x8": ["GameCore::Other()::$_0::operator()() const"],
        })
        for address in ("0x2", "0x3", "0x4"):
            self.assertEqual(rows[address], dict(scope="in", implementation="unknown", reason="helper of 0x1"))
        self.assertEqual(rows["0x7"]["scope"], "out")
        self.assertEqual(rows["0x8"]["scope"], "unknown")

    def test_settled_overrides_and_worklist_folded_entries(self):
        self.table("docs/functions/Game.tsv", "rva\tstatus\n0x4\timplemented\n")
        self.table("docs/runtime_worklist.tsv",
                   "rva\ttier\tfolded_rvas\trelated_rvas\n0x1\tlisteners\t0x2\t0x3\n")
        self.table("docs/runtime_exclusions.tsv", "rva\tcategory\n0x4\tmajor-only\n0x5\tdiagnostics\n")
        ledger = self.table("target/graph/pending_settled.tsv",
                            "rva\tscope\trule\n0x5\tin\treachable from gameplay\n0x6\tout\tlogging or debug output\n")
        self.assertEqual(list(exclusions(ledger)), [("0x6", "diagnostics")])
        rows = annotations(self.root, ["0x1", "0x2", "0x3", "0x4", "0x5", "0x6"])
        self.assertEqual([r["scope"] for r in rows.values()], ["in", "in", "unknown", "out", "in", "out"])
        self.assertEqual(rows["0x4"]["implementation"], "implemented")
        self.assertEqual(rows["0x5"]["implementation"], "pending")

    def test_unit_local_lua_copy_requires_all_triggers_excluded(self):
        self.table("docs/functions/Game.tsv", "rva\tstatus\n0x1\timplemented\n0x2\timplemented\n0x3\timplemented\n")
        self.table("docs/runtime_lua_helpers.tsv",
                   "rva\txp2_unit\ttype\tcallers\n"
                   "0x1\tCache.cpp\ti\t0xa 0xb\n0x2\tGame.cpp\ti\t0xb 0xc\n0x3\tOther.cpp\ti\t0xb 0xd\n")
        self.table("docs/runtime_exclusions.tsv", "rva\tcategory\n0xa\tui-script-host\n0xb\tui-script-host\n")
        self.table("target/graph/pending_settled.tsv", "rva\tscope\trule\n0xc\tin\treachable from gameplay\n")
        rows = annotations(self.root, ["0x1", "0x2", "0x3"])
        self.assertEqual([r["scope"] for r in rows.values()], ["out", "in", "in"])
        self.assertIn("Cache.cpp", rows["0x1"]["reason"])
        self.assertEqual(rows["0x1"]["implementation"], "implemented")

    def test_invalid_records_are_not_counted(self):
        self.table("docs/functions/Game.tsv", "rva\tstatus\n0x1\tunknown\n")
        with self.assertRaisesRegex(ValueError, "implementation status"):
            annotations(self.root, ["0x1"])
        self.table("target/graph/pending_settled.tsv", "rva\tscope\trule\n0x2\tunknown\tmissing evidence\n")
        with self.assertRaisesRegex(ValueError, "settled scope"):
            annotations(self.root, ["0x2"])


if __name__ == "__main__":
    unittest.main()
