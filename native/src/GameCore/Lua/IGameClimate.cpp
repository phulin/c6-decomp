#include "GameCore/Lua/IGameClimate.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9dd0
const char * IGameClimate::GetInstanceName() { return "GameClimate"; }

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
    GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L);
}

} // namespace GameCore::Lua
