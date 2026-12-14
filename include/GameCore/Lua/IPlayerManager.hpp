#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager> {
public:
    // XP2 declaration 0x2cdaaf0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdab60
    static GameCore::Player::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cdab70
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cdade0
    static int32_t lIsValid(lua_State * L);
    // XP2 declaration 0x2cdae40
    static int32_t lIsValidID(lua_State * L);
    // XP2 declaration 0x2cdaea0
    static int32_t lIsAlive(lua_State * L);
    // XP2 declaration 0x2cdaf00
    static int32_t lWasEverAlive(lua_State * L);
    // XP2 declaration 0x2cdaf60
    static int32_t lGetPlayer(lua_State * L);
    // XP2 declaration 0x2cdafd0
    static int32_t lGetAlive(lua_State * L);
    // XP2 declaration 0x2cdb080
    static int32_t lGetAliveIDs(lua_State * L);
    // XP2 declaration 0x2cdb120
    static int32_t lGetWasEverAlive(lua_State * L);
    // XP2 declaration 0x2cdb1d0
    static int32_t lGetWasEverAliveIDs(lua_State * L);
    // XP2 declaration 0x2cdb270
    static int32_t lGetAliveMajors(lua_State * L);
    // XP2 declaration 0x2cdb320
    static int32_t lGetAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x2cdb3c0
    static int32_t lGetWasEverAliveMajors(lua_State * L);
    // XP2 declaration 0x2cdb470
    static int32_t lGetWasEverAliveMajorIDs(lua_State * L);
    // XP2 declaration 0x2cdb510
    static int32_t lGetAliveMinors(lua_State * L);
    // XP2 declaration 0x2cdb5c0
    static int32_t lGetAliveMinorIDs(lua_State * L);
    // XP2 declaration 0x2cdb660
    static int32_t lGetAliveBarbarians(lua_State * L);
    // XP2 declaration 0x2cdb710
    static int32_t lGetAliveBarbarianIDs(lua_State * L);
    // XP2 declaration 0x2cdb7b0
    static int32_t lSetLocalObserverTo(lua_State * L);
    // XP2 declaration 0x2cdb7e0
    static int32_t lSetLocalPlayerAndObserver(lua_State * L);
    // XP2 declaration 0x2cdb830
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x2cdb8f0
    static int32_t lGetDefaultProperty(lua_State * L);
    // XP2 declaration 0x2cdb990
    static int32_t lSetProperty(lua_State * L);
    // XP2 declaration 0x2cdba90
    static int32_t lSetDefaultProperty(lua_State * L);
public:
    // XP2 declaration 0x2cdbae0
    IPlayerManager();
protected:
    // XP2 declaration 0x2cdbb40
    static int32_t lGetWasEverAliveCount(lua_State * L);
    // XP2 declaration 0x2cdbb50
    static int32_t lGetAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x2cdbb60
    static int32_t lGetWasEverAliveMajorsCount(lua_State * L);
    // XP2 declaration 0x2cdbb70
    static int32_t lGetAliveMinorsCount(lua_State * L);
    // XP2 declaration 0x2cdbb80
    static int32_t lGetAliveBarbariansCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2cdbc90
    static const char* GetInstanceName() { return "PlayerManager"; }
};

} // namespace GameCore::Lua
