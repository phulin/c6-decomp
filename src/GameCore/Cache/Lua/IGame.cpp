#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Cache/District/Instance.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/Unit/InstanceOwner.inl"
#include "GameCore/Cache/Unit/InstanceID.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Cache/Lua/IGameFalloutManager.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"
#include "GameCore/Cache/Lua/IGameGossipManager.hpp"
#include "GameCore/Cache/Lua/IGameGreatPeople.hpp"
#include "auto/GameCore/Game/Culture.inl"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/Cache/Lua/IGameNationalParks.hpp"
#include "GameCore/Cache/Lua/IQuestsManager.hpp"
#include "GameCore/Cache/Lua/IGameReligion.hpp"
#include "GameCore/Cache/Lua/ITradeManager.hpp"
#include "GameCore/Cache/Lua/IGame.hpp"
#include "Platform/Memory.hpp"
#include "Platform/Time.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Math/RandomPCG32.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGame.cpp.h"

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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.cpp",
            79, 51, 0) IGame());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2788750
int32 IGame::lGetCurrentGameTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentGameTurn);
}

// Linux XP2 RVA 0x27887d0
int32 IGame::lGetCurrentTurnPhase(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhase);
}

// Linux XP2 RVA 0x27887e0
int32 IGame::lGetCurrentTurnPhaseName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhaseName);
}

// Linux XP2 RVA 0x2788810
int32 IGame::lGetCurrentTurnSegmentName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnSegmentName);
}

// Linux XP2 RVA 0x27887f0
int32 IGame::lGetCurrentTurnPhaseSound(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhaseSound);
}

// Linux XP2 RVA 0x2788800
int32 IGame::lGetCurrentTurnSegment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnSegment);
}

// Linux XP2 RVA 0x2788770
int32 IGame::lGetGameEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetGameEndTurn);
}

// Linux XP2 RVA 0x2788820
int32 IGame::lGetGreatWorkTypeFromIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetGreatWorkTypeFromIndex);
}

// Linux XP2 RVA 0x2788790
int32 IGame::lGetLocalObserver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetLocalObserver);
}

// Linux XP2 RVA 0x2788780
int32 IGame::lGetLocalPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetLocalPlayer);
}

// Linux XP2 RVA 0x2788760
int32 IGame::lGetMaxGameTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetMaxGameTurns);
}

// Linux XP2 RVA 0x27887b0
int32 IGame::lIsAllowStrategicCommands(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::IsAllowStrategicCommands);
}

// Linux XP2 RVA 0x27887c0
int32 IGame::lIsAllowTacticalCommands(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::IsAllowTacticalCommands);
}

// Linux XP2 RVA 0x27887a0
int32 IGame::lObserverCanSeePlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::ObserverCanSeePlayer);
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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2788550
const GameCore::Cache::City::Instance * IGame::GetCityCenterAtPlot(const GameCore::PlotCoord & kLocation) {
    if (kLocation.IsValid()) {
        auto district = GameCore::Cache::Context::GetMap().GetCities().GetDistrict(kLocation);
        if (district.IsValid()) {
            auto* district2 = GameCore::Cache::City::Manager::GetDistrict(district);
            if (district2) {
                if (district2->IsCityCenter()) return GameCore::Cache::City::Manager::GetCity(district2->GetCityID());
                return nullptr;
            }
            return nullptr;
        }
        return nullptr;
    }
    return nullptr;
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

} // namespace GameCore::Cache::Lua
