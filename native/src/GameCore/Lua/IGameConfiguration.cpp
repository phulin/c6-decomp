#include "GameCore/Lua/IGameConfiguration.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb7540
void IGameConfiguration::RegisterMembers(lua_State * L) {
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

// Linux XP2 RVA 0x2ce96e0
const char * IGameConfiguration::GetInstanceName() { return "GameConfiguration"; }

// Linux XP2 RVA 0x2cb7740
int32 IGameConfiguration::lGetTurnTimerType(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(Context::Globals::GetContext()->GetConfiguration().GetTurnTimerType()));
    return 1;
}

// Linux XP2 RVA 0x2cb77d0
int32 IGameConfiguration::lIsAnyMultiplayer(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsAnyMultiplayer());
    return 1;
}

// Linux XP2 RVA 0x2cb7800
int32 IGameConfiguration::lIsNetworkMultiplayer(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsNetworkMultiplayer());
    return 1;
}

// Linux XP2 RVA 0x2cb7830
int32 IGameConfiguration::lIsHotseat(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsHotseat());
    return 1;
}

// Linux XP2 RVA 0x2cb7860
int32 IGameConfiguration::lIsLAN(lua_State* L) {
    lua_pushboolean(L, Context::Globals::GetContext()->GetConfiguration().IsLAN());
    return 1;
}

} // namespace GameCore::Lua
