#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Lua/IGameClimate.hpp"
#include "GameCore/Scripting/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb5610
void IGameClimate::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetClimateChangeLevel, "GetClimateChangeLevel");
    RegisterMethod(L, lGetClimateChangeFromRealism, "GetClimateChangeFromRealism");
    RegisterMethod(L, lGetClimateChangeFromTemperature, "GetClimateChangeFromTemperature");
    RegisterMethod(L, lGetClimateChangeForLastSeaLevelEvent, "GetClimateChangeForLastSeaLevelEvent");
    RegisterMethod(L, lGetSeverityForLastSeaLevelEvent, "GetSeverityForLastSeaLevelEvent");
    RegisterMethod(L, lGetTemperatureChange, "GetTemperatureChange");
    RegisterMethod(L, lGetCurrentAverageTemperature, "GetCurrentAverageTemperature");
    RegisterMethod(L, lGetTotalCO2Footprint, "GetTotalCO2Footprint");
    RegisterMethod(L, lGetPlayerCO2Footprint, "GetPlayerCO2Footprint");
    RegisterMethod(L, lGetCO2FootprintModifier, "GetCO2FootprintModifier");
    RegisterMethod(L, lGetDeforestationType, "GetDeforestationType");
    RegisterMethod(L, lGetNextIceLossTurns, "GetNextIceLossTurns");
    RegisterMethod(L, lGetNextSeaLevelRiseTurns, "GetNextSeaLevelRiseTurns");
    RegisterMethod(L, lGetPlayerResourceConsumption, "GetPlayerResourceConsumption");
    RegisterMethod(L, lGetPlayerRawResourceConsumption, "GetPlayerRawResourceConsumption");
    RegisterMethod(L, lGetPlayerResourceCO2Footprint, "GetPlayerResourceCO2Footprint");
    RegisterMethod(L, lGetStormPercentChance, "GetStormPercentChance");
    RegisterMethod(L, lGetDroughtPercentChance, "GetDroughtPercentChance");
    RegisterMethod(L, lGetFloodPercentChance, "GetFloodPercentChance");
    RegisterMethod(L, lGetEruptionPercentChance, "GetEruptionPercentChance");
    RegisterMethod(L, lGetFirePercentChance, "GetFirePercentChance");
    RegisterMethod(L, lGetStormClimateIncreasedChance, "GetStormClimateIncreasedChance");
    RegisterMethod(L, lGetDroughtClimateIncreasedChance, "GetDroughtClimateIncreasedChance");
    RegisterMethod(L, lGetFloodClimateIncreasedChance, "GetFloodClimateIncreasedChance");
    RegisterMethod(L, lGetEruptionClimateIncreasedChance, "GetEruptionClimateIncreasedChance");
    RegisterMethod(L, lGetFireClimateIncreasedChance, "GetFireClimateIncreasedChance");
    RegisterMethod(L, lGetTilesFlooded, "GetTilesFlooded");
    RegisterMethod(L, lGetTilesSubmerged, "GetTilesSubmerged");
    RegisterMethod(L, lGetNumActiveStorms, "GetNumActiveStorms");
    RegisterMethod(L, lGetActiveStormByIndex, "GetActiveStormByIndex");
    RegisterMethod(L, lGetActiveStormPlotsByIndex, "GetActiveStormPlotsByIndex");
    RegisterMethod(L, lGetActiveStormAtPlot, "GetActiveStormAtPlot");
    RegisterMethod(L, lGetActiveStormIDAtPlot, "GetActiveStormIDAtPlot");
    RegisterMethod(L, lGetActiveStormTypeAtPlot, "GetActiveStormTypeAtPlot");
    RegisterMethod(L, lGetStormByID, "GetStormByID");
    RegisterMethod(L, lGetStormPlotsByID, "GetStormPlotsByID");
    RegisterMethod(L, lGetNumActiveDroughts, "GetNumActiveDroughts");
    RegisterMethod(L, lGetActiveDroughtByIndex, "GetActiveDroughtByIndex");
    RegisterMethod(L, lGetActiveDroughtPlotsByIndex, "GetActiveDroughtPlotsByIndex");
    RegisterMethod(L, lGetActiveDroughtAtPlot, "GetActiveDroughtAtPlot");
    RegisterMethod(L, lGetActiveDroughtIDAtPlot, "GetActiveDroughtIDAtPlot");
    RegisterMethod(L, lGetActiveDroughtTypeAtPlot, "GetActiveDroughtTypeAtPlot");
    RegisterMethod(L, lGetDroughtTurnsAtPlot, "GetDroughtTurnsAtPlot");
    RegisterMethod(L, lGetDroughtByID, "GetDroughtByID");
    RegisterMethod(L, lGetDroughtPlotsByID, "GetDroughtPlotsByID");
    RegisterMethod(L, lIsStormRevealed, "IsStormRevealed");
    RegisterMethod(L, lGetNumStorms, "GetNumStorms");
    RegisterMethod(L, lGetLocationsForPossibleTriggerableEvents, "GetLocationsForPossibleTriggerableEvents");
    RegisterMethod(L, lGetOneOffByID, "GetOneOffByID");
    RegisterMethod(L, lGetOneOffPlotsByID, "GetOneOffPlotsByID");
    GameCore::Scripting::Manager::IsGameCoreState(L);
}

namespace {

const GameCore::Game::Climate::ClimateDataModel& sharedWeather(lua_State* L) {
    const auto* weather = climate::GetSharedData(L).weather;
    if (!weather) luaL_error(L, "No weather bound to this climate model.");
    return climate::GetSharedData(L).GetClimateModel();
}

const Simulation::RandomEvents::Manager& liveEvents(lua_State* L) {
    const auto* terrain = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!terrain || !terrain->GetClimate().weather)
        luaL_error(L, "No random events bound to this map.");
    return terrain->GetClimate().weather->events;
}

void pushClimatePlots(lua_State* L, const std::vector<int>& plots) {
    lua_createtable(L, int(plots.size()), 0);
    int index = 1;
    for (const int plot : plots) {
        lua_pushinteger(L, plot);
        lua_rawseti(L, -2, index++);
    }
}

} // namespace

// Linux XP2 RVA 0x2cb5a70
int32_t IGameClimate::lGetClimateChangeLevel(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetClimateModel();
    lua_pushinteger(L, model.GetClimateChangeLevel());
    return 1;
}

// Linux XP2 RVA 0x2cb5aa0
int32_t IGameClimate::lGetClimateChangeFromRealism(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetClimateModel();
    lua_pushinteger(L, model.GetClimateChangeFromRealism());
    return 1;
}

// Linux XP2 RVA 0x2cb5ad0
int32_t IGameClimate::lGetClimateChangeFromTemperature(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetClimateModel();
    lua_pushinteger(L, model.GetClimateChangeFromTemperature());
    return 1;
}

// Linux XP2 RVA 0x2cb5b00
int32_t IGameClimate::lGetClimateChangeForLastSeaLevelEvent(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetSeaLevelModel();
    lua_pushinteger(L, model.GetClimateChangeForLastSeaLevelEvent());
    return 1;
}

// Linux XP2 RVA 0x2cb5b30
int32_t IGameClimate::lGetSeverityForLastSeaLevelEvent(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetSeaLevelModel();
    lua_pushinteger(L, model.GetSeverityForLastSeaLevelEvent());
    return 1;
}

// Linux XP2 RVA 0x2cb5b60
int32_t IGameClimate::lGetTemperatureChange(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    lua_pushnumber(L, model.GetTemperatureChange());
    return 1;
}

// Linux XP2 RVA 0x2cb5b90
int32_t IGameClimate::lGetCurrentAverageTemperature(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    lua_pushnumber(L, float(model.GetCurrentAverageTemperature().raw) / 256.0f);
    return 1;
}

// Linux XP2 RVA 0x2cb5be0
int32_t IGameClimate::lGetTotalCO2Footprint(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    lua_pushinteger(L, model.GetTotalCO2Footprint());
    return 1;
}

// Linux XP2 RVA 0x2cb5c10
int32_t IGameClimate::lGetPlayerCO2Footprint(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    const bool turn = lua_toboolean(L, 3);
    const int player = int(Utility::GetPlayerID(L, 1));
    lua_pushinteger(L, model.GetPlayerCO2Footprint(player, turn));
    return 1;
}

// Linux XP2 RVA 0x2cb5c70
int32_t IGameClimate::lGetCO2FootprintModifier(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    lua_pushinteger(L, model.GetCO2FootprintModifier());
    return 1;
}

// Linux XP2 RVA 0x2cb5ca0
int32_t IGameClimate::lGetDeforestationType(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    lua_pushinteger(L, model.GetDeforestationType());
    return 1;
}

// Linux XP2 RVA 0x2cb5cd0
int32_t IGameClimate::lGetNextIceLossTurns(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    lua_pushinteger(L, model.GetNextIceLossTurns());
    return 1;
}

// Linux XP2 RVA 0x2cb5d00
int32_t IGameClimate::lGetNextSeaLevelRiseTurns(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetAtmosphereModel();
    lua_pushinteger(L, model.GetNextSeaLevelRiseTurns());
    return 1;
}

// Linux XP2 RVA 0x2cb5d30
int32_t IGameClimate::lGetPlayerResourceConsumption(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetResourceModel();
    const bool turn = lua_toboolean(L, 3);
    const int player = int(Utility::GetPlayerID(L, 1));
    const int resource = Utility::GetNumberOrHash(L, 2);
    lua_pushinteger(L, model.GetPlayerResourceConsumption(player, resource, turn));
    return 1;
}

// Linux XP2 RVA 0x2cb5da0
int32_t IGameClimate::lGetPlayerRawResourceConsumption(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetResourceModel();
    const bool turn = lua_toboolean(L, 3);
    const int player = int(Utility::GetPlayerID(L, 1));
    const int resource = Utility::GetNumberOrHash(L, 2);
    lua_pushinteger(L, model.GetPlayerRawResourceConsumption(player, resource, turn));
    return 1;
}

// Linux XP2 RVA 0x2cb5e10
int32_t IGameClimate::lGetPlayerResourceCO2Footprint(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetResourceModel();
    const bool turn = lua_toboolean(L, 3);
    const int player = int(Utility::GetPlayerID(L, 1));
    const int resource = Utility::GetNumberOrHash(L, 2);
    lua_pushinteger(L, model.GetPlayerResourceCO2Footprint(player, resource, turn));
    return 1;
}

// Linux XP2 RVA 0x2cb5e80
int32_t IGameClimate::lGetStormPercentChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetStormPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5ec0
int32_t IGameClimate::lGetDroughtPercentChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetDroughtPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5f00
int32_t IGameClimate::lGetFloodPercentChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetFloodPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5f40
int32_t IGameClimate::lGetEruptionPercentChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetEruptionPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5f80
int32_t IGameClimate::lGetFirePercentChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetFirePercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5fc0
int32_t IGameClimate::lGetStormClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetStormClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6000
int32_t IGameClimate::lGetDroughtClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetDroughtClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6040
int32_t IGameClimate::lGetFloodClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetFloodClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6080
int32_t IGameClimate::lGetEruptionClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetEruptionClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb60c0
int32_t IGameClimate::lGetFireClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, liveEvents(L).GetFireClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6100
int32_t IGameClimate::lGetTilesFlooded(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetSeaLevelModel();
    lua_pushinteger(L, model.GetTilesFlooded());
    return 1;
}

// Linux XP2 RVA 0x2cb6130
int32_t IGameClimate::lGetTilesSubmerged(lua_State* L) {
    const auto& model = climate::GetSharedData(L).GetSeaLevelModel();
    lua_pushinteger(L, model.GetTilesSubmerged());
    return 1;
}

// Linux XP2 RVA 0x2cb6160
int32_t IGameClimate::lGetNumActiveStorms(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    lua_pushinteger(L, model.GetNumActiveStorms());
    return 1;
}

// Linux XP2 RVA 0x2cb6190
int32_t IGameClimate::lGetActiveStormByIndex(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    const auto* site = model.GetActiveStormByIndex(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    PushStorm(L, site);
    return 1;
}

// Linux XP2 RVA 0x2cb61f0
int32_t IGameClimate::lGetActiveStormPlotsByIndex(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    const auto* site = model.GetActiveStormByIndex(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    pushClimatePlots(L, model.GetStormPlots(*site));
    return 1;
}

// Linux XP2 RVA 0x2cb62f0
int32_t IGameClimate::lGetActiveStormAtPlot(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    int plot;
    if (!Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) return 0;
    const auto* site = model.GetActiveStormAtPlot(plot);
    if (!site) return 0;
    PushStorm(L, site);
    return 1;
}

// Linux XP2 RVA 0x2cb6360
int32_t IGameClimate::lGetActiveStormIDAtPlot(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr))
        lua_pushinteger(L, model.GetActiveStormIDAtPlot(plot));
    else
        lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2cb63e0
int32_t IGameClimate::lGetActiveStormTypeAtPlot(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    int plot;
    lua_pushinteger(L, Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)
        ? model.GetActiveStormTypeAtPlot(plot) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cb6440
int32_t IGameClimate::lGetStormByID(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    const auto* site = model.GetStormByID(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    PushStorm(L, site);
    return 1;
}

// Linux XP2 RVA 0x2cb64b0
int32_t IGameClimate::lGetStormPlotsByID(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    const auto* site = model.GetStormByID(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    pushClimatePlots(L, model.GetStormPlots(*site));
    return 1;
}

// Linux XP2 RVA 0x2cb65c0
int32_t IGameClimate::lGetNumActiveDroughts(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    lua_pushinteger(L, model.GetNumActiveDroughts());
    return 1;
}

// Linux XP2 RVA 0x2cb65f0
int32_t IGameClimate::lGetActiveDroughtByIndex(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    const auto* site = model.GetActiveDroughtByIndex(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    PushDrought(L, site);
    return 1;
}

// Linux XP2 RVA 0x2cb6650
int32_t IGameClimate::lGetActiveDroughtPlotsByIndex(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    const auto* site = model.GetActiveDroughtByIndex(int(lua_tointeger(L, 1)));
    if (!site || !site->IsActive()) return 0;
    std::vector<int> plots;
    model.GetDroughtPlots(*site, plots);
    pushClimatePlots(L, plots);
    return 1;
}

// Linux XP2 RVA 0x2cb6770
int32_t IGameClimate::lGetActiveDroughtAtPlot(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    int plot;
    if (!Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) return 0;
    const auto* site = model.GetActiveDroughtAtPlot(plot);
    if (!site) return 0;
    PushDrought(L, site);
    return 1;
}

// Linux XP2 RVA 0x2cb67e0
int32_t IGameClimate::lGetActiveDroughtIDAtPlot(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr))
        lua_pushinteger(L, model.GetActiveDroughtIDAtPlot(plot));
    else
        lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2cb6860
int32_t IGameClimate::lGetActiveDroughtTypeAtPlot(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    int plot;
    lua_pushinteger(L, Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)
        ? model.GetActiveDroughtTypeAtPlot(plot) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cb68c0
int32_t IGameClimate::lGetDroughtTurnsAtPlot(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    int plot;
    if (!Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) return 0;
    const auto* site = model.GetActiveDroughtAtPlot(plot);
    if (!site) return 0;
    const auto turn = ScriptMapBindings::Get(L).map.world.game.GetCurrentGameTurn();
    lua_pushinteger(L, int(unsigned(site->GetEndTurn()) - unsigned(turn)));
    return 1;
}

// Linux XP2 RVA 0x2cb6940
int32_t IGameClimate::lGetDroughtByID(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    const auto* site = model.GetDroughtByID(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    PushDrought(L, site);
    return 1;
}

// Linux XP2 RVA 0x2cb69b0
int32_t IGameClimate::lGetDroughtPlotsByID(lua_State* L) {
    const GameCore::Game::Climate::DroughtModel& model = sharedWeather(L);
    const auto* site = model.GetDroughtByID(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    std::vector<int> plots;
    model.GetDroughtPlots(*site, plots);
    pushClimatePlots(L, plots);
    return 1;
}

// Linux XP2 RVA 0x2cb6ac0
int32_t IGameClimate::lIsStormRevealed(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    const int index = int(lua_tointeger(L, 1));
    const int player = int(lua_tointeger(L, 2));
    const auto* storm = model.GetStormByIndex(index);
    if (!storm) return 0;
    const int endpoint = storm->GetTurnEndPlot();
    if (endpoint < 0) return 0;
    const int id = model.GetActiveStormIDAtPlot(endpoint);
    if (id != -1 && !sharedWeather(L).GetValues().weather->effects.revealed)
        return luaL_error(L, "No player visibility bound to this weather model.");
    lua_pushboolean(L, model.IsStormRevealed(id, player));
    return 1;
}

// Linux XP2 RVA 0x2cb6b80
int32_t IGameClimate::lGetNumStorms(lua_State* L) {
    const GameCore::Game::Climate::StormModel& model = sharedWeather(L);
    lua_pushinteger(L, model.GetNumStorms());
    return 1;
}

// Linux XP2 RVA 0x2cb6bb0
int32_t IGameClimate::lGetLocationsForPossibleTriggerableEvents(lua_State* L) {
    const auto* damage = liveEvents(L).damage_manager;
    if (!damage) return luaL_error(L, "No disaster damage manager bound to this game.");
    const int player = int(lua_tointeger(L, 1));
    std::vector<int> plots;
    damage->GetLocationsForPossibleTriggerableEvents(player, plots, -1);
    // XP2 reports one result even when it leaves the stack unchanged.
    if (!plots.empty()) pushClimatePlots(L, plots);
    return 1;
}

// Linux XP2 RVA 0x2cb6ca0
int32_t IGameClimate::lGetOneOffByID(lua_State* L) {
    const GameCore::Game::Climate::OneOffModel& model = sharedWeather(L);
    const auto* site = model.GetOneOffByID(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    PushOneOff(L, site);
    return 1;
}

// Linux XP2 RVA 0x2cb6d10
int32_t IGameClimate::lGetOneOffPlotsByID(lua_State* L) {
    const GameCore::Game::Climate::OneOffModel& model = sharedWeather(L);
    const auto* site = model.GetOneOffByID(int(lua_tointeger(L, 1)));
    if (!site) return 0;
    std::vector<int> plots;
    model.GetOneOffPlots(*site, plots);
    pushClimatePlots(L, plots);
    return 1;
}

// Linux XP2 RVA 0x2ce9dd0
const char* IGameClimate::GetInstanceName() { return "GameClimate"; }

} // namespace GameCore::Lua
