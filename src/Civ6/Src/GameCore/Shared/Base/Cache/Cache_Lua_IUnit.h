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
