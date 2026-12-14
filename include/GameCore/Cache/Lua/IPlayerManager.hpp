#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager> {
public:
    // XP2 declaration 0x27a5940
    static void Register(lua_State * L);
    // XP2 declaration 0x27a59b0
    static GameCore::Cache::Player::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27a59c0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27a5ba0
    static int32_t lGetAlive(lua_State * L);
    // XP2 declaration 0x27a5c50
    static int32_t lGetAliveIDs(lua_State * L);
    // XP2 declaration 0x27a5cf0
    static int32_t lGetWasEverAlive(lua_State * L);
    // XP2 declaration 0x27a5da0
    static int32_t lGetWasEverAliveIDs(lua_State * L);
    // XP2 declaration 0x27a5e40
    static int32_t lGetAliveMajors(lua_State * L);
    // XP2 declaration 0x27a5ef0
    static int32_t lGetAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x27a5f90
    static int32_t lGetWasEverAliveMajors(lua_State * L);
    // XP2 declaration 0x27a6040
    static int32_t lGetWasEverAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x27a60e0
    static int32_t lGetAliveMinors(lua_State * L);
    // XP2 declaration 0x27a6190
    static int32_t lGetAliveMinorIDs(lua_State * L);
    // XP2 declaration 0x27a6230
    static int32_t lGetAliveBarbarians(lua_State * L);
    // XP2 declaration 0x27a62e0
    static int32_t lGetAliveBarbarianIDs(lua_State * L);
public:
    // XP2 declaration 0x27a6380
    IPlayerManager();
protected:
    // XP2 declaration 0x27a63e0
    static int32_t lGetWasEverAliveCount(lua_State * L);
    // XP2 declaration 0x27a63f0
    static int32_t lGetAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x27a6400
    static int32_t lGetWasEverAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x27a6410
    static int32_t lGetAliveMinorsCount(lua_State * L);
    // XP2 declaration 0x27a6420
    static int32_t lGetAliveBarbariansCount(lua_State * L);
    // XP2 declaration 0x27a6430
    static int32_t lIsAlive(lua_State * L);
    // XP2 declaration 0x27a6440
    static int32_t lIsValid(lua_State * L);
    // XP2 declaration 0x27a6450
    static int32_t lIsMajor(lua_State * L);
    // XP2 declaration 0x27a6460
    static int32_t lIsBarbarian(lua_State * L);
public:
    // Linux XP2 RVA 0x27a66b0
    static const char* GetInstanceName() { return "PlayerManager"; }
};

} // namespace GameCore::Cache::Lua
