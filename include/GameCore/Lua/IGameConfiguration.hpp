#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameConfiguration : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance> {
public:
    static GameCore::Configuration::Game::Instance * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lGetValue(lua_State * L);
    static int32_t lGetStartTurn(lua_State * L);
    static int32_t lGetStartYear(lua_State * L);
    static int32_t lGetMaxTurns(lua_State * L);
    static int32_t lGetTurnTimerType(lua_State * L);
    static int32_t lGetGameSpeedType(lua_State * L);
    static int32_t lGetStartEra(lua_State * L);
    static int32_t lIsAnyMultiplayer(lua_State * L);
    static int32_t lIsNetworkMultiplayer(lua_State * L);
    static int32_t lIsHotseat(lua_State * L);
    static int32_t lIsLAN(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce96e0
    static const char* GetInstanceName() { return "GameConfiguration"; }
};

} // namespace GameCore::Lua
