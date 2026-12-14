#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Lua {

class IPlayerManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager> {
public:
    static void Register(lua_State * L);
    static Simulation::Initialization::Initializer* GetInstance(lua_State *, int);
    virtual void RegisterMembers(lua_State * L);
protected:
    static int32_t lIsValid(lua_State * L);
    static int32_t lIsValidID(lua_State * L);
    static int32_t lIsAlive(lua_State * L);
    static int32_t lWasEverAlive(lua_State * L);
    static int32_t lGetPlayer(lua_State * L);
    static int32_t lGetAlive(lua_State * L);
    static int32_t lGetAliveIDs(lua_State * L);
    static int32_t lGetWasEverAlive(lua_State * L);
    static int32_t lGetWasEverAliveIDs(lua_State * L);
    static int32_t lGetAliveMajors(lua_State * L);
    static int32_t lGetAliveMajorIDs(lua_State * L);
    static int32_t lGetWasEverAliveMajors(lua_State * L);
    static int32_t lGetWasEverAliveMajorIDs(lua_State * L);
    static int32_t lGetAliveMinors(lua_State * L);
    static int32_t lGetAliveMinorIDs(lua_State * L);
    static int32_t lGetAliveBarbarians(lua_State * L);
    static int32_t lGetAliveBarbarianIDs(lua_State * L);
    // XP2 declaration 0x2cdb7b0
    static int32_t lSetLocalObserverTo(lua_State * L);
    // XP2 declaration 0x2cdb7e0
    static int32_t lSetLocalPlayerAndObserver(lua_State * L);
    static int32_t lGetProperty(lua_State * L);
    static int32_t lGetDefaultProperty(lua_State * L);
    static int32_t lSetProperty(lua_State * L);
    static int32_t lSetDefaultProperty(lua_State * L);
public:
    IPlayerManager();
protected:
    static int32_t lGetWasEverAliveCount(lua_State * L);
    static int32_t lGetAliveMajorsCount(lua_State * L);
    static int32_t lGetWasEverAliveMajorsCount(lua_State * L);
    static int32_t lGetAliveMinorsCount(lua_State * L);
    static int32_t lGetAliveBarbariansCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2cdbc90
    static const char* GetInstanceName() { return "PlayerManager"; }
};

} // namespace GameCore::Lua
