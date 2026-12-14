#include "map/fixture.hpp"
#include "GameCore/Lua/IFractal.hpp"
#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Lua/IMapResourceBuilder.hpp"
#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/XP1/IPlayer.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "c6/random_events/random_events.hpp"
#include "c6/rivers.hpp"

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

void generation() {
    Fixture f;
    f.world.Initialize();
    f.sight.Initialize(5, 4, false, false);
    f.grants.State(0);
    f.map_rng.Reset(789);
    Random expected;
    expected.Reset(789);
    map_turn::RiverManager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "generation Lua state");
    luaL_openlibs(L);
    lua::IFractal::Register(L);
    lua::IMap::Register(L);
    lua::IMapStartPositioner::Register(L);
    run(L, R"(
        S = StartPositioner
        assert(select('#', S.PlaceOceanStartCivs(true, 0)) == 0)
        assert(select('#', S.PlaceOceanStartCivs(true, -1)) == 0)
        assert(not pcall(S.PlaceOceanStartCivs, true, 1))
        assert(not pcall(Fractal.Create, 5, 4, 2, {}, 5, 4))
    )");
    host.Bind(L);
    run(L, R"(
        GameCoreState = true
        p = Map.GetPlotByIndex(6)
        assert(not p:IsOwned() and p:GetOwner() == -1)
        assert(not pcall(p.SetOwner, {}, 0, 3))
        assert(select('#', p:SetOwner('0', -2)) == 0)
        assert(p:IsOwned() and p:GetOwner() == 0)
    )");
    check(f.cities.plots[6].owner == 0 && f.cities.plots[6].purchased &&
          f.cities.plots[6].purchased->id == 0xfffffffeu &&
          f.yields.plots[6].city_id == 0xfffffffeu, "scoped plot ownership and unsigned city");
    run(L, R"(
        p:SetOwner({}, nil)
        assert(p:IsOwned())
    )");
    check(f.cities.plots[6].purchased->id == 0, "unchecked owner and city conversions");
    run(L, R"(
        p:SetOwner(65)
        assert(not p:IsOwned() and p:GetOwner() == -1)
        assert(not pcall(S.PlaceOceanStartCivs, true, {}))
        assert(not pcall(S.GetOceanStartTile, -1))
        assert(S.PlaceOceanStartCivs(false, 1) == 0)
    )");
    check(!f.cities.plots[6].purchased && f.world.starts.ocean.empty(), "owner cleared and no ocean");
    for (auto& plot : f.yields.plots) plot.terrain = 16;
    run(L, R"(
        assert(S.GetTotalOceanStartCandidates(false) == 14 and S.GetTotalOceanStartCandidates(0) == 16)
        assert(S.PlaceOceanStartCivs(0, '1', {'0', false, ignored=18}) == 1)
        assert(S.GetOceanStartTile('0') == 9)
        assert(S.PlaceOceanStartCivs(false, 1, 'ignored') == 1)
        assert(not pcall(S.GetOceanStartTile, 2))
        assert(not pcall(Fractal.Create, 5, 4, 2, nil))
        assert(not pcall(Fractal.Create, 0, 4, 2, {}, 5, 4))
        assert(not pcall(Fractal.CreateRifts, 5, 4, 2, {}, nil, {}, 4))
    )");
    check(f.world.starts.ocean.size() == 2 && !f.map_rng.calls && !f.gameplay.calls,
          "start appends and invalid calls draw nothing");
    run(L, R"(
        local seen = {}
        local flags = setmetatable({}, {__index=function(_, key)
            seen[#seen+1] = key
            return false
        end})
        r = Fractal.Create('5', 4, '2', flags, 5, 4)
        assert(table.concat(seen, ',') ==
            'FRAC_WRAP_X,FRAC_WRAP_Y,FRAC_PERCENT,FRAC_POLAR,FRAC_CENTER_RIFT,FRAC_INVERT_HEIGHTS')
        assert(type(r) == 'userdata' and r:GetHeight(-1, 0) == 0)
        assert(not pcall(r.GetHeight, r) and not pcall(r.GetHeight, r, 1, 2, 3))
        assert(not pcall(r.GetHeight, {}) and not pcall(r.BuildRidges, r, 4, 0))
        h = r:GetHeight('2', 1)
        percentile = r:GetHeight(60)
    )");
    auto compare = [&](const fractal::Instance& value) {
        lua_getfield(L, lua::detail::globals, "h");
        lua_getfield(L, lua::detail::globals, "percentile");
        check(lua_tointeger(L, -2) == value.GetHeight(2, 1) &&
              lua_tointeger(L, -1) == value.GetHeightFromPercent(60), "Lua fractal samples");
        lua_settop(L, 0);
        check(f.map_rng.seed == expected.seed && f.map_rng.calls == expected.calls && !f.gameplay.calls,
              "fractal map RNG draw order");
    };
    fractal::Instance rift, result;
    rift.Initialize(5, 4, 2, expected, 63, nullptr, 5, 4);
    compare(rift);
    run(L, R"(
        m = Fractal.CreateRifts(5, 4, 1, {FRAC_WRAP_X=0}, r, '5', 4)
        h, percentile = r.GetHeight(m, 2, 1), m:GetHeight(60)
    )");
    result.Initialize(5, 4, 1, expected, fractal::wrap_x, &rift, 5, 4);
    compare(result);
    run(L, R"(
        assert(select('#', m:BuildRidges('4', {FRAC_POLAR=false}, 2, 3)) == 0)
        h, percentile = m:GetHeight(2, 1), m:GetHeight(60)
        r, m = nil, nil
        collectgarbage()
        collectgarbage()
    )");
    result.RidgeBuilder(expected, 4, fractal::polar, 2, 3);
    compare(result);
    run(L, R"(
        local m = Fractal.Create(5, 4, 1, {}, nil, nil)
        h, percentile = m:GetHeight(2, 1), m:GetHeight(60)
    )");
    result.Initialize(5, 4, 1, expected, 0);
    compare(result);
    run(L, R"(
        local m = Fractal.CreateRifts(5, 4, 1, {}, false, nil, nil)
        h, percentile = m:GetHeight(2, 1), m:GetHeight(60)
    )");
    result.Initialize(5, 4, 1, expected, 0);
    compare(result);
    run(L, R"(
        local m = Fractal.Create(5, 4, 1, {})
        h, percentile = m:GetHeight(2, 1), m:GetHeight(60)
    )");
    result.Initialize(5, 4, 1, expected, 0, nullptr, 0, 0);
    compare(result);
}

void builders() {
    Fixture f;
    f.terrain.features.resize(2);
    f.terrain.features[1].valid_terrains = {0};
    f.defs.improvements.resize(3);
    f.world.Initialize();
    f.sight.Initialize(5, 4, false, false);
    py::Player viewer;
    f.yields.players.slots[0] = {0, &viewer};
    f.build.tiles.at(6).directions = 4;
    map_turn::RiverManager rivers{f.yields};
    rivers.Reset();
    rivers.floodplain_features = {72};
    auto* river = rivers.AddRiver(4);
    river->plots = {1, 2, 3, 4};
    ResourceClimate resources;
    climate::Manager climate{resources, &f.yields};
    climate.coastal_types = {{0, 10, 20, 0x800u}, {1, 30, 40}};
    climate.effects.terrain = &f.terrain;
    terrain::Manager terrain{climate, &f.map};
    random_events::Manager events{climate};
    events.rivers = &rivers;
    events.definitions = {{.type=1, .effect_operator=random_events::floodplain, .frequencies={{2, 5}}}};
    world::RandomEvents world{};
    world.game_end = 101;
    map_turn::FloodSettings settings{world, events, 2};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "builder Lua state");
    luaL_openlibs(L);
    lua::IMap::Register(L);
    lua::IMapTerrainBuilder::Register(L);
    lua::IMapImprovementBuilder::Register(L);
    host.Bind(L);
    run(L, R"(
        T, I = TerrainBuilder, ImprovementBuilder
        p = Map.GetPlotByIndex(6)
        for i=0,19 do T.SetTerrainType(i,0) end
        assert(not pcall(T.AddIce,6,1) and not pcall(T.AddCoastalLowland,6,1))
        assert(not pcall(T.GenerateFloodplains,true,1,2))
        for _,fn in ipairs({T.SetWOfCliff,T.SetNWOfCliff,T.SetNEOfCliff,T.SetContinentType,I.SetImprovementType}) do
            assert(not pcall(fn,6,1,0))
        end
        assert(select('#',T.SetNEOfCliff(p,0)) == 0)
        assert(not pcall(T.SetContinentType,p,{}))
        assert(not pcall(I.SetImprovementType,p,1))
    )");
    check(f.terrain.edges.at(6).cliffs == 8 && f.yields.plots[6].continent == -1 &&
          f.yields.plots[6].improvement == -1, "truthy zero and rejected mutations");
    f.world.terrain_manager = &terrain;
    host.flood_settings = &settings;
    run(L, R"(
        assert(select('#',T.SetNWOfCliff(p,'yes')) == 0)
        T.SetNEOfCliff(p)
        assert(select('#',T.SetContinentType(p,'7')) == 0)
        assert(select('#',I.SetImprovementType(p,1,0,3,true)) == 0)
        assert(not pcall(I.SetImprovementType,p,2,{}))
        for _,fn in ipairs({T.AddIce,T.AddCoastalLowland}) do
            assert(not pcall(fn,p,1) and not pcall(fn,6,nil))
        end
        assert(not pcall(T.GenerateFloodplains,true,1,{}))
    )");
    check(f.terrain.edges.at(6).cliffs == 4 && f.yields.plots[6].continent == 7 &&
          f.cities.plots[6].continent == 7 && f.terrain.GetContinentInUse(7) &&
          f.terrain.GetContinentInUse(7)->GetBoundaries().west == 1,
          "northwest cliff and continent on live plot");
    check(f.yields.plots[6].improvement == 1 && f.cities.plots[6].improvement_owner == 0 &&
          f.build.players.at(0).improved == std::vector<int>{6} && !f.build.tiles.at(6).directions,
          "owner and default direction survive invalid replacement");
    check(climate.ice.empty() && climate.lowlands.empty() && river->floodplains.empty() &&
          river->periods_q8.empty(), "invalid arguments precede component edits");
    run(L, R"(
        assert(select('#',T.SetWOfCliff(p,true)) == 0)
        T.SetNWOfCliff(p,false)
        assert(select('#',I.SetImprovementType(p,-1,{})) == 0)
        assert(select('#',T.AddCoastalLowland(6,2048)) == 0)
        assert(select('#',T.AddIce(8,-1)) == 0)
        T.AddIce(9,23)
        assert(select('#',T.GenerateFloodplains(0,1,2)) == 0)
    )");
    check(f.terrain.edges.at(6).cliffs == 2 && f.yields.plots[6].improvement == -1 &&
          f.cities.plots[6].improvement_owner == -1 && f.build.players.at(0).improved.empty(),
          "west cliff and removal ignoring owner argument");
    check(climate.lowlands.size() == 1 && climate.lowlands[0].plot == 6 &&
          climate.lowlands[0].type == 0 && climate.lowlands[0].original_terrain == 0,
          "lowland resolved by hash");
    check(climate.ice.size() == 2 && climate.ice[0].plot == 8 && climate.ice[0].event == -1 &&
          climate.GetIceLossEvent(9) == 23 && climate.volatile_features == std::set<int>{9},
          "permanent and volatile ice");
    check(river->floodplains == std::vector<int>{4, 3} && river->periods_q8 == std::vector<int>{5120} &&
          f.yields.plots[4].feature == 1 && f.yields.plots[3].feature == 1 &&
          rivers.floodplain_river_ids[3] == std::vector<int>{4}, "reverse generation, limit and flood periods");
    run(L, R"(
        T.SetWOfCliff(p,nil)
        T.AddCoastalLowland(6,-1)
        T.GenerateFloodplains(false,5,6)
    )");
    check(!f.terrain.edges.at(6).cliffs && climate.lowlands.empty() && river->floodplains.size() == 2,
          "clear cliff and lowland, skip short river");
    check(!f.map_rng.calls && !f.gameplay.calls, "map builder mutations consume no RNG");
}

void exercise() {
    Fixture f(5, 4, true);
    f.defs.resources[1].hash = init::MakeHash("RESOURCE_TEST");
    f.defs.resources[1].valid_terrains = {0};
    f.terrain.features.resize(2);
    f.terrain.features[0].tiles = 2;
    for (auto& row : f.terrain.features) row.valid_terrains = {0};
    f.world.Initialize();
    map_turn::RiverManager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    lua::IMap::Register(L);
    lua::IMapAreaBuilder::Register(L);
    lua::IMapTerrainBuilder::Register(L);
    lua::IMapResourceBuilder::Register(L);
    run(L, "assert(not pcall(Map.GetGridSize))");
    host.Bind(L);
    run(L, R"(
        local w,h = Map.GetGridSize()
        assert(w == 5 and h == 4 and Map.GetPlotCount() == 20)
        p = Map.GetPlot(-4,1)
        q = Map.GetPlotByIndex(7)
        assert(p == Map.GetPlotByIndex(6) and p == Map.GetAdjacentPlot(0,1,1))
        assert(Map.GetPlotXY(0,2) == Map.GetPlot(1,2))
        assert(Map.GetPlotXY(1,1,0,1) == Map.GetPlot(2,2))
        assert(select('#',Map.GetPlot(1,4)) == 0 and select('#',Map.GetPlotByIndex(20)) == 0)
        assert(select('#',Map.GetPlotXY(0,4)) == 1 and Map.GetPlotXY(0,4) == nil)
        assert(select('#',Map.GetAdjacentPlot(1,0,3)) == 1 and Map.GetAdjacentPlot(1,0,3) == nil)
        T = TerrainBuilder
        T.SetTerrainType(6)
        assert(not pcall(T.SetTerrainType,p,{}))
        assert(Map.GetLandPlotCount() == 0)
        for i=0,19 do T.SetTerrainType(i,1) end
        T.SetTerrainType(-4,1,0)
        assert(Map.GetLandPlotCount() == 20)
        AreaBuilder.Calculate()
    )");
    check(f.world.areas.GetCount() == 1 && f.cities.plots[6].landmass == -1, "area only");
    run(L, R"(
        AreaBuilder.Recalculate()
        assert(T.CanHaveFeature(p,0) and not T.CanHaveFeature(p,0,false))
        assert(not T.CanHaveFeature(p,0,{}) and T.CanHaveFeature(p,0,
            {CheckMultiTiled=true, DontCheckMultiTiled=true}))
        assert(select('#',T.GetFeaturePlacementPlotList(p,77)) == 0)
        assert(T.SetFeatureType(p,72) and not T.CanHaveFeature(p,1))
        assert(T.CanHaveFeature(p,1,{IgnoreExisting=true}) and T.SetFeatureType(p,-1))
        T.SetTerrainType(q,0)
        local list = T.GetFeaturePlacementPlotList(q,1,{Feature=0,Direction=4})
        assert(#list == 2 and list[1] == 7 and list[2] == 6)
        assert(not T.SetMultiPlotFeatureType(false))
        assert(T.SetMultiPlotFeatureType(list,0) and T.GetAdjacentFeatureCount(p,0) == 1)
        assert(Map.GetFeatureCount("71") == 1)
    )");
    check(f.cities.plots[6].landmass != -1 && f.world.GetNaturalWonderCount() == 1, "landmass and wonder");
    run(L, R"(
        R = ResourceBuilder
        local r = Map.GetPlotByIndex(11)
        T.SetTerrainType(r,0)
        assert(R.CanHaveResource(r,1) and R.CanHaveResource(r,99,'top') == 'top')
        assert(not pcall(R.SetResourceType,r,1) and Map.GetResourceCount(1) == 0)
        assert(not pcall(R.SetResourceCount,{},2))
        R.SetResourceType(r,1,2)
        assert(Map.GetResourceCount('RESOURCE_TEST') == 1 and Map.GetLandResourceCount(1) == 1)
        assert(Map.GetResourceCount('') == 0 and Map.GetResourceCount() == 0)
        R.SetResourceCount(r,-1)
        assert(R.GetAdjacentResourceCount(p) == 0)
        R.ChangeResourceCount(r,5)
        assert(R.GetAdjacentResourceCount(p,8,9) == 5)
        assert(R.GetAdjacentResourceCount(6) == 5 and R.GetAdjacentResourceCount(1,1) == 5)
        assert(R.GetAdjacentResourceCount() == 0 and R.GetAdjacentResourceCount(1,2,3) == 0)
        R.SetResourceType(r,-1)
        assert(Map.GetResourceCount(1) == 0)
        assert(not pcall(T.SetNEOfRiver,r,true,0,{}))
    )");
    check(f.yields.plots.at(11).river && !rivers.GetNumRivers(), "river flag precedes ID error");
    run(L, R"(
        local r = Map.GetPlotByIndex(11)
        T.SetNEOfRiver(r,true,0,6)
        T.SetNWOfRiver(r,true,3,6)
        T.SetWOfRiver(r,true,4,7)
    )");
    using D = map_turn::RiverDirection;
    check(rivers.GetRiverIDAtEdge(11, D::southwest) == 6 &&
          rivers.GetRiverIDAtEdge(11, D::southeast) == 6 &&
          rivers.GetRiverIDAtEdge(11, D::east) == 7, "three river directions");
    run(L, R"(
        local r = Map.GetPlotByIndex(11)
        T.SetWOfRiver(r,false,-1,{})
        T.SetNEOfRiver(r,false,-1)
        T.SetNWOfRiver(r,false,-1)
        assert(not pcall(T.GetRandomNumber,9) and not pcall(T.GetRandomNumber,{},'reason'))
    )");
    check(!f.yields.plots.at(11).river && rivers.GetRiverIDs(11).empty(), "removed river edges");
    check(!f.map_rng.calls && !f.gameplay.calls, "rejections and map edits consume no RNG");
    auto expected = f.map_rng;
    auto draw = expected.Get(13);
    run(L, "draw = T.GetRandomNumber(65549, 'reason')");
    lua_getfield(L, lua::detail::globals, "draw");
    check(lua_tointeger(L, -1) == draw && f.map_rng.calls == 1 &&
          f.map_rng.seed == expected.seed && !f.gameplay.calls, "narrowed bound on map RNG");
    lua_settop(L, 0);

    lua::XP1::IPlayer::Register(L);
    lua::IPlayerConfiguration::Register(L);
    lua::IPlayerVisibility::Register(L);
    run(L, R"(
        player, missing = Players[0], Players[1]
        assert(select('#',player:GetStartingPlot()) == 0 and player:GetID() == -1)
        assert(Players[63] and not Players[64] and next(Teams) == nil)
        assert(type(player.GetGovernors) == 'function')
        for i=0,63 do
            assert(Players[i].TypeName == 'Player')
            assert(PlayerConfigurations[i].TypeName == 'PlayerConfiguration')
            assert(PlayersVisibility[i].TypeName == 'PlayerVisibility')
            assert(Players[i].__instance == PlayersVisibility[i].__instance)
        end
        assert(PlayerConfigurations[64] == nil and PlayersVisibility[64] == nil)
    )");
    f.game.InitializePlayerManager();
    for (int id : {0, 2, 3}) {
        f.game.AllocateInstance(id);
        f.config.slots[id].team = id == 3 ? 4 : 7;
    }
    f.game.lists.ever_alive = {2, 3, 0};
    lua::IPlayer::Register(L);
    run(L, "assert(next(Teams) == nil and player == Players[0]); Teams = nil");
    lua::IPlayer::Register(L);
    run(L, R"(
        assert(Teams[7][1] == 2 and Teams[7][2] == 0 and Teams[4][1] == 3)
        assert(player:GetID() == 0 and player:GetTeam() == 7)
        assert(missing:GetID() == -1 and missing:GetTeam() == -1)
        assert(not pcall(player.GetID, 0))
    )");
    lua_pushboolean(L, 1);
    lua_pushstring(L, "2");
    check(int(lua::IPlayer::GetPlayerID(L, 1)) == -1 &&
          lua::IPlayer::GetPlayerInstance(L, 2) == f.game.GetPlayer(2), "indexed player conversion");
    lua::IPlayer::PushPlayer(L, GameCore::PlayerTypes(3));
    check(int(lua::IPlayer::GetPlayerID(L, 3)) == 3 &&
          lua::IPlayer::GetPlayerInstance(L, 3) == f.game.GetPlayer(3), "scoped player lookup");
    lua::IPlayer::PushPlayer(L, GameCore::PlayerTypes(1000));
    check(int(lua::IPlayer::GetPlayerID(L, 4)) == 1000 &&
          !lua::IPlayer::GetPlayerInstance(L, 4), "observer sentinel");
    lua_settop(L, 0);
    run(L, R"(
        assert(select('#',missing:GetStartingPlot()) == 0)
        assert(select('#',player:GetStartingPlot()) == 1 and player:GetStartingPlot() == nil)
        assert(not pcall(missing.SetStartingPlot,missing,{}))
        missing:SetStartingPlot(p)
        player:SetStartingPlot(q)
        assert(player:GetStartingPlot() == q)
    )");
    check(f.config.slots[0].position == PlotCoord{2, 1} && !f.game.starts.starting_plots.contains(6),
          "valid player alone changes starts");
}
} // namespace

int main() {
    try {
        generation();
        builders();
        exercise();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
