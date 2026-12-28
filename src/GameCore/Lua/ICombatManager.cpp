#include "GameCore/Unit/IInstance.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Unit/IInstanceID.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Combat/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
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

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca6f30
int32 ICombatManager::lGetBestInterceptor(lua_State * L) {
    auto* unitInstance = GameCore::Lua::Utility::GetUnitInstance(L, 1);
    if (unitInstance) {
        const auto owner = unitInstance->GetOwner();
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            auto* bestInterceptor = GameCore::Combat::Manager::GetBestInterceptor(plotCoord, nullptr, static_cast<GameCore::PlayerTypes>(-1), owner, unitInstance, 0);
            if (bestInterceptor) {
                lua_pushinteger(L, static_cast<int>(bestInterceptor->GetOwner()));
                lua_pushinteger(L, bestInterceptor->GetID());
                return 2;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
