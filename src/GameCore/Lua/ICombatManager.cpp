#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/CombatTypes.hpp"
#include "auto/GameCore/Combat/Results.inl"
#include "GameCore/Combat/Results.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/District/InstanceLocation.inl"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "Data/TypedVariantMap.hpp"
#include "auto/GameCore/Unit/CInstance.inl"
#include "GameCore/DomainTypes.hpp"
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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca7a20
int32 ICombatManager::lCanAttackTarget(lua_State * L) {
    bool result;
    int result3;
    int result2;
    int result4;
    int result5;
    int result6;
    auto* unitInstance = GameCore::Lua::Utility::GetUnitInstance(L, 1);
    auto* districtInstance = GameCore::Lua::Utility::GetDistrictInstance(L, 1);
    auto* unitInstance2 = GameCore::Lua::Utility::GetUnitInstance(L, 2);
    auto* districtInstance2 = GameCore::Lua::Utility::GetDistrictInstance(L, 2);
    const auto value = luaL_optinteger(L, 3, -1);
    if (unitInstance) {
        if (unitInstance2) {
            auto& value2 = GameCore::Rules::Combat::Get();
            const auto attackTarget = value2.CanAttackTarget(unitInstance, unitInstance2, static_cast<GameCore::CombatTypes>(value));
            if (districtInstance2) {
                auto& value3 = GameCore::Rules::Combat::Get();
                result = value3.CanAttackTarget(unitInstance, districtInstance2, static_cast<GameCore::CombatTypes>(value)) || attackTarget;
            } else {
                result = attackTarget;
            }
            result2 = result;
        } else {
            if (!districtInstance2) {
                result3 = 0;
            } else {
                auto& value4 = GameCore::Rules::Combat::Get();
                result3 = (!value4.CanAttackTarget(unitInstance, districtInstance2, static_cast<GameCore::CombatTypes>(value)) ? 0 : 1);
            }
            result2 = result3;
        }
        result4 = result2;
    } else {
        result4 = 0;
    }
    if (districtInstance) {
        if (unitInstance2) {
            auto& value5 = GameCore::Rules::Combat::Get();
            result5 = (!value5.CanAttackTarget(districtInstance, unitInstance2, static_cast<GameCore::CombatTypes>(value)) ? result4 : 1);
        } else {
            result5 = result4;
        }
        result6 = result5;
    } else {
        result6 = result4;
    }
    lua_pushboolean(L, result6);
    return 1;
}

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
