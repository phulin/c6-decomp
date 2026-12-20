#include "GameCoreLock.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Cache/Trade/Manager.hpp"
#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/XP2/IPlayerTrade.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Map/Fixture.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
namespace lua = GameCore::Lua;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "stack balance");
}

void tradeQueries() {
    Fixture f;
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    auto congress = GameCore::Congress::Manager::CreateComponent();
    auto& session = *congress;
    session.favor_per_partner = 3;
    Components::Context parent;
    Components::Game registry{parent, {}};
    f.game.components = &registry;
    registry.trade_index = registry.GetComponentCount();
    registry.AddComponent(GameCore::Trade::Manager::CreateComponent(f.map), "TradeManager");
    auto& manager = *GameCore::Trade::Manager::Edit(registry);
    session.routes = &manager;
    registry.congress_index = registry.GetComponentCount();
    registry.AddComponent(std::move(congress), "WorldCongress");

    constexpr Trade::CityID home{0, 7}, foreign{1, 7};
    manager.yield_count = 3;
    manager.gold = 2;
    manager.base_range = 8;
    manager.cities = {{home, 0}, {foreign, 4}};
    for (auto& city : manager.cities) city.m_vbConstructedTradingPosts.resize(2);
    for (int id : {0, 1}) {
        auto& p = manager.players[id];
        p.Initialize(id, true, {3, 0, 0});
        p.capacity = 1;
        p.met.insert(1 - id);
        p.units = {{{id, 262147}, id * 4}};
        p.revealed = {0, 1, 2, 3, 4};
    }
    manager.graph.AddPathToCity(home, foreign, {0, 1, 2, 3, 4});
    manager.graph.AddPathToCity(foreign, home, {4, 3, 2, 1, 0});
    manager.cities[1].districts[1] = 2;
    manager.district_rows = {{1, 2, 0, 0, 1.25f}};
    auto& player = manager.players.at(0);
    player.rates.flat[1].raw = 40;
    player.rates.path_tile[2].raw = -47;
    manager.cities[1].m_axFlatYieldBonusFromOthers[1].raw = -20;

    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    luaL_openlibs(L);
    host.Bind(L);
    const auto draws = f.gameplay.calls;
    GameCore::Player::CityID from, to;
    for (int v : {0, 65537, -1, -2, 11}) lua_pushinteger(L, v);
    check(!lua::GetOriginAndDestination(L, 2, from, to) && from.GetPlayer() == GameCore::PlayerTypes(-1), "short pair");
    lua_pushnil(L);
    check(lua::GetOriginAndDestination(L, 2, from, to) && from.GetPlayer() == GameCore::PlayerTypes(1) &&
          from.GetID() == UINT32_MAX && to.GetPlayer() == GameCore::PlayerTypes(-2) && to.GetID() == 11, "city ID widths");
    lua_settop(L, 0);
    lua::PushVector(L, {16777217, -1});
    lua_setfield(L, lua::detail::globals, "values");
    lua::ITradeManager::Push(L, &manager);
    lua_setfield(L, lua::detail::globals, "m");
    lua::XP2::IPlayerTrade::Register(L);
    lua::IPlayerTrade::Push(L, &player);
    lua_setfield(L, lua::detail::globals, "p");
    run(L, R"(
        assert(values[1] == 65536 and values[2] == -1/256 and not values[0])
        assert(not pcall(m.CanStartRoute, p) and not pcall(p.CountOutgoingRoutes, m))
        assert(p:GetOutgoingRouteCapacity() == 1 and p:CountOutgoingRoutes() == 0)
        assert(p:CalcFavorPerTurnFromTradePartners() == 0)
        assert(m:CanStartRoute(0,7,1,7) == false and m:CanStartRouteWithResource(0,7,1,7) == false)
        assert(m:CanStartRoute("0",7,1,7,nil) and m:CanStartRouteWithResource(0,7,1,7,-1))
        assert(not m:CanStartRouteWithResource(0,7,1,7,0))
        for _,side in ipairs{"Origin","Destination"} do
            for _,source in ipairs{"PotentialRoute","AttachingResource","Path","Modifiers"} do
                local scalar = m["Calculate"..side.."YieldFrom"..source]
                local batch = m["Calculate"..side.."YieldsFrom"..source]
                assert(scalar(m,0,7,1,7) == 0 and next(batch(m,0,7,1,7)) == nil)
                local a = batch(m,0,7,1,7,-1)
                assert(#a == 3 and a[0] == nil and a[4] == nil)
                for i=0,2 do assert(a[i+1] == scalar(m,0,7,1,7,i,-1)) end
                if source == "AttachingResource" or (side == "Destination" and source ~= "Modifiers") then
                    assert(a[1] == 0 and a[2] == 0 and a[3] == 0)
                end
            end
        end
        assert(m:CalculateOriginYieldFromPotentialRoute(0,7,1,7,2) == 2.5)
        assert(m:CalculateOriginYieldFromPath(0,7,1,7,2) < 0)
        assert(m:CalculateOriginYieldFromModifiers(0,7,1,7,1,-1) == 40/256)
        assert(m:CalculateDestinationYieldFromModifiers(0,7,1,7,1,-1) == -20/256)
        assert(m:CalculateYieldFromOutgoingRoutes(0,7,1) == 0)
    )");
    Simulation::Test::LockedEngine engine;
    GameCore::Cache::Trade::Manager cache;
    cache.Bind(registry);
    const auto homePlayer = GameCore::PlayerTypes(0), awayPlayer = GameCore::PlayerTypes(1);
    const auto yield = GameCore::YieldTypes(1), all = GameCore::YieldTypes(-1);
    const auto resource = GameCore::ResourceTypes(-1);
    const auto religion = GameCore::ReligionTypes(1);
    Trade::Amounts amounts;
    check(cache.CanStartRoute(homePlayer, 7, awayPlayer, 7, false) ==
          manager.CanStartRoute(home, foreign, false), "CanStartRoute");
    check(cache.CanStartRouteWithResource(homePlayer, 7, awayPlayer, 7, resource) ==
          manager.CanStartRouteWithResource(home, foreign, -1), "CanStartRouteWithResource");
    check(cache.IsRouteAllowed(homePlayer, 7, awayPlayer, 7, false) ==
          manager.IsRouteAllowed(home, foreign, false), "IsRouteAllowed");
    check(cache.CalculateOriginYieldFromPotentialRoute(homePlayer, 7, awayPlayer, 7, yield) ==
          manager.CalculateOriginYieldFromPotentialRoute(home, foreign, 1), "CalculateOriginYieldFromPotentialRoute");
    cache.CalculateOriginYieldsFromPotentialRoute(homePlayer, 7, awayPlayer, 7, &amounts);
    check(amounts ==
          manager.CalculateOriginYieldsFromPotentialRoute(home, foreign), "CalculateOriginYieldsFromPotentialRoute");
    check(cache.CalculateDestinationYieldFromPotentialRoute(homePlayer, 7, awayPlayer, 7, yield) ==
          manager.CalculateDestinationYieldFromPotentialRoute(home, foreign, 1), "CalculateDestinationYieldFromPotentialRoute");
    cache.CalculateDestinationYieldsFromPotentialRoute(homePlayer, 7, awayPlayer, 7, &amounts);
    check(amounts ==
          manager.CalculateDestinationYieldsFromPotentialRoute(home, foreign), "CalculateDestinationYieldsFromPotentialRoute");
    check(cache.CalculateOriginYieldFromAttachingResource(homePlayer, 7, awayPlayer, 7, yield, resource) ==
          manager.CalculateOriginYieldFromAttachingResource(home, foreign, 1, -1), "CalculateOriginYieldFromAttachingResource");
    cache.CalculateOriginYieldsFromAttachingResource(homePlayer, 7, awayPlayer, 7, &amounts, resource);
    check(amounts ==
          manager.CalculateOriginYieldsFromAttachingResource(home, foreign, -1), "CalculateOriginYieldsFromAttachingResource");
    check(cache.CalculateDestinationYieldFromAttachingResource(homePlayer, 7, awayPlayer, 7, yield, resource) ==
          manager.CalculateDestinationYieldFromAttachingResource(home, foreign, 1, -1), "CalculateDestinationYieldFromAttachingResource");
    cache.CalculateDestinationYieldsFromAttachingResource(homePlayer, 7, awayPlayer, 7, &amounts, resource);
    check(amounts ==
          manager.CalculateDestinationYieldsFromAttachingResource(home, foreign, -1), "CalculateDestinationYieldsFromAttachingResource");
    check(cache.CalculateOriginYieldFromPath(homePlayer, 7, awayPlayer, 7, yield) ==
          manager.CalculateOriginYieldFromPath(home, foreign, 1), "CalculateOriginYieldFromPath");
    cache.CalculateOriginYieldsFromPath(homePlayer, 7, awayPlayer, 7, &amounts);
    check(amounts ==
          manager.CalculateOriginYieldsFromPath(home, foreign), "CalculateOriginYieldsFromPath");
    check(cache.CalculateDestinationYieldFromPath(homePlayer, 7, awayPlayer, 7, yield) ==
          manager.CalculateDestinationYieldFromPath(home, foreign, 1), "CalculateDestinationYieldFromPath");
    cache.CalculateDestinationYieldsFromPath(homePlayer, 7, awayPlayer, 7, &amounts);
    check(amounts ==
          manager.CalculateDestinationYieldsFromPath(home, foreign), "CalculateDestinationYieldsFromPath");
    check(cache.CalculateOriginYieldFromModifiers(homePlayer, 7, awayPlayer, 7, yield, resource) ==
          manager.CalculateOriginYieldFromModifiers(home, foreign, 1, -1, true), "CalculateOriginYieldFromModifiers");
    cache.CalculateOriginYieldsFromModifiers(homePlayer, 7, awayPlayer, 7, &amounts, resource, true, all);
    check(amounts ==
          manager.CalculateOriginYieldsFromModifiers(home, foreign, -1, true, -1), "CalculateOriginYieldsFromModifiers");
    check(cache.CalculateDestinationYieldFromModifiers(homePlayer, 7, awayPlayer, 7, yield, resource) ==
          manager.CalculateDestinationYieldFromModifiers(home, foreign, 1, -1, true), "CalculateDestinationYieldFromModifiers");
    cache.CalculateDestinationYieldsFromModifiers(homePlayer, 7, awayPlayer, 7, &amounts, resource, true, all);
    check(amounts ==
          manager.CalculateDestinationYieldsFromModifiers(home, foreign, -1, true, -1), "CalculateDestinationYieldsFromModifiers");
    check(cache.CalculateOriginReligiousPressureFromPotentialRoute(homePlayer, 7, awayPlayer, 7, religion) ==
          manager.CalculateOriginReligiousPressureFromPotentialRoute(home, foreign, 1), "CalculateOriginReligiousPressureFromPotentialRoute");
    check(cache.CalculateDestinationReligiousPressureFromPotentialRoute(homePlayer, 7, awayPlayer, 7, religion) ==
          manager.CalculateDestinationReligiousPressureFromPotentialRoute(home, foreign, 1), "CalculateDestinationReligiousPressureFromPotentialRoute");
    check(cache.CalculateYieldFromOutgoingRoutes(homePlayer, 7, yield) ==
          manager.CalculateYieldFromOutgoingRoutes(home, 1), "CalculateYieldFromOutgoingRoutes");
    check(cache.CalculateYieldFromIncomingRoutes(homePlayer, 7, yield) ==
          manager.CalculateYieldFromIncomingRoutes(home, 1), "CalculateYieldFromIncomingRoutes");
    check(!cache.CanStartRouteWithResource(homePlayer, 7, awayPlayer, 7, GameCore::ResourceTypes(0)),
          "resource rejected through the cache");
    check(engine.depth == 0 && engine.acquisitions == 24, "one lock pair per cache query");
    check(manager.temporary.size() == 1 && manager.EditTempRoute(home, foreign), "shared preview");
    manager.temporary.front().AdjustOriginYieldAmount(1, 17);
    run(L, R"(
        assert(m:CalculateDestinationYieldsFromModifiers(0,7,1,7,-1)[2] == -3/256)
    )");
    check(manager.StartRoute(player.units.front(), home, foreign, -1) &&
          manager.StartRoute(manager.players.at(1).units.front(), foreign, home, -1), "active routes");
    manager.graph.EditRoute(home, foreign)->AdjustOriginYieldAmount(1, 31);
    manager.graph.EditRoute(foreign, home)->AdjustOriginYieldAmount(1, 11);
    run(L, R"(
        assert(p:CountOutgoingRoutes() == 1 and p:CalcFavorPerTurnFromTradePartners() == 3)
        assert(not m:CanStartRoute(0,7,1,7,true))
        assert(m:CalculateYieldFromOutgoingRoutes(0,7,1) == 71/256)
        assert(m:CalculateYieldFromIncomingRoutes(0,7,1) == 11/256)
        assert(m:CalculateYieldFromIncomingRoutes(1,7,1) == 11/256)
    )");
    check(cache.CalculateYieldFromOutgoingRoutes(homePlayer, 7, yield) == 71 &&
          cache.CalculateYieldFromIncomingRoutes(homePlayer, 7, yield) == 11,
          "live route sums through the cache");
    check(engine.depth == 0 && engine.acquisitions == 26, "gameplay Lua bypasses cache locks");
    player.capacity = 4;
    session.favor_per_partner = -2;
    player.rates.flat[1].raw = -50;
    run(L, R"(
        assert(p:GetOutgoingRouteCapacity() == 4 and p:CalcFavorPerTurnFromTradePartners() == -2)
        assert(m:CalculateYieldFromOutgoingRoutes(0,7,1) == -19/256)
    )");
    check(!cache.CanStartRoute(homePlayer, 7, awayPlayer, 7, true) &&
          cache.CalculateYieldFromOutgoingRoutes(homePlayer, 7, yield) == -19 &&
          cache.CalculateYieldFromIncomingRoutes(homePlayer, 7, yield) == 11,
          "cache rejects duplicates and reads updated signed yields in each direction");
    check(engine.depth == 0 && engine.acquisitions == 29, "live cache queries release each lock");
    check(f.gameplay.calls == draws, "trade queries consumed RNG");
    f.game.components = nullptr;
}
}

int main() {
    tradeQueries();
}
