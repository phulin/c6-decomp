#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerCulture : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">> {
public:
    // XP2 declaration 0x279e930
    static const char * GetTypeName();
    // XP2 declaration 0x279f370
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279f3e0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279f3f0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x279fe50
    // DWARF: static int32 lGetTouristsFromTooltip(lua_State * L);
    static int32_t lGetTouristsFromTooltip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ff10
    // DWARF: static int32 lGetSlotType(lua_State * L);
    static int32_t lGetSlotType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ff60
    // DWARF: static int32 lGetSlotPolicy(lua_State * L);
    static int32_t lGetSlotPolicy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ffb0
    // DWARF: static int32 lIsPolicyUnlocked(lua_State * L);
    static int32_t lIsPolicyUnlocked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0010
    // DWARF: static int32 lIsPolicyObsolete(lua_State * L);
    static int32_t lIsPolicyObsolete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0070
    // DWARF: static int32 lIsPolicyActive(lua_State * L);
    static int32_t lIsPolicyActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a00d0
    // DWARF: static int32 lRequestEnactPolicy(lua_State * L);
    static int32_t lRequestEnactPolicy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0140
    // DWARF: static int32 lRequestPolicyChanges(lua_State * L);
    static int32_t lRequestPolicyChanges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0410
    // DWARF: static int32 lRequestClearSlot(lua_State * L);
    static int32_t lRequestClearSlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0460
    // DWARF: static int32 lGetEnactPolicyCost(lua_State * L);
    static int32_t lGetEnactPolicyCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a04c0
    // DWARF: static int32 lCanSlotPolicy(lua_State * L);
    static int32_t lCanSlotPolicy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0530
    // DWARF: static int32 lIsGovernmentUnlocked(lua_State * L);
    static int32_t lIsGovernmentUnlocked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0590
    // DWARF: static int32 lCanChangeGovernment(lua_State * L);
    static int32_t lCanChangeGovernment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a05f0
    // DWARF: static int32 lCanChangeGovernmentAtAll(lua_State * L);
    static int32_t lCanChangeGovernmentAtAll(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0620
    // DWARF: static int32 lRequestChangeGovernment(lua_State * L);
    static int32_t lRequestChangeGovernment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0680
    // DWARF: static int32 lGetProgressingCivic(lua_State * L);
    static int32_t lGetProgressingCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a06b0
    // DWARF: static int32 lGetTurnsLeft(lua_State * L);
    static int32_t lGetTurnsLeft(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a06e0
    // DWARF: static int32 lGetTurnsToProgressCivic(lua_State * L);
    static int32_t lGetTurnsToProgressCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0730
    // DWARF: static int32 lGetCivicPath(lua_State * L);
    static int32_t lGetCivicPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a08b0
    // DWARF: static int32 lGetCivicQueue(lua_State * L);
    static int32_t lGetCivicQueue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0980
    // DWARF: static int32 lGetTourismTooltipAt(lua_State * L);
    static int32_t lGetTourismTooltipAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0a40
    // DWARF: static int32 lGetGreatWorksInCity(lua_State * L);
    static int32_t lGetGreatWorksInCity(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a0c00
    IPlayerCulture();
protected:
    // XP2 declaration 0x27a0c20
    // DWARF: static int32 lGetCultureYield(lua_State * L);
    static int32_t lGetCultureYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0c30
    // DWARF: static int32 lGetCultureYieldToolTip(lua_State * L);
    static int32_t lGetCultureYieldToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0c40
    // DWARF: static int32 lGetLifetimeCulture(lua_State * L);
    static int32_t lGetLifetimeCulture(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0c50
    // DWARF: static int32 lGetStaycationers(lua_State * L);
    static int32_t lGetStaycationers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0c60
    // DWARF: static int32 lGetTouristsTo(lua_State * L);
    static int32_t lGetTouristsTo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0c70
    // DWARF: static int32 lGetTouristsFrom(lua_State * L);
    static int32_t lGetTouristsFrom(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0c80
    // DWARF: static int32 lGetCurrentGovernment(lua_State * L);
    static int32_t lGetCurrentGovernment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0c90
    // DWARF: static int32 lIsInAnarchy(lua_State * L);
    static int32_t lIsInAnarchy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0ca0
    // DWARF: static int32 lGetNumPolicySlots(lua_State * L);
    static int32_t lGetNumPolicySlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0cb0
    // DWARF: static int32 lGetNumPolicySlotsOpen(lua_State * L);
    static int32_t lGetNumPolicySlotsOpen(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0cc0
    // DWARF: static int32 lGetNumPoliciesUnlocked(lua_State * L);
    static int32_t lGetNumPoliciesUnlocked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0cd0
    // DWARF: static int32 lGetExtraTradeRouteTourismModifier(lua_State * L);
    static int32_t lGetExtraTradeRouteTourismModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0ce0
    // DWARF: static int32 lGetAnarchyTurns(lua_State * L);
    static int32_t lGetAnarchyTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0cf0
    // DWARF: static int32 lGetAnarchyEndTurn(lua_State * L);
    static int32_t lGetAnarchyEndTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d00
    // DWARF: static int32 lHasCivic(lua_State * L);
    static int32_t lHasCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d10
    // DWARF: static int32 lGetCulturalProgress(lua_State * L);
    static int32_t lGetCulturalProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d20
    // DWARF: static int32 lGetCultureCost(lua_State * L);
    static int32_t lGetCultureCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d30
    // DWARF: static int32 lCanProgress(lua_State * L);
    static int32_t lCanProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d40
    // DWARF: static int32 lCanTriggerBoost(lua_State * L);
    static int32_t lCanTriggerBoost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d50
    // DWARF: static int32 lHasBoostBeenTriggered(lua_State * L);
    static int32_t lHasBoostBeenTriggered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d60
    // DWARF: static int32 lCivicCompletedThisTurn(lua_State * L);
    static int32_t lCivicCompletedThisTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d70
    // DWARF: static int32 lGetCivicCompletedThisTurn(lua_State * L);
    static int32_t lGetCivicCompletedThisTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d80
    // DWARF: static int32 lCivicUnlocksGovernment(lua_State * L);
    static int32_t lCivicUnlocksGovernment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0d90
    // DWARF: static int32 lPolicyChangeMade(lua_State * L);
    static int32_t lPolicyChangeMade(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0da0
    // DWARF: static int32 lGovernmentChangeMade(lua_State * L);
    static int32_t lGovernmentChangeMade(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0db0
    // DWARF: static int32 lGovernmentChangeConsidered(lua_State * L);
    static int32_t lGovernmentChangeConsidered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0dc0
    // DWARF: static int32 lSetGovernmentChangeConsidered(lua_State * L);
    static int32_t lSetGovernmentChangeConsidered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0dd0
    // DWARF: static int32 lGetCostToUnlockPolicies(lua_State * L);
    static int32_t lGetCostToUnlockPolicies(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0de0
    // DWARF: static int32 lGetFlatBonus(lua_State * L);
    static int32_t lGetFlatBonus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0df0
    // DWARF: static int32 lGetIncrementingBonus(lua_State * L);
    static int32_t lGetIncrementingBonus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e00
    // DWARF: static int32 lGetIncrementingBonusInterval(lua_State * L);
    static int32_t lGetIncrementingBonusInterval(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e10
    // DWARF: static int32 lGetIncrementingBonusIncrement(lua_State * L);
    static int32_t lGetIncrementingBonusIncrement(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e20
    // DWARF: static int32 lGetIncrementingBonusTurnsUntilNext(lua_State * L);
    static int32_t lGetIncrementingBonusTurnsUntilNext(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e30
    // DWARF: static int32 lGetTouristsAt(lua_State * L);
    static int32_t lGetTouristsAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e40
    // DWARF: static int32 lGetTourismAt(lua_State * L);
    static int32_t lGetTourismAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e50
    // DWARF: static int32 lIsDominantOver(lua_State * L);
    static int32_t lIsDominantOver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e60
    // DWARF: static int32 lGetAutoThemedBuilding(lua_State * L);
    static int32_t lGetAutoThemedBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a0e70
    // DWARF: static int32 lIsCivicRevealed(lua_State * L);
    static int32_t lIsCivicRevealed(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
