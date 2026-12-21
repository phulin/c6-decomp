import unittest

from port import Skip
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
