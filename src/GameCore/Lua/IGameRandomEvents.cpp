#include "GameCore/Lua/IGameRandomEvents.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"
#include "au/GameCore/Lua/IGameRandomEvents.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9b50
const char * IGameRandomEvents::GetInstanceName() { return "GameRandomEvents"; }

// Linux XP2 RVA 0x2cbe0d0
void IGameRandomEvents::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetCurrentTurnEvent, "GetCurrentTurnEvent");
    RegisterMethod(L, lGetEventsForTurn, "GetEventsForTurn");
    RegisterMethod(L, lGetCurrentAffectedCities, "GetCurrentAffectedCities");
    RegisterMethod(L, lGetCurrentTurnEventAtPlot, "GetCurrentTurnEventAtPlot");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        RegisterMethod(L, lApplyEvent, "ApplyEvent");
    }
}

} // namespace GameCore::Lua
