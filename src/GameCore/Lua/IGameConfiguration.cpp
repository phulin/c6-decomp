#include "GameCore/Lua/IGameConfiguration.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb7530
GameCore::Configuration::Game::Instance* IGameConfiguration::GetInstance(lua_State* L, int) {
    return &ScriptMapBindings::Get(L).map.world.game.config;
}

// Linux XP2 RVA 0x2cb7540
void IGameConfiguration::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetValue, "GetValue");
    RegisterMethod(L, lGetStartTurn, "GetStartTurn");
    RegisterMethod(L, lGetStartYear, "GetStartYear");
    RegisterMethod(L, lGetMaxTurns, "GetMaxTurns");
    RegisterMethod(L, lGetTurnTimerType, "GetTurnTimerType");
    RegisterMethod(L, lGetGameSpeedType, "GetGameSpeedType");
    RegisterMethod(L, lGetStartEra, "GetStartEra");
    RegisterMethod(L, lIsAnyMultiplayer, "IsAnyMultiplayer");
    RegisterMethod(L, lIsNetworkMultiplayer, "IsNetworkMultiplayer");
}

// Linux XP2 RVA 0x2cb7610
int32_t IGameConfiguration::lGetValue(lua_State* L) {
    if (!lua_isstring(L, 1)) return 0;
    const auto* values = GetInstance(L, 1)->GameVariants();
    return values ? Utility::GetProperty(L, 1, *values) : 0;
}

// Linux XP2 RVA 0x2cb76b0
int32_t IGameConfiguration::lGetStartTurn(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetStartTurn()));
    return 1;
}

// Linux XP2 RVA 0x2cb76e0
int32_t IGameConfiguration::lGetStartYear(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetStartYear()));
    return 1;
}

// Linux XP2 RVA 0x2cb7710
int32_t IGameConfiguration::lGetMaxTurns(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetMaxTurns()));
    return 1;
}

// Linux XP2 RVA 0x2cb7740
int32_t IGameConfiguration::lGetTurnTimerType(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetTurnTimerType()));
    return 1;
}

// Linux XP2 RVA 0x2cb7770
int32_t IGameConfiguration::lGetGameSpeedType(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetGameSpeedType()));
    return 1;
}

// Linux XP2 RVA 0x2cb77a0
int32_t IGameConfiguration::lGetStartEra(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1)->GetStartEra()));
    return 1;
}

// Linux XP2 RVA 0x2cb77d0
int32_t IGameConfiguration::lIsAnyMultiplayer(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->IsAnyMultiplayer());
    return 1;
}

// Linux XP2 RVA 0x2cb7800
int32_t IGameConfiguration::lIsNetworkMultiplayer(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->IsNetworkMultiplayer());
    return 1;
}

// Linux XP2 RVA 0x2cb7830
int32_t IGameConfiguration::lIsHotseat(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->IsHotseat());
    return 1;
}

// Linux XP2 RVA 0x2cb7860
int32_t IGameConfiguration::lIsLAN(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->IsLAN());
    return 1;
}

// Linux XP2 RVA 0x2ce96e0
const char* IGameConfiguration::GetInstanceName() { return "GameConfiguration"; }

} // namespace GameCore::Lua
