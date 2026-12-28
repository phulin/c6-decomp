#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerManager.cpp.h"

namespace GameCore::Cache::Lua {



// Linux XP2 RVA 0x27a59c0
void IPlayerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWasEverAliveCount, "GetWasEverAliveCount");
    RegisterMethod(L, lGetAliveMajorsCount, "GetAliveMajorsCount");
    RegisterMethod(L, lGetWasEverAliveMajorsCount, "GetWasEverAliveMajorsCount");
    RegisterMethod(L, lGetAliveMinorsCount, "GetAliveMinorsCount");
    RegisterMethod(L, lGetAliveBarbariansCount, "GetAliveBarbariansCount");
    RegisterMethod(L, lIsAlive, "IsAlive");
    RegisterMethod(L, lIsValid, "IsValid");
    RegisterMethod(L, lIsMajor, "IsMajor");
    RegisterMethod(L, lIsBarbarian, "IsBarbarian");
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
}

// Linux XP2 RVA 0x27a5940
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerManager.cpp",
            29, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {



















} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a62e0
int32 IPlayerManager::lGetAliveBarbarianIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveBarbarianIDs().size(), 0);
    auto& aliveBarbarianIDs = instance.GetAliveBarbarianIDs();
    auto* begin2 = aliveBarbarianIDs.begin();
    auto* end2 = aliveBarbarianIDs.end();
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a5c50
int32 IPlayerManager::lGetAliveIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveIDs().size(), 0);
    auto& aliveIDs = instance.GetAliveIDs();
    auto* begin2 = aliveIDs.begin();
    auto* end2 = aliveIDs.end();
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a5ef0
int32 IPlayerManager::lGetAliveMajorIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveMajorIDs().size(), 0);
    auto& aliveMajorIDs = instance.GetAliveMajorIDs();
    auto* begin2 = aliveMajorIDs.begin();
    auto* end2 = aliveMajorIDs.end();
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a6190
int32 IPlayerManager::lGetAliveMinorIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveMinorIDs().size(), 0);
    auto& aliveMinorIDs = instance.GetAliveMinorIDs();
    auto* begin2 = aliveMinorIDs.begin();
    auto* end2 = aliveMinorIDs.end();
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a5da0
int32 IPlayerManager::lGetWasEverAliveIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetWasEverAliveIDs().size(), 0);
    auto& wasEverAliveIDs = instance.GetWasEverAliveIDs();
    auto* begin2 = wasEverAliveIDs.begin();
    auto* end2 = wasEverAliveIDs.end();
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a6040
int32 IPlayerManager::lGetWasEverAliveMajorIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetWasEverAliveMajorIDs().size(), 0);
    auto& wasEverAliveMajorIDs = instance.GetWasEverAliveMajorIDs();
    auto* begin2 = wasEverAliveMajorIDs.begin();
    auto* end2 = wasEverAliveMajorIDs.end();
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
