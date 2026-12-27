#pragma once

#include "Libraries.hpp"

namespace GameCore::Configuration::Game { class Instance; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IGameConfiguration : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance> {
public:
    // XP2 declaration 0x2ce96e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cb7530
    static GameCore::Configuration::Game::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cb7540
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb7610
    static int32 lGetValue(lua_State * L);
    // XP2 declaration 0x2cb76b0
    static int32 lGetStartTurn(lua_State * L);
    // XP2 declaration 0x2cb76e0
    static int32 lGetStartYear(lua_State * L);
    // XP2 declaration 0x2cb7710
    static int32 lGetMaxTurns(lua_State * L);
    // XP2 declaration 0x2cb7740
    static int32 lGetTurnTimerType(lua_State * L);
    // XP2 declaration 0x2cb7770
    static int32 lGetGameSpeedType(lua_State * L);
    // XP2 declaration 0x2cb77a0
    static int32 lGetStartEra(lua_State * L);
    // XP2 declaration 0x2cb77d0
    static int32 lIsAnyMultiplayer(lua_State * L);
    // XP2 declaration 0x2cb7800
    static int32 lIsNetworkMultiplayer(lua_State * L);
    // XP2 declaration 0x2cb7830
    static int32 lIsHotseat(lua_State * L);
    // XP2 declaration 0x2cb7860
    static int32 lIsLAN(lua_State * L);
};

} // namespace GameCore::Lua
