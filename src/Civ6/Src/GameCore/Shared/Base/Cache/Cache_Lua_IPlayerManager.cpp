#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"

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
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerManager.cpp"),
            29, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a62e0
int32 IPlayerManager::lGetAliveBarbarianIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveBarbarianIDs().size(), 0);
    auto& aliveBarbarianIDs = instance.GetAliveBarbarianIDs();
    int i2 = 1;
    for (auto& value : aliveBarbarianIDs) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a5c50
int32 IPlayerManager::lGetAliveIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveIDs().size(), 0);
    auto& aliveIDs = instance.GetAliveIDs();
    int i2 = 1;
    for (auto& value : aliveIDs) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a5ef0
int32 IPlayerManager::lGetAliveMajorIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveMajorIDs().size(), 0);
    auto& aliveMajorIDs = instance.GetAliveMajorIDs();
    int i2 = 1;
    for (auto& value : aliveMajorIDs) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a6190
int32 IPlayerManager::lGetAliveMinorIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveMinorIDs().size(), 0);
    auto& aliveMinorIDs = instance.GetAliveMinorIDs();
    int i2 = 1;
    for (auto& value : aliveMinorIDs) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a5da0
int32 IPlayerManager::lGetWasEverAliveIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetWasEverAliveIDs().size(), 0);
    auto& wasEverAliveIDs = instance.GetWasEverAliveIDs();
    int i2 = 1;
    for (auto& value : wasEverAliveIDs) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a6040
int32 IPlayerManager::lGetWasEverAliveMajorIDs(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetWasEverAliveMajorIDs().size(), 0);
    auto& wasEverAliveMajorIDs = instance.GetWasEverAliveMajorIDs();
    int i2 = 1;
    for (auto& value : wasEverAliveMajorIDs) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a5ba0
int32 IPlayerManager::lGetAlive(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAlive().size(), 0);
#ifdef _MSC_VER
    int index = 1;
    for (auto* player : instance.GetAlive()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
#else
    auto& alive = instance.GetAlive();
    auto* begin2 = alive.begin();
    auto* end2 = alive.end();
    GameCore::Cache::Player::Instance* * it2 = const_cast<GameCore::Cache::Player::Instance **>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        GameCore::Cache::Lua::IPlayer::PushPlayer(L, (*it2)->GetID());
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
#endif
    return 1;
}

// Linux XP2 RVA 0x27a6230
int32 IPlayerManager::lGetAliveBarbarians(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveBarbarians().size(), 0);
#ifdef _MSC_VER
    int index = 1;
    for (auto* player : instance.GetAliveBarbarians()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
#else
    auto& aliveBarbarians = instance.GetAliveBarbarians();
    auto* begin2 = aliveBarbarians.begin();
    auto* end2 = aliveBarbarians.end();
    GameCore::Cache::Player::Instance* * it2 = const_cast<GameCore::Cache::Player::Instance **>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        GameCore::Cache::Lua::IPlayer::PushPlayer(L, (*it2)->GetID());
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
#endif
    return 1;
}

// Linux XP2 RVA 0x27a5e40
int32 IPlayerManager::lGetAliveMajors(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveMajors().size(), 0);
#ifdef _MSC_VER
    int index = 1;
    for (auto* player : instance.GetAliveMajors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
#else
    auto& aliveMajors = instance.GetAliveMajors();
    auto* begin2 = aliveMajors.begin();
    auto* end2 = aliveMajors.end();
    GameCore::Cache::Player::Instance* * it2 = const_cast<GameCore::Cache::Player::Instance **>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        GameCore::Cache::Lua::IPlayer::PushPlayer(L, (*it2)->GetID());
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
#endif
    return 1;
}

// Linux XP2 RVA 0x27a60e0
int32 IPlayerManager::lGetAliveMinors(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetAliveMinors().size(), 0);
#ifdef _MSC_VER
    int index = 1;
    for (auto* player : instance.GetAliveMinors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
#else
    auto& aliveMinors = instance.GetAliveMinors();
    auto* begin2 = aliveMinors.begin();
    auto* end2 = aliveMinors.end();
    GameCore::Cache::Player::Instance* * it2 = const_cast<GameCore::Cache::Player::Instance **>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        GameCore::Cache::Lua::IPlayer::PushPlayer(L, (*it2)->GetID());
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
#endif
    return 1;
}

// Linux XP2 RVA 0x27a5cf0
int32 IPlayerManager::lGetWasEverAlive(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetWasEverAlive().size(), 0);
#ifdef _MSC_VER
    int index = 1;
    for (auto* player : instance.GetWasEverAlive()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
#else
    auto& wasEverAlive = instance.GetWasEverAlive();
    auto* begin2 = wasEverAlive.begin();
    auto* end2 = wasEverAlive.end();
    GameCore::Cache::Player::Instance* * it2 = const_cast<GameCore::Cache::Player::Instance **>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        GameCore::Cache::Lua::IPlayer::PushPlayer(L, (*it2)->GetID());
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
#endif
    return 1;
}

// Linux XP2 RVA 0x27a5f90
int32 IPlayerManager::lGetWasEverAliveMajors(lua_State * L) {
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    lua_createtable(L, instance.GetWasEverAliveMajors().size(), 0);
#ifdef _MSC_VER
    int index = 1;
    for (auto* player : instance.GetWasEverAliveMajors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
#else
    auto& wasEverAliveMajors = instance.GetWasEverAliveMajors();
    auto* begin2 = wasEverAliveMajors.begin();
    auto* end2 = wasEverAliveMajors.end();
    GameCore::Cache::Player::Instance* * it2 = const_cast<GameCore::Cache::Player::Instance **>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        GameCore::Cache::Lua::IPlayer::PushPlayer(L, (*it2)->GetID());
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
#endif
    return 1;
}

} // namespace GameCore::Cache::Lua
