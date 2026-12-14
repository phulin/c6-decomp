#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameConfiguration : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance">> {
public:
    // XP2 declaration 0x2cb7530
    // DWARF: static GameCore::Configuration::Game::Instance * GetInstance(lua_State *, int);
    static GameCore::Configuration::Game::Instance * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cb7540
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb7610
    // DWARF: static int32 lGetValue(lua_State * L);
    static int32_t lGetValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb76b0
    // DWARF: static int32 lGetStartTurn(lua_State * L);
    static int32_t lGetStartTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb76e0
    // DWARF: static int32 lGetStartYear(lua_State * L);
    static int32_t lGetStartYear(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7710
    // DWARF: static int32 lGetMaxTurns(lua_State * L);
    static int32_t lGetMaxTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7740
    // DWARF: static int32 lGetTurnTimerType(lua_State * L);
    static int32_t lGetTurnTimerType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7770
    // DWARF: static int32 lGetGameSpeedType(lua_State * L);
    static int32_t lGetGameSpeedType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb77a0
    // DWARF: static int32 lGetStartEra(lua_State * L);
    static int32_t lGetStartEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb77d0
    // DWARF: static int32 lIsAnyMultiplayer(lua_State * L);
    static int32_t lIsAnyMultiplayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7800
    // DWARF: static int32 lIsNetworkMultiplayer(lua_State * L);
    static int32_t lIsNetworkMultiplayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7830
    // DWARF: static int32 lIsHotseat(lua_State * L);
    static int32_t lIsHotseat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7860
    // DWARF: static int32 lIsLAN(lua_State * L);
    static int32_t lIsLAN(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce96e0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
