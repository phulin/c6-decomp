#include "CivTech/Libs/Platform/Common/Platform_String.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGame.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IBarbarians.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFalloutManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameGreatPeople.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IQuestsManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ITradeManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb2720
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Lua\Lua_IGame.cpp)", "Shared/Base/Lua/Lua_IGame.cpp"),
            57, 51, 0) IGame());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cb2790
Game::Instance* IGame::GetInstance(lua_State*, int) {
    return Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2cb27a0
void IGame::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetComponentID, "GetComponentID");
    RegisterMethod(L, lGetCurrentGameTurn, "GetCurrentGameTurn");
    RegisterMethod(L, lSetCurrentGameTurn, "SetCurrentGameTurn");
    RegisterMethod(L, lGetLocalPlayer, "GetLocalPlayer");
    RegisterMethod(L, lGetLocalObserver, "GetLocalObserver");
    RegisterMethod(L, lObserverCanSeePlayer, "ObserverCanSeePlayer");
    RegisterMethod(L, lGetTradeManager, "GetTradeManager");
    RegisterMethod(L, lGetGreatPeople, "GetGreatPeople");
    RegisterMethod(L, lGetQuestsManager, "GetQuestsManager");
    RegisterMethod(L, lGetBarbarianManager, "GetBarbarianManager");
    RegisterMethod(L, lGetFalloutManager, "GetFalloutManager");
    RegisterMethod(L, lGetHeroesManager, "GetHeroesManager");
    RegisterMethod(L, lGetRandomSeed, "GetRandomSeed");
    RegisterMethod(L, lSetRandomSeed, "SetRandomSeed");
    RegisterMethod(L, lGetRandNum, "GetRandNum");
    RegisterMethod(L, lIsAllowStrategicCommands, "IsAllowStrategicCommands");
    RegisterMethod(L, lIsAllowTacticalCommands, "IsAllowTacticalCommands");
    RegisterMethod(L, lGetPhaseName, "GetPhaseName");
    RegisterMethod(L, lGetCurrentTurnPhase, "GetCurrentTurnPhase");
    RegisterMethod(L, lGetCurrentTurnPhaseName, "GetCurrentTurnPhaseName");
    RegisterMethod(L, lGetCurrentTurnSegment, "GetCurrentTurnSegment");
    RegisterMethod(L, lGetCurrentTurnSegmentName, "GetCurrentTurnSegmentName");
    RegisterMethod(L, lGetReligion, "GetReligion");
    RegisterMethod(L, lGetGameDiplomacy, "GetGameDiplomacy");
    RegisterMethod(L, lRetirePlayer, "RetirePlayer");
    RegisterMethod(L, lIsVictoryEnabled, "IsVictoryEnabled");
    RegisterMethod(L, lIsDefeatEnabled, "IsDefeatEnabled");
    RegisterMethod(L, lGetDefeatRequirements, "GetDefeatRequirements");
    RegisterMethod(L, lGetVictoryRequirements, "GetVictoryRequirements");
    RegisterMethod(L, lGetWinningTeam, "GetWinningTeam");
    RegisterMethod(L, lGetVictoryProgressForTeam, "GetVictoryProgressForTeam");
    RegisterMethod(L, lSetWinningTeam, "SetWinningTeam");
    RegisterMethod(L, lGetPlayers, "GetPlayers");
    RegisterMethod(L, lWriteHistoryLog, "WriteHistoryLog");
    RegisterMethod(L, lAddWorldViewText, "AddWorldViewText");
    RegisterMethod(L, lGetProperty, "GetProperty");
    RegisterMethod(L, lSetProperty, "SetProperty");
    RegisterMethod(L, lGetProperties, "GetProperties");
    RegisterMethod(L, lGetObjectFromComponentID, "GetObjectFromComponentID");
    RegisterMethod(L, lUnlockAchievement, "UnlockAchievement");
}

// Linux XP2 RVA 0x2cb2b20
int32 IGame::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1)->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cb2b60
int32 IGame::lGetTradeManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        ITradeManager::Push(L, &Trade::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2d40
int32 IGame::lGetGameDiplomacy(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameDiplomacy::Push(L, &Game::DiplomaticRelations::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2d70
int32 IGame::lRetirePlayer(lua_State* L) {
    if (auto* game = GetInstance(L, 1)) {
 
        const int player = lua_tointeger(L, 1);
        if (player != -1) game->GetVictoryManager().RetirePlayer(PlayerTypes(player));   }
    return 0;
}

// Linux XP2 RVA 0x2cb2dc0
int32 IGame::lIsVictoryEnabled(lua_State* L) {
    int iVictoryType = -1;
    int eType = lua_type(L, 1);
    if (eType == LUA_TNUMBER) {
        iVictoryType = lua_tointeger(L, 1);
    } else if (eType == LUA_TSTRING) {
        iVictoryType = static_cast<int>(Utilities::MakeHash(lua_tostring(L, 1)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }

    const bool bEnabled = GetInstance(L, 1)->GetVictoryManager().IsVictoryEnabled(static_cast<VictoryTypes>(iVictoryType));
    lua_pushboolean(L, bEnabled);
    return 1;
}

// Linux XP2 RVA 0x2cb2e50
int32 IGame::lIsDefeatEnabled(lua_State* L) {
    int iDefeatType = -1;
    int eType = lua_type(L, 1);
    if (eType == LUA_TNUMBER) {
        iDefeatType = lua_tointeger(L, 1);
    } else if (eType == LUA_TSTRING) {
        iDefeatType = static_cast<int>(Utilities::MakeHash(lua_tostring(L, 1)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }

    const bool bEnabled = GetInstance(L, 1)->GetVictoryManager().IsDefeatEnabled(static_cast<DefeatTypes>(iDefeatType));
    lua_pushboolean(L, bEnabled);
    return 1;
}

// Linux XP2 RVA 0x2cb2fc0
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

// Linux XP2 RVA 0x2cb2ee0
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

// Linux XP2 RVA 0x2cb30a0
int32 IGame::lGetWinningTeam(lua_State* L) {
    const auto team = GetInstance(L, 1)->GetVictoryManager().GetWinningTeam();
    const auto type = GetInstance(L, 1)->GetVictoryManager().GetWinningVictoryType();
    if (int(team) != -1) {
        if (L->m_apistack.top + 2 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 2);
        lua_pushinteger(L, int(team));
        lua_pushinteger(L, int(type));
        return 2;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3120
int32 IGame::lGetVictoryProgressForTeam(lua_State* L) {
    VictoryTypes eVictoryType = VictoryTypes::NO_VICTORY;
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

// Linux XP2 RVA 0x2cb3210
int32 IGame::lSetWinningTeam(lua_State* L) {
    if (auto* game = GetInstance(L, 1)) {
        const auto team = TeamTypes(lua_tointeger(L, 1));
        const auto victory = VictoryTypes(lua_tointeger(L, 2));
        if (int(team) != -1) game->GetVictoryManager().SetWinningTeam(team, victory);
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2b90
int32 IGame::lGetGreatPeople(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameGreatPeople::Push(L, &Game::GreatPeople::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2bc0
int32 IGame::lGetQuestsManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        IQuestsManager::Push(L, &Quests::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2bf0
int32 IGame::lGetBarbarianManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        IBarbarianTribes::Push(L, &Barbarian::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2c20
int32 IGame::lGetFalloutManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameFalloutManager::Push(L, &Game::Fallout::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2c50
int32 IGame::lGetHeroesManager(lua_State* L) {
    auto* game = GetInstance(L, 1);
    if (game) {
        IGameHeroesManager::Push(L, &Game::HeroesManager::Edit());
        return 1;
    }
    return 0;
    return 1;
}

// Linux XP2 RVA 0x2cb2c80
int32 IGame::lGetRandNum(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1);
    IntRange iRange = static_cast<IntRange>(lua_tointeger(L, 1));
    const char* pszRollName = lua_tostring(L, 2);
    IntRange iRoll = 0;
    if (iRange > 0 && pkInstance) {
        iRoll = pkInstance->GetRandNum(iRange, pszRollName);
    }
    lua_pushinteger(L, iRoll);
    return 1;
}

// Linux XP2 RVA 0x2cb2d10
int32 IGame::lGetReligion(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameReligion::Push(L, &Game::Religion::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3270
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
        if (lua_isboolean(L, -1)) {
            iIncludeMajor = lua_toboolean(L, -1);
        }

        lua_getfield(L, 1, "Minor");
        if (lua_isboolean(L, -1)) {
            iIncludeMinor = lua_toboolean(L, -1);
        }

        lua_getfield(L, 1, "Human");
        if (lua_isboolean(L, -1)) {
            iIncludeHuman = lua_toboolean(L, -1);
        }

        lua_getfield(L, 1, "Nonhuman");
        if (lua_isboolean(L, -1)) {
            iIncludeNonHuman = lua_toboolean(L, -1);
        }

        lua_getfield(L, 1, "Alive");
        if (lua_isboolean(L, -1)) {
            iIncludeAlive = lua_toboolean(L, -1);
        }

        lua_getfield(L, 1, "Dead");
        if (lua_isboolean(L, -1)) {
            iIncludeDead = lua_toboolean(L, -1);
        }

        bIncludeMajor = (iIncludeMajor == -1 && iIncludeMinor == -1) ? true : (iIncludeMajor == 1);
        bIncludeMinor = (iIncludeMajor == -1 && iIncludeMinor == -1) ? true : (iIncludeMinor == 1);
        bIncludeHuman = (iIncludeHuman == -1 && iIncludeNonHuman == -1) ? true : (iIncludeHuman == 1);
        bIncludeNonHuman = (iIncludeHuman == -1 && iIncludeNonHuman == -1) ? true : (iIncludeNonHuman == 1);
        bIncludeAlive = (iIncludeAlive == -1 && iIncludeDead == -1) ? true : (iIncludeAlive == 1);
        bIncludeDead = (iIncludeAlive == -1 && iIncludeDead == -1) ? true : (iIncludeDead == 1);
    }

    Game::Instance* pGame = GetInstance(L, 1);

    lua_getglobal(L, "Players");
    const int PlayersTableIndex = lua_gettop(L);

    lua_createtable(L, 0, 0);
    const int ResultsTableIndex = lua_gettop(L);

    int i = 1;
    for (Player::Instance* pkPlayer : Player::Manager::GetInstance().GetWasEverAlive()) {
        const bool bInclude = (pkPlayer->IsMajor() ? bIncludeMajor : bIncludeMinor) &&
            (pkPlayer->IsHuman() ? bIncludeHuman : bIncludeNonHuman) &&
            (pkPlayer->IsAlive() ? bIncludeAlive : bIncludeDead);

        if (bInclude) {
            lua_rawgeti(L, PlayersTableIndex, int(pkPlayer->GetID()));
            lua_rawseti(L, ResultsTableIndex, i);
            ++i;
        }
    }

    return 1;
}

// Linux XP2 RVA 0x2cb35c0
int32 IGame::lWriteHistoryLog(lua_State * L) {
    return 0;
}

// Linux XP2 RVA 0x2cb3a90
int32 IGame::lGetProperty(lua_State* L) {
    const auto& properties = GetInstance(L, 1)->GetDynamicProperties();
    const int top = lua_gettop(L);
    if (top >= 1) return Utility::GetProperty(L, top > 1 ? 2 : 1, properties);
    return 0;
}

// Linux XP2 RVA 0x2cb3ae0
int32 IGame::lSetProperty(lua_State* L) {
    auto& properties = GetInstance(L, 1)->EditDynamicProperties();
    const int top = lua_gettop(L);
    if (top < 2) return 0;
    uint key;
    const auto result = Utility::SetProperty(L, top > 2 ? 2 : 1, properties, &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed)
        Reporting::Event::Send(0x4082a91eu, int(key));
    return 0;
}

// Linux XP2 RVA 0x2cb3b60
int32 IGame::lGetProperties(lua_State* L) {
    Game::Instance* pkInstance = GetInstance(L, 1);
    auto& properties = pkInstance->EditDynamicProperties();
    Context::Globals::GetScriptSystem()->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x2cb3bf0
int32 IGame::lUnlockAchievement(lua_State * L) {
    const auto value = luaL_checkinteger(L, 1);
    const auto value2 = luaL_checklstring(L, 2, nullptr);
    if (Platform::strcmp(value2, "DLC3_ACHIEVEMENT_10") == 0) {
        auto* context = GameCore::Context::Globals::EditContext();
        if (context) {
            auto* achievements = context->EditAchievements();
            if (achievements) {
                achievements->UnlockAchievement(static_cast<GameCore::PlayerTypes>(value), value2);
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2ce0
int32 IGame::lGetPhaseName(lua_State* L) {
    const auto* name = GetInstance(L, 1)->GetCurrentTurnPhaseName();
    if (name) {
        lua_pushstring(L, name);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3ba0
int32 IGame::lGetObjectFromComponentID(lua_State* L) {
    Player::ComponentID key;
    int result = 1;
    if (!::Lua::Details::Get(L, &key, 1)) goto failed;
    if (!Utility::PushObject(L, key)) goto failed;
    return result;
failed:
    result = 0;
    return result;
}

} // namespace GameCore::Lua
