#include "GameCore/Cache/Lua/IBarbarians.hpp"
#include "GameCore/Cache/Lua/IGameCulture.hpp"
#include "GameCore/Cache/Lua/IGameEconomicManager.hpp"
#include "GameCore/Cache/Lua/IGameHeroesManager.hpp"
#include "GameCore/Cache/Lua/IGameTechs.hpp"
#include "auto/GameCore/Cache/Map/Instance.inl"
#include "GameCore/IntRange.hpp"
#include "auto/GameCore/Cache/Game/Instance.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "GameCore/Map/IInstance.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "auto/GameCore/Cache/Player/Units.inl"
#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/TeamTypes.hpp"
#include "auto/GameCore/Utilities/Functions.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/DefeatTypes.hpp"
#include "GameCore/VictoryTypes.hpp"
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
    GameCore::Cache::Lua::IGameGossipManager::Push(L, const_cast<GameCore::Cache::Game::Gossip::Manager *>(&GetInstance(L, 1)->GetGossipManager()));
    return 1;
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
    GameCore::Cache::Lua::IBarbarians::Push(L, const_cast<GameCore::Cache::Barbarian::Manager *>(&GetInstance(L, 1)->GetBarbarianManager()));
    return 1;
}

// Linux XP2 RVA 0x2788490
int32 IGame::lGetCulture(lua_State * L) {
    GameCore::Cache::Lua::IGameCulture::Push(L, const_cast<GameCore::Cache::Game::Culture *>(&GetInstance(L, 1)->GetCulture()));
    return 1;
}

// Linux XP2 RVA 0x27884f0
int32 IGame::lGetEconomicManager(lua_State * L) {
    GameCore::Cache::Lua::IGameEconomicManager::Push(L, const_cast<GameCore::Cache::Game::Economic::Manager *>(&GetInstance(L, 1)->GetEconomicManager()));
    return 1;
}

// Linux XP2 RVA 0x27884c0
int32 IGame::lGetHeroesManager(lua_State * L) {
    GameCore::Cache::Lua::IGameHeroesManager::Push(L, const_cast<GameCore::Cache::Game::HeroesManager *>(&GetInstance(L, 1)->GetHeroesManager()));
    return 1;
}

// Linux XP2 RVA 0x2788460
int32 IGame::lGetTechs(lua_State * L) {
    GameCore::Cache::Lua::IGameTechs::Push(L, const_cast<GameCore::Cache::Game::Techs *>(&GetInstance(L, 1)->GetTechs()));
    return 1;
}

} // namespace GameCore::Cache::Lua
