#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Culture; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerCulture : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture> {
public:
    // XP2 declaration 0x279f370
    static void Register(lua_State * L);
    // XP2 declaration 0x279f3f0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x279f3e0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e930
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a0c20
    static int32 lGetCultureYield(lua_State * L);
    // XP2 declaration 0x27a0c30
    static int32 lGetCultureYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a0c40
    static int32 lGetLifetimeCulture(lua_State * L);
    // XP2 declaration 0x27a0c50
    static int32 lGetStaycationers(lua_State * L);
    // XP2 declaration 0x27a0c60
    static int32 lGetTouristsTo(lua_State * L);
    // XP2 declaration 0x27a0c70
    static int32 lGetTouristsFrom(lua_State * L);
    // XP2 declaration 0x279fe50
    static int32 lGetTouristsFromTooltip(lua_State * L);
    // XP2 declaration 0x27a0c80
    static int32 lGetCurrentGovernment(lua_State * L);
    // XP2 declaration 0x27a0c90
    static int32 lIsInAnarchy(lua_State * L);
    // XP2 declaration 0x27a0ca0
    static int32 lGetNumPolicySlots(lua_State * L);
    // XP2 declaration 0x27a0cb0
    static int32 lGetNumPolicySlotsOpen(lua_State * L);
    // XP2 declaration 0x27a0cc0
    static int32 lGetNumPoliciesUnlocked(lua_State * L);
    // XP2 declaration 0x27a0cd0
    static int32 lGetExtraTradeRouteTourismModifier(lua_State * L);
    // XP2 declaration 0x279ffb0
    static int32 lIsPolicyUnlocked(lua_State * L);
    // XP2 declaration 0x27a0010
    static int32 lIsPolicyObsolete(lua_State * L);
    // XP2 declaration 0x27a0070
    static int32 lIsPolicyActive(lua_State * L);
    // XP2 declaration 0x279ff10
    static int32 lGetSlotType(lua_State * L);
    // XP2 declaration 0x279ff60
    static int32 lGetSlotPolicy(lua_State * L);
    // XP2 declaration 0x27a00d0
    static int32 lRequestEnactPolicy(lua_State * L);
    // XP2 declaration 0x27a0410
    static int32 lRequestClearSlot(lua_State * L);
    // XP2 declaration 0x27a0140
    static int32 lRequestPolicyChanges(lua_State * L);
    // XP2 declaration 0x27a0460
    static int32 lGetEnactPolicyCost(lua_State * L);
    // XP2 declaration 0x27a04c0
    static int32 lCanSlotPolicy(lua_State * L);
    // XP2 declaration 0x27a0530
    static int32 lIsGovernmentUnlocked(lua_State * L);
    // XP2 declaration 0x27a0ce0
    static int32 lGetAnarchyTurns(lua_State * L);
    // XP2 declaration 0x27a0cf0
    static int32 lGetAnarchyEndTurn(lua_State * L);
    // XP2 declaration 0x27a0590
    static int32 lCanChangeGovernment(lua_State * L);
    // XP2 declaration 0x27a05f0
    static int32 lCanChangeGovernmentAtAll(lua_State * L);
    // XP2 declaration 0x27a0620
    static int32 lRequestChangeGovernment(lua_State * L);
    // XP2 declaration 0x27a0680
    static int32 lGetProgressingCivic(lua_State * L);
    // XP2 declaration 0x27a06b0
    static int32 lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x27a06e0
    static int32 lGetTurnsToProgressCivic(lua_State * L);
    // XP2 declaration 0x27a0730
    static int32 lGetCivicPath(lua_State * L);
    // XP2 declaration 0x27a08b0
    static int32 lGetCivicQueue(lua_State * L);
    // XP2 declaration 0x27a0d00
    static int32 lHasCivic(lua_State * L);
    // XP2 declaration 0x27a0d10
    static int32 lGetCulturalProgress(lua_State * L);
    // XP2 declaration 0x27a0d20
    static int32 lGetCultureCost(lua_State * L);
    // XP2 declaration 0x27a0d30
    static int32 lCanProgress(lua_State * L);
    // XP2 declaration 0x27a0d40
    static int32 lCanTriggerBoost(lua_State * L);
    // XP2 declaration 0x27a0d50
    static int32 lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x27a0d60
    static int32 lCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x27a0d70
    static int32 lGetCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x27a0d80
    static int32 lCivicUnlocksGovernment(lua_State * L);
    // XP2 declaration 0x27a0d90
    static int32 lPolicyChangeMade(lua_State * L);
    // XP2 declaration 0x27a0da0
    static int32 lGovernmentChangeMade(lua_State * L);
    // XP2 declaration 0x27a0db0
    static int32 lGovernmentChangeConsidered(lua_State * L);
    // XP2 declaration 0x27a0dc0
    static int32 lSetGovernmentChangeConsidered(lua_State * L);
    // XP2 declaration 0x27a0dd0
    static int32 lGetCostToUnlockPolicies(lua_State * L);
    // XP2 declaration 0x27a0de0
    static int32 lGetFlatBonus(lua_State * L);
    // XP2 declaration 0x27a0df0
    static int32 lGetIncrementingBonus(lua_State * L);
    // XP2 declaration 0x27a0e00
    static int32 lGetIncrementingBonusInterval(lua_State * L);
    // XP2 declaration 0x27a0e10
    static int32 lGetIncrementingBonusIncrement(lua_State * L);
    // XP2 declaration 0x27a0e20
    static int32 lGetIncrementingBonusTurnsUntilNext(lua_State * L);
    // XP2 declaration 0x27a0e30
    static int32 lGetTouristsAt(lua_State * L);
    // XP2 declaration 0x27a0980
    static int32 lGetTourismTooltipAt(lua_State * L);
    // XP2 declaration 0x27a0e40
    static int32 lGetTourismAt(lua_State * L);
    // XP2 declaration 0x27a0e50
    static int32 lIsDominantOver(lua_State * L);
    // XP2 declaration 0x27a0e60
    static int32 lGetAutoThemedBuilding(lua_State * L);
    // XP2 declaration 0x27a0a40
    static int32 lGetGreatWorksInCity(lua_State * L);
    // XP2 declaration 0x27a0e70
    static int32 lIsCivicRevealed(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerCulture::GetTypeName() { return "CachePlayerCulture"; }
}

namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lCanProgress(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CanProgress);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lCanTriggerBoost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CanTriggerBoost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CivicCompletedThisTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lCivicUnlocksGovernment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CivicUnlocksGovernment);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetAnarchyEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetAnarchyEndTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetAnarchyTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetAnarchyTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetAutoThemedBuilding(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetAutoThemedBuilding);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetCivicCompletedThisTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCivicCompletedThisTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetCostToUnlockPolicies(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCostToUnlockPolicies);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetCulturalProgress(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCulturalProgress);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetCultureCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCultureCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetCultureYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCultureYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetCultureYieldToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCultureYieldToolTip);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetCurrentGovernment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCurrentGovernment);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetExtraTradeRouteTourismModifier(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetExtraTradeRouteTourismModifier);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetFlatBonus(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetFlatBonus);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetIncrementingBonusIncrement(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonusIncrement);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetIncrementingBonus(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonus);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetIncrementingBonusInterval(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonusInterval);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetIncrementingBonusTurnsUntilNext(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonusTurnsUntilNext);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetLifetimeCulture(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetLifetimeCulture);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetNumPoliciesUnlocked(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetNumPoliciesUnlocked);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetNumPolicySlots(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetNumPolicySlots);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetNumPolicySlotsOpen(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetNumPolicySlotsOpen);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetStaycationers(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetStaycationers);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetTourismAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTourismAt);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetTouristsAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTouristsAt);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetTouristsFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTouristsFrom);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGetTouristsTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTouristsTo);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGovernmentChangeConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GovernmentChangeConsidered);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lGovernmentChangeMade(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GovernmentChangeMade);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lHasBoostBeenTriggered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::HasBoostBeenTriggered);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lHasCivic(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::HasCivic);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lIsInAnarchy(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::IsInAnarchy);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lPolicyChangeMade(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::PolicyChangeMade);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerCulture::lSetGovernmentChangeConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::SetGovernmentChangeConsidered);
}
}

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a0e70
inline int32 IPlayerCulture::lIsCivicRevealed(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::CivicTypes>(L, &GameCore::Cache::Player::Culture::IsCivicRevealed);
}

// Linux XP2 RVA 0x27a0e50
inline int32 IPlayerCulture::lIsDominantOver(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::PlayerTypes>(L, &GameCore::Cache::Player::Culture::IsDominantOver);
}

} // namespace GameCore::Cache::Lua
