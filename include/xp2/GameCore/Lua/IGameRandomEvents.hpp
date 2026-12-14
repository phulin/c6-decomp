#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameRandomEvents : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents">> {
public:
    // XP2 declaration 0x2cbe0c0
    // DWARF: static GameCore::Game::RandomEvents * GetInstance(lua_State *, int);
    static GameCore::Game::RandomEvents * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cbe0d0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cbe160
    // DWARF: static int32 lGetCurrentTurnEvent(lua_State * L);
    static int32_t lGetCurrentTurnEvent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbe1a0
    // DWARF: static int32 lGetEventsForTurn(lua_State * L);
    static int32_t lGetEventsForTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbe290
    // DWARF: static int32 lGetCurrentAffectedCities(lua_State * L);
    static int32_t lGetCurrentAffectedCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbe3d0
    // DWARF: static int32 lGetCurrentTurnEventAtPlot(lua_State * L);
    static int32_t lGetCurrentTurnEventAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbe430
    // DWARF: static int32 lApplyEvent(lua_State * L);
    static int32_t lApplyEvent(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9b50
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
