#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IGameClimate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.auto.inl"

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
    GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L);
}

// Linux XP2 RVA 0x2cb6e20
static const Game::Climate::ClimateDataModel& GetSharedData(lua_State* L) {
    if (Scripting::Manager::GetInstance().IsGameCoreState(L))
        return Game::Climate::Manager::Get().GetClimateModel();
    return Cache::Game::Climate::Manager::Get().GetClimateModel();
}

// Linux XP2 RVA 0x2cb5a70
int32 IGameClimate::lGetClimateChangeLevel(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetClimateChangeLevel());
    return 1;
}

// Linux XP2 RVA 0x2cb5aa0
int32 IGameClimate::lGetClimateChangeFromRealism(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetClimateChangeFromRealism());
    return 1;
}

// Linux XP2 RVA 0x2cb5ad0
int32 IGameClimate::lGetClimateChangeFromTemperature(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetClimateChangeFromTemperature());
    return 1;
}

// Linux XP2 RVA 0x2cb5b00
int32 IGameClimate::lGetClimateChangeForLastSeaLevelEvent(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetClimateChangeForLastSeaLevelEvent());
    return 1;
}

// Linux XP2 RVA 0x2cb5b30
int32 IGameClimate::lGetSeverityForLastSeaLevelEvent(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetSeverityForLastSeaLevelEvent());
    return 1;
}

// Linux XP2 RVA 0x2cb5b60
int32 IGameClimate::lGetTemperatureChange(lua_State* L) {
    lua_pushnumber(L, GetSharedData(L).GetTemperatureChange());
    return 1;
}

// Linux XP2 RVA 0x2cb5b90
int32 IGameClimate::lGetCurrentAverageTemperature(lua_State* L) {
    lua_pushnumber(L, GetSharedData(L).GetCurrentAverageTemperature().AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2cb5be0
int32 IGameClimate::lGetTotalCO2Footprint(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetTotalCO2Footprint());
    return 1;
}

// Linux XP2 RVA 0x2cb5c10
int32 IGameClimate::lGetPlayerCO2Footprint(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto& atmosphere = static_cast<const Game::Climate::AtmosphereModel&>(model);
    const bool lastTurn = lua_toboolean(L, 3);
    const auto player = Utility::GetPlayerID(L, 1);
    lua_pushinteger(L, atmosphere.GetPlayerCO2Footprint(player, lastTurn));
    return 1;
}

// Linux XP2 RVA 0x2cb5c70
int32 IGameClimate::lGetCO2FootprintModifier(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetCO2FootprintModifier());
    return 1;
}

// Linux XP2 RVA 0x2cb5ca0
int32 IGameClimate::lGetDeforestationType(lua_State* L) {
    lua_pushinteger(L, int(GetSharedData(L).GetDeforestationType()));
    return 1;
}

// Linux XP2 RVA 0x2cb5cd0
int32 IGameClimate::lGetNextIceLossTurns(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetNextIceLossTurns());
    return 1;
}

// Linux XP2 RVA 0x2cb5d00
int32 IGameClimate::lGetNextSeaLevelRiseTurns(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetNextSeaLevelRiseTurns());
    return 1;
}

// Linux XP2 RVA 0x2cb5d30
int32 IGameClimate::lGetPlayerResourceConsumption(lua_State* L) {
    const auto& model = GetSharedData(L);
    const bool lastTurn = lua_toboolean(L, 3);
    const auto resource = ResourceTypes(Utility::GetNumberOrHash(L, 2));
    const auto player = Utility::GetPlayerID(L, 1);
    lua_pushinteger(L, static_cast<const Game::Climate::ResourceModel&>(model).GetPlayerResourceConsumption(player, resource, lastTurn));
    return 1;
}

// Linux XP2 RVA 0x2cb5da0
int32 IGameClimate::lGetPlayerRawResourceConsumption(lua_State* L) {
    const auto& model = GetSharedData(L);
    const bool lastTurn = lua_toboolean(L, 3);
    const auto resource = ResourceTypes(Utility::GetNumberOrHash(L, 2));
    const auto player = Utility::GetPlayerID(L, 1);
    lua_pushinteger(L, static_cast<const Game::Climate::ResourceModel&>(model).GetPlayerRawResourceConsumption(player, resource, lastTurn));
    return 1;
}

// Linux XP2 RVA 0x2cb5e10
int32 IGameClimate::lGetPlayerResourceCO2Footprint(lua_State* L) {
    const auto& model = GetSharedData(L);
    const bool lastTurn = lua_toboolean(L, 3);
    const auto resource = ResourceTypes(Utility::GetNumberOrHash(L, 2));
    const auto player = Utility::GetPlayerID(L, 1);
    lua_pushinteger(L, static_cast<const Game::Climate::ResourceModel&>(model).GetPlayerResourceCO2Footprint(player, resource, lastTurn));
    return 1;
}

// Linux XP2 RVA 0x2cb5e80
int32 IGameClimate::lGetStormPercentChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetStormPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5ec0
int32 IGameClimate::lGetDroughtPercentChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetDroughtPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5f00
int32 IGameClimate::lGetFloodPercentChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetFloodPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5f40
int32 IGameClimate::lGetEruptionPercentChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetEruptionPercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5f80
int32 IGameClimate::lGetFirePercentChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetFirePercentChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb5fc0
int32 IGameClimate::lGetStormClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetStormClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6000
int32 IGameClimate::lGetDroughtClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetDroughtClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6040
int32 IGameClimate::lGetFloodClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetFloodClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6080
int32 IGameClimate::lGetEruptionClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetEruptionClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb60c0
int32 IGameClimate::lGetFireClimateIncreasedChance(lua_State* L) {
    lua_pushinteger(L, Game::RandomEvents::Get().GetFireClimateIncreasedChance().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2cb6100
int32 IGameClimate::lGetTilesFlooded(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetTilesFlooded());
    return 1;
}

// Linux XP2 RVA 0x2cb6130
int32 IGameClimate::lGetTilesSubmerged(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetTilesSubmerged());
    return 1;
}

// Linux XP2 RVA 0x2cb6160
int32 IGameClimate::lGetNumActiveStorms(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetNumActiveStorms());
    return 1;
}

// Linux XP2 RVA 0x2cb65c0
int32 IGameClimate::lGetNumActiveDroughts(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetNumActiveDroughts());
    return 1;
}

// Linux XP2 RVA 0x2cb6b80
int32 IGameClimate::lGetNumStorms(lua_State* L) {
    lua_pushinteger(L, GetSharedData(L).GetNumStorms());
    return 1;
}

// Linux XP2 RVA 0x2cb6e60
static void PushStorm(lua_State* L, const Game::Climate::Storm* site) {
    if (!site) return;
    auto table = ::Lua::Table::Create(L, 0, 4);
    table["StormType"] = int(site->m_eStormType);
    table["Severity"] = int(site->m_eSeverity);
    table["StartTurn"] = site->m_iStartTurn;
    table["CurrentLocation"] = site->m_iCurrentPlot;
    table["CurrentDirection"] = int(site->m_eCurrentDirection);
    table.Push();
}

// Linux XP2 RVA 0x2cb6ff0
static void PushDrought(lua_State* L, const Game::Climate::Drought* site) {
    if (!site) return;
    auto table = ::Lua::Table::Create(L, 0, 4);
    table["DroughtType"] = int(site->m_eDroughtType);
    table["Severity"] = int(site->m_eSeverity);
    table["StartTurn"] = site->m_iStartTurn;
    table["CurrentLocation"] = site->m_iCurrentPlot;
    table.Push();
}

// Linux XP2 RVA 0x2cb7130
static void PushOneOff(lua_State* L, const Game::Climate::OneOff* site) {
    if (!site) return;
    auto table = ::Lua::Table::Create(L, 0, 4);
    table["Type"] = int(site->m_eEventType);
    table["Severity"] = int(site->m_eSeverity);
    table["StartTurn"] = site->m_iStartTurn;
    table["StartLocation"] = site->m_iStartPlot;
    table["Name"] = site->m_szName.c_str();
    table.Push();
}

// Linux XP2 RVA 0x2cb6190
int32 IGameClimate::lGetActiveStormByIndex(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetActiveStormByIndex(lua_tointeger(L, 1));
    if (site) {
        PushStorm(L, site);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb61f0
int32 IGameClimate::lGetActiveStormPlotsByIndex(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetActiveStormByIndex(lua_tointeger(L, 1));
    if (site) {
        Game::Climate::PlotIndexVector plots;
        model.GetStormPlots(*site, plots);
        lua_createtable(L, int(plots.size()), 0);
        int index = 1;
        for (int plot : plots) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb62f0
int32 IGameClimate::lGetActiveStormAtPlot(lua_State* L) {
    const auto& model = GetSharedData(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        const auto* site = model.GetActiveStormAtPlot(plot);
        if (!site) return 0;
        PushStorm(L, site);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb6360
int32 IGameClimate::lGetActiveStormIDAtPlot(lua_State* L) {
    const auto& model = GetSharedData(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr))
        lua_pushinteger(L, model.GetActiveStormIDAtPlot(plot).GetID());
    else
        lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2cb63e0
int32 IGameClimate::lGetActiveStormTypeAtPlot(lua_State* L) {
    const auto& model = GetSharedData(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        lua_pushinteger(L, int(model.GetActiveStormTypeAtPlot(plot)));
    } else {
        lua_pushinteger(L, -1);
    }
    return 1;
}

// Linux XP2 RVA 0x2cb6440
int32 IGameClimate::lGetStormByID(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetStormByID(StormID(lua_tointeger(L, 1)));
    if (site) {
        PushStorm(L, site);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb64b0
int32 IGameClimate::lGetStormPlotsByID(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetStormByID(StormID(lua_tointeger(L, 1)));
    if (site) {
        Game::Climate::PlotIndexVector plots;
        model.GetStormPlots(*site, plots);
        lua_createtable(L, int(plots.size()), 0);
        int index = 1;
        for (int plot : plots) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb65f0
int32 IGameClimate::lGetActiveDroughtByIndex(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetActiveDroughtByIndex(lua_tointeger(L, 1));
    if (site) {
        PushDrought(L, site);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb6650
int32 IGameClimate::lGetActiveDroughtPlotsByIndex(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetActiveDroughtByIndex(lua_tointeger(L, 1));
    if (site && site->IsActive()) {
        Game::Climate::PlotIndexVector plots;
        model.GetDroughtPlots(*site, plots);
        lua_createtable(L, int(plots.size()), 0);
        int index = 1;
        for (int plot : plots) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb6770
int32 IGameClimate::lGetActiveDroughtAtPlot(lua_State* L) {
    const auto& model = GetSharedData(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        const auto* site = model.GetActiveDroughtAtPlot(plot);
        if (!site) return 0;
        PushDrought(L, site);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb67e0
int32 IGameClimate::lGetActiveDroughtIDAtPlot(lua_State* L) {
    const auto& model = GetSharedData(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr))
        lua_pushinteger(L, model.GetActiveDroughtIDAtPlot(plot).GetID());
    else
        lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2cb6860
int32 IGameClimate::lGetActiveDroughtTypeAtPlot(lua_State* L) {
    const auto& model = GetSharedData(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        lua_pushinteger(L, int(model.GetActiveDroughtTypeAtPlot(plot)));
    } else {
        lua_pushinteger(L, -1);
    }
    return 1;
}

// Linux XP2 RVA 0x2cb6940
int32 IGameClimate::lGetDroughtByID(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetDroughtByID(DroughtID(lua_tointeger(L, 1)));
    if (site) {
        PushDrought(L, site);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb69b0
int32 IGameClimate::lGetDroughtPlotsByID(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetDroughtByID(DroughtID(lua_tointeger(L, 1)));
    if (site) {
        Game::Climate::PlotIndexVector plots;
        model.GetDroughtPlots(*site, plots);
        lua_createtable(L, int(plots.size()), 0);
        int index = 1;
        for (int plot : plots) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb6ca0
int32 IGameClimate::lGetOneOffByID(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetOneOffByID(OneOffID(lua_tointeger(L, 1)));
    if (site) {
        PushOneOff(L, site);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb6d10
int32 IGameClimate::lGetOneOffPlotsByID(lua_State* L) {
    const auto& model = GetSharedData(L);
    const auto* site = model.GetOneOffByID(OneOffID(lua_tointeger(L, 1)));
    if (site) {
        Game::Climate::PlotIndexVector plots;
        model.GetOneOffPlots(*site, plots);
        lua_createtable(L, int(plots.size()), 0);
        int index = 1;
        for (int plot : plots) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb68c0
int32 IGameClimate::lGetDroughtTurnsAtPlot(lua_State* L) {
    const auto& model = GetSharedData(L);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        const auto* site = model.GetActiveDroughtAtPlot(plot);
        if (!site) return 0;
        const auto end = unsigned(site->m_iEndTurn);
        lua_pushinteger(L, int(end - unsigned(Context::Globals::GetGame()->GetCurrentGameTurn())));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb6ac0
int32 IGameClimate::lIsStormRevealed(lua_State* L) {
    const auto& model = GetSharedData(L);
    const int index = lua_tointeger(L, 1);
    const auto player = PlayerTypes(lua_tointeger(L, 2));
    const auto* storm = model.GetStormByIndex(index);
    if (storm) {
        const int endpoint = storm->GetTurnEndPlot();
        if (endpoint < 0) return 0;
        const auto id = model.GetActiveStormIDAtPlot(endpoint);
        lua_pushboolean(L, model.IsStormRevealed(id, player));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb6bb0
int32 IGameClimate::lGetLocationsForPossibleTriggerableEvents(lua_State* L) {
    const auto& events = Game::RandomEvents::Get();
    const auto player = PlayerTypes(lua_tointeger(L, 1));
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> plots;
    events.GetLocationsForPossibleTriggerableEvents(player, plots, PlayerTypes(-1));
    if (plots.size()) {
        lua_createtable(L, int(plots.size()), 0);
        if (int(plots.size()) > 0) {
            int i = 0;
            do {
                lua_pushinteger(L, plots[i]);
                lua_rawseti(L, -2, i + 1);
                ++i;
            } while (i < int(plots.size()));
        }
    }
    return 1;
}

} // namespace GameCore::Lua
