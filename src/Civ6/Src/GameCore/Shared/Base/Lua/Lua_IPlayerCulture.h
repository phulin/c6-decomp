#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Culture; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerCulture : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture> {
public:
    // XP2 declaration 0x2cd75d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd7650
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd7640
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6260
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd7c90
    static int32 lGetCultureYield(lua_State * L);
    // XP2 declaration 0x2cd7ca0
    static int32 lChangeCurrentCulturalProgress(lua_State * L);
    // XP2 declaration 0x2cd7cb0
    static int32 lSetCulturalProgress(lua_State * L);
    // XP2 declaration 0x2cd7cc0
    static int32 lGetCultureCost(lua_State * L);
    // XP2 declaration 0x2cd7cd0
    static int32 lHasCivic(lua_State * L);
    // XP2 declaration 0x2cd7ce0
    static int32 lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x2cd7cf0
    static int32 lTriggerBoost(lua_State * L);
    // XP2 declaration 0x2cd7d00
    static int32 lReverseBoost(lua_State * L);
    // XP2 declaration 0x2cd7d10
    static int32 lIsPolicyUnlocked(lua_State * L);
    // XP2 declaration 0x2cd7d20
    static int32 lIsPolicyActive(lua_State * L);
    // XP2 declaration 0x2cd7d30
    static int32 lGetSlotPolicy(lua_State * L);
    // XP2 declaration 0x2cd7d40
    static int32 lClearPolicySlot(lua_State * L);
    // XP2 declaration 0x2cd7d50
    static int32 lIsGovernmentUnlocked(lua_State * L);
    // XP2 declaration 0x2cd7d60
    static int32 lGetAnarchyTurns(lua_State * L);
    // XP2 declaration 0x2cd7d70
    static int32 lIsPolicyObsolete(lua_State * L);
    // XP2 declaration 0x2cd7d80
    static int32 lSetCivic(lua_State * L);
    // XP2 declaration 0x2cd7d90
    static int32 lUnlockGovernment(lua_State * L);
    // XP2 declaration 0x2cd7da0
    static int32 lUnlockPolicy(lua_State * L);
    // XP2 declaration 0x2cd7db0
    static int32 lGetProgressingCivic(lua_State * L);
    // XP2 declaration 0x2cd7b30
    static int32 lSetProgressingCivic(lua_State * L);
    // XP2 declaration 0x2cd7dc0
    static int32 lGetTurnsLeftOnCurrentCivic(lua_State * L);
    // XP2 declaration 0x2cd7dd0
    static int32 lSetCurrentGovernment(lua_State * L);
    // XP2 declaration 0x2cd7de0
    static int32 lCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x2cd7df0
    static int32 lGetCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x2cd7e00
    static int32 lSetCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x2cd7e10
    static int32 lGetNumPolicySlots(lua_State * L);
    // XP2 declaration 0x2cd7e20
    static int32 lIsDominantOver(lua_State * L);
    // XP2 declaration 0x2cd7e30
    static int32 lReset(lua_State * L);
};

} // namespace GameCore::Lua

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
