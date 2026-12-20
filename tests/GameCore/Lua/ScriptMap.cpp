#include "GameEffects/PlotYieldData.hpp"
#include "GameCore/Player/Religion.hpp"
#include <algorithm>
#include "GameCore/Exports/ScriptSystemUtility.hpp"
#include "GameCore/Lua/IEnums.hpp"
#include "GameCore/Lua/IGameCapabilities.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Lua/IMapAreas.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Lua/IGameClimate.hpp"
#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "GameCore/Lua/IFractal.hpp"
#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Lua/IMapResourceBuilder.hpp"
#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/XP1/IPlayer.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/River/Manager.hpp"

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

struct ClimateDefense : CityEndEffects {
    void StartDestroy(Id, int) override { throw std::logic_error("unexpected destruction"); }
    std::span<const Id> DistrictOrder(Id) const override { return {}; }
    TurnDistrict* FindDistrict(int, Id) override { return nullptr; }
    void SignalBesieged(Id) override { throw std::logic_error("unexpected siege"); }
    void NotifyBesieged(int, Id, Id) override { throw std::logic_error("unexpected notice"); }
    int GarrisonHeal() const override { return 0; }
    bool IsMajor(int) const override { return true; }
    bool CanRaze(Id, int) const override { return false; }
    void ReportDamage(Id, Id, int, int) override { throw std::logic_error("unexpected damage"); }
};

void climate_queries() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    f.config.slots[2].civilization = 200;
    f.game.ManagerInitializePlayer(2, 0);
    f.game.SetCurrentGameTurn(19);
    f.sight.Initialize(5, 4, false, false);
    Visibility::Builder reveal{f.sight};
    for (int plot : {6, 7, 12}) reveal.SetRevealed(2, plot, true);

    ResourceClimate resources;
    resources.speed_percent = 100;
    resources.definitions = {{4, {1, 1000}}};
    resources.consumed.emplace_back(2, 4, 3 * 256 + 19, 256, 7 * 256, 2 * 256);
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    GameCore::Map::Terrain::Manager terrain{&f.map};
    climate.BindTerrain(terrain);
    f.world.terrain_manager = &terrain;
    climate.effects.terrain = &f.terrain;
    climate.EditValues().ever_alive_majors = {2};
    climate.EditValues().co2_per_degree = 4000;
    climate.EditValues().realism = 2;
    climate.EditValues().realism_points[2] = 5;
    climate.EditValues().last_sea_level_points = 3;
    climate.EditValues().last_severity = 8;
    climate.EditValues().deforestation_type = 6;
    climate.EditValues().next_ice_loss_turns = 25;
    climate.EditValues().next_sea_level_turns = 31;
    terrain.EditCoastalLowlands().EditList() = {{2, 6, true}, {4, 7, false, true, true}};
    climate.EditValues().tiles_flooded = 1;
    climate.EditValues().tiles_submerged = 2;
    const WorkerCityID key{0, 99};
    GameCore::Player::Religion faith{0};
    auto& city = f.cities.players[0].cities.try_emplace(key.id, key, faith).first->second;
    f.yields.cities.push_back(city.plot_state);
    f.yields.plots[6].owner = key.owner;
    f.yields.plots[6].city_id = key.id;

    ClimateDefense defenses;
    GameCore::Unit::Manager lifetime{f.cities};
    GameCore::Game::RandomEvents damage{climate, f.build, lifetime, f, defenses};
    auto& events = damage.events;
    Simulation::Weather::Context weather{events};
    climate.weather = events.weather = &weather;
    weather.storms = {{31, 7, 4, 5, 3, 8, {6}, {}, {}, false},
                      {41, 8, 2, 6, 1, 4, {6}}, {51, 9, 5, 7, 0, 3}};
    weather.active_storms = {1};
    weather.droughts = {{14, 7, 6, 9, 6, 4, {1, 2}, {}, false},
                        {15, 9, 7, 23, 8, 5, {7, 8, 7}}};
    weather.active_droughts = {1, 0};
    weather.one_offs = {{61, 12, 8, 9, {9, 10, 9}, "Site"}};
    std::vector<int> seen;
    weather.effects.revealed = [&](int player, int plot) {
        seen.push_back(plot);
        return player == 2 && plot == 6;
    };
    events.storms = {257, -1};
    events.droughts = {514, 7 * 256 + 1};
    events.fires = {769, 8 * 256 + 2};
    events.floods = {1025, 9 * 256 + 3};
    events.one_offs = {102, 201};
    events.eruptions = {1281, 10 * 256 + 4};
    check(events.GetStormPercentChance().raw == 257 && events.GetStormClimateIncreasedChance().raw == -1 &&
          events.GetDroughtPercentChance().raw == 514 && events.GetDroughtClimateIncreasedChance().raw == 1793 &&
          events.GetFirePercentChance().raw == 769 && events.GetFireClimateIncreasedChance().raw == 2050 &&
          events.GetFloodPercentChance().raw == 1025 && events.GetFloodClimateIncreasedChance().raw == 2307 &&
          events.GetEruptionPercentChance().raw == 1281 && events.GetEruptionClimateIncreasedChance().raw == 2564,
          "all ten distinct Q8 event fields skip one-offs");
    const auto& air = climate.GetAtmosphereModel();
    check(air.GetCurrentAverageTemperature().raw == 2368, "8.5 baseline plus three quarters");
    climate.EditValues().map_temperature_average = -0.001f;
    check(air.GetCurrentAverageTemperature().raw == 191, "negative map baseline rounds down in Q8");
    climate.EditValues().starting_temperature_average = 11.125f;
    check(climate.GetStormModel().GetActiveStormByIndex(0) == &weather.storms[1] &&
          climate.GetDroughtModel().GetActiveDroughtByIndex(0) == &weather.droughts[1] &&
          climate.GetClimateModel().GetOneOffByID(-1) == nullptr, "active and history IDs");

    GameCore::Map::River::Instance river{2, {12, 7, 6}};
    GameCore::Map::River::Manager rivers{f.yields, {&river}};
    events.rivers = &rivers;
    events.definitions = {{.type=1, .effect_operator=Simulation::RandomEvents::floodplain}};
    events.triggerable = {{1, 5, 2}};
    events.damage_manager = &damage;

    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "climate Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::IGameClimate::Register(L);
    lua::IMapTerrainManager::Register(L);
    run(L, R"(
        C, T = GameClimate, TerrainManager
        assert(not pcall(C.GetDeforestationType) and not T.ClearCoastalFlooding)
    )");
    ResourceClimate cachedResources;
    GameCore::Game::Climate::Manager cache{cachedResources, &f.yields};
    GameCore::Map::Terrain::Manager cachedTerrain{&f.map};
    cache.BindTerrain(cachedTerrain);
    cachedTerrain.EditCoastalLowlands().EditList() = {{1, 6}};
    host.cachedClimate = &cache;
    f.gameplay.Reset(137);
    f.map_rng.Reset(483);
    const auto gameSeed = f.gameplay.seed, mapSeed = f.map_rng.seed;
    run(L, R"(
        assert(C.GetDeforestationType() == -1 and C.GetStormPercentChance() == 1)
        assert(T.GetCoastalLowlandType(6) == 1 and not T.IsFlooded(6))
        assert(not pcall(C.GetNumStorms))
        GameCoreState = true
        assert(C.GetClimateChangeLevel() == 6 and C.GetClimateChangeFromTemperature() == 1)
        assert(C.GetClimateChangeFromRealism() == 5 and C.GetClimateChangeForLastSeaLevelEvent() == 3)
        assert(C.GetSeverityForLastSeaLevelEvent() == 8 and C.GetTemperatureChange() == 0.75)
        assert(C.GetCurrentAverageTemperature() == 11.875 and C.GetTotalCO2Footprint() == 3)
        assert(C.GetPlayerCO2Footprint('2', true) == 3 and C.GetPlayerCO2Footprint(2, nil, 0) == 1)
        assert(C.GetCO2FootprintModifier() == 0 and C.GetDeforestationType() == 6)
        assert(C.GetNextIceLossTurns() == 25 and C.GetNextSeaLevelRiseTurns() == 31)
        assert(C.GetPlayerResourceConsumption(2, '4') == 3 and C.GetPlayerResourceConsumption(2, 4, true) == 1)
        assert(C.GetPlayerRawResourceConsumption(2, 4) == 7 and C.GetPlayerRawResourceConsumption(2, 4, 0) == 2)
        assert(C.GetPlayerResourceCO2Footprint(2, 4) == 3 and C.GetPlayerResourceCO2Footprint(2, 4, true) == 1)
        assert(C.GetPlayerResourceConsumption(3, 4) == 0 and C.GetPlayerRawResourceConsumption(2, 'missing') == 0)
        assert(C.GetDroughtPercentChance() == 2 and C.GetFirePercentChance() == 3)
        assert(C.GetFloodPercentChance() == 4 and C.GetEruptionPercentChance() == 5)
        assert(C.GetStormClimateIncreasedChance() == -1 and C.GetDroughtClimateIncreasedChance() == 7)
        assert(C.GetFireClimateIncreasedChance() == 8 and C.GetFloodClimateIncreasedChance() == 9)
        assert(C.GetEruptionClimateIncreasedChance() == 10)
        assert(C.GetNumStorms() == 3 and C.GetNumActiveStorms() == 1 and C.GetNumActiveDroughts() == 2)
        local s = C.GetActiveStormByIndex('0')
        assert(s.StormType == 41 and s.Severity == 4 and s.StartTurn == 8)
        assert(s.CurrentDirection == 1 and s.CurrentLocation == 6 and s.Name == nil)
        assert(C.GetStormByID(0).StormType == 31 and #C.GetStormPlotsByID(0) == 0)
        assert(C.GetActiveStormAtPlot(1, 1).StormType == 41 and C.GetActiveStormIDAtPlot(6) == 1)
        assert(C.GetActiveStormTypeAtPlot(6) == 41 and C.GetActiveStormTypeAtPlot() == -1)
        assert(C.GetActiveStormIDAtPlot(7) == -1 and C.GetActiveStormIDAtPlot() == nil)
        assert(C.GetStormPlotsByID(1)[1] == 6 and C.GetActiveStormPlotsByIndex(0)[1] == 6)
        assert(select('#', C.GetActiveStormByIndex(-1)) == 0 and select('#', C.GetStormPlotsByID(9)) == 0)
        assert(C.IsStormRevealed(0, 2) and C.IsStormRevealed(1, 3) == false)
        assert(select('#', C.IsStormRevealed(2, 2)) == 0 and select('#', C.IsStormRevealed(-1, 2)) == 0)
        local d = C.GetActiveDroughtByIndex(0)
        assert(d.DroughtType == 15 and d.CurrentLocation == 8 and d.StartTurn == 9 and d.Severity == 5)
        assert(C.GetActiveDroughtIDAtPlot(7) == 1 and C.GetActiveDroughtAtPlot(8).DroughtType == 15)
        assert(C.GetActiveDroughtTypeAtPlot(8) == 15 and C.GetActiveDroughtTypeAtPlot() == -1)
        assert(C.GetDroughtTurnsAtPlot(7) == 4 and select('#', C.GetDroughtTurnsAtPlot(1)) == 0)
        assert(C.GetDroughtByID(0).DroughtType == 14 and C.GetActiveDroughtIDAtPlot() == nil)
        assert(table.concat(C.GetActiveDroughtPlotsByIndex(0), ',') == '7,8,7')
        assert(select('#', C.GetActiveDroughtPlotsByIndex(1)) == 0)
        assert(table.concat(C.GetDroughtPlotsByID(0), ',') == '1,2')
        local o = C.GetOneOffByID(0)
        assert(o.Type == 61 and o.StartLocation == 8 and o.Name == 'Site' and o.Severity == 9 and o.StartTurn == 12)
        assert(table.concat(C.GetOneOffPlotsByID(0), ',') == '9,10,9' and select('#', C.GetOneOffByID(1)) == 0)
        assert(C.GetLocationsForPossibleTriggerableEvents(-1) == -1)
        assert(table.concat(C.GetLocationsForPossibleTriggerableEvents(2), ',') == '7,12')
        assert(T.IsFlooded(6) and T.IsProtected(7) and T.IsSubmerged(7) and T.GetCoastalLowlandType(6) == 2)
        assert(C.GetTilesFlooded() == 1 and C.GetTilesSubmerged() == 2)
    )");
    check(seen == std::vector<int>{6, 6}, "historical endpoint chooses active storm before visibility");
    weather.effects.revealed = {};
    run(L, "assert(not pcall(C.IsStormRevealed, 0, 2))");
    lua::IMapTerrainManager::Register(L);
    run(L, R"(
        T.ClearCoastalFlooding({player=0, type=1, id=99})
        T.ClearCoastalFlooding(0, 98)
        assert(T.IsFlooded(6))
        assert(select('#', T.ClearCoastalFlooding(0, 99)) == 0 and not T.IsFlooded(6))
        T.FloodCoast(2, 5)
        assert(T.IsFlooded(6))
        T.ClearCoastalFlooding({player=0, type=2, id=99})
        assert(not T.IsFlooded(6))
        assert(select('#', T.SubmergeCoast(44, 5)) == 0 and not T.IsSubmerged(6))
    )");
    check(!f.gameplay.calls && !f.map_rng.calls && f.gameplay.seed == gameSeed && f.map_rng.seed == mapSeed,
          "climate queries and coastal calls preserve both RNG streams");
}

void stockMap() {
    Fixture f(5, 4, true);
    f.build.definitions[1].terrains = {{0}};
    f.land.lake_max_size = 1;
    f.world.Initialize();
    f.world.RestoreMapSize(0x80000007u);
    f.map_rng.Initialize(1);
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "stock map Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::IMap::Register(L);
    lua::IMapAreas::Register(L);
    lua::IMapAreaBuilder::Register(L);
    lua::IMapTerrainBuilder::Register(L);
    lua::IMapImprovementBuilder::Register(L);
    run(L, R"(
        T, I = TerrainBuilder, ImprovementBuilder
        assert(Map.GetMapSize() == -2147483641)
        assert(Map.GetPlotDistance(nil, '4') == 1 and Map.GetPlotDistance(0,1,4,1) == 1)
        assert(Map.GetPlotDistance() == 5 and Map.GetPlotDistance(1,2,3) == 5)
        local at = Map.GetPlotXYWithRangeCheck
        assert(at(0,1,-1,0,1) == Map.GetPlot(4,1) and at() == Map.GetPlot(0,0))
        assert(at(1,1,0,1,1) == Map.GetPlot(2,2))
        assert(at(1,1,1,1,1) == nil and select('#',at(1,1,1,1,1)) == 1)
        assert(at(0,0,0,-1,1) == nil and at(0,0,0,0,-1) == nil)
        assert(select('#',Areas.FindBiggestArea(false)) == 0)
        local flags = T.GetFractalFlags()
        assert(flags.FRAC_WRAP_X == true and flags.FRAC_WRAP_Y == nil)
        p = Map.GetPlotByIndex(6)
        for _,fn in ipairs({Map.FindSecondContinent,Map.FindWater,I.CanHaveImprovement}) do
            assert(not pcall(fn,nil,1,-1) and not pcall(fn,p,{},-1))
        end
        assert(not pcall(I.CanHaveImprovement,p,1) and not pcall(T.GetInlandCorner,{}))
        for i=0,19 do T.SetTerrainType(i,0) end
        assert(I.CanHaveImprovement(p,'1',-1) and not I.CanHaveImprovement(p,99,-1))
        assert(T.GetInlandCorner(p) == Map.GetAdjacentPlot(1,1,0))
        assert(not Map.FindWater(p,1) and not Map.FindSecondContinent(p,3))
        for i=0,19 do T.SetTerrainType(i,3) end
        local function corner(...) assert(select('#',...) == 1 and ... == nil) end
        corner(T.GetInlandCorner(p))
        assert(not I.CanHaveImprovement(p,1,-1))
        for i=0,19 do if i ~= 7 then T.SetTerrainType(i,0) end end
        AreaBuilder.Recalculate()
        local land, lake = Areas.FindBiggestArea(false), Areas.FindBiggestArea(0)
        assert(land == p:GetArea() and land:GetPlotCount() == 19)
        assert(lake == Map.GetPlotByIndex(7):GetArea() and lake:IsWater() and lake:GetPlotCount() == 1)
        assert(not Map.FindWater(p,0) and Map.FindWater(p,'1') and Map.FindWater(p,0,true))
        assert(not Map.FindWater(p,-1,true))
        for i=0,19 do T.SetContinentType(Map.GetPlotByIndex(i),2) end
        assert(not Map.FindSecondContinent(p,1))
        T.SetContinentType(Map.GetPlotByIndex(11),1)
        assert(Map.FindSecondContinent(p,'1') and not Map.FindSecondContinent(p,0))
        assert(not Map.FindSecondContinent(Map.GetPlotByIndex(7),3))
        assert(not pcall(Map.GetContinentsInUse) and not pcall(T.StampContinents))
    )");
    GameCore::Random expected;
    expected.Initialize(1);
    for (int i = 0; i < 2; ++i)
        for (int bound = 4; bound; --bound) expected.Get(bound);
    check(f.map_rng.calls == 8 && f.map_rng.seed == expected.seed && !f.gameplay.calls,
          "inland corners each draw four times on the map stream");
}

void startRegions() {
    Fixture f;
    f.defs.terrains[0].hash = 6000;
    f.defs.features[1].hash = 0x5bec0394;
    f.defs.yields = {{py::food}, {py::production}};
    f.defs.terrain_changes = {{6000, {py::food, 2}}};
    f.land.lake_max_size = 1;
    auto& starts = f.world.GetStartPositioner();
    starts.parameters = {.gold_exchange=4, .coast=0, .fresh_water=0};
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "starting regions Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::IMap::Register(L);
    lua::IMapAreaBuilder::Register(L);
    lua::IMapTerrainBuilder::Register(L);
    lua::IMapStartPositioner::Register(L);
    run(L, R"(
        S, T = StartPositioner, TerrainBuilder
        for i=0,19 do T.SetTerrainType(i,i == 7 and 3 or 0) end
        AreaBuilder.Recalculate()
        for i=0,19 do T.SetContinentType(Map.GetPlotByIndex(i),i == 11 and 3 or 2) end
        assert(Map.GetPlotByIndex(7):GetContinentType() == 2)
        assert(S.GetNumMajorCivStarts() == 0 and S.GetNumMinorCivStarts() == 0)
        assert(not pcall(S.DivideMapIntoMajorRegions,{},1,1))
        assert(not pcall(S.DivideMapIntoMajorRegions,1,nil,1))
        assert(not pcall(S.DivideMapIntoMajorRegions,1,1))
        assert(not pcall(S.DivideMapIntoMinorRegions,{}))
        assert(select('#',S.DivideMapIntoMajorRegions('1',10,1,true)) == 0)
        assert(S.GetNumMajorCivStarts() == 1 and S.GetNumMinorCivStarts() == 1)
        local info = S.GetMajorCivStartInfo(nil)
        assert(info.ContinentType == 2 and info.Fertility == 144 and info.TotalPlots == 20)
        assert(info.NorthEdge == 3 and info.SouthEdge == 0 and info.WestEdge == 0 and info.EastEdge == 4)
        mass = info.LandmassID
        major = '0,1,2,3,4,5,6,8,9,10,12,13,14,15,16,17,18,19'
        assert(table.concat(S.GetMajorCivStartPlots('0'),',') == major)
        assert(S.GetPlotFertility(Map.GetPlotByIndex(0):GetIndex(),-1) == 8)
        assert(S.GetPlotFertility(nil,'0',false) == 8 and S.GetPlotFertility(0,0,0) == 6)
        assert(not pcall(S.GetPlotFertility,20,-1) and not pcall(S.GetPlotFertility,0,{}))
        assert(not pcall(S.GetPlotFertility,0,1))
        assert(not pcall(S.MarkMajorRegionUsed,nil) and not pcall(S.MarkMajorRegionUsed,1))
        assert(select('#',S.MarkMajorRegionUsed('0')) == 0)
        assert(select('#',S.DivideMapIntoMinorRegions(1)) == 0)
        assert(S.GetNumMinorCivStarts() == 2)
        assert(S.GetMinorCivStartInfo(0).Fertility == 144 and S.GetMinorCivStartInfo(1).Fertility == 8)
        local other = S.GetMinorCivStartInfo(1)
        assert(other.ContinentType == 3 and other.LandmassID == mass and other.TotalPlots == 1)
        assert(other.NorthEdge == 2 and other.SouthEdge == 2 and other.WestEdge == 1 and other.EastEdge == 1)
        assert(table.concat(S.GetMinorCivStartPlots(0),',') == major)
        assert(table.concat(S.GetMinorCivStartPlots(1),',') == '11')
        for _,fn in ipairs({S.GetMajorCivStartInfo,S.GetMajorCivStartPlots,
                            S.GetMinorCivStartInfo,S.GetMinorCivStartPlots}) do
            assert(select('#',fn(2)) == 0 and select('#',fn(-1)) == 0)
        end
    )");
    lua_getfield(L, lua::detail::globals, "mass");
    check(lua_tointeger(L, -1) == f.world.View(0).GetLandmass()->GetID() &&
          starts.majors[0].used && !starts.minors[0].used && !starts.minors[1].used,
          "landmass identity and independent minor copies after marking a major region");
    lua_settop(L, 0);
    run(L, R"(
        S.DivideMapIntoMajorRegions(1,-1,1)
        assert(S.GetNumMajorCivStarts() == 0 and S.GetNumMinorCivStarts() == 2)
    )");
    check(!f.gameplay.calls && !f.map_rng.calls, "region queries and division consume no RNG");
}

void generation() {
    Fixture f;
    f.world.Initialize();
    f.sight.Initialize(5, 4, false, false);
    f.grants.State(0);
    f.map_rng.Reset(789);
    GameCore::Random expected;
    expected.Reset(789);
    GameCore::Map::River::Manager rivers{f.yields};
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
    check(!f.cities.plots[6].purchased && f.world.GetStartPositioner().ocean.empty(), "owner cleared and no ocean");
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
    check(f.world.GetStartPositioner().ocean.size() == 2 && !f.map_rng.calls && !f.gameplay.calls,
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
    auto compare = [&](const GameCore::Fractal::Instance& value) {
        lua_getfield(L, lua::detail::globals, "h");
        lua_getfield(L, lua::detail::globals, "percentile");
        check(lua_tointeger(L, -2) == value.GetHeight(2, 1) &&
              lua_tointeger(L, -1) == value.GetHeightFromPercent(60), "Lua fractal samples");
        lua_settop(L, 0);
        check(f.map_rng.seed == expected.seed && f.map_rng.calls == expected.calls && !f.gameplay.calls,
              "fractal map RNG draw order");
    };
    GameCore::Fractal::Instance rift, result;
    rift.Initialize(5, 4, 2, expected, 63, nullptr, 5, 4);
    compare(rift);
    run(L, R"(
        m = Fractal.CreateRifts(5, 4, 1, {FRAC_WRAP_X=0}, r, '5', 4)
        h, percentile = r.GetHeight(m, 2, 1), m:GetHeight(60)
    )");
    result.Initialize(5, 4, 1, expected, Simulation::Fractal::wrap_x, &rift, 5, 4);
    compare(result);
    run(L, R"(
        assert(select('#', m:BuildRidges('4', {FRAC_POLAR=false}, 2, 3)) == 0)
        h, percentile = m:GetHeight(2, 1), m:GetHeight(60)
        r, m = nil, nil
        collectgarbage()
        collectgarbage()
    )");
    result.RidgeBuilder(expected, 4, Simulation::Fractal::polar, 2, 3);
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
    auto site = f.world.View(6);
    site.EditImprovement().SetDirection(GameCore::DirectionTypes{2}, true);
    GameCore::Map::River::Manager rivers{f.yields};
    rivers.Reset();
    rivers.floodplain_features = {72};
    auto* river = rivers.AddRiver(4);
    river->plots = {1, 2, 3, 4};
    ResourceClimate resources;
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    climate.coastal_types = {{0, 10, 20, 0x800u}, {1, 30, 40}};
    climate.effects.terrain = &f.terrain;
    GameCore::Map::Terrain::Manager terrain{&f.map};
    climate.BindTerrain(terrain);
    Simulation::RandomEvents::Manager events{climate};
    events.rivers = &rivers;
    events.definitions = {{.type=1, .effect_operator=Simulation::RandomEvents::floodplain, .frequencies={{2, 5}}}};
    World::RandomEvents world{};
    world.game_end = 101;
    MapTurn::FloodSettings settings{world, events, 2};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "builder Lua state");
    check(&host.propertyNames == f.map.GetPropertyValueManager(), "Lua uses the live map key registry");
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
        assert(p:IsNWOfCliff() and not p:IsNEOfCliff() and not p:IsWOfCliff())
        assert(p:GetContinentType() == 7 and p:GetImprovementType() == 1)
        assert(p:GetImprovementOwner() == 0 and not p:IsImprovementPillaged())
        for _,fn in ipairs({T.AddIce,T.AddCoastalLowland}) do
            assert(not pcall(fn,p,1) and not pcall(fn,6,nil))
        end
        assert(not pcall(T.GenerateFloodplains,true,1,{}))
    )");
    check(f.terrain.edges.at(6).cliffs == 4 && f.yields.plots[6].continent == 7 &&
          f.cities.plots[6].continent == 7 && f.world.GetContinentInUse(GameCore::ContinentTypes{7}) &&
          f.world.GetContinentInUse(GameCore::ContinentTypes{7})->GetBoundaries().west == 1,
          "northwest cliff and continent on live plot");
    check(f.yields.plots[6].improvement == 1 && f.cities.plots[6].improvement_owner == 0 &&
          std::ranges::equal(f.build.players.at(0).Plots(), std::vector<int>{6}) && !site.GetImprovement().GetDirections(),
          "owner and default direction survive invalid replacement");
    check(climate.ice.empty() && terrain.GetCoastalLowlands().GetList().empty() && river->floodplains.empty() &&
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
          f.cities.plots[6].improvement_owner == -1 && f.build.players.at(0).Plots().empty(),
          "west cliff and removal ignoring owner argument");
    check(terrain.GetCoastalLowlands().GetList().size() == 1 && terrain.GetCoastalLowlands().GetList()[0].plot == 6 &&
          int(terrain.GetCoastalLowlands().GetList()[0].type) == 0 && int(terrain.GetCoastalLowlands().GetList()[0].original_terrain) == 0,
          "lowland resolved by hash");
    check(climate.ice.size() == 2 && climate.ice[0].plot == 8 && climate.ice[0].event == -1 &&
          climate.GetIceLossEvent(9) == 23 && climate.volatile_features == std::set<int>{9},
          "permanent and volatile ice");
    check(river->floodplains == eastl::vector<int>{4, 3} && river->periods_q8 == eastl::vector<FixedPointT<8>>{20} &&
          f.yields.plots[4].feature == 1 && f.yields.plots[3].feature == 1 &&
          rivers.floodplain_river_ids[3] == std::vector<int>{4}, "reverse generation, limit and flood periods");
    run(L, R"(
        T.SetWOfCliff(p,nil)
        T.AddCoastalLowland(6,-1)
        T.GenerateFloodplains(false,5,6)
    )");
    check(!f.terrain.edges.at(6).cliffs && terrain.GetCoastalLowlands().GetList().empty() && river->floodplains.size() == 2,
          "clear cliff and lowland, skip short river");
    check(!f.map_rng.calls && !f.gameplay.calls, "map builder mutations consume no RNG");
}

void gameplayLibraries() {
    Fixture f;
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "gameplay state");
    luaL_openlibs(L);
    host.Bind(L);

    // Fingerprint the objdump sequence with the fixture's yield IDs 0..5.
    // Leave tables empty so repeated assignments still invoke __newindex.
    run(L, R"(
        local count, digest = 0, 0
        local function add(n) digest = (digest * 257 + n) % 4294967296 end
        local function text(s)
            for i=1,#s do add(string.byte(s, i)) end
            add(0)
        end
        enumTrace = function() return count, digest end
        setmetatable(_G, {__newindex = function(_, name, t)
            setmetatable(t, {__newindex = function(_, key, value)
                count = count + 1
                text(name)
                text(key)
                add(value)
            end})
        end})
    )");
    lua::IEnums::Register(L);
    run(L, R"(
        setmetatable(_G, nil)
        local count, digest = enumTrace()
        assert(count == 964 and digest == 1472548382)
        GameCoreState = true
    )");

    auto utility = std::make_unique<GameCore::Exports::ScriptSystemUtility>();
    using Interface = GameCore::Interfaces::IScriptSystemUtility1;
    check(Interface::GetInterfaceId() == ::Types::GUID{0xc6d97ecb, 0x78f6, 0x4fff,
        {0x87, 0x77, 0x26, 0x75, 0x49, 0xdd, 0x73, 0xbb}}, "script utility GUID");
    auto* script = static_cast<Interface*>(utility->QueryInterface(Interface::GetInterfaceId()));
    check(script == utility.get() && utility->QueryInterface(GameCore::Interfaces::ICvUnknown::GetInterfaceId()) == script &&
          !utility->QueryInterface({}), "script utility interfaces");
    script->RegisterScriptLibraries(L);
    run(L, R"(
        assert(GameDefines.MAX_PLAYERS == 64 and ActivityTypes.ACTIVITY_HEAL == -1298237662)
        assert(DirectionTypes.DIRECTION_NORTHWEST == 5 and DirectionTypes.NO_DIRECTION == -1)
        assert(MilitaryFormationTypes.ARMY_FORMATION == 2 and IdentityConversionOutcome.STABLE == 0)
        assert(RevealedState.VISIBLE == 2 and YieldTypes.FOOD == 0 and YieldTypes.FAITH == 5)
        assert(type(Game.GetEras) == 'function' and type(Players[0].GetGovernors) == 'function')
        assert(DealManager.GetWorkingDeal and DealManager.RequestUpdate and MapRoutes.GetPortalCount)
        oldDirections, oldPlayer, oldCapabilities = DirectionTypes, Players[0], GameCapabilities
        DirectionTypes.NUM_DIRECTION_TYPES, DirectionTypes.extra = -1, 71
        local has = GameCapabilities.HasCapability
        assert(has() == false and has(nil) == false and has(false) == false and has({}) == false)
        -- Expansion 2 Pangaea calls AddTerrainFromContinents in terraingenerator.lua.
        function volcanoTarget(iDesiredVolcanoes)
            if GameCapabilities.HasCapability("CAPABILITY_MEGADISASTERS") then
                iDesiredVolcanoes = iDesiredVolcanoes * 2 + 2
            end
            return iDesiredVolcanoes
        end
        assert(has('') == false and volcanoTarget(3) == 3)
    )");
    Simulation::Components::Context context;
    f.game.capability_manager = context.m_pkCapabilities.get();
    const Simulation::Capabilities::Rules rules{{
        GameCore::Utilities::MakeHash("CAPABILITY_MEGADISASTERS"), 42u, 0xfffffffeu,
        GameCore::Utilities::MakeHash("17"), GameCore::Utilities::MakeHash("")}};
    f.game.capability_manager->Initialize(rules);
    check(lua::IGameCapabilities::GetInstance(L, 0) == f.game.capability_manager, "live capabilities");
    // The native utility is borrowed. Releasing its interface leaves it usable.
    GameCore::Interfaces::ICvUnknown::operator delete(script);
    script = static_cast<Interface*>(utility->QueryInterface(Interface::GetInterfaceId()));
    check(script == utility.get(), "borrowed script utility survives release");
    f.defs.types.food = 8;
    lua_pushinteger(L, 77);
    script->RegisterScriptLibraries(L);
    check(lua_gettop(L) == 1 && lua_tointeger(L, 1) == 77, "registration stack");
    lua_settop(L, 0);
    run(L, R"(
        assert(DirectionTypes == oldDirections and DirectionTypes.extra == 71 and YieldTypes.FOOD == 8)
        assert(DirectionTypes.NUM_DIRECTION_TYPES == 6 and oldPlayer == Players[0])
        assert(GameCapabilities == oldCapabilities)
        local has = GameCapabilities.HasCapability
        assert(volcanoTarget(3) == 8 and not has('CAPABILITY_MISSING'))
        assert(has(42) and has('42', false) and has(-2) and not has('17') and not has(''))
        assert(select('#', has({})) == 1)
    )");
    check(!f.map_rng.calls && !f.gameplay.calls, "registration and capabilities use no RNG");
    auto expected = f.map_rng;
    const auto draw = expected.Get(6);
    // Expansion 2 assignstartingplots.lua:1055.
    run(L, R"(dir = TerrainBuilder.GetRandomNumber(DirectionTypes.NUM_DIRECTION_TYPES, "Random Direction"))");
    lua_getfield(L, lua::detail::globals, "dir");
    check(lua_tointeger(L, -1) == draw && f.map_rng.calls == 1 &&
          f.map_rng.seed == expected.seed && !f.gameplay.calls, "stock direction draw");
}

void exercise() {
    Fixture f(5, 4, true);
    f.defs.resources[1].hash = GameCore::Utilities::MakeHash("RESOURCE_TEST");
    f.defs.resources[1].valid_terrains = {0};
    f.terrain.features.resize(2);
    f.terrain.features[0].tiles = 2;
    for (auto& row : f.terrain.features) row.valid_terrains = {0};
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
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
        assert(p:GetIndex() == 6 and p:GetX() == 1 and p:GetY() == 1)
        assert(p:IsAt("1", 1) and not p:IsAt(1, 0) and not pcall(p.GetIndex, {}))
        local id = p:GetComponentID()
        assert(id.player == -1 and id.id == 6 and id.type == 78)
        assert(p:GetArea() == nil and p:GetAreaID() == -1)
        assert(not pcall(p.GetRouteType,p) and not pcall(p.HasFeatureBeenAdded,p) and not pcall(p.GetAppeal,p))
        assert(not p:IsStartingPlot() and not p:IsUnit() and p:GetUnitCount() == 0)
        assert(not p:IsCity() and p:GetWorkerCount() == 0 and p:GetDistrictID() == -1)
        assert(p:GetDistrictType() == -1 and not p:IsInternalOnlyDistrict())
        assert(p:GetWonderType() == -1 and not p:IsWonderComplete())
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
    check(f.world.GetAreas().GetCount() == 1 && f.cities.plots[6].landmass == -1, "area only");
    const GameCore::Map::Plot::Instance* read = nullptr;
    GameCore::Map::Plot::Instance* edit = nullptr;
    int next = -1;
    lua_pushinteger(L, 6);
    check(lua::IMapPlot::GetPlotInstance(L, &read, 1, 0, &next) && next == 2 &&
          read == &host.plots.at(6), "read by index returns the scoped plot");
    check(!lua::IMapPlot::EditPlotInstance(L, &edit, 1, &next) && next == 2 && !edit,
          "the edit overload rejects a lone index without advancing");
    lua_settop(L, 0);
    lua_pushinteger(L, -4);
    lua_pushinteger(L, 1);
    lua_pushinteger(L, 77);
    check(lua::IMapPlot::EditPlotInstance(L, &edit, 1, &next) && next == 3 && edit == read &&
          lua::IMapPlot::GetPlotInstance(L, &read, 1, 1, &next) && next == 3 && read == edit,
          "coordinates wrap, reserve trailing arguments and reuse the live view");
    check(!lua::IMapPlot::GetPlotInstance(L, &read, 1, 0, &next) && next == 1 && read == edit,
          "bad read count resets cursor and preserves output");
    lua_settop(L, 0);
    lua_getfield(L, lua::detail::globals, "q");
    check(lua::IMapPlot::GetPlotInstance(L, &read, 1, 0, nullptr) &&
          lua::IMapPlot::EditPlotInstance(L, &edit, 1, &next) && next == 2 &&
          read == edit && edit == &host.plots.at(7), "scoped plot overloads");
    lua_settop(L, 0);
    lua_pushinteger(L, 20);
    check(lua::IMapPlot::GetPlotInstance(L, &read, 1, 0, &next) && next == 2 && !read,
          "out of bounds remains a consumed index");
    lua_settop(L, 0);
    run(L, R"(
        AreaBuilder.Recalculate()
        local area = p:GetArea()
        assert(area == q:GetArea() and area:GetID() == p:GetAreaID() and area:GetPlotCount() == 20)
        assert(area == p:GetNearestLandArea() and p:GetNearestLandPlot() == p)
        assert(p:IsAdjacentToArea(area) and q:SharesAdjacentArea(p))
        assert(not pcall(p.IsAdjacentToArea, p, q) and not pcall(p.SharesAdjacentArea, p, area))
        assert(not area:IsWater() and not area:IsMountains() and not area:IsCanyons())
        assert(area:HasNoFlatCoast() and area:GetRiverEdgeCount() == 0)
        assert(area:GetImprovementCount("1") == 0 and area:GetTotalImprovements() == 0)
        assert(area:GetTotalResources() == 0 and area:GetTotalNaturalWonders() == 0)
        assert(not pcall(area.GetResourceCount, area, -1) and not pcall(area.GetImprovementCount, area, 3))
        local b = area:GetBoundaries()
        assert(b.NorthEdge == 3 and b.SouthEdge == 0 and b.WestEdge == 0 and b.EastEdge == 4)
        assert(p:GetTerrainType() == 0 and p:GetTerrainClassType() == 17)
        assert(p:IsFlatlands() and p:IsOpenGround() and not p:IsRoughGround())
        assert(q:IsHills() and q:IsRoughGround() and not q:IsFlatlands() and not q:IsOpenGround())
        assert(not p:IsMountain() and not p:IsCanyon() and not p:IsImpassable())
        assert(not p:IsWater() and not p:IsLake() and not p:IsCoastalLand(-1))
        assert(not p:IsAdjacentOwned() and not p:IsAdjacentPlayer(2))
        feature = p:GetFeature()
        assert(feature:GetType() == -1 and feature:GetDirection() == -1)
        assert(table.concat(feature:GetPlots(), ',') == '6')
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
        assert(p:GetFeatureType() == 0 and p:IsNaturalWonder())
        assert(feature == p:GetFeature() and feature:GetType() == 0)
        assert(table.concat(feature:GetPlots(), ',') == '7,6')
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
        assert(r:GetResourceType() == 1 and r:GetResourceCount() == 2)
        assert(r:GetArea():GetResourceCount(1) == 1 and r:GetArea():GetTotalResources() == 1)
        resourceHash = r:GetResourceTypeHash()
        assert(Map.GetResourceCount('RESOURCE_TEST') == 1 and Map.GetLandResourceCount(1) == 1)
        assert(Map.GetResourceCount('') == 0 and Map.GetResourceCount() == 0)
        R.SetResourceCount(r,-1)
        assert(R.GetAdjacentResourceCount(p) == 0)
        R.ChangeResourceCount(r,5)
        assert(R.GetAdjacentResourceCount(p,8,9) == 5)
        assert(R.GetAdjacentResourceCount(6) == 5 and R.GetAdjacentResourceCount(1,1) == 5)
        assert(R.GetAdjacentResourceCount() == 0 and R.GetAdjacentResourceCount(1,2,3) == 0)
        assert(r:GetResourceCount() == 5)
        R.SetResourceType(r,-1)
        assert(r:GetResourceType() == -1 and r:GetResourceTypeHash() == -1)
        assert(Map.GetResourceCount(1) == 0)
        assert(not pcall(T.SetNEOfRiver,r,true,0,{}))
    )");
    lua_getfield(L, lua::detail::globals, "resourceHash");
    check(lua_tointeger(L, -1) == int(f.defs.resources[1].hash), "signed raw resource hash");
    lua_settop(L, 0);
    check(f.yields.plots.at(11).river && !rivers.GetNumRivers(), "river flag precedes ID error");
    run(L, R"(
        local r = Map.GetPlotByIndex(11)
        T.SetNEOfRiver(r,true,0,6)
        T.SetNWOfRiver(r,true,3,6)
        T.SetWOfRiver(r,true,4,7)
    )");
    using D = MapTurn::RiverDirection;
    check(rivers.GetRiverIDAtEdge(11, D::southwest) == 6 &&
          rivers.GetRiverIDAtEdge(11, D::southeast) == 6 &&
          rivers.GetRiverIDAtEdge(11, D::east) == 7, "three river directions");
    run(L, R"(
        local r = Map.GetPlotByIndex(11)
        assert(r:IsRiver() and r:IsRiverSide() and r:IsRiverAdjacent() and r:IsFreshWater())
        assert(r:IsNEOfRiver() and r:IsNWOfRiver() and r:IsWOfRiver())
        assert(r:GetRiverEFlowDirection() == 4 and r:GetRiverSEFlowDirection() == 3)
        assert(r:GetRiverSWFlowDirection() == 0 and r:GetRiverCrossingCount() == 3)
        assert(r:IsRiverConnection(0) and not r:IsRiverConnection(-1))
        assert(r:IsRiverCrossing("1") and not r:IsRiverCrossing(-1))
        assert(r:IsRiverCrossingToPlot(Map.GetPlotByIndex(12)))
        assert(not r:IsRiverCrossingFlowClockwise(1) and not pcall(r.IsRiverCrossingToPlot, r, {}))
        T.SetWOfRiver(r,false,-1,{})
        T.SetNEOfRiver(r,false,-1)
        T.SetNWOfRiver(r,false,-1)
        assert(not pcall(T.GetRandomNumber,9) and not pcall(T.GetRandomNumber,{},'reason'))
    )");
    check(!f.yields.plots.at(11).river && rivers.GetRiverIDs(11).empty(), "removed river edges");
    Components::Context context;
    Components::Game components{context, {}};
    f.game.components = &components;
    auto& manager = GameCore::Rules::Manager::Get(components);
    manager.Register("YIELDS", {});
    manager.CreateRules();
    f.defs.districts.resize(2);
    f.defs.adjacency = {{"Wonder", {1, 3}, 1}};
    f.defs.adjacency[0].feature = 0;
    f.defs.districts[1].adjacency = {0};
    py::Player viewer;
    viewer.unlocked.resize(2);
    f.yields.players.slots[2] = {0, &viewer};
    f.defs.resources[1].changes = {py::ResourceYield{1, 4}};
    f.defs.conditions = {py::Condition{f.defs.resources[1].hash, true}};
    GameEffects::PlotYieldData effects{nullptr, nullptr, GameCore::ImprovementTypes(-1)};
    effects.ChangePlotYield(GameCore::YieldTypes(1), 5);
    auto& data = f.yields.plots[11];
    data.effects = &effects;
    data.resource = 1;
    f.yields.plots[7].owner = 2;
    f.yields.plots[7].appeal = -3;
    f.grants.layer_zero_counts[7] = 2;
    UnitPillage::World pillage{f.build, f};
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    f.harvest.routes = &routes;
    pillage.routes[7].type = 2;
    pillage.routes[7].movement.pillaged = true;
    Builder::Planting planting{f.terrain};
    GameCore::Rules::Appeal::Instance appeal{planting};
    f.cities.appeal = &appeal;
    planting.SetFeatureHasBeenAdded(*f.map.GetPlot(6), true);
    run(L, R"(
        local r = Map.GetPlotByIndex(11)
        assert(not r:IsRiver() and r:GetRiverCrossingCount() == 0)
        assert(r:GetYield(1) == 4 and r:GetYield(1, false) == 9 and r:GetYield(1, 0) == 4)
        assert(r:GetYield("1", true, 2) == 0 and r:GetResourceType() == 1)
        assert(r:GetYield(1, true, -1) == 4 and r:GetYield(1, true, 68) == 4)
        assert(p:GetAdjacencyYield(2, 7, 1) == 0 and p:GetAdjacencyYield(2, 7, 1, 1) == 3)
        assert(q:IsUnit() and q:GetUnitCount() == 2 and q:GetAppeal() == -3)
        assert(p:IsAdjacentOwned() and p:IsAdjacentPlayer('2', true))
        assert(q:IsRoute() and q:IsRoutePillaged() and q:GetRouteType() == 2)
        assert(not p:IsRoute() and p:GetRouteType() == -1 and not p:IsRoutePillaged())
        assert(p:HasFeatureBeenAdded() and not q:HasFeatureBeenAdded())
    )");
    viewer.unlocked[1] = true;
    run(L, "assert(Map.GetPlotByIndex(11):GetYield(1, true, 2) == 4)");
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
        gameplayLibraries();
        stockMap();
        startRegions();
        climate_queries();
        generation();
        builders();
        exercise();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
