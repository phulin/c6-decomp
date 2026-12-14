#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameClimate : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager> {
public:
    // XP2 declaration 0x2cb5610
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb5a70
    static int32_t lGetClimateChangeLevel(lua_State * L);
    // XP2 declaration 0x2cb5aa0
    static int32_t lGetClimateChangeFromRealism(lua_State * L);
    // XP2 declaration 0x2cb5ad0
    static int32_t lGetClimateChangeFromTemperature(lua_State * L);
    // XP2 declaration 0x2cb5b00
    static int32_t lGetClimateChangeForLastSeaLevelEvent(lua_State * L);
    // XP2 declaration 0x2cb5b30
    static int32_t lGetSeverityForLastSeaLevelEvent(lua_State * L);
    // XP2 declaration 0x2cb5b60
    static int32_t lGetTemperatureChange(lua_State * L);
    // XP2 declaration 0x2cb5b90
    static int32_t lGetCurrentAverageTemperature(lua_State * L);
    // XP2 declaration 0x2cb5be0
    static int32_t lGetTotalCO2Footprint(lua_State * L);
    // XP2 declaration 0x2cb5c10
    static int32_t lGetPlayerCO2Footprint(lua_State * L);
    // XP2 declaration 0x2cb5c70
    static int32_t lGetCO2FootprintModifier(lua_State * L);
    // XP2 declaration 0x2cb5ca0
    static int32_t lGetDeforestationType(lua_State * L);
    // XP2 declaration 0x2cb5cd0
    static int32_t lGetNextIceLossTurns(lua_State * L);
    // XP2 declaration 0x2cb5d00
    static int32_t lGetNextSeaLevelRiseTurns(lua_State * L);
    // XP2 declaration 0x2cb5d30
    static int32_t lGetPlayerResourceConsumption(lua_State * L);
    // XP2 declaration 0x2cb5da0
    static int32_t lGetPlayerRawResourceConsumption(lua_State * L);
    // XP2 declaration 0x2cb5e10
    static int32_t lGetPlayerResourceCO2Footprint(lua_State * L);
    // XP2 declaration 0x2cb5e80
    static int32_t lGetStormPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5ec0
    static int32_t lGetDroughtPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5f00
    static int32_t lGetFloodPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5f40
    static int32_t lGetEruptionPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5f80
    static int32_t lGetFirePercentChance(lua_State * L);
    // XP2 declaration 0x2cb5fc0
    static int32_t lGetStormClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6000
    static int32_t lGetDroughtClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6040
    static int32_t lGetFloodClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6080
    static int32_t lGetEruptionClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb60c0
    static int32_t lGetFireClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6100
    static int32_t lGetTilesFlooded(lua_State * L);
    // XP2 declaration 0x2cb6130
    static int32_t lGetTilesSubmerged(lua_State * L);
    // XP2 declaration 0x2cb6160
    static int32_t lGetNumActiveStorms(lua_State * L);
    // XP2 declaration 0x2cb6190
    static int32_t lGetActiveStormByIndex(lua_State * L);
    // XP2 declaration 0x2cb61f0
    static int32_t lGetActiveStormPlotsByIndex(lua_State * L);
    // XP2 declaration 0x2cb62f0
    static int32_t lGetActiveStormAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6360
    static int32_t lGetActiveStormIDAtPlot(lua_State * L);
    // XP2 declaration 0x2cb63e0
    static int32_t lGetActiveStormTypeAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6440
    static int32_t lGetStormByID(lua_State * L);
    // XP2 declaration 0x2cb64b0
    static int32_t lGetStormPlotsByID(lua_State * L);
    // XP2 declaration 0x2cb65c0
    static int32_t lGetNumActiveDroughts(lua_State * L);
    // XP2 declaration 0x2cb65f0
    static int32_t lGetActiveDroughtByIndex(lua_State * L);
    // XP2 declaration 0x2cb6650
    static int32_t lGetActiveDroughtPlotsByIndex(lua_State * L);
    // XP2 declaration 0x2cb6770
    static int32_t lGetActiveDroughtAtPlot(lua_State * L);
    // XP2 declaration 0x2cb67e0
    static int32_t lGetActiveDroughtIDAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6860
    static int32_t lGetActiveDroughtTypeAtPlot(lua_State * L);
    // XP2 declaration 0x2cb68c0
    static int32_t lGetDroughtTurnsAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6940
    static int32_t lGetDroughtByID(lua_State * L);
    // XP2 declaration 0x2cb69b0
    static int32_t lGetDroughtPlotsByID(lua_State * L);
    // XP2 declaration 0x2cb6ac0
    static int32_t lIsStormRevealed(lua_State * L);
    // XP2 declaration 0x2cb6b80
    static int32_t lGetNumStorms(lua_State * L);
    // XP2 declaration 0x2cb6bb0
    static int32_t lGetLocationsForPossibleTriggerableEvents(lua_State * L);
    // XP2 declaration 0x2cb6ca0
    static int32_t lGetOneOffByID(lua_State * L);
    // XP2 declaration 0x2cb6d10
    static int32_t lGetOneOffPlotsByID(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9dd0
    static const char* GetInstanceName() { return "GameClimate"; }
};

} // namespace GameCore::Lua
