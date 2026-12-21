import json
import unittest

from transform_history import transform as history
from port import ROOT, Skip
from transform import apply, source_body, worklist
from transform_game import transform as game
from transform_objects import transform as objects


class TransformTest(unittest.TestCase):
    def test_bounds_and_marker(self):
        prefix = b"// Linux XP2 RVA 0x123\n"
        text = prefix + b"void Foo::Run() { act(); }"
        ast = dict(start_byte=len(prefix), body_start_byte=text.index(b"{"),
                   body_end_byte=len(text), end_byte=len(text), rva=0x123)
        row = dict(rva="0x123", ast=[ast])
        self.assertEqual(source_body(row, text), "{ act(); }")
        for stale in (text[:-1], text.replace(b"0x123", b"0x456")):
            with self.assertRaises(Skip):
                source_body(row, stale)

    def test_unresolved_or_competing_rules(self):
        def valid(*args):
            return "valid", "{ return m_Player; }", []

        def invalid(*args):
            return "invalid", "{ return Simulation::player; }", []

        for rules in ((), (valid, valid), (invalid,)):
            with self.assertRaises(Skip):
                apply({}, "{}", (), rules)

    def test_guid_register_order_and_source_agreement(self):
        row = dict(owner="GameEffects::Objects::City", method="GetTypeId",
                   native=dict(type="GameEffects::ModifierObjectTypeId", params=[]))
        code = ("movabs rax,0x4d5f3ad18f769784", "movabs rdx,0x601797ef21c756a5", "ret")
        body = "{ return Simulation::Modifiers::Events::guid(0x4d5f3ad18f769784ULL, 0x601797ef21c756a5ULL); }"
        result = objects(row, body, code)
        self.assertIn("{0x8f769784, 0x3ad1, 0x4d5f, {0xa5, 0x56, 0xc7, 0x21, 0xef, 0x97, 0x17, 0x60}}", result[1])
        self.assertIsNone(objects(row, body.replace("a5ULL", "a6ULL"), code))
        self.assertIsNone(objects(row, body, (code[1], code[0], code[2])))
        self.assertIsNone(objects(row, body, code + ("ret",)))

    def test_queue(self):
        row = dict(owner="Game::World", method="Get", signature="exact", dependencies=["PlotCoord"],
                   instructions=31, indirect=2, status="skipped", reason="no-rule")
        queue = worklist({"0x1": dict(row, rva="0x1"), "0x2": dict(row, rva="0x2", status="staged"),
                          "0x3": dict(row, rva="0x3", reason="already-installed")})
        self.assertEqual(queue.splitlines()[1:], ["Game::World\tGet\t0x1\texact\t31\t2\tno-rule\tPlotCoord"])

    def test_owner_and_slot(self):
        row = dict(owner="GameEffects::Objects::City", method="GetPlayer", native=dict(params=[]))
        source = "{ return Simulation::Modifiers::Events::valid_player(*GetInitializer(), int(GetPlayerId())); }"
        code = ("push r14", "push rbx", "push rax", "mov rbx,rdi",
                "call 1 <GameCore::Context::Globals::GetPlayerManager()@plt>",
                "mov r14,rax", "add rbx,0x120", "mov rdi,rbx",
                "call 2 <GameCore::Player::ComponentID::GetOwner() const@plt>",
                "mov rdi,r14", "mov esi,eax", "add rsp,0x8", "pop rbx", "pop r14",
                "jmp 3 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>")
        self.assertIn("GetValidPlayer(m_City.GetOwner())", objects(row, source, code)[1])
        for before, after in (("0x120", "0x128"), ("GetValidPlayer", "EditValidPlayer"),
                              ("GetOwner", "GetID")):
            self.assertIsNone(objects(row, source, tuple(s.replace(before, after) for s in code)))
        self.assertIsNone(objects(row, source, code + ("call rax",)))

    @unittest.skipUnless((ROOT / "target/classes/assembly.json").is_file() and
                         (ROOT / "target/reconstruction/types.jsonl").is_file(), "requires XP2 evidence")
    def test_history_subscription(self):
        folder = ROOT / "target/classes"
        row = dict(owner="GameCore::Game::History::CityBuiltMomentDispatcher", method="Initialize", rva="0x29e3ef0")
        start, size = json.loads((folder / "assembly.json").read_text())["index"][row["rva"]]
        with (folder / "assembly.txt").open("rb") as listing:
            listing.seek(start)
            code = tuple(" ".join(line.split(": ", 1)[1].split())
                         for line in listing.read(size).decode().splitlines())
        source = "{ if (game.game_attached) Listen(game.GetSignals().city_built, callback); return true; }"
        result = history(row, source, code)
        self.assertIn("game->GetSignals().OnCityBuilt", result[1])
        self.assertIn("Message::Slot(this, &CityBuiltMomentDispatcher::OnSignal)", result[1])
        for before, after in (("0x288", "0x289"), ("0x21", "0x19"), ("je ", "jne "),
                              ("EditGame", "GetGame"), ("CityBuiltMomentDispatcher", "OtherDispatcher")):
            self.assertIsNone(history(row, source, tuple(s.replace(before, after) for s in code)))

    def test_versioned_quest(self):
        row = dict(owner="GameCore::Quests::Logic::TrainUnitType", method="WriteParameterData")
        source = ("{ Simulation::MessageStream::Write(out.bytes, 1); "
                  "Serialization::WriteIndexToHash(out.bytes, data.m_iPrimaryParameter, "
                  "Definitions::GetUnitDefinitions()); }")
        code = ("mov DWORD PTR [rsp+0xc],0x1",
                "call 1 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>",
                "mov ebp,DWORD PTR [r14+0x1c]",
                "call 2 <GameCore::Definitions::GetUnitDefinitions()@plt>",
                "call 3 <void Serialization::WriteIndexToHash<GameCore::Definition::"
                "DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, "
                "unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>")
        _, body, _ = game(row, source, code)
        self.assertIn("out << 1;", body)
        self.assertNotIn(".bytes", body)
        self.assertIsNone(game(row, source.replace("UnitDefinitions", "DistrictDefinitions"), code))
        self.assertIsNone(game(row, source, code[1:]))


if __name__ == "__main__":
    unittest.main()
