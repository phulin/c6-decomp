#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerCulture : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">> {
public:
    // XP2 declaration 0x2cd6260
    static const char * GetTypeName();
    // XP2 declaration 0x2cd75d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7640
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7650
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cd7b30
    // DWARF: static int32 lSetProgressingCivic(lua_State * L);
    static int32_t lSetProgressingCivic(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd7c70
    IPlayerCulture();
protected:
    // XP2 declaration 0x2cd7c90
    // DWARF: static int32 lGetCultureYield(lua_State * L);
    static int32_t lGetCultureYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7ca0
    // DWARF: static int32 lChangeCurrentCulturalProgress(lua_State * L);
    static int32_t lChangeCurrentCulturalProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7cb0
    // DWARF: static int32 lSetCulturalProgress(lua_State * L);
    static int32_t lSetCulturalProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7cc0
    // DWARF: static int32 lGetCultureCost(lua_State * L);
    static int32_t lGetCultureCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7cd0
    // DWARF: static int32 lHasCivic(lua_State * L);
    static int32_t lHasCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7ce0
    // DWARF: static int32 lHasBoostBeenTriggered(lua_State * L);
    static int32_t lHasBoostBeenTriggered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7cf0
    // DWARF: static int32 lTriggerBoost(lua_State * L);
    static int32_t lTriggerBoost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d00
    // DWARF: static int32 lReverseBoost(lua_State * L);
    static int32_t lReverseBoost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d10
    // DWARF: static int32 lIsPolicyUnlocked(lua_State * L);
    static int32_t lIsPolicyUnlocked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d20
    // DWARF: static int32 lIsPolicyActive(lua_State * L);
    static int32_t lIsPolicyActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d30
    // DWARF: static int32 lGetSlotPolicy(lua_State * L);
    static int32_t lGetSlotPolicy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d40
    // DWARF: static int32 lClearPolicySlot(lua_State * L);
    static int32_t lClearPolicySlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d50
    // DWARF: static int32 lIsGovernmentUnlocked(lua_State * L);
    static int32_t lIsGovernmentUnlocked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d60
    // DWARF: static int32 lGetAnarchyTurns(lua_State * L);
    static int32_t lGetAnarchyTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d70
    // DWARF: static int32 lIsPolicyObsolete(lua_State * L);
    static int32_t lIsPolicyObsolete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d80
    // DWARF: static int32 lSetCivic(lua_State * L);
    static int32_t lSetCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7d90
    // DWARF: static int32 lUnlockGovernment(lua_State * L);
    static int32_t lUnlockGovernment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7da0
    // DWARF: static int32 lUnlockPolicy(lua_State * L);
    static int32_t lUnlockPolicy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7db0
    // DWARF: static int32 lGetProgressingCivic(lua_State * L);
    static int32_t lGetProgressingCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7dc0
    // DWARF: static int32 lGetTurnsLeftOnCurrentCivic(lua_State * L);
    static int32_t lGetTurnsLeftOnCurrentCivic(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7dd0
    // DWARF: static int32 lSetCurrentGovernment(lua_State * L);
    static int32_t lSetCurrentGovernment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7de0
    // DWARF: static int32 lCivicCompletedThisTurn(lua_State * L);
    static int32_t lCivicCompletedThisTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7df0
    // DWARF: static int32 lGetCivicCompletedThisTurn(lua_State * L);
    static int32_t lGetCivicCompletedThisTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7e00
    // DWARF: static int32 lSetCivicCompletedThisTurn(lua_State * L);
    static int32_t lSetCivicCompletedThisTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7e10
    // DWARF: static int32 lGetNumPolicySlots(lua_State * L);
    static int32_t lGetNumPolicySlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7e20
    // DWARF: static int32 lIsDominantOver(lua_State * L);
    static int32_t lIsDominantOver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd7e30
    // DWARF: static int32 lReset(lua_State * L);
    static int32_t lReset(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
