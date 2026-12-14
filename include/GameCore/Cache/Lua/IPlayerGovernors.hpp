#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerGovernors : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors> {
public:
    // XP2 declaration 0x27a39a0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a3a10
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a3a20
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a3dd0
    static int32_t lCanAppointGovernor(lua_State * L);
    // XP2 declaration 0x27a3e30
    static int32_t lCanEverAppointGovernor(lua_State * L);
    // XP2 declaration 0x27a3e90
    static int32_t lHasGovernor(lua_State * L);
    // XP2 declaration 0x27a3ef0
    static int32_t lIsGovernorEstablished(lua_State * L);
    // XP2 declaration 0x27a3f40
    static int32_t lGetAssignedGovernor(lua_State * L);
    // XP2 declaration 0x27a3fa0
    static int32_t lGetAssignedCity(lua_State * L);
    // XP2 declaration 0x27a4000
    static int32_t lGetGovernor(lua_State * L);
    // XP2 declaration 0x27a4060
    static int32_t lGetGovernorList(lua_State * L);
    // XP2 declaration 0x27a4140
    static int32_t lGetTurnsToEstablish(lua_State * L);
    // XP2 declaration 0x27a41a0
    static int32_t lCanAssignGovernor(lua_State * L);
    // XP2 declaration 0x27a4300
    static int32_t lCanPromoteGovernor(lua_State * L);
    // XP2 declaration 0x27a4360
    static int32_t lCanEarnPromotion(lua_State * L);
public:
    // XP2 declaration 0x27a4410
    IPlayerGovernors();
protected:
    // XP2 declaration 0x27a4430
    static int32_t lGetGovernorPoints(lua_State * L);
    // XP2 declaration 0x27a4440
    static int32_t lCanAppoint(lua_State * L);
    // XP2 declaration 0x27a4450
    static int32_t lCanPromote(lua_State * L);
    // XP2 declaration 0x27a4460
    static int32_t lGetGovernorPointsSpent(lua_State * L);
    // XP2 declaration 0x27a4470
    static int32_t lGetBaseTurnsUntilEstablished(lua_State * L);
    // XP2 declaration 0x27a4480
    static int32_t lHasTitleBeenConsidered(lua_State * L);
    // XP2 declaration 0x27a4490
    static int32_t lSetTitleConsidered(lua_State * L);
    // XP2 declaration 0x27a44a0
    static int32_t lGetSecretSociety(lua_State * L);
    // XP2 declaration 0x27a44b0
    static int32_t lIsAwareOfSecretSociety(lua_State * L);
public:
    // Linux XP2 RVA 0x27a4b50
    static const char* GetTypeName() { return "CachePlayerGovernors"; }
};

} // namespace GameCore::Cache::Lua
