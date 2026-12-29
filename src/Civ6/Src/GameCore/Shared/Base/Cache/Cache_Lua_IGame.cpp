#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IBarbarians.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Lua_IGameEconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameTechs.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameNationalParks.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IQuestsManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/Time.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "CivTech/Libs/Math/Common/Math_Random.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerChoices1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerScores1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerThresholds1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Lua {

static Math::RandomPCG32 ms_Random;

// Linux XP2 RVA 0x2786b60
Game::Instance* IGame::GetInstance(lua_State*, int) {
    return const_cast<Game::Instance*>(&Context::GetGame());
}

// Linux XP2 RVA 0x2786b70
void IGame::RegisterMembers(lua_State* L) {
    ms_Random.Seed(Platform::GetTime(false, true));
    RegisterMethod(L, lGetComponentID, "GetComponentID");
    RegisterMethod(L, lGetCurrentGameTurn, "GetCurrentGameTurn");
    RegisterMethod(L, lGetMaxGameTurns, "GetMaxGameTurns");
    RegisterMethod(L, lGetGameEndTurn, "GetGameEndTurn");
    RegisterMethod(L, lGetLocalPlayer, "GetLocalPlayer");
    RegisterMethod(L, lGetLocalObserver, "GetLocalObserver");
    RegisterMethod(L, lObserverCanSeePlayer, "ObserverCanSeePlayer");
    RegisterMethod(L, lGetTradeManager, "GetTradeManager");
    RegisterMethod(L, lGetGreatPeople, "GetGreatPeople");
    RegisterMethod(L, lGetQuestsManager, "GetQuestsManager");
    RegisterMethod(L, lGetGossipManager, "GetGossipManager");
    RegisterMethod(L, lGetReligion, "GetReligion");
    RegisterMethod(L, lGetGameDiplomacy, "GetGameDiplomacy");
    RegisterMethod(L, lGetFalloutManager, "GetFalloutManager");
    RegisterMethod(L, lGetNationalParks, "GetNationalParks");
    RegisterMethod(L, lIsAllowStrategicCommands, "IsAllowStrategicCommands");
    RegisterMethod(L, lIsAllowTacticalCommands, "IsAllowTacticalCommands");
    RegisterMethod(L, lGetPhaseName, "GetPhaseName");
    RegisterMethod(L, lGetPhaseSound, "GetPhaseSound");
    RegisterMethod(L, lGetCurrentTurnPhase, "GetCurrentTurnPhase");
    RegisterMethod(L, lGetCurrentTurnPhaseName, "GetCurrentTurnPhaseName");
    RegisterMethod(L, lGetCurrentTurnPhaseSound, "GetCurrentTurnPhaseSound");
    RegisterMethod(L, lGetCurrentTurnSegment, "GetCurrentTurnSegment");
    RegisterMethod(L, lGetCurrentTurnSegmentName, "GetCurrentTurnSegmentName");
    RegisterMethod(L, lGetPlayers, "GetPlayers");
    RegisterMethod(L, lGetUnits, "GetUnits");
    RegisterMethod(L, lGetActivePlayerCount, "GetActivePlayerCount");
    RegisterMethod(L, lGetGreatWorkType, "GetGreatWorkType");
    RegisterMethod(L, lGetGreatWorkPlayer, "GetGreatWorkPlayer");
    RegisterMethod(L, lGetArtifactAtPlot, "GetArtifactAtPlot");
    RegisterMethod(L, lGetArtifactByIndex, "GetArtifactByIndex");
    RegisterMethod(L, lIsVictoryEnabled, "IsVictoryEnabled");
    RegisterMethod(L, lIsDefeatEnabled, "IsDefeatEnabled");
    RegisterMethod(L, lGetDefeatRequirements, "GetDefeatRequirements");
    RegisterMethod(L, lGetVictoryRequirements, "GetVictoryRequirements");
    RegisterMethod(L, lGetVictoryProgressForTeam, "GetVictoryProgressForTeam");
    RegisterMethod(L, lGetWinningTeam, "GetWinningTeam");
    RegisterMethod(L, lGetGreatWorkTypeFromIndex, "GetGreatWorkTypeFromIndex");
    RegisterMethod(L, lGetGreatWorkDataFromIndex, "GetGreatWorkDataFromIndex");
    RegisterMethod(L, lGetProperty, "GetProperty");
    RegisterMethod(L, lGetProperties, "GetProperties");
    RegisterMethod(L, lGetUnitNamePrefix, "GetUnitNamePrefix");
    RegisterMethod(L, lGetUnitNameSuffix, "GetUnitNameSuffix");
    RegisterMethod(L, lGenerateUnitName, "GenerateUnitName");
    RegisterMethod(L, lGetTechs, "GetTechs");
    RegisterMethod(L, lGetCulture, "GetCulture");
    RegisterMethod(L, lGetHeroesManager, "GetHeroesManager");
    RegisterMethod(L, lGetEconomicManager, "GetEconomicManager");
    RegisterMethod(L, lGetBarbarianManager, "GetBarbarianManager");
}

// Linux XP2 RVA 0x2786af0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IGame.cpp"),
            79, 51, 0) IGame());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2787870
int32 IGame::lGetActivePlayerCount(lua_State * L) {
    lua_pushinteger(L, GameCore::Player::Processor::GetActivePlayerCount());
    return 1;
}

// Linux XP2 RVA 0x2787190
int32 IGame::lGetPhaseName(lua_State * L) {
    const auto currentTurnPhaseName = GetInstance(L, 1)->GetCurrentTurnPhaseName();
    if (currentTurnPhaseName) {
        lua_pushstring(L, currentTurnPhaseName);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27871c0
int32 IGame::lGetPhaseSound(lua_State * L) {
    const auto currentTurnPhaseSound = GetInstance(L, 1)->GetCurrentTurnPhaseSound();
    if (currentTurnPhaseSound) {
        lua_pushstring(L, currentTurnPhaseSound);
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2788550
const GameCore::Cache::City::Instance * IGame::GetCityCenterAtPlot(const GameCore::PlotCoord & kLocation) {
    if (kLocation.IsValid()) {
        auto district = GameCore::Cache::Context::GetMap().GetCities().GetDistrict(kLocation);
        if (district.IsValid()) {
            auto* district2 = GameCore::Cache::City::Manager::GetDistrict(district);
            if (district2 && district2->IsCityCenter()) return GameCore::Cache::City::Manager::GetCity(district2->GetCityID());
            return nullptr;
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2786ad0
GameCore::IntRange IGame::GetRandNum(GameCore::IntRange iNum, const char * pszLog) {
    return static_cast<GameCore::IntRange>(ms_Random.Rand() % iNum);
}

// Linux XP2 RVA 0x2787900
int32 IGame::lGetGreatWorkPlayer(lua_State * L) {
    int result;
    const auto value = lua_tointeger(L, 1);
    auto& value2 = GameCore::Game::Culture::Get();
    if (value >= 0) {
        result = static_cast<int>((value < value2.GetGreatWorks().size() ? value2.GetGreatWorks()[value].m_ePlayer : static_cast<GameCore::PlayerTypes>(-1)));
    } else {
        result = -1;
    }
    lua_pushinteger(L, result);
    return 1;
}

// Linux XP2 RVA 0x2787890
int32 IGame::lGetGreatWorkType(lua_State * L) {
    int result;
    const auto value = lua_tointeger(L, 1);
    auto& value2 = GameCore::Game::Culture::Get();
    if (value >= 0) {
        result = static_cast<int>((value < value2.GetGreatWorks().size() ? value2.GetGreatWorks()[value].m_eType : static_cast<GameCore::GreatWorkTypes>(-1)));
    } else {
        result = -1;
    }
    lua_pushinteger(L, result);
    return 1;
}

// Linux XP2 RVA 0x2787da0
int32 IGame::lGetWinningTeam(lua_State * L) {
    const auto winningTeam = GetInstance(L, 1)->GetVictoryManager().GetWinningTeam();
    const auto winningVictoryType = GetInstance(L, 1)->GetVictoryManager().GetWinningVictoryType();
    if (winningTeam != static_cast<GameCore::TeamTypes>(-1)) {
        if (&L->m_apistack.top[2] > L->m_apistack.alloc_top) L->m_callStack.growApiStack(L, 2);
        lua_pushinteger(L, static_cast<int>(winningTeam));
        lua_pushinteger(L, static_cast<int>(winningVictoryType));
        return 2;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2787130
int32 IGame::lGetFalloutManager(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameFalloutManager::Push(L, const_cast<GameCore::Cache::Game::Fallout::Manager *>(&instance->GetFalloutManager()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2787100
int32 IGame::lGetGameDiplomacy(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameDiplomacy::Push(L, const_cast<GameCore::Cache::Game::DiplomaticRelations *>(&instance->GetGameDiplomacy()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27870a0
int32 IGame::lGetGossipManager(lua_State * L) {
#ifdef _MSC_VER
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameGossipManager::Push(L, const_cast<GameCore::Cache::Game::Gossip::Manager *>(&instance->GetGossipManager()));
        return 1;
    }
    return 0;
#else
    GameCore::Cache::Lua::IGameGossipManager::Push(L, const_cast<GameCore::Cache::Game::Gossip::Manager *>(&GetInstance(L, 1)->GetGossipManager()));
    return 1;
#endif
}

// Linux XP2 RVA 0x2787040
int32 IGame::lGetGreatPeople(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameGreatPeople::Push(L, const_cast<GameCore::Cache::Game::GreatPeople *>(&instance->GetGreatPeople()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2787160
int32 IGame::lGetNationalParks(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameNationalParks::Push(L, const_cast<GameCore::Cache::Game::NationalParks *>(&instance->GetNationalParks()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2788140
int32 IGame::lGetProperties(lua_State * L) {
    auto& properties = GetInstance(L, 1)->GetProperties();
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x2788070
int32 IGame::lGetProperty(lua_State * L) {
    auto& properties = GetInstance(L, 1)->GetProperties();
    const auto value = lua_gettop(L);
    if (value > 0) {
        if (lua_isnumber(L, 2 - (value == 1)) != 0) {
            auto* variant = properties.FindVariant(lua_tointeger(L, 2 - (value == 1)));
            if (variant) {
                auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
                scriptSystem->PushDataVariantValue(L, *variant);
                return 1;
            }
            return 0;
        }
        if (lua_isstring(L, 2 - (value == 1)) != 0) {
            const auto value2 = lua_tostring(L, 2 - (value == 1));
            if (*value2 != 0) {
                auto* manager = properties.GetManager();
                auto* variant2 = properties.FindVariant(static_cast<unsigned int>(manager->CreateKey(value2)));
                if (variant2) {
                    auto* scriptSystem2 = GameCore::Context::Globals::GetScriptSystem();
                    scriptSystem2->PushDataVariantValue(L, *variant2);
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        auto* variant3 = properties.FindVariant(0);
        if (variant3) {
            auto* scriptSystem3 = GameCore::Context::Globals::GetScriptSystem();
            scriptSystem3->PushDataVariantValue(L, *variant3);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2787070
int32 IGame::lGetQuestsManager(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IQuestsManager::Push(L, const_cast<GameCore::Cache::Quests::Manager *>(&instance->GetQuestsManager()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27870d0
int32 IGame::lGetReligion(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameReligion::Push(L, const_cast<GameCore::Cache::Game::Religion *>(&instance->GetReligion()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2787010
int32 IGame::lGetTradeManager(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::ITradeManager::Push(L, const_cast<GameCore::Cache::Trade::Manager *>(&instance->GetTradeManager()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2788180
int32 IGame::lGetUnitNamePrefix(lua_State * L) {
    int result;
    int result2;
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    if (instance) {
        const auto owner = instance->GetOwner();
        const auto iD = instance->GetID();
        if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
            GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
            auto& units = GameCore::Context::Globals::GetPlayer(owner).GetUnits();
            auto* value = units.Find(iD);
            GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
            result = (value ? GameCore::Game::NameManager::Edit().GetUnitNamePrefix(*value) : 0);
        } else {
            result = 0;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushinteger(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2788230
int32 IGame::lGetUnitNameSuffix(lua_State * L) {
    int result;
    int result2;
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 1, true);
    if (instance) {
        const auto owner = instance->GetOwner();
        const auto iD = instance->GetID();
        if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
            GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
            auto& units = GameCore::Context::Globals::GetPlayer(owner).GetUnits();
            auto* value = units.Find(iD);
            GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
            result = (value ? GameCore::Game::NameManager::Edit().GetUnitNameSuffix(*value) : 0);
        } else {
            result = 0;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushinteger(L, result2);
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2788520
int32 IGame::lGetBarbarianManager(lua_State * L) {
#ifdef _MSC_VER
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IBarbarians::Push(L, const_cast<GameCore::Cache::Barbarian::Manager *>(&instance->GetBarbarianManager()));
        return 1;
    }
    return 0;
#else
    GameCore::Cache::Lua::IBarbarians::Push(L, const_cast<GameCore::Cache::Barbarian::Manager *>(&GetInstance(L, 1)->GetBarbarianManager()));
    return 1;
#endif
}

// Linux XP2 RVA 0x2788490
int32 IGame::lGetCulture(lua_State * L) {
#ifdef _MSC_VER
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameCulture::Push(L, const_cast<GameCore::Cache::Game::Culture *>(&instance->GetCulture()));
        return 1;
    }
    return 0;
#else
    GameCore::Cache::Lua::IGameCulture::Push(L, const_cast<GameCore::Cache::Game::Culture *>(&GetInstance(L, 1)->GetCulture()));
    return 1;
#endif
}

// Linux XP2 RVA 0x27884f0
int32 IGame::lGetEconomicManager(lua_State * L) {
#ifdef _MSC_VER
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameEconomicManager::Push(L, const_cast<GameCore::Cache::Game::Economic::Manager *>(&instance->GetEconomicManager()));
        return 1;
    }
    return 0;
#else
    GameCore::Cache::Lua::IGameEconomicManager::Push(L, const_cast<GameCore::Cache::Game::Economic::Manager *>(&GetInstance(L, 1)->GetEconomicManager()));
    return 1;
#endif
}

// Linux XP2 RVA 0x27884c0
int32 IGame::lGetHeroesManager(lua_State * L) {
#ifdef _MSC_VER
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameHeroesManager::Push(L, const_cast<GameCore::Cache::Game::HeroesManager *>(&instance->GetHeroesManager()));
        return 1;
    }
    return 0;
#else
    GameCore::Cache::Lua::IGameHeroesManager::Push(L, const_cast<GameCore::Cache::Game::HeroesManager *>(&GetInstance(L, 1)->GetHeroesManager()));
    return 1;
#endif
}

// Linux XP2 RVA 0x2788460
int32 IGame::lGetTechs(lua_State * L) {
#ifdef _MSC_VER
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameTechs::Push(L, const_cast<GameCore::Cache::Game::Techs *>(&instance->GetTechs()));
        return 1;
    }
    return 0;
#else
    GameCore::Cache::Lua::IGameTechs::Push(L, const_cast<GameCore::Cache::Game::Techs *>(&GetInstance(L, 1)->GetTechs()));
    return 1;
#endif
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2787a60
int32 IGame::lIsDefeatEnabled(lua_State * L) {
    uint type = static_cast<uint>(-1);
    const int argument = lua_type(L, 1);
    if (argument == LUA_TNUMBER) type = lua_tointeger(L, 1);
    else if (argument == LUA_TSTRING) type = GameCore::Utilities::MakeHash(lua_tostring(L, 1));
    else luaL_error(L, "Invalid argument type.  Expected number or string.");
    lua_pushboolean(L, GetInstance(L, 1)->GetVictoryManager().IsDefeatEnabled(static_cast<GameCore::DefeatTypes>(type)));
    return 1;
}

// Linux XP2 RVA 0x27879d0
int32 IGame::lIsVictoryEnabled(lua_State * L) {
    uint type = static_cast<uint>(-1);
    const int argument = lua_type(L, 1);
    if (argument == LUA_TNUMBER) type = lua_tointeger(L, 1);
    else if (argument == LUA_TSTRING) type = GameCore::Utilities::MakeHash(lua_tostring(L, 1));
    else luaL_error(L, "Invalid argument type.  Expected number or string.");
    lua_pushboolean(L, GetInstance(L, 1)->GetVictoryManager().IsVictoryEnabled(static_cast<GameCore::VictoryTypes>(type)));
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"

namespace GameCore::Cache::Lua {

int32 IGame::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1)->GetComponentID());
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

namespace GameCore::Cache::Lua {

int32 IGame::lGetDefeatRequirements(lua_State* L) {
    const auto owner = PlayerTypes(luaL_checkinteger(L, 1));
    int typeValue = -1;
    switch (lua_type(L, 2)) {
    case 3: typeValue = lua_tointeger(L, 2); break;
    case 4: typeValue = int(Utilities::MakeHash(lua_tostring(L, 2))); break;
    default: luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    const auto type = DefeatTypes(typeValue);
    int value = -1;
    const auto set = GetInstance(L, 1)->GetVictoryManager().GetDefeatRequirements(type, owner);
    if (set) value = set->GetInstanceId();
    lua_pushinteger(L, value);
    return 1;
}

int32 IGame::lGetVictoryRequirements(lua_State* L) {
    const auto owner = TeamTypes(luaL_checkinteger(L, 1));
    int typeValue = -1;
    switch (lua_type(L, 2)) {
    case 3: typeValue = lua_tointeger(L, 2); break;
    case 4: typeValue = int(Utilities::MakeHash(lua_tostring(L, 2))); break;
    default: luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    const auto type = VictoryTypes(typeValue);
    int value = -1;
    const auto set = GetInstance(L, 1)->GetVictoryManager().GetVictoryRequirements(type, owner);
    if (set) value = set->GetInstanceId();
    lua_pushinteger(L, value);
    return 1;
}

int32 IGame::lGetVictoryProgressForTeam(lua_State* L) {
    VictoryTypes eVictoryType;
    if (lua_isnumber(L, 1)) {
        eVictoryType = VictoryTypes(lua_tointeger(L, 1));
    } else if (lua_isstring(L, 1)) {
        eVictoryType = VictoryTypes(Utilities::MakeHash(lua_tostring(L, 1)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
        eVictoryType = VictoryTypes(-1);
    }

    const TeamTypes iTeamType = TeamTypes(luaL_checkinteger(L, 2));
    int current = 0;
    int total = 0;
    const bool bResult = GetInstance(L, 1)->GetVictoryManager().GetVictoryProgress(
        iTeamType, eVictoryType, current, total);
    if (bResult) {

        lua_pushnumber(L, total ? static_cast<float>(current) / static_cast<float>(total) : 0.0f);
        return 1;
    }
    return 0;
}

int32 IGame::lGetPlayers(lua_State* L) {
    auto option = [L](const char* key) {
        lua_getfield(L, 1, key);
        const int value = lua_isboolean(L, -1) ? lua_toboolean(L, -1) : -1;
        lua_pop(L, 1);
        return value;
    };
    bool major = true, minor = true, human = true, nonhuman = true, alive = true, dead = true;
    auto filter = [&](const char* first, const char* second, bool& a, bool& b) {
        const int x = option(first);
        const int y = option(second);
        if (x != -1 || y != -1) {
            a = x == 1;
            b = y == 1;
        }
    };
    if (lua_istable(L, 1)) {
        filter("Major", "Minor", major, minor);
        filter("Human", "Nonhuman", human, nonhuman);
        filter("Alive", "Dead", alive, dead);
    }
    GetInstance(L, 1);
    lua_getglobal(L, "Players");
    const int players = lua_gettop(L);
    lua_createtable(L, 0, 0);
    const int result = lua_gettop(L);
    int index = 1;
    for (auto* player : Player::Manager::GetInstance().GetWasEverAlive()) {
        if (!(player->IsMajor() ? major : minor)) continue;
        if (!(player->IsHuman() ? human : nonhuman)) continue;
        if (!(player->IsAlive() ? alive : dead)) continue;
        lua_rawgeti(L, players, static_cast<int>(player->GetID()));
        lua_rawseti(L, result, index++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
namespace GameCore::Cache::Lua {

static int PushArtifact(lua_State* L, int index) {
    if (index < 0) return 0;
    const auto& records = GameCore::Game::Archaeology::Get().GetArchaeologyList();
    if (static_cast<uint>(index) >= records.size()) return 0;
    const auto& record = records[index];
    lua_createtable(L, 1, 0);
    lua_pushinteger(L, static_cast<int>(record.m_eActingPlayerID));
    lua_setfield(L, -2, "ActingPlayerID");
    lua_pushinteger(L, static_cast<int>(record.m_eTargetPlayerID));
    lua_setfield(L, -2, "TargetPlayerID");
    lua_pushinteger(L, static_cast<int>(record.m_eActingPlayerEra));
    lua_setfield(L, -2, "ActingPlayerEra");
    lua_pushinteger(L, static_cast<int>(record.m_eTargetPlayerEra));
    lua_setfield(L, -2, "TargetPlayerEra");
    lua_pushinteger(L, static_cast<int>(record.m_eType));
    lua_setfield(L, -2, "Type");
    return 1;
}

int32 IGame::lGetArtifactByIndex(lua_State* L) {
    return PushArtifact(L, lua_tointeger(L, 1));
}

int32 IGame::lGetArtifactAtPlot(lua_State* L) {
    const int plot = lua_tointeger(L, 1);
    return PushArtifact(L, GameCore::Game::Archaeology::Get().GetObjectAtPlot(plot));
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Random.h"
namespace GameCore::Cache::Lua {

int32 IGame::lGenerateUnitName(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1, true);
    const auto prefix = luaL_checkinteger(L, 2);
    const auto suffix = luaL_checkinteger(L, 3);
    std::string result;
    if (unit && unit->GetOwner() != static_cast<PlayerTypes>(-1)) {
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
        auto& units = GameCore::Context::Globals::GetPlayer(unit->GetOwner()).GetUnits();
        if (auto* live = units.Find(unit->GetID())) {
            LocalizationString name;
            if (GameCore::Game::NameManager::Edit().GenerateUnitName(*live, prefix, suffix, name,
                                                                    Random::RandomNumberDelegate(GetRandNum)))
                result = name.c_str();
        }
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    }
    lua_pushstring(L, result.c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;
extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
}
namespace GameCore::Cache::Lua {

int32 IGame::lGetUnits(lua_State* L) {
    bool nearCity = false;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "NearCity");
        nearCity = lua_isboolean(L, -1) && lua_toboolean(L, -1);
        lua_pop(L, 1);
    }
    const auto& map = GetInstance(L, 1)->GetMap();
    int width = map.GetGridWidth(), height = map.GetGridHeight();
    bool wrapX = map.IsWrapX(), wrapY = map.IsWrapY();
    lua_createtable(L, 0, 0);
    int index = 1;
    for (auto* player : Player::Manager::GetInstance().GetAlive()) {
        for (const auto& unit : player->GetUnits()) {
            if (nearCity) {
                const auto& loc = unit.GetLocation();
                if (!loc.IsValid()) continue;
                if (!GetCityCenterAtPlot(loc) &&
                    !GetCityCenterAtPlot(Map::GetAdjacentPlotCoord(loc, DirectionTypes(1), width, height, wrapX, wrapY)) &&
                    !GetCityCenterAtPlot(Map::GetAdjacentPlotCoord(loc, DirectionTypes(4), width, height, wrapX, wrapY)))
                    continue;
            }
            lua_createtable(L, 2, 0);
            lua_pushinteger(L, static_cast<int>(player->GetID()));
            lua_rawseti(L, -2, 1);
            lua_pushinteger(L, unit.GetID());
            lua_rawseti(L, -2, 2);
            lua_rawseti(L, -2, index++);
        }
    }
    return 1;
}

int32 IGame::lGetGreatWorkDataFromIndex(lua_State* L) {
    const auto& works = GameCore::Game::Culture::Get().GetGreatWorks();
    const unsigned index = lua_tointeger(L, 1);
    if (index >= works.size()) return 0;
    const auto& work = works[index];
    lua_createtable(L, 0, 3);
    lua_pushinteger(L, work.m_iTurnCreated);
    lua_setfield(L, -2, "TurnCreated");
    lua_pushinteger(L, static_cast<int>(work.m_eType));
    lua_setfield(L, -2, "GreatWorkType");
    const auto* definition = Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(work.m_eType));
    if (!definition) return 1;
    auto object = GreatWorkObjectTypes(definition->GetGreatWorkObjectReference()->GetCollectionIndex());
    if (object == GREATWORKOBJECT_ARTIFACT || object == GREATWORKOBJECT_HERO) {
        lua_pushstring(L, GameCore::Context::Globals::GetPlayer(work.m_ePlayer).GetName());
    } else if (object == GREATWORKOBJECT_PRODUCT) {
        auto* improvement = Definitions::GetGreatWork_ImprovementTypeDefinitions().Find(definition->GetTypeHash());
        if (!improvement) return 1;
        auto* resource = Definitions::GetResourceDefinitions().Find(improvement->GetResourceTypeHash());
        if (!resource) return 1;
        auto name = GameCore::Game::Economic::Manager::Get().GetCorporationName(
            work.m_ePlayer, ResourceTypes(resource->GetCollectionIndex()));
        if (!name.GetLength()) {
            auto fallback = Localization::Lookup("LOC_IMPROVEMENT_CORPORATION_TYPE_NAME");
            fallback << resource->GetName();
            name = fallback.toUTF8();
        }
        lua_pushstring(L, name.c_str());
    } else {
        lua_pushstring(L, work.m_szGreatPersonName.c_str());
    }
    lua_setfield(L, -2, "CreatorName");
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
