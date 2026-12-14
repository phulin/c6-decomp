#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager">> {
public:
    // XP2 declaration 0x27a5940
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a59b0
    // DWARF: static GameCore::Cache::Player::Manager * GetInstance(lua_State *, int);
    static GameCore::Cache::Player::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x27a59c0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27a5ba0
    // DWARF: static int32 lGetAlive(lua_State * L);
    static int32_t lGetAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5c50
    // DWARF: static int32 lGetAliveIDs(lua_State * L);
    static int32_t lGetAliveIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5cf0
    // DWARF: static int32 lGetWasEverAlive(lua_State * L);
    static int32_t lGetWasEverAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5da0
    // DWARF: static int32 lGetWasEverAliveIDs(lua_State * L);
    static int32_t lGetWasEverAliveIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5e40
    // DWARF: static int32 lGetAliveMajors(lua_State * L);
    static int32_t lGetAliveMajors(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5ef0
    // DWARF: static int32 lGetAliveMajorIDs(lua_State * L);
    static int32_t lGetAliveMajorIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a5f90
    // DWARF: static int32 lGetWasEverAliveMajors(lua_State * L);
    static int32_t lGetWasEverAliveMajors(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6040
    // DWARF: static int32 lGetWasEverAliveMajorIDs(lua_State * L);
    static int32_t lGetWasEverAliveMajorIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a60e0
    // DWARF: static int32 lGetAliveMinors(lua_State * L);
    static int32_t lGetAliveMinors(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6190
    // DWARF: static int32 lGetAliveMinorIDs(lua_State * L);
    static int32_t lGetAliveMinorIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6230
    // DWARF: static int32 lGetAliveBarbarians(lua_State * L);
    static int32_t lGetAliveBarbarians(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a62e0
    // DWARF: static int32 lGetAliveBarbarianIDs(lua_State * L);
    static int32_t lGetAliveBarbarianIDs(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a6380
    IPlayerManager();
protected:
    // XP2 declaration 0x27a63e0
    // DWARF: static int32 lGetWasEverAliveCount(lua_State * L);
    static int32_t lGetWasEverAliveCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a63f0
    // DWARF: static int32 lGetAliveMajorsCount(lua_State * L);
    static int32_t lGetAliveMajorsCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6400
    // DWARF: static int32 lGetWasEverAliveMajorsCount(lua_State * L);
    static int32_t lGetWasEverAliveMajorsCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6410
    // DWARF: static int32 lGetAliveMinorsCount(lua_State * L);
    static int32_t lGetAliveMinorsCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6420
    // DWARF: static int32 lGetAliveBarbariansCount(lua_State * L);
    static int32_t lGetAliveBarbariansCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6430
    // DWARF: static int32 lIsAlive(lua_State * L);
    static int32_t lIsAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6440
    // DWARF: static int32 lIsValid(lua_State * L);
    static int32_t lIsValid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6450
    // DWARF: static int32 lIsMajor(lua_State * L);
    static int32_t lIsMajor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6460
    // DWARF: static int32 lIsBarbarian(lua_State * L);
    static int32_t lIsBarbarian(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a66b0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
