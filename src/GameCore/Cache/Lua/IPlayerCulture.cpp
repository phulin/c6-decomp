#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/Cache/Lua/IPlayerCulture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerCulture.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e930
const char * IPlayerCulture::GetTypeName() { return "CachePlayerCulture"; }

// Linux XP2 RVA 0x279f3e0
void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x279f370
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCulture.cpp",
            34, 51, 0) IPlayerCulture());
    }
}

// Linux XP2 RVA 0x279f3f0
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCultureYield, 0, "lGetCultureYield", 0);
    lua_setfield(L, t, "GetCultureYield");
    hks_pushnamedcclosure(L, lGetCultureYieldToolTip, 0, "lGetCultureYieldToolTip", 0);
    lua_setfield(L, t, "GetCultureYieldToolTip");
    hks_pushnamedcclosure(L, lGetLifetimeCulture, 0, "lGetLifetimeCulture", 0);
    lua_setfield(L, t, "GetLifetimeCulture");
    hks_pushnamedcclosure(L, lGetStaycationers, 0, "lGetStaycationers", 0);
    lua_setfield(L, t, "GetStaycationers");
    hks_pushnamedcclosure(L, lGetTouristsTo, 0, "lGetTouristsTo", 0);
    lua_setfield(L, t, "GetTouristsTo");
    hks_pushnamedcclosure(L, lGetTouristsFrom, 0, "lGetTouristsFrom", 0);
    lua_setfield(L, t, "GetTouristsFrom");
    hks_pushnamedcclosure(L, lGetTouristsFromTooltip, 0, "lGetTouristsFromTooltip", 0);
    lua_setfield(L, t, "GetTouristsFromTooltip");
    hks_pushnamedcclosure(L, lGetCurrentGovernment, 0, "lGetCurrentGovernment", 0);
    lua_setfield(L, t, "GetCurrentGovernment");
    hks_pushnamedcclosure(L, lIsInAnarchy, 0, "lIsInAnarchy", 0);
    lua_setfield(L, t, "IsInAnarchy");
    hks_pushnamedcclosure(L, lGetNumPolicySlots, 0, "lGetNumPolicySlots", 0);
    lua_setfield(L, t, "GetNumPolicySlots");
    hks_pushnamedcclosure(L, lGetNumPolicySlotsOpen, 0, "lGetNumPolicySlotsOpen", 0);
    lua_setfield(L, t, "GetNumPolicySlotsOpen");
    hks_pushnamedcclosure(L, lGetNumPoliciesUnlocked, 0, "lGetNumPoliciesUnlocked", 0);
    lua_setfield(L, t, "GetNumPoliciesUnlocked");
    hks_pushnamedcclosure(L, lGetExtraTradeRouteTourismModifier, 0, "lGetExtraTradeRouteTourismModifier", 0);
    lua_setfield(L, t, "GetExtraTradeRouteTourismModifier");
    hks_pushnamedcclosure(L, lGetSlotType, 0, "lGetSlotType", 0);
    lua_setfield(L, t, "GetSlotType");
    hks_pushnamedcclosure(L, lGetSlotPolicy, 0, "lGetSlotPolicy", 0);
    lua_setfield(L, t, "GetSlotPolicy");
    hks_pushnamedcclosure(L, lIsPolicyUnlocked, 0, "lIsPolicyUnlocked", 0);
    lua_setfield(L, t, "IsPolicyUnlocked");
    hks_pushnamedcclosure(L, lIsPolicyObsolete, 0, "lIsPolicyObsolete", 0);
    lua_setfield(L, t, "IsPolicyObsolete");
    hks_pushnamedcclosure(L, lIsPolicyActive, 0, "lIsPolicyActive", 0);
    lua_setfield(L, t, "IsPolicyActive");
    hks_pushnamedcclosure(L, lRequestEnactPolicy, 0, "lRequestEnactPolicy", 0);
    lua_setfield(L, t, "RequestEnactPolicy");
    hks_pushnamedcclosure(L, lRequestPolicyChanges, 0, "lRequestPolicyChanges", 0);
    lua_setfield(L, t, "RequestPolicyChanges");
    hks_pushnamedcclosure(L, lRequestClearSlot, 0, "lRequestClearSlot", 0);
    lua_setfield(L, t, "RequestClearSlot");
    hks_pushnamedcclosure(L, lGetEnactPolicyCost, 0, "lGetEnactPolicyCost", 0);
    lua_setfield(L, t, "GetEnactPolicyCost");
    hks_pushnamedcclosure(L, lCanSlotPolicy, 0, "lCanSlotPolicy", 0);
    lua_setfield(L, t, "CanSlotPolicy");
    hks_pushnamedcclosure(L, lIsGovernmentUnlocked, 0, "lIsGovernmentUnlocked", 0);
    lua_setfield(L, t, "IsGovernmentUnlocked");
    hks_pushnamedcclosure(L, lGetAnarchyTurns, 0, "lGetAnarchyTurns", 0);
    lua_setfield(L, t, "GetAnarchyTurns");
    hks_pushnamedcclosure(L, lGetAnarchyEndTurn, 0, "lGetAnarchyEndTurn", 0);
    lua_setfield(L, t, "GetAnarchyEndTurn");
    hks_pushnamedcclosure(L, lCanChangeGovernment, 0, "lCanChangeGovernment", 0);
    lua_setfield(L, t, "CanChangeGovernment");
    hks_pushnamedcclosure(L, lCanChangeGovernmentAtAll, 0, "lCanChangeGovernmentAtAll", 0);
    lua_setfield(L, t, "CanChangeGovernmentAtAll");
    hks_pushnamedcclosure(L, lRequestChangeGovernment, 0, "lRequestChangeGovernment", 0);
    lua_setfield(L, t, "RequestChangeGovernment");
    hks_pushnamedcclosure(L, lGetProgressingCivic, 0, "lGetProgressingCivic", 0);
    lua_setfield(L, t, "GetProgressingCivic");
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lGetTurnsToProgressCivic, 0, "lGetTurnsToProgressCivic", 0);
    lua_setfield(L, t, "GetTurnsToProgressCivic");
    hks_pushnamedcclosure(L, lHasCivic, 0, "lHasCivic", 0);
    lua_setfield(L, t, "HasCivic");
    hks_pushnamedcclosure(L, lGetCulturalProgress, 0, "lGetCulturalProgress", 0);
    lua_setfield(L, t, "GetCulturalProgress");
    hks_pushnamedcclosure(L, lGetCultureCost, 0, "lGetCultureCost", 0);
    lua_setfield(L, t, "GetCultureCost");
    hks_pushnamedcclosure(L, lGetCivicPath, 0, "lGetCivicPath", 0);
    lua_setfield(L, t, "GetCivicPath");
    hks_pushnamedcclosure(L, lGetCivicQueue, 0, "lGetCivicQueue", 0);
    lua_setfield(L, t, "GetCivicQueue");
    hks_pushnamedcclosure(L, lCanProgress, 0, "lCanProgress", 0);
    lua_setfield(L, t, "CanProgress");
    hks_pushnamedcclosure(L, lCanTriggerBoost, 0, "lCanTriggerBoost", 0);
    lua_setfield(L, t, "CanTriggerBoost");
    hks_pushnamedcclosure(L, lHasBoostBeenTriggered, 0, "lHasBoostBeenTriggered", 0);
    lua_setfield(L, t, "HasBoostBeenTriggered");
    hks_pushnamedcclosure(L, lCivicCompletedThisTurn, 0, "lCivicCompletedThisTurn", 0);
    lua_setfield(L, t, "CivicCompletedThisTurn");
    hks_pushnamedcclosure(L, lGetCivicCompletedThisTurn, 0, "lGetCivicCompletedThisTurn", 0);
    lua_setfield(L, t, "GetCivicCompletedThisTurn");
    hks_pushnamedcclosure(L, lCivicUnlocksGovernment, 0, "lCivicUnlocksGovernment", 0);
    lua_setfield(L, t, "CivicUnlocksGovernment");
    hks_pushnamedcclosure(L, lPolicyChangeMade, 0, "lPolicyChangeMade", 0);
    lua_setfield(L, t, "PolicyChangeMade");
    hks_pushnamedcclosure(L, lGovernmentChangeMade, 0, "lGovernmentChangeMade", 0);
    lua_setfield(L, t, "GovernmentChangeMade");
    hks_pushnamedcclosure(L, lGovernmentChangeConsidered, 0, "lGovernmentChangeConsidered", 0);
    lua_setfield(L, t, "GovernmentChangeConsidered");
    hks_pushnamedcclosure(L, lSetGovernmentChangeConsidered, 0, "lSetGovernmentChangeConsidered", 0);
    lua_setfield(L, t, "SetGovernmentChangeConsidered");
    hks_pushnamedcclosure(L, lGetCostToUnlockPolicies, 0, "lGetCostToUnlockPolicies", 0);
    lua_setfield(L, t, "GetCostToUnlockPolicies");
    hks_pushnamedcclosure(L, lGetFlatBonus, 0, "lGetFlatBonus", 0);
    lua_setfield(L, t, "GetFlatBonus");
    hks_pushnamedcclosure(L, lGetIncrementingBonus, 0, "lGetIncrementingBonus", 0);
    lua_setfield(L, t, "GetIncrementingBonus");
    hks_pushnamedcclosure(L, lGetIncrementingBonusInterval, 0, "lGetIncrementingBonusInterval", 0);
    lua_setfield(L, t, "GetIncrementingBonusInterval");
    hks_pushnamedcclosure(L, lGetIncrementingBonusIncrement, 0, "lGetIncrementingBonusIncrement", 0);
    lua_setfield(L, t, "GetIncrementingBonusIncrement");
    hks_pushnamedcclosure(L, lGetIncrementingBonusTurnsUntilNext, 0, "lGetIncrementingBonusTurnsUntilNext", 0);
    lua_setfield(L, t, "GetIncrementingBonusTurnsUntilNext");
    hks_pushnamedcclosure(L, lGetTouristsAt, 0, "lGetTouristsAt", 0);
    lua_setfield(L, t, "GetTouristsAt");
    hks_pushnamedcclosure(L, lGetTourismTooltipAt, 0, "lGetTourismTooltipAt", 0);
    lua_setfield(L, t, "GetTourismTooltipAt");
    hks_pushnamedcclosure(L, lGetTourismAt, 0, "lGetTourismAt", 0);
    lua_setfield(L, t, "GetTourismAt");
    hks_pushnamedcclosure(L, lIsDominantOver, 0, "lIsDominantOver", 0);
    lua_setfield(L, t, "IsDominantOver");
    hks_pushnamedcclosure(L, lGetAutoThemedBuilding, 0, "lGetAutoThemedBuilding", 0);
    lua_setfield(L, t, "GetAutoThemedBuilding");
    hks_pushnamedcclosure(L, lGetGreatWorksInCity, 0, "lGetGreatWorksInCity", 0);
    lua_setfield(L, t, "GetGreatWorksInCity");
    hks_pushnamedcclosure(L, lIsCivicRevealed, 0, "lIsCivicRevealed", 0);
    lua_setfield(L, t, "IsCivicRevealed");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a0d30
int32 IPlayerCulture::lCanProgress(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CanProgress);
}

// Linux XP2 RVA 0x27a0d40
int32 IPlayerCulture::lCanTriggerBoost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CanTriggerBoost);
}

// Linux XP2 RVA 0x27a0d60
int32 IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CivicCompletedThisTurn);
}

// Linux XP2 RVA 0x27a0d80
int32 IPlayerCulture::lCivicUnlocksGovernment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::CivicUnlocksGovernment);
}

// Linux XP2 RVA 0x27a0cf0
int32 IPlayerCulture::lGetAnarchyEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetAnarchyEndTurn);
}

// Linux XP2 RVA 0x27a0ce0
int32 IPlayerCulture::lGetAnarchyTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetAnarchyTurns);
}

// Linux XP2 RVA 0x27a0e60
int32 IPlayerCulture::lGetAutoThemedBuilding(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetAutoThemedBuilding);
}

// Linux XP2 RVA 0x27a0d70
int32 IPlayerCulture::lGetCivicCompletedThisTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCivicCompletedThisTurn);
}

// Linux XP2 RVA 0x27a0dd0
int32 IPlayerCulture::lGetCostToUnlockPolicies(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCostToUnlockPolicies);
}

// Linux XP2 RVA 0x27a0d10
int32 IPlayerCulture::lGetCulturalProgress(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCulturalProgress);
}

// Linux XP2 RVA 0x27a0d20
int32 IPlayerCulture::lGetCultureCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCultureCost);
}

// Linux XP2 RVA 0x27a0c20
int32 IPlayerCulture::lGetCultureYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCultureYield);
}

// Linux XP2 RVA 0x27a0c30
int32 IPlayerCulture::lGetCultureYieldToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCultureYieldToolTip);
}

// Linux XP2 RVA 0x27a0c80
int32 IPlayerCulture::lGetCurrentGovernment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetCurrentGovernment);
}

// Linux XP2 RVA 0x27a0cd0
int32 IPlayerCulture::lGetExtraTradeRouteTourismModifier(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetExtraTradeRouteTourismModifier);
}

// Linux XP2 RVA 0x27a0de0
int32 IPlayerCulture::lGetFlatBonus(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetFlatBonus);
}

// Linux XP2 RVA 0x27a0e10
int32 IPlayerCulture::lGetIncrementingBonusIncrement(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonusIncrement);
}

// Linux XP2 RVA 0x27a0df0
int32 IPlayerCulture::lGetIncrementingBonus(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonus);
}

// Linux XP2 RVA 0x27a0e00
int32 IPlayerCulture::lGetIncrementingBonusInterval(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonusInterval);
}

// Linux XP2 RVA 0x27a0e20
int32 IPlayerCulture::lGetIncrementingBonusTurnsUntilNext(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetIncrementingBonusTurnsUntilNext);
}

// Linux XP2 RVA 0x27a0c40
int32 IPlayerCulture::lGetLifetimeCulture(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetLifetimeCulture);
}

// Linux XP2 RVA 0x27a0cc0
int32 IPlayerCulture::lGetNumPoliciesUnlocked(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetNumPoliciesUnlocked);
}

// Linux XP2 RVA 0x27a0ca0
int32 IPlayerCulture::lGetNumPolicySlots(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetNumPolicySlots);
}

// Linux XP2 RVA 0x27a0cb0
int32 IPlayerCulture::lGetNumPolicySlotsOpen(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetNumPolicySlotsOpen);
}

// Linux XP2 RVA 0x27a0c50
int32 IPlayerCulture::lGetStaycationers(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetStaycationers);
}

// Linux XP2 RVA 0x27a0e40
int32 IPlayerCulture::lGetTourismAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTourismAt);
}

// Linux XP2 RVA 0x27a0e30
int32 IPlayerCulture::lGetTouristsAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTouristsAt);
}

// Linux XP2 RVA 0x27a0c70
int32 IPlayerCulture::lGetTouristsFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTouristsFrom);
}

// Linux XP2 RVA 0x27a0c60
int32 IPlayerCulture::lGetTouristsTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetTouristsTo);
}

// Linux XP2 RVA 0x27a0db0
int32 IPlayerCulture::lGovernmentChangeConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GovernmentChangeConsidered);
}

// Linux XP2 RVA 0x27a0da0
int32 IPlayerCulture::lGovernmentChangeMade(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GovernmentChangeMade);
}

// Linux XP2 RVA 0x27a0d50
int32 IPlayerCulture::lHasBoostBeenTriggered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::HasBoostBeenTriggered);
}

// Linux XP2 RVA 0x27a0d00
int32 IPlayerCulture::lHasCivic(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::HasCivic);
}

// Linux XP2 RVA 0x27a0c90
int32 IPlayerCulture::lIsInAnarchy(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::IsInAnarchy);
}

// Linux XP2 RVA 0x27a0d90
int32 IPlayerCulture::lPolicyChangeMade(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::PolicyChangeMade);
}

// Linux XP2 RVA 0x27a0dc0
int32 IPlayerCulture::lSetGovernmentChangeConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::SetGovernmentChangeConsidered);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a05f0
int32 IPlayerCulture::lCanChangeGovernmentAtAll(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->CanChangeGovernmentAtAll());
    return 1;
}

// Linux XP2 RVA 0x27a0680
int32 IPlayerCulture::lGetProgressingCivic(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetProgressingCivic());
    return 1;
}

// Linux XP2 RVA 0x27a06b0
int32 IPlayerCulture::lGetTurnsLeft(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTurnsLeft());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a0590
int32 IPlayerCulture::lCanChangeGovernment(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->CanChangeGovernment(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a04c0
int32 IPlayerCulture::lCanSlotPolicy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushboolean(L, instance->CanSlotPolicy(GameCore::HashID(typeHash), lua_tointeger(L, 3)));
    return 1;
}

// Linux XP2 RVA 0x27a0460
int32 IPlayerCulture::lGetEnactPolicyCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetEnactPolicyCost(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x279ff60
int32 IPlayerCulture::lGetSlotPolicy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, static_cast<int>(instance->GetSlotPolicy(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x279ff10
int32 IPlayerCulture::lGetSlotType(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, static_cast<int>(instance->GetSlotType(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0980
int32 IPlayerCulture::lGetTourismTooltipAt(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    Localization::String string;
    string = instance->GetTourismTooltipAt(value);
    lua_pushstring(L, string.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x279fe50
int32 IPlayerCulture::lGetTouristsFromTooltip(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    Localization::String string;
    string = instance->GetTouristsFromTooltip(static_cast<GameCore::PlayerTypes>(value));
    lua_pushstring(L, string.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x27a06e0
int32 IPlayerCulture::lGetTurnsToProgressCivic(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetTurnsLeft(static_cast<GameCore::CivicTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0530
int32 IPlayerCulture::lIsGovernmentUnlocked(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsGovernmentUnlocked(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0010
int32 IPlayerCulture::lIsPolicyObsolete(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsPolicyObsolete(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x279ffb0
int32 IPlayerCulture::lIsPolicyUnlocked(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsPolicyUnlocked(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0620
int32 IPlayerCulture::lRequestChangeGovernment(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->RequestChangeGovernment(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0410
int32 IPlayerCulture::lRequestClearSlot(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->RequestClearSlot(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x27a00d0
int32 IPlayerCulture::lRequestEnactPolicy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushboolean(L, instance->RequestEnactPolicy(GameCore::HashID(typeHash), lua_tointeger(L, 3)));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a08b0
int32 IPlayerCulture::lGetCivicQueue(lua_State * L) {
    eastl::vector<GameCore::CivicTypes, eastl::allocator> vector(GetInstance(L, 1, true)->GetResearchQueue());
    lua_createtable(L, vector.size(), 0);
    auto* begin2 = vector.begin();
    auto* end2 = vector.end();
    if (begin2 != end2) {
        GameCore::CivicTypes * it2 = begin2;
        int i2 = 1;
        do {
            lua_pushinteger(L, static_cast<int>(*it2));
            lua_rawseti(L, -2, i2);
            ++it2;
            ++i2;
        } while (end2 != &it2[1]);
        return 1;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
