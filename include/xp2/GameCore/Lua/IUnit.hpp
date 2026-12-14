#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnit : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IUnit, GameCore::Unit::Instance">> {
public:
    // XP2 declaration 0x2cb5600
    static const char * GetTypeName();
    // XP2 declaration 0x2ce1050
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ce1c70
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1ca0
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1cd0
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1d00
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1d30
    // DWARF: static int32 lGetTypeHash(lua_State * L);
    static int32_t lGetTypeHash(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1d90
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1dc0
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1df0
    // DWARF: static int32 lGetOriginalOwner(lua_State * L);
    static int32_t lGetOriginalOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1e20
    // DWARF: static int32 lGetDamage(lua_State * L);
    static int32_t lGetDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1e50
    // DWARF: static int32 lChangeDamage(lua_State * L);
    static int32_t lChangeDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1e90
    // DWARF: static int32 lSetDamage(lua_State * L);
    static int32_t lSetDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1ed0
    // DWARF: static int32 lGetMaxDamage(lua_State * L);
    static int32_t lGetMaxDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1f00
    // DWARF: static int32 lGetMaxMoves(lua_State * L);
    static int32_t lGetMaxMoves(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1f30
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1f70
    // DWARF: static int32 lGetExtraMoves(lua_State * L);
    static int32_t lGetExtraMoves(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce1fb0
    // DWARF: static int32 lChangeExtraMoves(lua_State * L);
    static int32_t lChangeExtraMoves(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2000
    // DWARF: static int32 lGetMovesRemaining(lua_State * L);
    static int32_t lGetMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2050
    // DWARF: static int32 lGetName(lua_State * L);
    static int32_t lGetName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2080
    // DWARF: static int32 lGetDomain(lua_State * L);
    static int32_t lGetDomain(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce20b0
    // DWARF: static int32 lGetExperience(lua_State * L);
    static int32_t lGetExperience(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce20e0
    // DWARF: static int32 lSetFortifyTurns(lua_State * L);
    static int32_t lSetFortifyTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2120
    // DWARF: static int32 lGetFortifyTurns(lua_State * L);
    static int32_t lGetFortifyTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2150
    // DWARF: static int32 lGetUpgradeCost(lua_State * L);
    static int32_t lGetUpgradeCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2190
    // DWARF: static int32 lIsGreatPerson(lua_State * L);
    static int32_t lIsGreatPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce21c0
    // DWARF: static int32 lIsDelayedDeath(lua_State * L);
    static int32_t lIsDelayedDeath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce21f0
    // DWARF: static int32 lIsDead(lua_State * L);
    static int32_t lIsDead(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2220
    // DWARF: static int32 lIsReadyToAutomate(lua_State * L);
    static int32_t lIsReadyToAutomate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2250
    // DWARF: static int32 lIsReadyToSelect(lua_State * L);
    static int32_t lIsReadyToSelect(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2280
    // DWARF: static int32 lIsReadyToMove(lua_State * L);
    static int32_t lIsReadyToMove(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce22b0
    // DWARF: static int32 lIsEmbarked(lua_State * L);
    static int32_t lIsEmbarked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce22e0
    // DWARF: static int32 lIsHuman(lua_State * L);
    static int32_t lIsHuman(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2310
    // DWARF: static int32 lHasPendingOperations(lua_State * L);
    static int32_t lHasPendingOperations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2340
    // DWARF: static int32 lHasMovedIntoZOC(lua_State * L);
    static int32_t lHasMovedIntoZOC(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2370
    // DWARF: static int32 lHasHiddenVisibility(lua_State * L);
    static int32_t lHasHiddenVisibility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce23a0
    // DWARF: static int32 lIgnoresZOC(lua_State * L);
    static int32_t lIgnoresZOC(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce23d0
    // DWARF: static int32 lGetCombat(lua_State * L);
    static int32_t lGetCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2430
    // DWARF: static int32 lGetRangedCombat(lua_State * L);
    static int32_t lGetRangedCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2460
    // DWARF: static int32 lGetBombardCombat(lua_State * L);
    static int32_t lGetBombardCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2490
    // DWARF: static int32 lGetAntiAirCombat(lua_State * L);
    static int32_t lGetAntiAirCombat(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce24c0
    // DWARF: static int32 lGetRange(lua_State * L);
    static int32_t lGetRange(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce24f0
    // DWARF: static int32 lGetMovementMovesRemaining(lua_State * L);
    static int32_t lGetMovementMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2540
    // DWARF: static int32 lGetFormationMovesRemaining(lua_State * L);
    static int32_t lGetFormationMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2590
    // DWARF: static int32 lGetAttacksRemaining(lua_State * L);
    static int32_t lGetAttacksRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce25c0
    // DWARF: static int32 lGetFormationMaxMoves(lua_State * L);
    static int32_t lGetFormationMaxMoves(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce25f0
    // DWARF: static int32 lGetBuildCharges(lua_State * L);
    static int32_t lGetBuildCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2620
    // DWARF: static int32 lGetDisasterCharges(lua_State * L);
    static int32_t lGetDisasterCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2650
    // DWARF: static int32 lGetParkCharges(lua_State * L);
    static int32_t lGetParkCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2680
    // DWARF: static int32 lGetActionCharges(lua_State * L);
    static int32_t lGetActionCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce26b0
    // DWARF: static int32 lGetHeroClassType(lua_State * L);
    static int32_t lGetHeroClassType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce26f0
    // DWARF: static int32 lGetMilitaryFormation(lua_State * L);
    static int32_t lGetMilitaryFormation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2720
    // DWARF: static int32 lSetMilitaryFormation(lua_State * L);
    static int32_t lSetMilitaryFormation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2760
    // DWARF: static int32 lGetFormationClass(lua_State * L);
    static int32_t lGetFormationClass(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2790
    // DWARF: static int32 lGetFormationUnitCount(lua_State * L);
    static int32_t lGetFormationUnitCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce27c0
    // DWARF: static int32 lGetFormationID(lua_State * L);
    static int32_t lGetFormationID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce27f0
    // DWARF: static int32 lGetFormationUnits(lua_State * L);
    static int32_t lGetFormationUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2910
    // DWARF: static int32 lGetFormationUnitIDs(lua_State * L);
    static int32_t lGetFormationUnitIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2a10
    // DWARF: static int32 lGetReligion(lua_State * L);
    static int32_t lGetReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2a40
    // DWARF: static int32 lGetAbility(lua_State * L);
    static int32_t lGetAbility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2a70
    // DWARF: static int32 lGetGreatPerson(lua_State * L);
    static int32_t lGetGreatPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2aa0
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2ad0
    // DWARF: static int32 lGetProperties(lua_State * L);
    static int32_t lGetProperties(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2b20
    // DWARF: static int32 lSetProperty(lua_State * L);
    static int32_t lSetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2ba0
    // DWARF: static int32 lGetOperationType(lua_State * L);
    static int32_t lGetOperationType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2c00
    // DWARF: static int32 lGetOperationParameter(lua_State * L);
    static int32_t lGetOperationParameter(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2d70
    // DWARF: static int32 lGetParentID(lua_State * L);
    static int32_t lGetParentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2e00
    // DWARF: static int32 lGetChildIDs(lua_State * L);
    static int32_t lGetChildIDs(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce2ee0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce2ef0
    // DWARF: static int32 lChangeMovesRemaining(lua_State * L);
    static int32_t lChangeMovesRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2f00
    // DWARF: static int32 lSetActionCharges(lua_State * L);
    static int32_t lSetActionCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2f10
    // DWARF: static int32 lChangeActionCharges(lua_State * L);
    static int32_t lChangeActionCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce2f20
    // DWARF: static int32 lIsHero(lua_State * L);
    static int32_t lIsHero(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
