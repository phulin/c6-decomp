#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnit : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance> {
public:
    // Linux XP2 RVA 0x2cb5600
    static const char* GetTypeName() { return "Unit"; }
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetID(lua_State * L);
    static int32_t lGetX(lua_State * L);
    static int32_t lGetY(lua_State * L);
    static int32_t lGetType(lua_State * L);
    static int32_t lGetTypeHash(lua_State * L);
    static int32_t lGetLocation(lua_State * L);
    static int32_t lGetOwner(lua_State * L);
    static int32_t lGetOriginalOwner(lua_State * L);
    static int32_t lGetDamage(lua_State * L);
    static int32_t lChangeDamage(lua_State * L);
    static int32_t lSetDamage(lua_State * L);
    static int32_t lGetMaxDamage(lua_State * L);
    static int32_t lGetMaxMoves(lua_State * L);
    static int32_t lGetComponentID(lua_State * L);
    static int32_t lGetExtraMoves(lua_State * L);
    static int32_t lChangeExtraMoves(lua_State * L);
    static int32_t lGetMovesRemaining(lua_State * L);
    static int32_t lGetName(lua_State * L);
    static int32_t lGetDomain(lua_State * L);
    static int32_t lGetExperience(lua_State * L);
    static int32_t lSetFortifyTurns(lua_State * L);
    static int32_t lGetFortifyTurns(lua_State * L);
    static int32_t lGetUpgradeCost(lua_State * L);
    static int32_t lIsGreatPerson(lua_State * L);
    static int32_t lIsDelayedDeath(lua_State * L);
    static int32_t lIsDead(lua_State * L);
    static int32_t lIsReadyToAutomate(lua_State * L);
    static int32_t lIsReadyToSelect(lua_State * L);
    static int32_t lIsReadyToMove(lua_State * L);
    static int32_t lIsEmbarked(lua_State * L);
    static int32_t lIsHuman(lua_State * L);
    static int32_t lHasPendingOperations(lua_State * L);
    static int32_t lHasMovedIntoZOC(lua_State * L);
    static int32_t lHasHiddenVisibility(lua_State * L);
    static int32_t lIgnoresZOC(lua_State * L);
    static int32_t lGetCombat(lua_State * L);
    static int32_t lGetRangedCombat(lua_State * L);
    static int32_t lGetBombardCombat(lua_State * L);
    static int32_t lGetAntiAirCombat(lua_State * L);
    static int32_t lGetRange(lua_State * L);
    static int32_t lGetMovementMovesRemaining(lua_State * L);
    static int32_t lGetFormationMovesRemaining(lua_State * L);
    static int32_t lGetAttacksRemaining(lua_State * L);
    static int32_t lGetFormationMaxMoves(lua_State * L);
    static int32_t lGetBuildCharges(lua_State * L);
    static int32_t lGetDisasterCharges(lua_State * L);
    static int32_t lGetParkCharges(lua_State * L);
    static int32_t lGetActionCharges(lua_State * L);
    static int32_t lGetHeroClassType(lua_State * L);
    static int32_t lGetMilitaryFormation(lua_State * L);
    static int32_t lSetMilitaryFormation(lua_State * L);
    static int32_t lGetFormationClass(lua_State * L);
    static int32_t lGetFormationUnitCount(lua_State * L);
    static int32_t lGetFormationID(lua_State * L);
    static int32_t lGetFormationUnits(lua_State * L);
    static int32_t lGetFormationUnitIDs(lua_State * L);
    static int32_t lGetReligion(lua_State * L);
    static int32_t lGetAbility(lua_State * L);
    static int32_t lGetGreatPerson(lua_State * L);
    static int32_t lGetProperty(lua_State * L);
    static int32_t lGetProperties(lua_State * L);
    static int32_t lSetProperty(lua_State * L);
    static int32_t lGetOperationType(lua_State * L);
    static int32_t lGetOperationParameter(lua_State * L);
    static int32_t lGetParentID(lua_State * L);
    static int32_t lGetChildIDs(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce2ee0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lChangeMovesRemaining(lua_State * L);
    static int32_t lSetActionCharges(lua_State * L);
    static int32_t lChangeActionCharges(lua_State * L);
    static int32_t lIsHero(lua_State * L);
};

} // namespace GameCore::Lua
