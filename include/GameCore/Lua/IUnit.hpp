#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnit : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance> {
public:
    // Linux XP2 RVA 0x2cb5600
    static const char* GetTypeName() { return "Unit"; }
    // XP2 declaration 0x2ce1050
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ce1c70
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2ce1ca0
    static int32_t lGetX(lua_State * L);
    // XP2 declaration 0x2ce1cd0
    static int32_t lGetY(lua_State * L);
    // XP2 declaration 0x2ce1d00
    static int32_t lGetType(lua_State * L);
    // XP2 declaration 0x2ce1d30
    static int32_t lGetTypeHash(lua_State * L);
    // XP2 declaration 0x2ce1d90
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x2ce1dc0
    static int32_t lGetOwner(lua_State * L);
    // XP2 declaration 0x2ce1df0
    static int32_t lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x2ce1e20
    static int32_t lGetDamage(lua_State * L);
    // XP2 declaration 0x2ce1e50
    static int32_t lChangeDamage(lua_State * L);
    // XP2 declaration 0x2ce1e90
    static int32_t lSetDamage(lua_State * L);
    // XP2 declaration 0x2ce1ed0
    static int32_t lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x2ce1f00
    static int32_t lGetMaxMoves(lua_State * L);
    // XP2 declaration 0x2ce1f30
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x2ce1f70
    static int32_t lGetExtraMoves(lua_State * L);
    // XP2 declaration 0x2ce1fb0
    static int32_t lChangeExtraMoves(lua_State * L);
    // XP2 declaration 0x2ce2000
    static int32_t lGetMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce2050
    static int32_t lGetName(lua_State * L);
    // XP2 declaration 0x2ce2080
    static int32_t lGetDomain(lua_State * L);
    // XP2 declaration 0x2ce20b0
    static int32_t lGetExperience(lua_State * L);
    // XP2 declaration 0x2ce20e0
    static int32_t lSetFortifyTurns(lua_State * L);
    // XP2 declaration 0x2ce2120
    static int32_t lGetFortifyTurns(lua_State * L);
    // XP2 declaration 0x2ce2150
    static int32_t lGetUpgradeCost(lua_State * L);
    // XP2 declaration 0x2ce2190
    static int32_t lIsGreatPerson(lua_State * L);
    // XP2 declaration 0x2ce21c0
    static int32_t lIsDelayedDeath(lua_State * L);
    // XP2 declaration 0x2ce21f0
    static int32_t lIsDead(lua_State * L);
    // XP2 declaration 0x2ce2220
    static int32_t lIsReadyToAutomate(lua_State * L);
    // XP2 declaration 0x2ce2250
    static int32_t lIsReadyToSelect(lua_State * L);
    // XP2 declaration 0x2ce2280
    static int32_t lIsReadyToMove(lua_State * L);
    // XP2 declaration 0x2ce22b0
    static int32_t lIsEmbarked(lua_State * L);
    // XP2 declaration 0x2ce22e0
    static int32_t lIsHuman(lua_State * L);
    // XP2 declaration 0x2ce2310
    static int32_t lHasPendingOperations(lua_State * L);
    // XP2 declaration 0x2ce2340
    static int32_t lHasMovedIntoZOC(lua_State * L);
    // XP2 declaration 0x2ce2370
    static int32_t lHasHiddenVisibility(lua_State * L);
    // XP2 declaration 0x2ce23a0
    static int32_t lIgnoresZOC(lua_State * L);
    // XP2 declaration 0x2ce23d0
    static int32_t lGetCombat(lua_State * L);
    // XP2 declaration 0x2ce2430
    static int32_t lGetRangedCombat(lua_State * L);
    // XP2 declaration 0x2ce2460
    static int32_t lGetBombardCombat(lua_State * L);
    // XP2 declaration 0x2ce2490
    static int32_t lGetAntiAirCombat(lua_State * L);
    // XP2 declaration 0x2ce24c0
    static int32_t lGetRange(lua_State * L);
    // XP2 declaration 0x2ce24f0
    static int32_t lGetMovementMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce2540
    static int32_t lGetFormationMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce2590
    static int32_t lGetAttacksRemaining(lua_State * L);
    // XP2 declaration 0x2ce25c0
    static int32_t lGetFormationMaxMoves(lua_State * L);
    // XP2 declaration 0x2ce25f0
    static int32_t lGetBuildCharges(lua_State * L);
    // XP2 declaration 0x2ce2620
    static int32_t lGetDisasterCharges(lua_State * L);
    // XP2 declaration 0x2ce2650
    static int32_t lGetParkCharges(lua_State * L);
    // XP2 declaration 0x2ce2680
    static int32_t lGetActionCharges(lua_State * L);
    // XP2 declaration 0x2ce26b0
    static int32_t lGetHeroClassType(lua_State * L);
    // XP2 declaration 0x2ce26f0
    static int32_t lGetMilitaryFormation(lua_State * L);
    // XP2 declaration 0x2ce2720
    static int32_t lSetMilitaryFormation(lua_State * L);
    // XP2 declaration 0x2ce2760
    static int32_t lGetFormationClass(lua_State * L);
    // XP2 declaration 0x2ce2790
    static int32_t lGetFormationUnitCount(lua_State * L);
    // XP2 declaration 0x2ce27c0
    static int32_t lGetFormationID(lua_State * L);
    // XP2 declaration 0x2ce27f0
    static int32_t lGetFormationUnits(lua_State * L);
    // XP2 declaration 0x2ce2910
    static int32_t lGetFormationUnitIDs(lua_State * L);
    // XP2 declaration 0x2ce2a10
    static int32_t lGetReligion(lua_State * L);
    // XP2 declaration 0x2ce2a40
    static int32_t lGetAbility(lua_State * L);
    // XP2 declaration 0x2ce2a70
    static int32_t lGetGreatPerson(lua_State * L);
    // XP2 declaration 0x2ce2aa0
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x2ce2ad0
    static int32_t lGetProperties(lua_State * L);
    // XP2 declaration 0x2ce2b20
    static int32_t lSetProperty(lua_State * L);
    // XP2 declaration 0x2ce2ba0
    static int32_t lGetOperationType(lua_State * L);
    // XP2 declaration 0x2ce2c00
    static int32_t lGetOperationParameter(lua_State * L);
    // XP2 declaration 0x2ce2d70
    static int32_t lGetParentID(lua_State * L);
    // XP2 declaration 0x2ce2e00
    static int32_t lGetChildIDs(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce2ee0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ce2ef0
    static int32_t lChangeMovesRemaining(lua_State * L);
    // XP2 declaration 0x2ce2f00
    static int32_t lSetActionCharges(lua_State * L);
    // XP2 declaration 0x2ce2f10
    static int32_t lChangeActionCharges(lua_State * L);
    // XP2 declaration 0x2ce2f20
    static int32_t lIsHero(lua_State * L);
};

} // namespace GameCore::Lua
