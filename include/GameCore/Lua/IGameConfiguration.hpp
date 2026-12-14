#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameConfiguration : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance> {
public:
    // XP2 declaration 0x2cb7530
    static GameCore::Configuration::Game::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cb7540
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb7610
    static int32_t lGetValue(lua_State * L);
    // XP2 declaration 0x2cb76b0
    static int32_t lGetStartTurn(lua_State * L);
    // XP2 declaration 0x2cb76e0
    static int32_t lGetStartYear(lua_State * L);
    // XP2 declaration 0x2cb7710
    static int32_t lGetMaxTurns(lua_State * L);
    // XP2 declaration 0x2cb7740
    static int32_t lGetTurnTimerType(lua_State * L);
    // XP2 declaration 0x2cb7770
    static int32_t lGetGameSpeedType(lua_State * L);
    // XP2 declaration 0x2cb77a0
    static int32_t lGetStartEra(lua_State * L);
    // XP2 declaration 0x2cb77d0
    static int32_t lIsAnyMultiplayer(lua_State * L);
    // XP2 declaration 0x2cb7800
    static int32_t lIsNetworkMultiplayer(lua_State * L);
    // XP2 declaration 0x2cb7830
    static int32_t lIsHotseat(lua_State * L);
    // XP2 declaration 0x2cb7860
    static int32_t lIsLAN(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce96e0
    static const char* GetInstanceName() { return "GameConfiguration"; }
};

} // namespace GameCore::Lua
