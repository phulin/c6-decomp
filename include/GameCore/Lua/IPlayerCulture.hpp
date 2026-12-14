#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerCulture : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture> {
public:
    // Linux XP2 RVA 0x2cd6260
    static const char* GetTypeName() { return "PlayerCulture"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cd7640
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    static int PolicyToUnlock(lua_State*, GameCore::Player::Culture*, int building);
    static int32_t lSetProgressingCivic(lua_State * L);
public:
    IPlayerCulture();
protected:
    static int32_t lGetCultureYield(lua_State * L);
    static int32_t lChangeCurrentCulturalProgress(lua_State * L);
    static int32_t lSetCulturalProgress(lua_State * L);
    static int32_t lGetCultureCost(lua_State * L);
    static int32_t lHasCivic(lua_State * L);
    static int32_t lHasBoostBeenTriggered(lua_State * L);
    static int32_t lTriggerBoost(lua_State * L);
    static int32_t lReverseBoost(lua_State * L);
    static int32_t lIsPolicyUnlocked(lua_State * L);
    static int32_t lIsPolicyActive(lua_State * L);
    static int32_t lGetSlotPolicy(lua_State * L);
    static int32_t lClearPolicySlot(lua_State * L);
    static int32_t lIsGovernmentUnlocked(lua_State * L);
    static int32_t lGetAnarchyTurns(lua_State * L);
    static int32_t lIsPolicyObsolete(lua_State * L);
    static int32_t lSetCivic(lua_State * L);
    static int32_t lUnlockGovernment(lua_State * L);
    static int32_t lUnlockPolicy(lua_State * L);
    static int32_t lGetProgressingCivic(lua_State * L);
    static int32_t lGetTurnsLeftOnCurrentCivic(lua_State * L);
    static int32_t lSetCurrentGovernment(lua_State * L);
    static int32_t lCivicCompletedThisTurn(lua_State * L);
    static int32_t lGetCivicCompletedThisTurn(lua_State * L);
    static int32_t lSetCivicCompletedThisTurn(lua_State * L);
    static int32_t lGetNumPolicySlots(lua_State * L);
    static int32_t lIsDominantOver(lua_State * L);
    static int32_t lReset(lua_State * L);
};

} // namespace GameCore::Lua
