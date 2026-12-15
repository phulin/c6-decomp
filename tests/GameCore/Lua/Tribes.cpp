#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "ConstructionFixture.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
using namespace Simulation;
namespace lua = GameCore::Lua;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "stack balance");
}
}

int main() {
    Test::ConstructionFixture f;
    f.gameplay.Initialize(1);
    f.processor.players[2].valid = f.processor.players[2].alive = true;
    f.config.slots[2].level = Initialization::barbarian;
    f.builder.players.try_emplace(2);
    f.plot.owner = -1;
    f.yields.players.slots[2] = {2, &f.viewer};
    f.defs.improvements = {{0x7000}};
    f.builder.definitions.resize(1);
    f.builder.definitions[0].camp = true;
    f.game.GetSignals().build = &f.builder;
    f.grants.types = {{.hash=5000, .base_moves=2, .combat=10}};
    f.grants.plot = [&](const auto&, const GameCore::Map::IInstance::Plot& plot) {
        const auto& tile = f.yields.plots.at(plot.index);
        return Initialization::PlacementPlot{.terrain=tile.terrain, .owner=tile.owner,
            .impassable=tile.impassable, .revealed=true, .water=tile.IsWater(f.defs)};
    };

    GameCore::Unit::Manager lifetime{f.cities};
    std::map<unsigned, NpcUnit> views;
    std::vector<NpcUnitDefinition> definitions{{"unit", {"spawn"}, 10}};
    NpcPlayer player{2, f.yields, definitions};
    player.BindUnits(lifetime, views);
    GameCore::Barbarian::Manager manager;
    manager.player = &player;
    manager.improvement = 0;
    manager.names = {{0}};
    manager.types.resize(1);
    manager.types[0].names = {0};
    manager.create_initial_units = false;

    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    lua::IBarbarianTribes::Push(L, &manager);
    lua_setfield(L, lua::detail::globals, "m");
    lua_pushinteger(L, f.p->index);
    lua_setfield(L, lua::detail::globals, "site");
    run(L, R"(
        assert(not pcall(m.CreateTribeOfType, {}, 0, site))
        assert(not pcall(m.CreateTribeUnits, 0, 'spawn', 1, site, 0))
        assert(not pcall(m.StartOperationWithCityTarget, nil, 0, 'order', 0, 42))
        assert(not pcall(m.CreateTribeOfType, m, 0, site))
    )");
    manager.BindCamps(f.builder);
    run(L, R"(
        assert(m:CreateTribeOfType(0, 999) == -1)
        assert(m:CreateTribeOfType(-1, -1) == -1)
        assert(m:CreateTribeUnits(0, 'spawn', 1, site, 0) == false)
        assert(m:StartOperationWithCityTarget(0, 'order', 0, 42) == false)
    )");
    check(!f.gameplay.calls && manager.tribes.empty(), "failed requests");
    run(L, R"(
        function one(...) assert(select('#', ...) == 1) return ... end
        assert(one(m:CreateTribeOfType('0', site, 'ignored')) == 0)
        assert(m:CreateTribeOfType(0, site) == -1)
    )");
    check(manager.tribes.size() == 1 && manager.tribes[0].camp == f.p->location &&
          f.plot.improvement == 0 && f.cities.plots[f.p->index].improvement_owner == 2 &&
          !manager.num_camps && f.gameplay.calls == 1 && f.gameplay.seed == 1103527590u,
          "explicit camp, no automatic placement, one name draw");
    run(L, R"(
        assert(m:CreateTribeUnits(0, nil, 1, site, 0) == false)
        assert(one(m:CreateTribeUnits('0', 'spawn', '1', -1, 0)) == true)
        assert(m:CreateTribeUnits(0, 'spawn', 1, site, 0) == false)
        assert(one(m:StartOperationWithCityTarget(0, 'order', '0', -2)) == false)
        assert(m:StartOperationWithCityTarget(0, 'order', 1, 42) == false)
        assert(m:StartOperationWithCityTarget(0, nil, 0, 42) == false)
        assert(one(m:StartOperationWithCityTarget(0, 'order', 0, '42')) == false)
    )");

    const auto* record = player.units.at(0)->record;
    check(player.units.size() == 1 && record && record->GetBarbarianTribeIndex() == 0 &&
          record->GetLocation() == f.p->location && lifetime.EditUnit({GameCore::PlayerTypes(2), record->id, GameCore::Player::ComponentID::UNIT}) == record &&
          f.gameplay.calls == 1 && f.gameplay.seed == 1103527590u && !f.map_rng.calls,
          "camp fallback, affiliation and occupancy");

    auto& actor = f.game.players[2];
    actor.id = 2;
    actor.game = &f.game;
    GameCore::AI::Control::Manager control;
    control.initialized = true;
    actor.ai_control = &control;
    GameCore::AI::BehaviorTree::Manager trees;
    actor.behavior_trees = &trees;
    GameCore::AI::Operation::OperationDef order;
    order.NameHash = int(GameCore::Utilities::MakeHash("order"));
    GameCore::AI::Military military;
    actor.military_ai = &military;
    military.bind(actor);
    military.addEvaluator(order);
    run(L, R"(
        assert(one(m:StartOperationWithCityTarget(0, 'order', 1, 42)) == false)
        assert(one(m:StartOperationWithCityTarget(0, 'order', 0, -2)) == false)
        assert(one(m:StartOperationWithCityTarget(0, 'order', 0, '42')) == true)
    )");
    const auto* op = military.GetOperation(0x10000);
    check(military.GetAllOperations().size() == 1 && op && int(op->GetEnemyPlayer()) == 0 &&
          op->GetTargetPoint() == f.city.GetLocation() && op->rallyPoint() == f.p->location,
          "Lua order targets the city and rallies at the camp");
    check(f.gameplay.calls == 1 && f.gameplay.seed == 1103527590u && !f.map_rng.calls,
          "city orders consume no RNG");
    military.Uninitialize();
    actor.military_ai = nullptr;
    actor.behavior_trees = nullptr;
    actor.ai_control = nullptr;
}
