#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerCulture : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture> {
public:
    // Linux XP2 RVA 0x279e930
    static const char* GetTypeName() { return "CachePlayerCulture"; }
    // XP2 declaration 0x279f370
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x279f3e0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x279f3f0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x279fe50
    static int32_t lGetTouristsFromTooltip(lua_State * L);
    // XP2 declaration 0x279ff10
    static int32_t lGetSlotType(lua_State * L);
    // XP2 declaration 0x279ff60
    static int32_t lGetSlotPolicy(lua_State * L);
    // XP2 declaration 0x279ffb0
    static int32_t lIsPolicyUnlocked(lua_State * L);
    // XP2 declaration 0x27a0010
    static int32_t lIsPolicyObsolete(lua_State * L);
    // XP2 declaration 0x27a0070
    static int32_t lIsPolicyActive(lua_State * L);
    // XP2 declaration 0x27a00d0
    static int32_t lRequestEnactPolicy(lua_State * L);
    // XP2 declaration 0x27a0140
    static int32_t lRequestPolicyChanges(lua_State * L);
    // XP2 declaration 0x27a0410
    static int32_t lRequestClearSlot(lua_State * L);
    // XP2 declaration 0x27a0460
    static int32_t lGetEnactPolicyCost(lua_State * L);
    // XP2 declaration 0x27a04c0
    static int32_t lCanSlotPolicy(lua_State * L);
    // XP2 declaration 0x27a0530
    static int32_t lIsGovernmentUnlocked(lua_State * L);
    // XP2 declaration 0x27a0590
    static int32_t lCanChangeGovernment(lua_State * L);
    // XP2 declaration 0x27a05f0
    static int32_t lCanChangeGovernmentAtAll(lua_State * L);
    // XP2 declaration 0x27a0620
    static int32_t lRequestChangeGovernment(lua_State * L);
    // XP2 declaration 0x27a0680
    static int32_t lGetProgressingCivic(lua_State * L);
    // XP2 declaration 0x27a06b0
    static int32_t lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x27a06e0
    static int32_t lGetTurnsToProgressCivic(lua_State * L);
    // XP2 declaration 0x27a0730
    static int32_t lGetCivicPath(lua_State * L);
    // XP2 declaration 0x27a08b0
    static int32_t lGetCivicQueue(lua_State * L);
    // XP2 declaration 0x27a0980
    static int32_t lGetTourismTooltipAt(lua_State * L);
    // XP2 declaration 0x27a0a40
    static int32_t lGetGreatWorksInCity(lua_State * L);
public:
    // XP2 declaration 0x27a0c00
    IPlayerCulture();
protected:
    // XP2 declaration 0x27a0c20
    static int32_t lGetCultureYield(lua_State * L);
    // XP2 declaration 0x27a0c30
    static int32_t lGetCultureYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a0c40
    static int32_t lGetLifetimeCulture(lua_State * L);
    // XP2 declaration 0x27a0c50
    static int32_t lGetStaycationers(lua_State * L);
    // XP2 declaration 0x27a0c60
    static int32_t lGetTouristsTo(lua_State * L);
    // XP2 declaration 0x27a0c70
    static int32_t lGetTouristsFrom(lua_State * L);
    // XP2 declaration 0x27a0c80
    static int32_t lGetCurrentGovernment(lua_State * L);
    // XP2 declaration 0x27a0c90
    static int32_t lIsInAnarchy(lua_State * L);
    // XP2 declaration 0x27a0ca0
    static int32_t lGetNumPolicySlots(lua_State * L);
    // XP2 declaration 0x27a0cb0
    static int32_t lGetNumPolicySlotsOpen(lua_State * L);
    // XP2 declaration 0x27a0cc0
    static int32_t lGetNumPoliciesUnlocked(lua_State * L);
    // XP2 declaration 0x27a0cd0
    static int32_t lGetExtraTradeRouteTourismModifier(lua_State * L);
    // XP2 declaration 0x27a0ce0
    static int32_t lGetAnarchyTurns(lua_State * L);
    // XP2 declaration 0x27a0cf0
    static int32_t lGetAnarchyEndTurn(lua_State * L);
    // XP2 declaration 0x27a0d00
    static int32_t lHasCivic(lua_State * L);
    // XP2 declaration 0x27a0d10
    static int32_t lGetCulturalProgress(lua_State * L);
    // XP2 declaration 0x27a0d20
    static int32_t lGetCultureCost(lua_State * L);
    // XP2 declaration 0x27a0d30
    static int32_t lCanProgress(lua_State * L);
    // XP2 declaration 0x27a0d40
    static int32_t lCanTriggerBoost(lua_State * L);
    // XP2 declaration 0x27a0d50
    static int32_t lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x27a0d60
    static int32_t lCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x27a0d70
    static int32_t lGetCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x27a0d80
    static int32_t lCivicUnlocksGovernment(lua_State * L);
    // XP2 declaration 0x27a0d90
    static int32_t lPolicyChangeMade(lua_State * L);
    // XP2 declaration 0x27a0da0
    static int32_t lGovernmentChangeMade(lua_State * L);
    // XP2 declaration 0x27a0db0
    static int32_t lGovernmentChangeConsidered(lua_State * L);
    // XP2 declaration 0x27a0dc0
    static int32_t lSetGovernmentChangeConsidered(lua_State * L);
    // XP2 declaration 0x27a0dd0
    static int32_t lGetCostToUnlockPolicies(lua_State * L);
    // XP2 declaration 0x27a0de0
    static int32_t lGetFlatBonus(lua_State * L);
    // XP2 declaration 0x27a0df0
    static int32_t lGetIncrementingBonus(lua_State * L);
    // XP2 declaration 0x27a0e00
    static int32_t lGetIncrementingBonusInterval(lua_State * L);
    // XP2 declaration 0x27a0e10
    static int32_t lGetIncrementingBonusIncrement(lua_State * L);
    // XP2 declaration 0x27a0e20
    static int32_t lGetIncrementingBonusTurnsUntilNext(lua_State * L);
    // XP2 declaration 0x27a0e30
    static int32_t lGetTouristsAt(lua_State * L);
    // XP2 declaration 0x27a0e40
    static int32_t lGetTourismAt(lua_State * L);
    // XP2 declaration 0x27a0e50
    static int32_t lIsDominantOver(lua_State * L);
    // XP2 declaration 0x27a0e60
    static int32_t lGetAutoThemedBuilding(lua_State * L);
    // XP2 declaration 0x27a0e70
    static int32_t lIsCivicRevealed(lua_State * L);
};

} // namespace GameCore::Cache::Lua
