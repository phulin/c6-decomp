#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerGovernors : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">> {
public:
    // XP2 declaration 0x27a39a0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3a10
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3a20
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a3dd0
    // DWARF: static int32 lCanAppointGovernor(lua_State * L);
    static int32_t lCanAppointGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3e30
    // DWARF: static int32 lCanEverAppointGovernor(lua_State * L);
    static int32_t lCanEverAppointGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3e90
    // DWARF: static int32 lHasGovernor(lua_State * L);
    static int32_t lHasGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3ef0
    // DWARF: static int32 lIsGovernorEstablished(lua_State * L);
    static int32_t lIsGovernorEstablished(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3f40
    // DWARF: static int32 lGetAssignedGovernor(lua_State * L);
    static int32_t lGetAssignedGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3fa0
    // DWARF: static int32 lGetAssignedCity(lua_State * L);
    static int32_t lGetAssignedCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4000
    // DWARF: static int32 lGetGovernor(lua_State * L);
    static int32_t lGetGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4060
    // DWARF: static int32 lGetGovernorList(lua_State * L);
    static int32_t lGetGovernorList(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4140
    // DWARF: static int32 lGetTurnsToEstablish(lua_State * L);
    static int32_t lGetTurnsToEstablish(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a41a0
    // DWARF: static int32 lCanAssignGovernor(lua_State * L);
    static int32_t lCanAssignGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4300
    // DWARF: static int32 lCanPromoteGovernor(lua_State * L);
    static int32_t lCanPromoteGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4360
    // DWARF: static int32 lCanEarnPromotion(lua_State * L);
    static int32_t lCanEarnPromotion(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a4410
    IPlayerGovernors();
protected:
    // XP2 declaration 0x27a4430
    // DWARF: static int32 lGetGovernorPoints(lua_State * L);
    static int32_t lGetGovernorPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4440
    // DWARF: static int32 lCanAppoint(lua_State * L);
    static int32_t lCanAppoint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4450
    // DWARF: static int32 lCanPromote(lua_State * L);
    static int32_t lCanPromote(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4460
    // DWARF: static int32 lGetGovernorPointsSpent(lua_State * L);
    static int32_t lGetGovernorPointsSpent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4470
    // DWARF: static int32 lGetBaseTurnsUntilEstablished(lua_State * L);
    static int32_t lGetBaseTurnsUntilEstablished(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4480
    // DWARF: static int32 lHasTitleBeenConsidered(lua_State * L);
    static int32_t lHasTitleBeenConsidered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4490
    // DWARF: static int32 lSetTitleConsidered(lua_State * L);
    static int32_t lSetTitleConsidered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a44a0
    // DWARF: static int32 lGetSecretSociety(lua_State * L);
    static int32_t lGetSecretSociety(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a44b0
    // DWARF: static int32 lIsAwareOfSecretSociety(lua_State * L);
    static int32_t lIsAwareOfSecretSociety(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a4b50
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
