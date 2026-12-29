#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCulture.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Lua {
inline void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lIsDominantOver(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::IsDominantOver);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetNumPolicySlots(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetNumPolicySlots);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lReset(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::Reset);
}
}
namespace GameCore::Lua {
inline const char * IPlayerCulture::GetTypeName() { return "PlayerCulture"; }
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    return BasicLuaMethod(L, &Player::Culture::CivicCompletedThisTurn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lChangeCurrentCulturalProgress(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::ChangeCurrentCulturalProgress);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetCultureCost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::GetCultureCost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lHasCivic(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::HasCivic);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lHasBoostBeenTriggered(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::HasBoostBeenTriggered);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lTriggerBoost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::TriggerBoost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lReverseBoost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::ReverseBoost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lSetCivic(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::SetCivic);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetCultureYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetCultureYield);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lSetCulturalProgress(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::SetCulturalProgress);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lIsPolicyUnlocked(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsPolicyUnlocked);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lIsPolicyActive(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsPolicyActive);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetSlotPolicy(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetSlotPolicy);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lClearPolicySlot(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::ClearPolicySlot);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lIsGovernmentUnlocked(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsGovernmentUnlocked);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetAnarchyTurns(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetAnarchyTurns);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lIsPolicyObsolete(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsPolicyObsolete);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lUnlockGovernment(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::UnlockGovernment);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lUnlockPolicy(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::UnlockPolicy);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetProgressingCivic(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetProgressingCivic);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetTurnsLeftOnCurrentCivic(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetTurnsLeftOnCurrentCivic);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lSetCurrentGovernment(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::SetCurrentGovernment);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lGetCivicCompletedThisTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetCivicCompletedThisTurn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerCulture::lSetCivicCompletedThisTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::SetCivicCompletedThisTurn);
}
}
