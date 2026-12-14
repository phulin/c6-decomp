#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnit : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance> {
public:
    // Linux XP2 RVA 0x276ff50
    static const char* GetTypeName() { return "CacheUnit"; }
    // XP2 declaration 0x27acd90
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27ace00
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27ace10
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27ada00
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x27ada40
    static int32_t lGetPlotId(lua_State * L);
    // XP2 declaration 0x27adaa0
    static int32_t lGetArchaeology(lua_State * L);
    // XP2 declaration 0x27adad0
    static int32_t lGetExperience(lua_State * L);
    // XP2 declaration 0x27adb00
    static int32_t lGetAbility(lua_State * L);
    // XP2 declaration 0x27adb30
    static int32_t lGetGreatPerson(lua_State * L);
    // XP2 declaration 0x27adb60
    static int32_t lGetTrade(lua_State * L);
    // XP2 declaration 0x27adb90
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x27adbd0
    static int32_t lGetType(lua_State * L);
    // XP2 declaration 0x27adbe0
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x27adc10
    static int32_t lGetProperties(lua_State * L);
    // XP2 declaration 0x27adc60
    static int32_t lGetLootName(lua_State * L);
    // XP2 declaration 0x27adcd0
    static int32_t lGetPursuingSpyName(lua_State * L);
    // XP2 declaration 0x27add40
    static int32_t lGetAirUnits(lua_State * L);
public:
    // XP2 declaration 0x27ade20
    IUnit();
protected:
    // XP2 declaration 0x27ade40
    static int32_t lGetX(lua_State * L);
    // XP2 declaration 0x27ade50
    static int32_t lGetY(lua_State * L);
    // XP2 declaration 0x27ade60
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x27ade70
    static int32_t lGetOwner(lua_State * L);
    // XP2 declaration 0x27ade80
    static int32_t lGetUnitType(lua_State * L);
    // XP2 declaration 0x27ade90
    static int32_t lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x27adea0
    static int32_t lIsAutomated(lua_State * L);
    // XP2 declaration 0x27adeb0
    static int32_t lIsDelayedDeath(lua_State * L);
    // XP2 declaration 0x27adec0
    static int32_t lIsDead(lua_State * L);
    // XP2 declaration 0x27aded0
    static int32_t lIsReadyToAutomate(lua_State * L);
    // XP2 declaration 0x27adee0
    static int32_t lIsReadyToSelect(lua_State * L);
    // XP2 declaration 0x27adef0
    static int32_t lIsReadyToMove(lua_State * L);
    // XP2 declaration 0x27adf00
    static int32_t lIsCannotAttack(lua_State * L);
    // XP2 declaration 0x27adf10
    static int32_t lIsEmbarked(lua_State * L);
    // XP2 declaration 0x27adf20
    static int32_t lIsHuman(lua_State * L);
    // XP2 declaration 0x27adf30
    static int32_t lHasPendingOperations(lua_State * L);
    // XP2 declaration 0x27adf40
    static int32_t lHasMovedIntoZOC(lua_State * L);
    // XP2 declaration 0x27adf50
    static int32_t lHasHiddenVisibility(lua_State * L);
    // XP2 declaration 0x27adf60
    static int32_t lIgnoresZOC(lua_State * L);
    // XP2 declaration 0x27adf70
    static int32_t lGetCombat(lua_State * L);
    // XP2 declaration 0x27adf80
    static int32_t lGetRangedCombat(lua_State * L);
    // XP2 declaration 0x27adf90
    static int32_t lGetBombardCombat(lua_State * L);
    // XP2 declaration 0x27adfa0
    static int32_t lGetAntiAirCombat(lua_State * L);
    // XP2 declaration 0x27adfb0
    static int32_t lGetRange(lua_State * L);
    // XP2 declaration 0x27adfc0
    static int32_t lGetDamage(lua_State * L);
    // XP2 declaration 0x27adfd0
    static int32_t lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x27adfe0
    static int32_t lGetMaxMoves(lua_State * L);
    // XP2 declaration 0x27adff0
    static int32_t lGetMovesRemaining(lua_State * L);
    // XP2 declaration 0x27ae000
    static int32_t lGetMovementMovesRemaining(lua_State * L);
    // XP2 declaration 0x27ae010
    static int32_t lGetFormationMovesRemaining(lua_State * L);
    // XP2 declaration 0x27ae020
    static int32_t lGetAttacksRemaining(lua_State * L);
    // XP2 declaration 0x27ae030
    static int32_t lGetFormationMaxMoves(lua_State * L);
    // XP2 declaration 0x27ae040
    static int32_t lGetBuildCharges(lua_State * L);
    // XP2 declaration 0x27ae050
    static int32_t lGetDisasterCharges(lua_State * L);
    // XP2 declaration 0x27ae060
    static int32_t lGetParkCharges(lua_State * L);
    // XP2 declaration 0x27ae070
    static int32_t lGetSpreadCharges(lua_State * L);
    // XP2 declaration 0x27ae080
    static int32_t lGetReligiousHealCharges(lua_State * L);
    // XP2 declaration 0x27ae090
    static int32_t lGetActionCharges(lua_State * L);
    // XP2 declaration 0x27ae0a0
    static int32_t lGetReligiousStrength(lua_State * L);
    // XP2 declaration 0x27ae0b0
    static int32_t lGetReligionType(lua_State * L);
    // XP2 declaration 0x27ae0c0
    static int32_t lGetFortifyTurns(lua_State * L);
    // XP2 declaration 0x27ae0d0
    static int32_t lGetFormationUnitCount(lua_State * L);
    // XP2 declaration 0x27ae0e0
    static int32_t lGetFormationID(lua_State * L);
    // XP2 declaration 0x27ae0f0
    static int32_t lGetHeroClassType(lua_State * L);
    // XP2 declaration 0x27ae100
    static int32_t lGetName(lua_State * L);
    // XP2 declaration 0x27ae110
    static int32_t lGetMilitaryFormation(lua_State * L);
    // XP2 declaration 0x27ae120
    static int32_t lGetFormationClass(lua_State * L);
    // XP2 declaration 0x27ae130
    static int32_t lGetUpgradeCost(lua_State * L);
    // XP2 declaration 0x27ae140
    static int32_t lGetGreatWorkIndex(lua_State * L);
    // XP2 declaration 0x27ae150
    static int32_t lGetArchaeologyHomeCity(lua_State * L);
    // XP2 declaration 0x27ae160
    static int32_t lGetSpyOperation(lua_State * L);
    // XP2 declaration 0x27ae170
    static int32_t lGetSpyOperationEndTurn(lua_State * L);
    // XP2 declaration 0x27ae180
    static int32_t lGetAirSlots(lua_State * L);
    // XP2 declaration 0x27ae190
    static int32_t lGetBarbarianTargetPlayer(lua_State * L);
    // XP2 declaration 0x27ae1a0
    static int32_t lGetBarbarianTribeIndex(lua_State * L);
};

} // namespace GameCore::Cache::Lua
