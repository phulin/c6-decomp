#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameClimate : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager">> {
public:
    // XP2 declaration 0x2cb5610
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb5a70
    // DWARF: static int32 lGetClimateChangeLevel(lua_State * L);
    static int32_t lGetClimateChangeLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5aa0
    // DWARF: static int32 lGetClimateChangeFromRealism(lua_State * L);
    static int32_t lGetClimateChangeFromRealism(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5ad0
    // DWARF: static int32 lGetClimateChangeFromTemperature(lua_State * L);
    static int32_t lGetClimateChangeFromTemperature(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5b00
    // DWARF: static int32 lGetClimateChangeForLastSeaLevelEvent(lua_State * L);
    static int32_t lGetClimateChangeForLastSeaLevelEvent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5b30
    // DWARF: static int32 lGetSeverityForLastSeaLevelEvent(lua_State * L);
    static int32_t lGetSeverityForLastSeaLevelEvent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5b60
    // DWARF: static int32 lGetTemperatureChange(lua_State * L);
    static int32_t lGetTemperatureChange(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5b90
    // DWARF: static int32 lGetCurrentAverageTemperature(lua_State * L);
    static int32_t lGetCurrentAverageTemperature(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5be0
    // DWARF: static int32 lGetTotalCO2Footprint(lua_State * L);
    static int32_t lGetTotalCO2Footprint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5c10
    // DWARF: static int32 lGetPlayerCO2Footprint(lua_State * L);
    static int32_t lGetPlayerCO2Footprint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5c70
    // DWARF: static int32 lGetCO2FootprintModifier(lua_State * L);
    static int32_t lGetCO2FootprintModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5ca0
    // DWARF: static int32 lGetDeforestationType(lua_State * L);
    static int32_t lGetDeforestationType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5cd0
    // DWARF: static int32 lGetNextIceLossTurns(lua_State * L);
    static int32_t lGetNextIceLossTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5d00
    // DWARF: static int32 lGetNextSeaLevelRiseTurns(lua_State * L);
    static int32_t lGetNextSeaLevelRiseTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5d30
    // DWARF: static int32 lGetPlayerResourceConsumption(lua_State * L);
    static int32_t lGetPlayerResourceConsumption(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5da0
    // DWARF: static int32 lGetPlayerRawResourceConsumption(lua_State * L);
    static int32_t lGetPlayerRawResourceConsumption(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5e10
    // DWARF: static int32 lGetPlayerResourceCO2Footprint(lua_State * L);
    static int32_t lGetPlayerResourceCO2Footprint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5e80
    // DWARF: static int32 lGetStormPercentChance(lua_State * L);
    static int32_t lGetStormPercentChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5ec0
    // DWARF: static int32 lGetDroughtPercentChance(lua_State * L);
    static int32_t lGetDroughtPercentChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5f00
    // DWARF: static int32 lGetFloodPercentChance(lua_State * L);
    static int32_t lGetFloodPercentChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5f40
    // DWARF: static int32 lGetEruptionPercentChance(lua_State * L);
    static int32_t lGetEruptionPercentChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5f80
    // DWARF: static int32 lGetFirePercentChance(lua_State * L);
    static int32_t lGetFirePercentChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb5fc0
    // DWARF: static int32 lGetStormClimateIncreasedChance(lua_State * L);
    static int32_t lGetStormClimateIncreasedChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6000
    // DWARF: static int32 lGetDroughtClimateIncreasedChance(lua_State * L);
    static int32_t lGetDroughtClimateIncreasedChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6040
    // DWARF: static int32 lGetFloodClimateIncreasedChance(lua_State * L);
    static int32_t lGetFloodClimateIncreasedChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6080
    // DWARF: static int32 lGetEruptionClimateIncreasedChance(lua_State * L);
    static int32_t lGetEruptionClimateIncreasedChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb60c0
    // DWARF: static int32 lGetFireClimateIncreasedChance(lua_State * L);
    static int32_t lGetFireClimateIncreasedChance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6100
    // DWARF: static int32 lGetTilesFlooded(lua_State * L);
    static int32_t lGetTilesFlooded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6130
    // DWARF: static int32 lGetTilesSubmerged(lua_State * L);
    static int32_t lGetTilesSubmerged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6160
    // DWARF: static int32 lGetNumActiveStorms(lua_State * L);
    static int32_t lGetNumActiveStorms(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6190
    // DWARF: static int32 lGetActiveStormByIndex(lua_State * L);
    static int32_t lGetActiveStormByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb61f0
    // DWARF: static int32 lGetActiveStormPlotsByIndex(lua_State * L);
    static int32_t lGetActiveStormPlotsByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb62f0
    // DWARF: static int32 lGetActiveStormAtPlot(lua_State * L);
    static int32_t lGetActiveStormAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6360
    // DWARF: static int32 lGetActiveStormIDAtPlot(lua_State * L);
    static int32_t lGetActiveStormIDAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb63e0
    // DWARF: static int32 lGetActiveStormTypeAtPlot(lua_State * L);
    static int32_t lGetActiveStormTypeAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6440
    // DWARF: static int32 lGetStormByID(lua_State * L);
    static int32_t lGetStormByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb64b0
    // DWARF: static int32 lGetStormPlotsByID(lua_State * L);
    static int32_t lGetStormPlotsByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb65c0
    // DWARF: static int32 lGetNumActiveDroughts(lua_State * L);
    static int32_t lGetNumActiveDroughts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb65f0
    // DWARF: static int32 lGetActiveDroughtByIndex(lua_State * L);
    static int32_t lGetActiveDroughtByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6650
    // DWARF: static int32 lGetActiveDroughtPlotsByIndex(lua_State * L);
    static int32_t lGetActiveDroughtPlotsByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6770
    // DWARF: static int32 lGetActiveDroughtAtPlot(lua_State * L);
    static int32_t lGetActiveDroughtAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb67e0
    // DWARF: static int32 lGetActiveDroughtIDAtPlot(lua_State * L);
    static int32_t lGetActiveDroughtIDAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6860
    // DWARF: static int32 lGetActiveDroughtTypeAtPlot(lua_State * L);
    static int32_t lGetActiveDroughtTypeAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb68c0
    // DWARF: static int32 lGetDroughtTurnsAtPlot(lua_State * L);
    static int32_t lGetDroughtTurnsAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6940
    // DWARF: static int32 lGetDroughtByID(lua_State * L);
    static int32_t lGetDroughtByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb69b0
    // DWARF: static int32 lGetDroughtPlotsByID(lua_State * L);
    static int32_t lGetDroughtPlotsByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6ac0
    // DWARF: static int32 lIsStormRevealed(lua_State * L);
    static int32_t lIsStormRevealed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6b80
    // DWARF: static int32 lGetNumStorms(lua_State * L);
    static int32_t lGetNumStorms(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6bb0
    // DWARF: static int32 lGetLocationsForPossibleTriggerableEvents(lua_State * L);
    static int32_t lGetLocationsForPossibleTriggerableEvents(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6ca0
    // DWARF: static int32 lGetOneOffByID(lua_State * L);
    static int32_t lGetOneOffByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb6d10
    // DWARF: static int32 lGetOneOffPlotsByID(lua_State * L);
    static int32_t lGetOneOffPlotsByID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9dd0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
