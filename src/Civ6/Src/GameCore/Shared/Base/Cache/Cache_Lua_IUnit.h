#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnit : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance> {
public:
    // XP2 declaration 0x27acd90
    static void Register(lua_State * L);
    // XP2 declaration 0x27ace10
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27ace00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x276ff50
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27ade40
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x27ade50
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x27ada00
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x27ada40
    static int32 lGetPlotId(lua_State * L);
    // XP2 declaration 0x27adaa0
    static int32 lGetArchaeology(lua_State * L);
    // XP2 declaration 0x27adad0
    static int32 lGetExperience(lua_State * L);
    // XP2 declaration 0x27adb00
    static int32 lGetAbility(lua_State * L);
    // XP2 declaration 0x27adb30
    static int32 lGetGreatPerson(lua_State * L);
    // XP2 declaration 0x27adb60
    static int32 lGetTrade(lua_State * L);
    // XP2 declaration 0x27ade60
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x27ade70
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x27adb90
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x27ade80
    static int32 lGetUnitType(lua_State * L);
    // XP2 declaration 0x27adbd0
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x27ade90
    static int32 lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x27adea0
    static int32 lIsAutomated(lua_State * L);
    // XP2 declaration 0x27adeb0
    static int32 lIsDelayedDeath(lua_State * L);
    // XP2 declaration 0x27adec0
    static int32 lIsDead(lua_State * L);
    // XP2 declaration 0x27aded0
    static int32 lIsReadyToAutomate(lua_State * L);
    // XP2 declaration 0x27adee0
    static int32 lIsReadyToSelect(lua_State * L);
    // XP2 declaration 0x27adef0
    static int32 lIsReadyToMove(lua_State * L);
    // XP2 declaration 0x27adf00
    static int32 lIsCannotAttack(lua_State * L);
    // XP2 declaration 0x27adf10
    static int32 lIsEmbarked(lua_State * L);
    // XP2 declaration 0x27adf20
    static int32 lIsHuman(lua_State * L);
    // XP2 declaration 0x27adf30
    static int32 lHasPendingOperations(lua_State * L);
    // XP2 declaration 0x27adf40
    static int32 lHasMovedIntoZOC(lua_State * L);
    // XP2 declaration 0x27adf50
    static int32 lHasHiddenVisibility(lua_State * L);
    // XP2 declaration 0x27adf60
    static int32 lIgnoresZOC(lua_State * L);
    // XP2 declaration 0x27adf70
    static int32 lGetCombat(lua_State * L);
    // XP2 declaration 0x27adf80
    static int32 lGetRangedCombat(lua_State * L);
    // XP2 declaration 0x27adf90
    static int32 lGetBombardCombat(lua_State * L);
    // XP2 declaration 0x27adfa0
    static int32 lGetAntiAirCombat(lua_State * L);
    // XP2 declaration 0x27adfb0
    static int32 lGetRange(lua_State * L);
    // XP2 declaration 0x27adfc0
    static int32 lGetDamage(lua_State * L);
    // XP2 declaration 0x27adfd0
    static int32 lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x27adfe0
    static int32 lGetMaxMoves(lua_State * L);
    // XP2 declaration 0x27adff0
    static int32 lGetMovesRemaining(lua_State * L);
    // XP2 declaration 0x27ae000
    static int32 lGetMovementMovesRemaining(lua_State * L);
    // XP2 declaration 0x27ae010
    static int32 lGetFormationMovesRemaining(lua_State * L);
    // XP2 declaration 0x27ae020
    static int32 lGetAttacksRemaining(lua_State * L);
    // XP2 declaration 0x27ae030
    static int32 lGetFormationMaxMoves(lua_State * L);
    // XP2 declaration 0x27ae040
    static int32 lGetBuildCharges(lua_State * L);
    // XP2 declaration 0x27ae050
    static int32 lGetDisasterCharges(lua_State * L);
    // XP2 declaration 0x27ae060
    static int32 lGetParkCharges(lua_State * L);
    // XP2 declaration 0x27ae070
    static int32 lGetSpreadCharges(lua_State * L);
    // XP2 declaration 0x27ae080
    static int32 lGetReligiousHealCharges(lua_State * L);
    // XP2 declaration 0x27ae090
    static int32 lGetActionCharges(lua_State * L);
    // XP2 declaration 0x27ae0a0
    static int32 lGetReligiousStrength(lua_State * L);
    // XP2 declaration 0x27ae0b0
    static int32 lGetReligionType(lua_State * L);
    // XP2 declaration 0x27ae0c0
    static int32 lGetFortifyTurns(lua_State * L);
    // XP2 declaration 0x27ae110
    static int32 lGetMilitaryFormation(lua_State * L);
    // XP2 declaration 0x27ae120
    static int32 lGetFormationClass(lua_State * L);
    // XP2 declaration 0x27ae130
    static int32 lGetUpgradeCost(lua_State * L);
    // XP2 declaration 0x27ae140
    static int32 lGetGreatWorkIndex(lua_State * L);
    // XP2 declaration 0x27ae150
    static int32 lGetArchaeologyHomeCity(lua_State * L);
    // XP2 declaration 0x27ae160
    static int32 lGetSpyOperation(lua_State * L);
    // XP2 declaration 0x27ae170
    static int32 lGetSpyOperationEndTurn(lua_State * L);
    // XP2 declaration 0x27ae190
    static int32 lGetBarbarianTargetPlayer(lua_State * L);
    // XP2 declaration 0x27ae1a0
    static int32 lGetBarbarianTribeIndex(lua_State * L);
    // XP2 declaration 0x27ae0d0
    static int32 lGetFormationUnitCount(lua_State * L);
    // XP2 declaration 0x27ae0e0
    static int32 lGetFormationID(lua_State * L);
    // XP2 declaration 0x27ae0f0
    static int32 lGetHeroClassType(lua_State * L);
    // XP2 declaration 0x27ae100
    static int32 lGetName(lua_State * L);
    // XP2 declaration 0x27adbe0
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x27adc10
    static int32 lGetProperties(lua_State * L);
    // XP2 declaration 0x27adc60
    static int32 lGetLootName(lua_State * L);
    // XP2 declaration 0x27adcd0
    static int32 lGetPursuingSpyName(lua_State * L);
    // XP2 declaration 0x27ae180
    static int32 lGetAirSlots(lua_State * L);
    // XP2 declaration 0x27add40
    static int32 lGetAirUnits(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
namespace GameCore::Cache::Lua {
inline const char * IUnit::GetTypeName() { return "CacheUnit"; }
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetActionCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetHeroClassType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetHeroClassType);
}
}

namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetX);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetY);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetUnitType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetUnitType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetOriginalOwner(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetOriginalOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsAutomated(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsAutomated);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsDelayedDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsDelayedDeath);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsDead(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsDead);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsReadyToAutomate(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToAutomate);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsReadyToSelect(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToSelect);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsReadyToMove(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToMove);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsCannotAttack(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsCannotAttack);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsEmbarked(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsEmbarked);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsHuman(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHuman);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lHasPendingOperations(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasPendingOperations);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lHasMovedIntoZOC(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasMovedIntoZOC);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lHasHiddenVisibility(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasHiddenVisibility);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIgnoresZOC(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IgnoresZOC);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetRangedCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetRangedCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBombardCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBombardCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetAntiAirCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAntiAirCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetRange(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetRange);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetDamage(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetDamage);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMaxDamage(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMaxDamage);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMaxMoves(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMaxMoves);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMovesRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMovementMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMovementMovesRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationMovesRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetAttacksRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAttacksRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationMaxMoves(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationMaxMoves);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBuildCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBuildCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetDisasterCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetDisasterCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetParkCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetParkCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpreadCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligiousHealCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetReligiousStrength(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligiousStrength);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetReligionType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligionType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFortifyTurns(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFortifyTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationUnitCount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationUnitCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetName(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMilitaryFormation(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMilitaryFormation);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationClass(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationClass);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetUpgradeCost(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetUpgradeCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetGreatWorkIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetGreatWorkIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetArchaeologyHomeCity(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetArchaeologyHomeCity);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetSpyOperation(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpyOperation);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetSpyOperationEndTurn(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpyOperationEndTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetAirSlots(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAirSlots);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBarbarianTargetPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBarbarianTargetPlayer);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBarbarianTribeIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBarbarianTribeIndex);
}
}
