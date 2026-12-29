#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_ICombatManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"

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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca6ae0
int32 ICombatManager::lGenerateCombatResults(lua_State * L) {
    GameCore::Combat::Results results;
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 3, 0, nullptr)) results.SetLocation(plotCoord);
    auto* unitInstance = GameCore::Lua::Utility::GetUnitInstance(L, 1);
    if (unitInstance) {
        auto& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(unitInstance->GetOwner());
        auto* unitInstance2 = GameCore::Lua::Utility::GetUnitInstance(L, 2);
        if (unitInstance2) {
            if (playerVisibility.IsVisible(unitInstance2)) {
                results.SetType(GameCore::Combat::Manager::GetCombatType(unitInstance, unitInstance2));
                results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(0), unitInstance);
                results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(1), unitInstance2);
                if (!plotCoord.IsValid()) results.SetLocation(unitInstance2->GetLocation());
                if (GameCore::Combat::Manager::GenerateCombatResults(&results, true, false)) {
                    Data::TypedVariantMap typedVariantMap;
                    results.Write(typedVariantMap);
                    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
                    scriptSystem->PushDataVariantMap(L, typedVariantMap, false);
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        auto* districtInstance = GameCore::Lua::Utility::GetDistrictInstance(L, 2);
        if (districtInstance && playerVisibility.IsVisible(districtInstance->GetLocation())) {
            results.SetType(GameCore::Combat::Manager::GetCombatType(unitInstance, districtInstance));
            results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(0), unitInstance);
            results.SetDistrict(static_cast<GameCore::Combat::CombatMemberTypes>(1), districtInstance);
            if (!plotCoord.IsValid()) results.SetLocation(districtInstance->GetLocation());
            if (GameCore::Combat::Manager::GenerateCombatResults(&results, true, false)) {
                Data::TypedVariantMap typedVariantMap2;
                results.Write(typedVariantMap2);
                auto* scriptSystem2 = GameCore::Context::Globals::GetScriptSystem();
                scriptSystem2->PushDataVariantMap(L, typedVariantMap2, false);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    auto* districtInstance2 = GameCore::Lua::Utility::GetDistrictInstance(L, 1);
    if (districtInstance2) {
        auto& playerVisibility2 = GameCore::Context::Globals::GetPlayerVisibility(districtInstance2->GetOwner());
        auto* unitInstance3 = GameCore::Lua::Utility::GetUnitInstance(L, 2);
        if (unitInstance3 && playerVisibility2.IsVisible(unitInstance3)) {
            results.SetType(GameCore::Combat::Manager::GetCombatType(districtInstance2, unitInstance3));
            results.SetDistrict(static_cast<GameCore::Combat::CombatMemberTypes>(0), districtInstance2);
            results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(1), unitInstance3);
            if (!plotCoord.IsValid()) results.SetLocation(unitInstance3->GetLocation());
            if (GameCore::Combat::Manager::GenerateCombatResults(&results, true, false)) {
                Data::TypedVariantMap typedVariantMap3;
                results.Write(typedVariantMap3);
                auto* scriptSystem3 = GameCore::Context::Globals::GetScriptSystem();
                scriptSystem3->PushDataVariantMap(L, typedVariantMap3, false);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca6600
int32 ICombatManager::lSimulateAttackVersus(lua_State * L) {
    int result;
    int result2;
    int result3;
    int result4;
    int result5;
    int result6;
    int result7;
    int result8;
    GameCore::Combat::Results results;
    auto* unitInstance = GameCore::Lua::Utility::GetUnitInstance(L, 1);
    if (unitInstance) {
        GameCore::PlotCoord plotCoord;
        results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(0), unitInstance);
        auto* unitInstance2 = GameCore::Lua::Utility::GetUnitInstance(L, 2);
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        if (unitInstance2) {
            if (unitInstance2->GetOwner() != unitInstance->GetOwner()) {
                auto& location = unitInstance2->GetLocation();
                if (location.IsValid()) {
                    auto* defensibleDistrict = GameCore::Combat::Manager::GetDefensibleDistrict(location);
                    if (defensibleDistrict) {
                        if (defensibleDistrict->IsPillaged()) {
                            const auto combatType = GameCore::Combat::Manager::GetCombatType(unitInstance, unitInstance2);
                            auto& value = GameCore::Rules::Combat::Get();
                            const auto attackTarget = value.CanAttackTarget(unitInstance, unitInstance2, static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType))));
                            if (attackTarget) {
                                results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(1), unitInstance2);
                                results.SetLocation(location);
                                results.SetType(static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType))));
                            }
                            result = (attackTarget ? 1 : 0);
                        } else {
                            const auto combatType2 = GameCore::Combat::Manager::GetCombatType(unitInstance, defensibleDistrict);
                            auto& value2 = GameCore::Rules::Combat::Get();
                            const auto attackTarget2 = value2.CanAttackTarget(unitInstance, defensibleDistrict, static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType2))));
                            if (attackTarget2) {
                                results.SetLocation(location);
                                results.SetDistrict(static_cast<GameCore::Combat::CombatMemberTypes>(1), defensibleDistrict);
                                results.SetType(static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType2))));
                            }
                            result = (attackTarget2 ? 1 : 0);
                        }
                        result2 = result;
                    } else {
                        const auto combatType3 = GameCore::Combat::Manager::GetCombatType(unitInstance, unitInstance2);
                        auto& value3 = GameCore::Rules::Combat::Get();
                        const auto attackTarget3 = value3.CanAttackTarget(unitInstance, unitInstance2, static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType3))));
                        if (attackTarget3) {
                            results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(1), unitInstance2);
                            results.SetLocation(location);
                            results.SetType(static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType3))));
                        }
                        result2 = (attackTarget3 ? 1 : 0);
                    }
                    result3 = result2;
                } else {
                    result3 = 0;
                }
                result4 = result3;
            } else {
                result4 = 0;
            }
            if (unitInstance->GetDomain() == static_cast<GameCore::DomainTypes>(1)) {
                const auto owner = unitInstance->GetOwner();
                GameCore::PlotCoord plotCoord2;
                auto* bestInterceptor = GameCore::Combat::Manager::GetBestInterceptor(plotCoord2, unitInstance2, static_cast<GameCore::PlayerTypes>(-1), owner, unitInstance, 64);
                if (bestInterceptor) results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(2), bestInterceptor);
                auto* bestAntiAir = GameCore::Combat::Manager::GetBestAntiAir(plotCoord2, unitInstance2, static_cast<GameCore::PlayerTypes>(-1), unitInstance->GetOwner(), unitInstance, 64);
                if (bestAntiAir) results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(3), bestAntiAir);
            }
            if (result4 == 0) {
                auto* districtInstance = GameCore::Lua::Utility::GetDistrictInstance(L, 2);
                if (districtInstance) {
                    if (districtInstance->GetOwner() != unitInstance->GetOwner()) {
                        const auto defensible = districtInstance->IsDefensible();
                        if (defensible) {
                            const auto combatType4 = GameCore::Combat::Manager::GetCombatType(unitInstance, districtInstance);
                            results.SetLocation(districtInstance->GetLocation());
                            results.SetDistrict(static_cast<GameCore::Combat::CombatMemberTypes>(1), districtInstance);
                            results.SetType(static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType4))));
                        }
                        result5 = (defensible ? 1 : 0);
                    } else {
                        result5 = 0;
                    }
                    result6 = result5;
                } else {
                    result6 = 0;
                }
                if (unitInstance->GetDomain() == static_cast<GameCore::DomainTypes>(1)) {
                    const auto owner2 = unitInstance->GetOwner();
                    GameCore::PlotCoord plotCoord3;
                    auto* bestInterceptor2 = GameCore::Combat::Manager::GetBestInterceptor(plotCoord3, nullptr, static_cast<GameCore::PlayerTypes>(-1), owner2, unitInstance, 64);
                    if (bestInterceptor2) results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(2), bestInterceptor2);
                    auto* bestAntiAir2 = GameCore::Combat::Manager::GetBestAntiAir(plotCoord3, nullptr, static_cast<GameCore::PlayerTypes>(-1), unitInstance->GetOwner(), unitInstance, 64);
                    if (bestAntiAir2) results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(3), bestAntiAir2);
                }
                if (result6 != 0 && GameCore::Combat::Manager::GenerateCombatResults(&results, true, false)) {
                    Data::TypedVariantMap typedVariantMap;
                    results.Write(typedVariantMap);
                    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
                    scriptSystem->PushDataVariantMap(L, typedVariantMap, false);
                    return 1;
                }
                return 0;
            }
            if (GameCore::Combat::Manager::GenerateCombatResults(&results, true, false)) {
                Data::TypedVariantMap typedVariantMap2;
                results.Write(typedVariantMap2);
                auto* scriptSystem2 = GameCore::Context::Globals::GetScriptSystem();
                scriptSystem2->PushDataVariantMap(L, typedVariantMap2, false);
                return 1;
            }
            return 0;
        }
        auto* districtInstance2 = GameCore::Lua::Utility::GetDistrictInstance(L, 2);
        if (districtInstance2) {
            if (districtInstance2->GetOwner() != unitInstance->GetOwner()) {
                const auto defensible2 = districtInstance2->IsDefensible();
                if (defensible2) {
                    const auto combatType5 = GameCore::Combat::Manager::GetCombatType(unitInstance, districtInstance2);
                    results.SetLocation(districtInstance2->GetLocation());
                    results.SetDistrict(static_cast<GameCore::Combat::CombatMemberTypes>(1), districtInstance2);
                    results.SetType(static_cast<GameCore::CombatTypes>((numberOrHash != -1 ? numberOrHash : static_cast<int>(combatType5))));
                }
                result7 = (defensible2 ? 1 : 0);
            } else {
                result7 = 0;
            }
            result8 = result7;
        } else {
            result8 = 0;
        }
        if (unitInstance->GetDomain() == static_cast<GameCore::DomainTypes>(1)) {
            const auto owner3 = unitInstance->GetOwner();
            GameCore::PlotCoord plotCoord4;
            auto* bestInterceptor3 = GameCore::Combat::Manager::GetBestInterceptor(plotCoord4, nullptr, static_cast<GameCore::PlayerTypes>(-1), owner3, unitInstance, 64);
            if (bestInterceptor3) results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(2), bestInterceptor3);
            auto* bestAntiAir3 = GameCore::Combat::Manager::GetBestAntiAir(plotCoord4, nullptr, static_cast<GameCore::PlayerTypes>(-1), unitInstance->GetOwner(), unitInstance, 64);
            if (bestAntiAir3) results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(3), bestAntiAir3);
        }
        if (result8 != 0 && GameCore::Combat::Manager::GenerateCombatResults(&results, true, false)) {
            Data::TypedVariantMap typedVariantMap3;
            results.Write(typedVariantMap3);
            auto* scriptSystem3 = GameCore::Context::Globals::GetScriptSystem();
            scriptSystem3->PushDataVariantMap(L, typedVariantMap3, false);
            return 1;
        }
        return 0;
    }
    auto* districtInstance3 = GameCore::Lua::Utility::GetDistrictInstance(L, 1);
    if (districtInstance3) {
        results.SetDistrict(static_cast<GameCore::Combat::CombatMemberTypes>(0), districtInstance3);
        GameCore::PlotCoord plotCoord5;
        auto* unitInstance3 = GameCore::Lua::Utility::GetUnitInstance(L, 2);
        if (unitInstance3 && unitInstance3->GetOwner() != districtInstance3->GetOwner()) {
            results.SetLocation(unitInstance3->GetLocation());
            results.SetUnit(static_cast<GameCore::Combat::CombatMemberTypes>(1), unitInstance3);
            results.SetType(static_cast<GameCore::CombatTypes>(784649805));
            if (GameCore::Combat::Manager::GenerateCombatResults(&results, true, false)) {
                Data::TypedVariantMap typedVariantMap4;
                results.Write(typedVariantMap4);
                auto* scriptSystem4 = GameCore::Context::Globals::GetScriptSystem();
                scriptSystem4->PushDataVariantMap(L, typedVariantMap4, false);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
namespace GameCore::Lua {

int32 ICombatManager::lGetBestDefender(lua_State* L) {
    auto* unit = Utility::GetUnitInstance(L, 1);
    auto* city = Utility::GetCityInstance(L, 1);
    auto* district = city ? &city->GetDistrict() : Utility::GetDistrictInstance(L, 1);
    Unit::Instance* defender = nullptr;
    PlotCoord loc;
    if (unit && Utility::GetPlotLocation(L, &loc, 2, 0, nullptr))
        defender = Combat::Manager::GetBestDefender(loc, PlayerTypes::NO_PLAYER, unit->GetOwner(), unit, 8);
    if (district && Utility::GetPlotLocation(L, &loc, 2, 0, nullptr))
        defender = Combat::Manager::GetBestDefender(loc, PlayerTypes::NO_PLAYER, district, 8);
    if (!defender) return 0;
    lua_pushinteger(L, static_cast<int>(defender->GetOwner()));
    lua_pushinteger(L, defender->GetID());
    return 2;
}

} // namespace GameCore::Lua
#endif
