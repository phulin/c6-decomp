#include "GameCore/Lua/IGameConfiguration.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "lua_State.hpp"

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

} // namespace GameCore::Lua
