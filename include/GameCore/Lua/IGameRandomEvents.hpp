#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameRandomEvents : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents> {
public:
    // XP2 declaration 0x2cbe0c0
    static GameCore::Game::RandomEvents * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cbe0d0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cbe160
    static int32_t lGetCurrentTurnEvent(lua_State * L);
    // XP2 declaration 0x2cbe1a0
    static int32_t lGetEventsForTurn(lua_State * L);
    // XP2 declaration 0x2cbe290
    static int32_t lGetCurrentAffectedCities(lua_State * L);
    // XP2 declaration 0x2cbe3d0
    static int32_t lGetCurrentTurnEventAtPlot(lua_State * L);
    // XP2 declaration 0x2cbe430
    static int32_t lApplyEvent(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9b50
    static const char* GetInstanceName() { return "GameRandomEvents"; }
};

} // namespace GameCore::Lua
