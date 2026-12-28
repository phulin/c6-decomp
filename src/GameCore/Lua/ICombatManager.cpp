#include "GameCore/Lua/ICombatManager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/ICombatManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca6500
void ICombatManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSimulateAttackInto, "SimulateAttackInto");
    RegisterMethod(L, lSimulatePriorityAttackInto, "SimulatePriorityAttackInto");
    RegisterMethod(L, lSimulateAttackVersus, "SimulateAttackVersus");
    RegisterMethod(L, lGenerateCombatResults, "GenerateCombatResults");
    RegisterMethod(L, lGetBestDefender, "GetBestDefender");
    RegisterMethod(L, lGetBestInterceptor, "GetBestInterceptor");
    RegisterMethod(L, lIsAttackChangeWarState, "IsAttackChangeWarState");
    RegisterMethod(L, lCanAttackTarget, "CanAttackTarget");
}

// Linux XP2 RVA 0x2ce9850
const char * ICombatManager::GetInstanceName() { return "CombatManager"; }

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca65c0
int32 ICombatManager::lSimulateAttackInto(lua_State * L) {
    return SimulateAttackInto_Internal(L, 1, 2, 3, false);
}

// Linux XP2 RVA 0x2ca65e0
int32 ICombatManager::lSimulatePriorityAttackInto(lua_State * L) {
    return SimulateAttackInto_Internal(L, 1, 2, 3, true);
}

} // namespace GameCore::Lua
