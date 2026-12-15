#include "Serialization/MilitaryStream.hpp"

#include "ConstructionFixture.hpp"
#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Serialization/MessageStream.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace GameCore::AI {
struct MilitaryTest {
    static auto& defenses(Military& m) { return m.m_civDefense; }
    static auto& preferences(Military& m) { return m.m_modifiedUnitPreferences; }
    static auto& operations(Military& m) { return m.m_activeOperations; }
    static auto& quotas(Military& m) { return m.m_currentOperationTypes; }
};
}

namespace {
using namespace GameCore::AI;
using GameCore::PlayerTypes;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Actor {
    Simulation::Test::ConstructionFixture& world;
    GameCore::Player::Instance& player;
    Control::Manager control;
    BehaviorTree::Manager trees;
    Military military;

    Actor(Simulation::Test::ConstructionFixture& w, int id) : world(w), player(w.game.players[id]) {
        auto& slot = w.config.slots[id];
        slot.level = id == 63 ? Simulation::Initialization::barbarian :
                     id == 62 ? Simulation::Initialization::free_cities : Simulation::Religion::minor_level;
        slot.leader = GameCore::Utilities::MakeHash(id == 62 ? "LEADER_FREE_CITIES" : "LEADER_MINOR_CIV_GENEVA");
        w.game.turn_state(id).valid = true;
        player.id = id;
        player.game = &w.game;
        player.ever_alive = true;
        player.difficulty = 0;
        player.player_signals = std::make_unique<GameCore::Player::Signals>();
        player.ai_control = &control;
        player.behavior_trees = &trees;
        player.military_ai = &military;
        trees.grants = &w.grants;
    }

    ~Actor() {
        military.Uninitialize();
        trees.Uninitialize();
        control.Uninitialize();
        player.military_ai = nullptr;
    }

    std::string save() {
        std::ostringstream out;
        Serialization::OStream stream{out, world.defs, {}};
        check(&(stream << military) == &stream, "military writer identity");
        return out.str();
    }

    void load(const std::string& bytes) {
        std::istringstream in(bytes + "!");
        Serialization::IStream stream{in, world.defs, {}};
        check(&(stream >> military) == &stream && in.get() == '!', "military reader boundary");
    }
};

void synthetic(Simulation::Test::ConstructionFixture& world) {
    Actor actor(world, 17);
    auto& m = actor.military;
    auto& p = actor.player;
    actor.control.Initialize(&p);
    actor.trees.Initialize(&p);
    m.Initialize(&p);
    m.AllowUnitConstruction(false);
    m.PrepareForWarWith(PlayerTypes{4}, true);
    auto& tree = actor.trees.install(0x30002, "Defense", 0, Control::ControlPriority{2});
    const auto controller = tree.GetControlId();
    auto& op = m.install(0x70004, p);
    op.editTreeManagerId() = tree.GetTreeId();
    op.editTreeControlId() = controller;
    auto& d = op.editOpDefinition();
    d.OpName = "Defense";
    d.EnemyType = "WAR";
    d.ActiveEmergency = "Aid";
    d.TargetLuaScript = "Target";
    d.MinOddsOfSuccess = 0.375f;
    d.OpType = 0;
    auto& requirement = d.Teams.emplace_back().Requirements.emplace_back();
    requirement.MinPercentage = 0.25f;
    requirement.UnitTagHash = -17;
    op.InitializeTeamDefs();
    auto& team = op.editTeams()[0];
    team.m_memberStorage = {{0x90001, 0x10003}, {}};
    team.m_memberStorageLocation = {{2, 7}, {3, 8}};
    team.m_endangeredMembers = {0x90001};
    team.m_localEnemyStrength = 137;
    team.m_teamMembers = {0x90001, 0x10003};
    team.m_newTeamMembers = {0x10003};
    team.m_opPositions[3] = {8, 9};
    op.editTarget().Location = {2, 3};
    op.editTarget().Enemy = PlayerTypes{4};
    op.editTarget().TargetId.Set(PlayerTypes{4}, 0x50002, GameCore::Player::ComponentID::CITY);
    op.editBackupTarget().Location = {11, 3};
    op.editOpStrength() = 450;
    op.editCurrentCombatStrength() = -32;
    op.ForceReadiness();
    op.SetWarReady(true);
    op.ForceTargetSwitch();
    op.SetIsEmergency(true);
    MilitaryTest::quotas(m)[0] = 1;
    m.pseudoYieldPreferences()[0] = GameCore::FixedPoint::FromRaw(-72);
    auto& slots = MilitaryTest::operations(m);
    slots.Generation() = 0x90000;
    slots.RestoreFreeIndices(std::vector<unsigned>{6, 3, 2, 1, 0, 5, 7});

    std::stringstream input;
    for (int value : {1, 17, 2, 12, 3, 1, 2, 1, 0x90001, 2, 7, 1, -1, 3, 8})
        Simulation::MessageStream::Write(input, value);
    Serialization::IStream read{input, world.defs, {}};
    MilitaryDefense::Assignment initial;
    MilitaryDefense::Assignment moved(std::move(initial));
    std::ostringstream emptyAssignment;
    Serialization::OStream assignmentStream{emptyAssignment, world.defs, {}};
    assignmentStream << moved;
    std::ostringstream defaults;
    for (int field : {1, -1, -9999, -9999}) Simulation::MessageStream::Write(defaults, field);
    check(defaults.str() == emptyAssignment.str(), "default and moved assignment use invalid unit and plot");
    auto& defense = MilitaryTest::defenses(m).emplace_back();
    read >> defense;
    std::ostringstream output;
    Serialization::OStream write{output, world.defs, {}};
    write << defense;
    check(output.str() == input.str() && defense.GetId() == 12 &&
          defense.IsType(MilitaryDefense::DefenseType::CHOKE), "defense assignments");

    const auto expected = actor.save();
    m.GetAllowedOperationTypes()[0] = 99;
    MilitaryTest::preferences(m)[0] = GameCore::FixedPoint{8};
    const auto changed = actor.save();
    check(changed != expected, "nondefault preference and quota");
    for (int i = 0; i < 2; ++i) {
        tree.editOperationId() = UINT32_MAX;
        actor.load(changed);
        check(actor.save() == expected, "recompute limits and read promotion keys through pseudo yields");
        auto* loaded = m.GetOperationForTree(controller);
        check(loaded && loaded == m.EditOperation(0x70004) && !m.GetOperation(0x80004) &&
              !m.GetOperationForTree(UINT32_MAX) && !m.GetOperationForTree(controller + 0x10000),
              "exact operation and controller generations");
        check(loaded->IsActive() && loaded->IsReady() && loaded->IsWarReady() &&
              loaded->GetOwner() == &p && loaded->GetCombatStrength() == 450 &&
              loaded->GetOpDef().Teams[0].Requirements[0].MinPercentage == 0.25f &&
              loaded->teams()[0].m_player == &p && loaded->teams()[0].m_teamDef == &loaded->GetOpDef().Teams[0] &&
              tree.GetOperation() == loaded && !tree.markedForDestroy(), "rebind live operation, team and tree");
        check(m.IsActivelyTargeting({2, 3}) && m.IsPreparingForWarWith(PlayerTypes{4}) &&
              !m.CanConstructUnits() && m.PseudoYieldBonus(GameCore::PseudoYieldTypes{0}).raw == -72 &&
              m.archive().GetID() == 0x370011 && m.archive().header.m_priority == 4 &&
              MilitaryTest::quotas(m)[0] == 1 && slots.NextID() == 0xa0006, "restored decisions and allocator");
    }
    m.EndOperation(0x70004);
    check(tree.markedForDestroy() && slots.empty() && slots.NextID() == 0xa0004 &&
          MilitaryTest::quotas(m)[0] == 0, "retire restored operation and recycle its slot");
    const auto empty = actor.save();
    actor.load(empty);
    check(actor.save() == empty && slots.NextID() == 0xa0004, "empty operation pool retains allocation order");
    for (auto bad : {expected.substr(0, expected.size() / 3), expected.substr(0, expected.size() - 3),
                     std::string(4, '\0') + expected.substr(4)}) {
        bool rejected = false;
        try { actor.load(bad); }
        catch (const std::exception&) { rejected = true; }
        check(rejected, "invalid military input");
        actor.load(empty);
    }
}

void captured(Simulation::Test::ConstructionFixture& world) {
    Serialization::IStream input{std::cin, world.defs, {}};
    Serialization::OStream output{std::cout, world.defs, {}};
    for (int id : {17, 62, 63}) {
        Actor actor(world, id);
        auto& m = actor.military;
        auto& control = actor.control;
        for (int load = 0; load < 2; ++load) {
            control.Read(input);
            input >> m;
            control.InitializePostLoad();
            const auto& slots = m.GetAllOperations();
            check(m.boundTo(actor.player) && control.owner == &actor.player &&
                  slots.size() == (id == 17 ? 1u : id == 62 ? 8u : 28u), "captured operation count");
            check(slots.Generation() == (id == 17 ? 0x110000u : id == 62 ? 0x250000u : 0x560000u) &&
                  slots.FirstFree() == (id == 17 ? 1u : id == 62 ? 7u : 28u), "captured generation and free head");
            check(MilitaryTest::defenses(m).size() == (id == 17 ? 16u : id == 62 ? 190u : 0u),
                  "captured defenses");
            for (const auto& op : slots) {
                check(op.GetOwner() == &actor.player && m.GetOperationForTree(op.GetTreeControlId()) == &op &&
                      m.GetOperation(op.GetControlId()) == &op && op.IsActive() &&
                      m.IsActivelyTargeting(op.GetTargetPoint()), "captured controller lookup and targeting");
                check(op.teams().size() == 1 && op.teams()[0].m_player == &actor.player &&
                      op.teams()[0].m_teamDef == &op.GetOpDef().Teams[0], "captured team links");
            }
            control.Write(output);
            output << m;
            const auto first = (*slots.begin()).GetControlId();
            m.EndOperation(first);
            check(!m.GetOperation(first) && slots.FirstFree() == 0, "release restored slot zero");
        }
    }
    check(std::cin.peek() == EOF, "captured stream end");
}
} // namespace

int main(int argc, char** argv) {
    sqlite3* raw = nullptr;
    const bool archive = argc == 2;
    check(sqlite3_open_v2(archive ? argv[1] : ":memory:", &raw,
                          archive ? 1 : 6,
                          nullptr) == 0, "open military catalog");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(raw, &sqlite3_close);
    if (!archive) check(sqlite3_exec(raw, R"(
        CREATE TABLE TypeProperties(Type, Name, Value);
        CREATE TABLE AiOperationTypes(OperationType, Value);
        INSERT INTO AiOperationTypes VALUES ('OP_DEFENSE', 0);
        CREATE TABLE UnitPromotionClasses(PromotionClassType, Name);
        INSERT INTO UnitPromotionClasses VALUES ('PROMOTION_CLASS_RECON','Recon');
        CREATE TABLE PseudoYields(PseudoYieldType, DefaultValue);
        INSERT INTO PseudoYields VALUES ('PSEUDOYIELD_UNIT_COMBAT', 0);
    )", nullptr, nullptr, nullptr) == 0, "seed military catalog");
    auto world = std::make_unique<Simulation::Test::ConstructionFixture>();
    auto live = std::make_unique<Simulation::Test::DefinitionContext>(world->game);
    auto& context = live->context;
    context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    context.m_pkDefinitions->Initialize(context.GetGameplayDatabase());
    GameCore::Game::Instance active;
    active.global_ai = &live->global_ai;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    if (archive) live->global_ai.Initialize();
    const auto seed = world->gameplay.GetSeed();
    if (archive) captured(*world);
    else synthetic(*world);
    check(world->gameplay.GetSeed() == seed && !world->gameplay.calls && !world->map_rng.calls, "military load RNG");
    if (archive) live->global_ai.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentGame = nullptr;
}
