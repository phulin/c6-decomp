#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCulture.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerCulture::GetTypeName() { return "CachePlayerCulture"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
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
