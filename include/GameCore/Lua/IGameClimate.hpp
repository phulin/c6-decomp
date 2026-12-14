#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameClimate : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager> {
public:
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lGetClimateChangeLevel(lua_State* L);
    static int32_t lGetClimateChangeFromRealism(lua_State* L);
    static int32_t lGetClimateChangeFromTemperature(lua_State* L);
    static int32_t lGetClimateChangeForLastSeaLevelEvent(lua_State* L);
    static int32_t lGetSeverityForLastSeaLevelEvent(lua_State* L);
    static int32_t lGetTemperatureChange(lua_State* L);
    static int32_t lGetCurrentAverageTemperature(lua_State* L);
    static int32_t lGetTotalCO2Footprint(lua_State* L);
    static int32_t lGetPlayerCO2Footprint(lua_State* L);
    static int32_t lGetCO2FootprintModifier(lua_State* L);
    static int32_t lGetDeforestationType(lua_State* L);
    static int32_t lGetNextIceLossTurns(lua_State* L);
    static int32_t lGetNextSeaLevelRiseTurns(lua_State* L);
    static int32_t lGetPlayerResourceConsumption(lua_State* L);
    static int32_t lGetPlayerRawResourceConsumption(lua_State* L);
    static int32_t lGetPlayerResourceCO2Footprint(lua_State* L);
    static int32_t lGetStormPercentChance(lua_State* L);
    static int32_t lGetDroughtPercentChance(lua_State* L);
    static int32_t lGetFloodPercentChance(lua_State* L);
    static int32_t lGetEruptionPercentChance(lua_State* L);
    static int32_t lGetFirePercentChance(lua_State* L);
    static int32_t lGetStormClimateIncreasedChance(lua_State* L);
    static int32_t lGetDroughtClimateIncreasedChance(lua_State* L);
    static int32_t lGetFloodClimateIncreasedChance(lua_State* L);
    static int32_t lGetEruptionClimateIncreasedChance(lua_State* L);
    static int32_t lGetFireClimateIncreasedChance(lua_State* L);
    static int32_t lGetTilesFlooded(lua_State* L);
    static int32_t lGetTilesSubmerged(lua_State* L);
    static int32_t lGetNumActiveStorms(lua_State* L);
    static int32_t lGetActiveStormByIndex(lua_State* L);
    static int32_t lGetActiveStormPlotsByIndex(lua_State* L);
    static int32_t lGetActiveStormAtPlot(lua_State* L);
    static int32_t lGetActiveStormIDAtPlot(lua_State* L);
    static int32_t lGetActiveStormTypeAtPlot(lua_State* L);
    static int32_t lGetStormByID(lua_State* L);
    static int32_t lGetStormPlotsByID(lua_State* L);
    static int32_t lGetNumActiveDroughts(lua_State* L);
    static int32_t lGetActiveDroughtByIndex(lua_State* L);
    static int32_t lGetActiveDroughtPlotsByIndex(lua_State* L);
    static int32_t lGetActiveDroughtAtPlot(lua_State* L);
    static int32_t lGetActiveDroughtIDAtPlot(lua_State* L);
    static int32_t lGetActiveDroughtTypeAtPlot(lua_State* L);
    static int32_t lGetDroughtTurnsAtPlot(lua_State* L);
    static int32_t lGetDroughtByID(lua_State* L);
    static int32_t lGetDroughtPlotsByID(lua_State* L);
    static int32_t lIsStormRevealed(lua_State* L);
    static int32_t lGetNumStorms(lua_State* L);
    static int32_t lGetLocationsForPossibleTriggerableEvents(lua_State* L);
    static int32_t lGetOneOffByID(lua_State* L);
    static int32_t lGetOneOffPlotsByID(lua_State* L);
public:
    // Linux XP2 RVA 0x2ce9dd0
    static const char* GetInstanceName() { return "GameClimate"; }
};

} // namespace GameCore::Lua
