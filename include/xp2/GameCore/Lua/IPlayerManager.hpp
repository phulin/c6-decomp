#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerManager, GameCore::Player::Manager">> {
public:
    // XP2 declaration 0x2cdaaf0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdab60
    // DWARF: static GameCore::Player::Manager * GetInstance(lua_State *, int);
    static GameCore::Player::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cdab70
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cdade0
    // DWARF: static int32 lIsValid(lua_State * L);
    static int32_t lIsValid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdae40
    // DWARF: static int32 lIsValidID(lua_State * L);
    static int32_t lIsValidID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdaea0
    // DWARF: static int32 lIsAlive(lua_State * L);
    static int32_t lIsAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdaf00
    // DWARF: static int32 lWasEverAlive(lua_State * L);
    static int32_t lWasEverAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdaf60
    // DWARF: static int32 lGetPlayer(lua_State * L);
    static int32_t lGetPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdafd0
    // DWARF: static int32 lGetAlive(lua_State * L);
    static int32_t lGetAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb080
    // DWARF: static int32 lGetAliveIDs(lua_State * L);
    static int32_t lGetAliveIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb120
    // DWARF: static int32 lGetWasEverAlive(lua_State * L);
    static int32_t lGetWasEverAlive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb1d0
    // DWARF: static int32 lGetWasEverAliveIDs(lua_State * L);
    static int32_t lGetWasEverAliveIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb270
    // DWARF: static int32 lGetAliveMajors(lua_State * L);
    static int32_t lGetAliveMajors(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb320
    // DWARF: static int32 lGetAliveMajorIDs(lua_State * L);
    static int32_t lGetAliveMajorIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb3c0
    // DWARF: static int32 lGetWasEverAliveMajors(lua_State * L);
    static int32_t lGetWasEverAliveMajors(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb470
    // DWARF: static int32 lGetWasEverAliveMajorIDs(lua_State * L);
    static int32_t lGetWasEverAliveMajorIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb510
    // DWARF: static int32 lGetAliveMinors(lua_State * L);
    static int32_t lGetAliveMinors(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb5c0
    // DWARF: static int32 lGetAliveMinorIDs(lua_State * L);
    static int32_t lGetAliveMinorIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb660
    // DWARF: static int32 lGetAliveBarbarians(lua_State * L);
    static int32_t lGetAliveBarbarians(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb710
    // DWARF: static int32 lGetAliveBarbarianIDs(lua_State * L);
    static int32_t lGetAliveBarbarianIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb7b0
    // DWARF: static int32 lSetLocalObserverTo(lua_State * L);
    static int32_t lSetLocalObserverTo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb7e0
    // DWARF: static int32 lSetLocalPlayerAndObserver(lua_State * L);
    static int32_t lSetLocalPlayerAndObserver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb830
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb8f0
    // DWARF: static int32 lGetDefaultProperty(lua_State * L);
    static int32_t lGetDefaultProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdb990
    // DWARF: static int32 lSetProperty(lua_State * L);
    static int32_t lSetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdba90
    // DWARF: static int32 lSetDefaultProperty(lua_State * L);
    static int32_t lSetDefaultProperty(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdbae0
    IPlayerManager();
protected:
    // XP2 declaration 0x2cdbb40
    // DWARF: static int32 lGetWasEverAliveCount(lua_State * L);
    static int32_t lGetWasEverAliveCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbb50
    // DWARF: static int32 lGetAliveMajorsCount(lua_State * L);
    static int32_t lGetAliveMajorsCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbb60
    // DWARF: static int32 lGetWasEverAliveMajorsCount(lua_State * L);
    static int32_t lGetWasEverAliveMajorsCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbb70
    // DWARF: static int32 lGetAliveMinorsCount(lua_State * L);
    static int32_t lGetAliveMinorsCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbb80
    // DWARF: static int32 lGetAliveBarbariansCount(lua_State * L);
    static int32_t lGetAliveBarbariansCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdbc90
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
