#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnit : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">> {
public:
    // XP2 declaration 0x276ff50
    static const char * GetTypeName();
    // XP2 declaration 0x27acd90
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ace00
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ace10
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27ada00
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ada40
    // DWARF: static int32 lGetPlotId(lua_State * L);
    static int32_t lGetPlotId(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adaa0
    // DWARF: static int32 lGetArchaeology(lua_State * L);
    static int32_t lGetArchaeology(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adad0
    // DWARF: static int32 lGetExperience(lua_State * L);
    static int32_t lGetExperience(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adb00
    // DWARF: static int32 lGetAbility(lua_State * L);
    static int32_t lGetAbility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adb30
    // DWARF: static int32 lGetGreatPerson(lua_State * L);
    static int32_t lGetGreatPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adb60
    // DWARF: static int32 lGetTrade(lua_State * L);
    static int32_t lGetTrade(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adb90
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adbd0
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adbe0
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adc10
    // DWARF: static int32 lGetProperties(lua_State * L);
    static int32_t lGetProperties(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adc60
    // DWARF: static int32 lGetLootName(lua_State * L);
    static int32_t lGetLootName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adcd0
    // DWARF: static int32 lGetPursuingSpyName(lua_State * L);
    static int32_t lGetPursuingSpyName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27add40
    // DWARF: static int32 lGetAirUnits(lua_State * L);
    static int32_t lGetAirUnits(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27ade20
    IUnit();
protected:
    // XP2 declaration 0x27ade40
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ade50
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ade60
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ade70
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ade80
    // DWARF: static int32 lGetUnitType(lua_State * L);
    static int32_t lGetUnitType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ade90
    // DWARF: static int32 lGetOriginalOwner(lua_State * L);
    static int32_t lGetOriginalOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adea0
    // DWARF: static int32 lIsAutomated(lua_State * L);
    static int32_t lIsAutomated(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adeb0
    // DWARF: static int32 lIsDelayedDeath(lua_State * L);
    static int32_t lIsDelayedDeath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adec0
    // DWARF: static int32 lIsDead(lua_State * L);
    static int32_t lIsDead(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aded0
    // DWARF: static int32 lIsReadyToAutomate(lua_State * L);
    static int32_t lIsReadyToAutomate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adee0
    // DWARF: static int32 lIsReadyToSelect(lua_State * L);
    static int32_t lIsReadyToSelect(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adef0
    // DWARF: static int32 lIsReadyToMove(lua_State * L);
    static int32_t lIsReadyToMove(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf00
    // DWARF: static int32 lIsCannotAttack(lua_State * L);
    static int32_t lIsCannotAttack(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf10
    // DWARF: static int32 lIsEmbarked(lua_State * L);
    static int32_t lIsEmbarked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf20
    // DWARF: static int32 lIsHuman(lua_State * L);
    static int32_t lIsHuman(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf30
    // DWARF: static int32 lHasPendingOperations(lua_State * L);
    static int32_t lHasPendingOperations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf40
    // DWARF: static int32 lHasMovedIntoZOC(lua_State * L);
    static int32_t lHasMovedIntoZOC(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf50
    // DWARF: static int32 lHasHiddenVisibility(lua_State * L);
    static int32_t lHasHiddenVisibility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf60
    // DWARF: static int32 lIgnoresZOC(lua_State * L);
    static int32_t lIgnoresZOC(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf70
    // DWARF: static int32 lGetCombat(lua_State * L);
    static int32_t lGetCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf80
    // DWARF: static int32 lGetRangedCombat(lua_State * L);
    static int32_t lGetRangedCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adf90
    // DWARF: static int32 lGetBombardCombat(lua_State * L);
    static int32_t lGetBombardCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adfa0
    // DWARF: static int32 lGetAntiAirCombat(lua_State * L);
    static int32_t lGetAntiAirCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adfb0
    // DWARF: static int32 lGetRange(lua_State * L);
    static int32_t lGetRange(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adfc0
    // DWARF: static int32 lGetDamage(lua_State * L);
    static int32_t lGetDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adfd0
    // DWARF: static int32 lGetMaxDamage(lua_State * L);
    static int32_t lGetMaxDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adfe0
    // DWARF: static int32 lGetMaxMoves(lua_State * L);
    static int32_t lGetMaxMoves(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27adff0
    // DWARF: static int32 lGetMovesRemaining(lua_State * L);
    static int32_t lGetMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae000
    // DWARF: static int32 lGetMovementMovesRemaining(lua_State * L);
    static int32_t lGetMovementMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae010
    // DWARF: static int32 lGetFormationMovesRemaining(lua_State * L);
    static int32_t lGetFormationMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae020
    // DWARF: static int32 lGetAttacksRemaining(lua_State * L);
    static int32_t lGetAttacksRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae030
    // DWARF: static int32 lGetFormationMaxMoves(lua_State * L);
    static int32_t lGetFormationMaxMoves(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae040
    // DWARF: static int32 lGetBuildCharges(lua_State * L);
    static int32_t lGetBuildCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae050
    // DWARF: static int32 lGetDisasterCharges(lua_State * L);
    static int32_t lGetDisasterCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae060
    // DWARF: static int32 lGetParkCharges(lua_State * L);
    static int32_t lGetParkCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae070
    // DWARF: static int32 lGetSpreadCharges(lua_State * L);
    static int32_t lGetSpreadCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae080
    // DWARF: static int32 lGetReligiousHealCharges(lua_State * L);
    static int32_t lGetReligiousHealCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae090
    // DWARF: static int32 lGetActionCharges(lua_State * L);
    static int32_t lGetActionCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae0a0
    // DWARF: static int32 lGetReligiousStrength(lua_State * L);
    static int32_t lGetReligiousStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae0b0
    // DWARF: static int32 lGetReligionType(lua_State * L);
    static int32_t lGetReligionType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae0c0
    // DWARF: static int32 lGetFortifyTurns(lua_State * L);
    static int32_t lGetFortifyTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae0d0
    // DWARF: static int32 lGetFormationUnitCount(lua_State * L);
    static int32_t lGetFormationUnitCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae0e0
    // DWARF: static int32 lGetFormationID(lua_State * L);
    static int32_t lGetFormationID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae0f0
    // DWARF: static int32 lGetHeroClassType(lua_State * L);
    static int32_t lGetHeroClassType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae100
    // DWARF: static int32 lGetName(lua_State * L);
    static int32_t lGetName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae110
    // DWARF: static int32 lGetMilitaryFormation(lua_State * L);
    static int32_t lGetMilitaryFormation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae120
    // DWARF: static int32 lGetFormationClass(lua_State * L);
    static int32_t lGetFormationClass(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae130
    // DWARF: static int32 lGetUpgradeCost(lua_State * L);
    static int32_t lGetUpgradeCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae140
    // DWARF: static int32 lGetGreatWorkIndex(lua_State * L);
    static int32_t lGetGreatWorkIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae150
    // DWARF: static int32 lGetArchaeologyHomeCity(lua_State * L);
    static int32_t lGetArchaeologyHomeCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae160
    // DWARF: static int32 lGetSpyOperation(lua_State * L);
    static int32_t lGetSpyOperation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae170
    // DWARF: static int32 lGetSpyOperationEndTurn(lua_State * L);
    static int32_t lGetSpyOperationEndTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae180
    // DWARF: static int32 lGetAirSlots(lua_State * L);
    static int32_t lGetAirSlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae190
    // DWARF: static int32 lGetBarbarianTargetPlayer(lua_State * L);
    static int32_t lGetBarbarianTargetPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ae1a0
    // DWARF: static int32 lGetBarbarianTribeIndex(lua_State * L);
    static int32_t lGetBarbarianTribeIndex(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
