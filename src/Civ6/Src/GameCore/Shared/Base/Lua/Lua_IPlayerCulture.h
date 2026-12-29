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
