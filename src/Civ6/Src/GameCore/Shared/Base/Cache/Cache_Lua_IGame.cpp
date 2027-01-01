#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IBarbarians.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Lua_IGameEconomicManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameTechs.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGreatPeople.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameNationalParks.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IQuestsManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Time.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"

#include "CivTech/Libs/Math/Common/Math_Random.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"

#include "EASTL/list.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

namespace GameCore::Cache::Lua {

static Math::RandomPCG32 ms_Random;

// Linux XP2 RVA 0x2786ad0
GameCore::IntRange IGame::GetRandNum(GameCore::IntRange iNum, const char * pszLog) {
    return static_cast<GameCore::IntRange>(ms_Random.Rand() % iNum);
}

// Linux XP2 RVA 0x2786af0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IGame.cpp)", "Shared/Base/Cache/Cache_Lua_IGame.cpp"),
            79, 51, 0) IGame());
    }
    RegisterMethods(L);
}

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

// Linux XP2 RVA 0x2787010
int32 IGame::lGetTradeManager(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::ITradeManager::Push(L, const_cast<GameCore::Cache::Trade::Manager *>(&instance->GetTradeManager()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2787040
int32 IGame::lGetGreatPeople(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameGreatPeople::Push(L, const_cast<GameCore::Cache::Game::GreatPeople *>(&instance->GetGreatPeople()));
        return 1;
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

// Linux XP2 RVA 0x2787130
int32 IGame::lGetFalloutManager(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameFalloutManager::Push(L, const_cast<GameCore::Cache::Game::Fallout::Manager *>(&instance->GetFalloutManager()));
        return 1;
    }
    return 0;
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

// Linux XP2 RVA 0x2787160
int32 IGame::lGetNationalParks(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameNationalParks::Push(L, const_cast<GameCore::Cache::Game::NationalParks *>(&instance->GetNationalParks()));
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

// Linux XP2 RVA 0x2787100
int32 IGame::lGetGameDiplomacy(lua_State * L) {
    if (auto* instance = GetInstance(L, 1)) {
        GameCore::Cache::Lua::IGameDiplomacy::Push(L, const_cast<GameCore::Cache::Game::DiplomaticRelations *>(&instance->GetGameDiplomacy()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2787870
int32 IGame::lGetActivePlayerCount(lua_State * L) {
    lua_pushinteger(L, GameCore::Player::Processor::GetActivePlayerCount());
    return 1;
}

// Linux XP2 RVA 0x2787890
int32 IGame::lGetGreatWorkType(lua_State * L) {
    const int iGWIndex = lua_tointeger(L, 1);
    auto eType = GameCore::GreatWorkTypes(-1);
    const auto& kCulture = GameCore::Game::Culture::Get();
    if (iGWIndex >= 0 && iGWIndex < static_cast<int>(kCulture.GetGreatWorks().size())) {
        eType = kCulture.GetGreatWorks()[iGWIndex].m_eType;
    }
    lua_pushinteger(L, static_cast<int>(eType));
    return 1;
}

// Linux XP2 RVA 0x2787900
int32 IGame::lGetGreatWorkPlayer(lua_State * L) {
    const int iGWIndex = lua_tointeger(L, 1);
    auto eType = GameCore::PlayerTypes(-1);
    const auto& kCulture = GameCore::Game::Culture::Get();
    if (iGWIndex >= 0 && iGWIndex < static_cast<int>(kCulture.GetGreatWorks().size())) {
        eType = kCulture.GetGreatWorks()[iGWIndex].m_ePlayer;
    }
    lua_pushinteger(L, static_cast<int>(eType));
    return 1;
}

// Linux XP2 RVA 0x27879d0
int32 IGame::lIsVictoryEnabled(lua_State * L) {
    int iVictoryType = -1;
    int eType = lua_type(L, 1);
    if (eType == LUA_TNUMBER) {
        iVictoryType = lua_tointeger(L, 1);
    } else if (eType == LUA_TSTRING) {
        iVictoryType = static_cast<int>(GameCore::Utilities::MakeHash(lua_tostring(L, 1)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }

    const bool bEnabled = GetInstance(L, 1)->GetVictoryManager().IsVictoryEnabled(static_cast<GameCore::VictoryTypes>(iVictoryType));
    lua_pushboolean(L, bEnabled);
    return 1;
}

// Linux XP2 RVA 0x2787a60
int32 IGame::lIsDefeatEnabled(lua_State * L) {
    int iDefeatType = -1;
    int eType = lua_type(L, 1);
    if (eType == LUA_TNUMBER) {
        iDefeatType = lua_tointeger(L, 1);
    } else if (eType == LUA_TSTRING) {
        iDefeatType = static_cast<int>(GameCore::Utilities::MakeHash(lua_tostring(L, 1)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }

    const bool bEnabled = GetInstance(L, 1)->GetVictoryManager().IsDefeatEnabled(static_cast<GameCore::DefeatTypes>(iDefeatType));
    lua_pushboolean(L, bEnabled);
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

#ifdef _MSC_VER

namespace GameCore::Cache::Lua {

int32 IGame::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1)->GetComponentID());
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

namespace GameCore::Cache::Lua {

int32 IGame::lGetDefeatRequirements(lua_State* L) {
    const auto owner = PlayerTypes(luaL_checkinteger(L, 1));

    int iDefeatType = -1;
    int eType = lua_type(L, 2);
    if (eType == LUA_TNUMBER) {
        iDefeatType = lua_tointeger(L, 2);
    } else if (eType == LUA_TSTRING) {
        iDefeatType = static_cast<int>(Utilities::MakeHash(lua_tostring(L, 2)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }

    int iRequirementSet = -1;
    const auto kRequirements = GetInstance(L, 1)->GetVictoryManager().GetDefeatRequirements(static_cast<DefeatTypes>(iDefeatType), owner);
    if (kRequirements) iRequirementSet = kRequirements->GetInstanceId();
    lua_pushinteger(L, iRequirementSet);
    return 1;
}

int32 IGame::lGetVictoryRequirements(lua_State* L) {
    const auto owner = TeamTypes(luaL_checkinteger(L, 1));

    int iVictoryType = -1;
    int eType = lua_type(L, 2);
    if (eType == LUA_TNUMBER) {
        iVictoryType = lua_tointeger(L, 2);
    } else if (eType == LUA_TSTRING) {
        iVictoryType = static_cast<int>(Utilities::MakeHash(lua_tostring(L, 2)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }

    int iRequirementSet = -1;
    const auto kRequirements = GetInstance(L, 1)->GetVictoryManager().GetVictoryRequirements(static_cast<VictoryTypes>(iVictoryType), owner);
    if (kRequirements) iRequirementSet = kRequirements->GetInstanceId();
    lua_pushinteger(L, iRequirementSet);
    return 1;
}

int32 IGame::lGetVictoryProgressForTeam(lua_State* L) {
    VictoryTypes eVictoryType = VictoryTypes(-1);
    if (lua_isnumber(L, 1)) {
        eVictoryType = VictoryTypes(lua_tointeger(L, 1));
    } else if (lua_isstring(L, 1)) {
        eVictoryType = VictoryTypes(Utilities::MakeHash(lua_tostring(L, 1)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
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
    bool bIncludeMajor = true;
    bool bIncludeMinor = true;
    bool bIncludeHuman = true;
    bool bIncludeNonHuman = true;
    bool bIncludeAlive = true;
    bool bIncludeDead = true;
    if (lua_istable(L, 1)) {
        int iIncludeMajor = -1;
        int iIncludeMinor = -1;
        int iIncludeHuman = -1;
        int iIncludeNonHuman = -1;
        int iIncludeAlive = -1;
        int iIncludeDead = -1;

        lua_getfield(L, 1, "Major");
        if (lua_isboolean(L, -1)) iIncludeMajor = lua_toboolean(L, -1);

        lua_getfield(L, 1, "Minor");
        if (lua_isboolean(L, -1)) iIncludeMinor = lua_toboolean(L, -1);

        lua_getfield(L, 1, "Human");
        if (lua_isboolean(L, -1)) iIncludeHuman = lua_toboolean(L, -1);

        lua_getfield(L, 1, "Nonhuman");
        if (lua_isboolean(L, -1)) iIncludeNonHuman = lua_toboolean(L, -1);

        lua_getfield(L, 1, "Alive");
        if (lua_isboolean(L, -1)) iIncludeAlive = lua_toboolean(L, -1);

        lua_getfield(L, 1, "Dead");
        if (lua_isboolean(L, -1)) iIncludeDead = lua_toboolean(L, -1);

        bIncludeMajor = (iIncludeMajor == -1 && iIncludeMinor == -1) ? true : iIncludeMajor == 1;
        bIncludeMinor = (iIncludeMajor == -1 && iIncludeMinor == -1) ? true : iIncludeMinor == 1;
        bIncludeHuman = (iIncludeHuman == -1 && iIncludeNonHuman == -1) ? true : iIncludeHuman == 1;
        bIncludeNonHuman = (iIncludeHuman == -1 && iIncludeNonHuman == -1) ? true : iIncludeNonHuman == 1;
        bIncludeAlive = (iIncludeAlive == -1 && iIncludeDead == -1) ? true : iIncludeAlive == 1;
        bIncludeDead = (iIncludeAlive == -1 && iIncludeDead == -1) ? true : iIncludeDead == 1;
    }

    auto* pGame = GetInstance(L, 1);

    lua_getglobal(L, "Players");
    const int PlayersTableIndex = lua_gettop(L);

    lua_createtable(L, 0, 0);
    const int ResultsTableIndex = lua_gettop(L);

    int i = 1;
    for (auto* pkPlayer : Player::Manager::GetInstance().GetWasEverAlive()) {
        const bool bInclude = (pkPlayer->IsMajor() ? bIncludeMajor : bIncludeMinor) &&
                              (pkPlayer->IsHuman() ? bIncludeHuman : bIncludeNonHuman) &&
                              (pkPlayer->IsAlive() ? bIncludeAlive : bIncludeDead);
        if (bInclude) {
            lua_rawgeti(L, PlayersTableIndex, static_cast<int>(pkPlayer->GetID()));
            lua_rawseti(L, ResultsTableIndex, i);
            i++;
        }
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
    auto& archaeology = GameCore::Game::Archaeology::Get();
    const auto artifact = archaeology.GetObjectAtPlot(plot);
    return PushArtifact(L, artifact);
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Random.h"
namespace GameCore::Cache::Lua {

int32 IGame::lGenerateUnitName(lua_State* L) {
    auto* pCacheUnit = IUnit::GetInstance(L, 1, true);
    const uint prefix = luaL_checkinteger(L, 2);
    const uint suffix = luaL_checkinteger(L, 3);
    std::string unitName;
    if (pCacheUnit) {
        const auto eOwner = pCacheUnit->GetOwner();
        const auto eId = pCacheUnit->GetID();
        if (eOwner != static_cast<PlayerTypes>(-1)) {
            GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();

            const auto& player = GameCore::Context::Globals::GetPlayer(eOwner);
            auto* const pUnit = player.GetUnits().Find(eId);
            if (pUnit) {
                LocalizationString result;
                if (GameCore::Game::NameManager::Edit().GenerateUnitName(*pUnit, prefix, suffix, result, Random::RandomNumberDelegate(GetRandNum))) {
                    unitName = result.c_str();
                }
            }
            GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        }
    }
    lua_pushstring(L, unitName.c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;
extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
}
namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2787540
int32 IGame::lGetUnits(lua_State* L) {
    bool bAll = true;
    bool bNearCity = false;
    if (lua_istable(L, 1)) {
        int iInCity = -1;
        lua_getfield(L, 1, "NearCity");
        if (lua_isboolean(L, -1)) iInCity = lua_toboolean(L, -1);
        bNearCity = iInCity == 1;
        if (iInCity == 1) bAll = false;
    }

    const auto* pGame = GetInstance(L, 1);
    const auto& kMap = pGame->GetMap();

    const uint iMapWidth = kMap.GetGridWidth();
    const uint iMapHeight = kMap.GetGridHeight();
    const bool bWrapX = kMap.IsWrapX();
    const bool bWrapY = kMap.IsWrapY();

    lua_createtable(L, 0, 0);
    const int ResultsTableIndex = lua_gettop(L);

    int i = 1;
    for (const auto* pkPlayer : Player::Manager::GetInstance().GetAlive()) {
        const auto& kUnits = pkPlayer->GetUnits();
        for (const auto& kUnit : kUnits) {
            bool bInclude = bAll;
            if (bNearCity && !bInclude && kUnit.GetLocation().IsValid()) {
                const auto* pkCity = GetCityCenterAtPlot(kUnit.GetLocation());
                const auto* pkCityEast = GetCityCenterAtPlot(Map::GetAdjacentPlotCoord(kUnit.GetLocation(), DirectionTypes(1), iMapWidth, iMapHeight, bWrapX, bWrapY));
                const auto* pkCityWest = GetCityCenterAtPlot(Map::GetAdjacentPlotCoord(kUnit.GetLocation(), DirectionTypes(4), iMapWidth, iMapHeight, bWrapX, bWrapY));
                if (pkCity || pkCityEast || pkCityWest) {
                    bInclude = true;
                }
            }

            if (bInclude) {
                lua_createtable(L, 2, 0);
                const int UnitIDTable = lua_gettop(L);

                lua_pushinteger(L, static_cast<int>(pkPlayer->GetID()));
                lua_rawseti(L, UnitIDTable, 1);

                lua_pushinteger(L, kUnit.GetID());
                lua_rawseti(L, UnitIDTable, 2);

                lua_rawseti(L, ResultsTableIndex, i);
                i++;
            }
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2788550
const GameCore::Cache::City::Instance * IGame::GetCityCenterAtPlot(const GameCore::PlotCoord & kLocation) {
    const GameCore::Cache::City::Instance * pkCity = nullptr;
    if (kLocation.IsValid()) {
        const auto& kEntry = GameCore::Cache::Context::GetMap().GetCities().GetDistrict(kLocation);
        if (kEntry.IsValid()) {
            const auto* district = GameCore::Cache::City::Manager::GetDistrict(kEntry);
            if (district && district->IsCityCenter()) {
                pkCity = GameCore::Cache::City::Manager::GetCity(district->GetCityID());
            }
        }
    }
    return pkCity;
}

// Linux XP2 RVA 0x2787e20
int32 IGame::lGetGreatWorkDataFromIndex(lua_State* L) {
    const int iIndex = lua_tointeger(L, 1);
    const auto& work = GameCore::Game::Culture::Get().GetGreatWorks()[iIndex];

    lua_createtable(L, 0, 3);
    lua_pushinteger(L, work.m_iTurnCreated);
    lua_setfield(L, -2, "TurnCreated");
    lua_pushinteger(L, static_cast<int>(work.m_eType));
    lua_setfield(L, -2, "GreatWorkType");

    const auto objectType = static_cast<GreatWorkObjectTypes>(Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(work.m_eType))->GetGreatWorkObjectReference()->GetCollectionIndex());
    if (objectType == GREATWORKOBJECT_ARTIFACT || objectType == GREATWORKOBJECT_HERO) {
        lua_pushstring(L, GameCore::Context::Globals::GetPlayer(work.m_ePlayer).GetName());
    } else if (objectType == GREATWORKOBJECT_PRODUCT) {
        const auto eWork = work.m_eType;
        const auto* gwInfo = Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(eWork));
        if (gwInfo) {
            const auto* gwImprovementType = Definitions::GetGreatWork_ImprovementTypeDefinitions().Find(gwInfo->GetTypeHash());
            if (gwImprovementType) {
                const auto* resourceInfo = Definitions::GetResourceDefinitions().Find(gwImprovementType->GetResourceTypeHash());
                if (resourceInfo) {
                    auto corpName = GameCore::Game::Economic::Manager::Get().GetCorporationName(work.m_ePlayer, static_cast<ResourceTypes>(resourceInfo->GetCollectionIndex()));
                    if (!(corpName.GetLength() > 0)) {
                        Localization::String genericName = Localization::Lookup("LOC_IMPROVEMENT_CORPORATION_TYPE_NAME");
                        genericName << resourceInfo->GetName();
                        corpName = genericName.toUTF8();
                    }
                    lua_pushstring(L, corpName.c_str());
                }
            }
        }
    } else {
        lua_pushstring(L, work.m_szGreatPersonName.c_str());
    }
    lua_setfield(L, -2, "CreatorName");
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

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

// Linux XP2 RVA 0x2788140
 
int32 IGame::lGetProperties(lua_State * L) {
    const auto* game = GetInstance(L, 1);
     
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->PushDataVariantMap(L, game->GetProperties(), true);   return 1;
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

} // namespace GameCore::Cache::Lua
