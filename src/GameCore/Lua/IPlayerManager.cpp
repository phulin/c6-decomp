#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Player/Manager.inl"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "GameCore/Player/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "au/GameCore/Lua/IPlayerManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdab70
void IPlayerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWasEverAliveCount, "GetWasEverAliveCount");
    RegisterMethod(L, lGetAliveMajorsCount, "GetAliveMajorsCount");
    RegisterMethod(L, lGetWasEverAliveMajorsCount, "GetWasEverAliveMajorsCount");
    RegisterMethod(L, lGetAliveMinorsCount, "GetAliveMinorsCount");
    RegisterMethod(L, lGetAliveBarbariansCount, "GetAliveBarbariansCount");
    RegisterMethod(L, lIsValid, "IsValid");
    RegisterMethod(L, lIsValidID, "IsValidID");
    RegisterMethod(L, lIsAlive, "IsAlive");
    RegisterMethod(L, lWasEverAlive, "WasEverAlive");
    RegisterMethod(L, lGetPlayer, "GetPlayer");
    RegisterMethod(L, lGetAlive, "GetAlive");
    RegisterMethod(L, lGetAliveIDs, "GetAliveIDs");
    RegisterMethod(L, lGetWasEverAlive, "GetWasEverAlive");
    RegisterMethod(L, lGetWasEverAliveIDs, "GetWasEverAliveIDs");
    RegisterMethod(L, lGetAliveMajors, "GetAliveMajors");
    RegisterMethod(L, lGetAliveMajorIDs, "GetAliveMajorIDs");
    RegisterMethod(L, lGetWasEverAliveMajors, "GetWasEverAliveMajors");
    RegisterMethod(L, lGetWasEverAliveMajorIDs, "GetWasEverAliveMajorIDs");
    RegisterMethod(L, lGetAliveMinors, "GetAliveMinors");
    RegisterMethod(L, lGetAliveMinorIDs, "GetAliveMinorIDs");
    RegisterMethod(L, lGetAliveBarbarians, "GetAliveBarbarians");
    RegisterMethod(L, lGetAliveBarbarianIDs, "GetAliveBarbarianIDs");
    RegisterMethod(L, lSetLocalObserverTo, "SetLocalObserverTo");
    RegisterMethod(L, lSetLocalPlayerAndObserver, "SetLocalPlayerAndObserver");
    RegisterMethod(L, lGetProperty, "GetProperty");
    RegisterMethod(L, lGetDefaultProperty, "GetDefaultProperty");
    RegisterMethod(L, lSetProperty, "SetProperty");
    RegisterMethod(L, lSetDefaultProperty, "SetDefaultProperty");
}

// Linux XP2 RVA 0x2cdaaf0
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerManager.cpp",
            34, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cdbb40
int32 IPlayerManager::lGetWasEverAliveCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetWasEverAliveCount);
}

// Linux XP2 RVA 0x2cdbb50
int32 IPlayerManager::lGetAliveMajorsCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetAliveMajorsCount);
}

// Linux XP2 RVA 0x2cdbb60
int32 IPlayerManager::lGetWasEverAliveMajorsCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetWasEverAliveMajorsCount);
}

// Linux XP2 RVA 0x2cdbb70
int32 IPlayerManager::lGetAliveMinorsCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetAliveMinorsCount);
}

// Linux XP2 RVA 0x2cdbb80
int32 IPlayerManager::lGetAliveBarbariansCount(lua_State* L) {
    return BasicLuaMethod(L, &Player::Manager::GetAliveBarbariansCount);
}

// Linux XP2 RVA 0x2cdab60
Player::Manager* IPlayerManager::GetInstance(lua_State*, int) {
    return &Player::Manager::GetInstance();
}

// Linux XP2 RVA 0x2cdade0
int32 IPlayerManager::lIsValid(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.IsValid(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdae40
int32 IPlayerManager::lIsValidID(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.IsValidRange(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdaea0
int32 IPlayerManager::lIsAlive(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.IsAlive(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdaf00
int32 IPlayerManager::lWasEverAlive(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.WasEverAlive(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdaf60
int32 IPlayerManager::lGetPlayer(lua_State* L) {
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized()) {
            const auto player = PlayerTypes(lua_tointeger(L, 1));
            if (!manager.IsValid(player)) return 0;
            IPlayer::PushPlayer(L, player);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdafd0
int32 IPlayerManager::lGetAlive(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAlive().size()), 0);
    int index = 1;
    for (auto player : manager.GetAlive()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb080
int32 IPlayerManager::lGetAliveIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb120
int32 IPlayerManager::lGetWasEverAlive(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAlive().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAlive()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb1d0
int32 IPlayerManager::lGetWasEverAliveIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAliveIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAliveIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb270
int32 IPlayerManager::lGetAliveMajors(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMajors().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMajors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb320
int32 IPlayerManager::lGetAliveMajorIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMajorIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMajorIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb3c0
int32 IPlayerManager::lGetWasEverAliveMajors(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAliveMajors().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAliveMajors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb470
int32 IPlayerManager::lGetWasEverAliveMajorIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAliveMajorIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAliveMajorIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb510
int32 IPlayerManager::lGetAliveMinors(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMinors().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMinors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb5c0
int32 IPlayerManager::lGetAliveMinorIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMinorIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMinorIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb660
int32 IPlayerManager::lGetAliveBarbarians(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveBarbarians().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveBarbarians()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb710
int32 IPlayerManager::lGetAliveBarbarianIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveBarbarianIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveBarbarianIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb830
int32 IPlayerManager::lGetProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if (top >= 2) {
        const auto player = IPlayer::GetPlayerID(L, 1);
        const auto key = Utility::GetNumberOrHash(L, 2);
        const Player::PropertyValue* value;
        if (top != 2) {
            const auto key2 = Utility::GetNumberOrHash(L, 3);
            value = manager.FindProperty(player, key, key2);
        } else {
            value = manager.FindProperty(player, key);
        }
        if (!value) return 0;

        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdb8f0
int32 IPlayerManager::lGetDefaultProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if (top >= 1) {
        const auto key = Utility::GetNumberOrHash(L, 1);
        const Player::PropertyValue* value;
        if (top >= 3) {
            const auto key2 = Utility::GetNumberOrHash(L, 2);
            value = manager.FindDefaultProperty(key, key2);
        } else {
            value = manager.FindDefaultProperty(key);
        }
        if (!value) return 0;

        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdb990
int32 IPlayerManager::lSetProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if (top < 2) return 0;

    const auto playerID = IPlayer::GetPlayerID(L, 1);
    auto* player = manager.EditValidPlayer(playerID);
    if (top >= 4) return 0;

    uint key;
    const auto result = Utility::SetProperty(L, 2, player->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        Reporting::Event::Send(0x153e72c2u,
            Reporting::Value(0xf06a2af2u, int(player->GetID())),
            Reporting::Value(0xd6fcf3e4u, key));
    }
    return 0;
}

// Linux XP2 RVA 0x2cdba90
int32 IPlayerManager::lSetDefaultProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if ((top & ~1) == 2) {
        uint key;
        Utility::SetProperty(L, 2, manager.EditDefaultProperties(), &key);
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdb7b0
int32 IPlayerManager::lSetLocalObserverTo(lua_State * L) {
    GameCore::Player::Manager::GetInstance().SetLocalObserverTo(GameCore::Lua::IPlayer::GetPlayerID(L, 1));
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdb7e0
int32 IPlayerManager::lSetLocalPlayerAndObserver(lua_State * L) {
    auto& instance = GameCore::Player::Manager::GetInstance();
    instance.SetLocalPlayerAndObserver(GameCore::Lua::IPlayer::GetPlayerID(L, 1), GameCore::Lua::IPlayer::GetPlayerID(L, 2), true);
    return 0;
}

} // namespace GameCore::Lua
