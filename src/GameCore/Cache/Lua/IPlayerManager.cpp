#include "GameCore/Cache/Lua/IPlayerManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a59b0
Player::Manager* IPlayerManager::GetInstance(lua_State*, int) {
    return &Player::Manager::GetInstance();
}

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

// Linux XP2 RVA 0x27a6420
int32 IPlayerManager::lGetAliveBarbariansCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetAliveBarbariansCount);
}

// Linux XP2 RVA 0x27a63f0
int32 IPlayerManager::lGetAliveMajorsCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetAliveMajorsCount);
}

// Linux XP2 RVA 0x27a6410
int32 IPlayerManager::lGetAliveMinorsCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetAliveMinorsCount);
}

// Linux XP2 RVA 0x27a63e0
int32 IPlayerManager::lGetWasEverAliveCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetWasEverAliveCount);
}

// Linux XP2 RVA 0x27a6400
int32 IPlayerManager::lGetWasEverAliveMajorsCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::GetWasEverAliveMajorsCount);
}

// Linux XP2 RVA 0x27a6430
int32 IPlayerManager::lIsAlive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsAlive);
}

// Linux XP2 RVA 0x27a6460
int32 IPlayerManager::lIsBarbarian(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsBarbarian);
}

// Linux XP2 RVA 0x27a6450
int32 IPlayerManager::lIsMajor(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsMajor);
}

// Linux XP2 RVA 0x27a6440
int32 IPlayerManager::lIsValid(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Manager::IsValid);
}

} // namespace GameCore::Cache::Lua
