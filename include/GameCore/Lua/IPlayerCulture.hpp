#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerCulture : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture> {
public:
    // Linux XP2 RVA 0x2cd6260
    static const char* GetTypeName() { return "PlayerCulture"; }
    // XP2 declaration 0x2cd75d0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cd7640
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cd7650
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd7b30
    static int32_t lSetProgressingCivic(lua_State * L);
public:
    // XP2 declaration 0x2cd7c70
    IPlayerCulture();
protected:
    // XP2 declaration 0x2cd7c90
    static int32_t lGetCultureYield(lua_State * L);
    // XP2 declaration 0x2cd7ca0
    static int32_t lChangeCurrentCulturalProgress(lua_State * L);
    // XP2 declaration 0x2cd7cb0
    static int32_t lSetCulturalProgress(lua_State * L);
    // XP2 declaration 0x2cd7cc0
    static int32_t lGetCultureCost(lua_State * L);
    // XP2 declaration 0x2cd7cd0
    static int32_t lHasCivic(lua_State * L);
    // XP2 declaration 0x2cd7ce0
    static int32_t lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x2cd7cf0
    static int32_t lTriggerBoost(lua_State * L);
    // XP2 declaration 0x2cd7d00
    static int32_t lReverseBoost(lua_State * L);
    // XP2 declaration 0x2cd7d10
    static int32_t lIsPolicyUnlocked(lua_State * L);
    // XP2 declaration 0x2cd7d20
    static int32_t lIsPolicyActive(lua_State * L);
    // XP2 declaration 0x2cd7d30
    static int32_t lGetSlotPolicy(lua_State * L);
    // XP2 declaration 0x2cd7d40
    static int32_t lClearPolicySlot(lua_State * L);
    // XP2 declaration 0x2cd7d50
    static int32_t lIsGovernmentUnlocked(lua_State * L);
    // XP2 declaration 0x2cd7d60
    static int32_t lGetAnarchyTurns(lua_State * L);
    // XP2 declaration 0x2cd7d70
    static int32_t lIsPolicyObsolete(lua_State * L);
    // XP2 declaration 0x2cd7d80
    static int32_t lSetCivic(lua_State * L);
    // XP2 declaration 0x2cd7d90
    static int32_t lUnlockGovernment(lua_State * L);
    // XP2 declaration 0x2cd7da0
    static int32_t lUnlockPolicy(lua_State * L);
    // XP2 declaration 0x2cd7db0
    static int32_t lGetProgressingCivic(lua_State * L);
    // XP2 declaration 0x2cd7dc0
    static int32_t lGetTurnsLeftOnCurrentCivic(lua_State * L);
    // XP2 declaration 0x2cd7dd0
    static int32_t lSetCurrentGovernment(lua_State * L);
    // XP2 declaration 0x2cd7de0
    static int32_t lCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x2cd7df0
    static int32_t lGetCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x2cd7e00
    static int32_t lSetCivicCompletedThisTurn(lua_State * L);
    // XP2 declaration 0x2cd7e10
    static int32_t lGetNumPolicySlots(lua_State * L);
    // XP2 declaration 0x2cd7e20
    static int32_t lIsDominantOver(lua_State * L);
    // XP2 declaration 0x2cd7e30
    static int32_t lReset(lua_State * L);
};

} // namespace GameCore::Lua
