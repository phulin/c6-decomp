#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Climate { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameClimate : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager> {
public:
    // XP2 declaration 0x2ce9dd0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cb5610
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb5a70
    static int32 lGetClimateChangeLevel(lua_State * L);
    // XP2 declaration 0x2cb5aa0
    static int32 lGetClimateChangeFromRealism(lua_State * L);
    // XP2 declaration 0x2cb5ad0
    static int32 lGetClimateChangeFromTemperature(lua_State * L);
    // XP2 declaration 0x2cb5b00
    static int32 lGetClimateChangeForLastSeaLevelEvent(lua_State * L);
    // XP2 declaration 0x2cb5b30
    static int32 lGetSeverityForLastSeaLevelEvent(lua_State * L);
    // XP2 declaration 0x2cb5b60
    static int32 lGetTemperatureChange(lua_State * L);
    // XP2 declaration 0x2cb5b90
    static int32 lGetCurrentAverageTemperature(lua_State * L);
    // XP2 declaration 0x2cb5be0
    static int32 lGetTotalCO2Footprint(lua_State * L);
    // XP2 declaration 0x2cb5c10
    static int32 lGetPlayerCO2Footprint(lua_State * L);
    // XP2 declaration 0x2cb5c70
    static int32 lGetCO2FootprintModifier(lua_State * L);
    // XP2 declaration 0x2cb5ca0
    static int32 lGetDeforestationType(lua_State * L);
    // XP2 declaration 0x2cb5cd0
    static int32 lGetNextIceLossTurns(lua_State * L);
    // XP2 declaration 0x2cb5d00
    static int32 lGetNextSeaLevelRiseTurns(lua_State * L);
    // XP2 declaration 0x2cb5d30
    static int32 lGetPlayerResourceConsumption(lua_State * L);
    // XP2 declaration 0x2cb5da0
    static int32 lGetPlayerRawResourceConsumption(lua_State * L);
    // XP2 declaration 0x2cb5e10
    static int32 lGetPlayerResourceCO2Footprint(lua_State * L);
    // XP2 declaration 0x2cb5e80
    static int32 lGetStormPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5ec0
    static int32 lGetDroughtPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5f00
    static int32 lGetFloodPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5f40
    static int32 lGetEruptionPercentChance(lua_State * L);
    // XP2 declaration 0x2cb5f80
    static int32 lGetFirePercentChance(lua_State * L);
    // XP2 declaration 0x2cb5fc0
    static int32 lGetStormClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6000
    static int32 lGetDroughtClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6040
    static int32 lGetFloodClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6080
    static int32 lGetEruptionClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb60c0
    static int32 lGetFireClimateIncreasedChance(lua_State * L);
    // XP2 declaration 0x2cb6100
    static int32 lGetTilesFlooded(lua_State * L);
    // XP2 declaration 0x2cb6130
    static int32 lGetTilesSubmerged(lua_State * L);
    // XP2 declaration 0x2cb6160
    static int32 lGetNumActiveStorms(lua_State * L);
    // XP2 declaration 0x2cb6190
    static int32 lGetActiveStormByIndex(lua_State * L);
    // XP2 declaration 0x2cb61f0
    static int32 lGetActiveStormPlotsByIndex(lua_State * L);
    // XP2 declaration 0x2cb62f0
    static int32 lGetActiveStormAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6360
    static int32 lGetActiveStormIDAtPlot(lua_State * L);
    // XP2 declaration 0x2cb63e0
    static int32 lGetActiveStormTypeAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6440
    static int32 lGetStormByID(lua_State * L);
    // XP2 declaration 0x2cb64b0
    static int32 lGetStormPlotsByID(lua_State * L);
    // XP2 declaration 0x2cb65c0
    static int32 lGetNumActiveDroughts(lua_State * L);
    // XP2 declaration 0x2cb65f0
    static int32 lGetActiveDroughtByIndex(lua_State * L);
    // XP2 declaration 0x2cb6650
    static int32 lGetActiveDroughtPlotsByIndex(lua_State * L);
    // XP2 declaration 0x2cb6770
    static int32 lGetActiveDroughtAtPlot(lua_State * L);
    // XP2 declaration 0x2cb67e0
    static int32 lGetActiveDroughtIDAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6860
    static int32 lGetActiveDroughtTypeAtPlot(lua_State * L);
    // XP2 declaration 0x2cb68c0
    static int32 lGetDroughtTurnsAtPlot(lua_State * L);
    // XP2 declaration 0x2cb6940
    static int32 lGetDroughtByID(lua_State * L);
    // XP2 declaration 0x2cb69b0
    static int32 lGetDroughtPlotsByID(lua_State * L);
    // XP2 declaration 0x2cb6ac0
    static int32 lIsStormRevealed(lua_State * L);
    // XP2 declaration 0x2cb6b80
    static int32 lGetNumStorms(lua_State * L);
    // XP2 declaration 0x2cb6bb0
    static int32 lGetLocationsForPossibleTriggerableEvents(lua_State * L);
    // XP2 declaration 0x2cb6ca0
    static int32 lGetOneOffByID(lua_State * L);
    // XP2 declaration 0x2cb6d10
    static int32 lGetOneOffPlotsByID(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IGameClimate::GetInstanceName() { return "GameClimate"; }
}
