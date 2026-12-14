#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityCulturalIdentity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity> {
public:
    // XP2 declaration 0x2776a90
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2776b00
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2776b10
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2776dc0
    static int32_t lGetLoyaltyPerTurnStatus(lua_State * L);
    // XP2 declaration 0x2776e10
    static int32_t lGetPlayerIdentitiesInCity(lua_State * L);
    // XP2 declaration 0x2776f50
    static int32_t lGetCityIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777130
    static int32_t lGetGovernorIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777290
    static int32_t lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2777b60
    static int32_t lGetIdentitySourcesDetailedBreakdown(lua_State * L);
public:
    // XP2 declaration 0x2779380
    ICityCulturalIdentity();
protected:
    // XP2 declaration 0x27793a0
    static int32_t lGetLoyalty(lua_State * L);
    // XP2 declaration 0x27793b0
    static int32_t lGetMaxLoyalty(lua_State * L);
    // XP2 declaration 0x27793c0
    static int32_t lGetLoyaltyPerTurn(lua_State * L);
    // XP2 declaration 0x27793d0
    static int32_t lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L);
    // XP2 declaration 0x27793e0
    static int32_t lGetPotentialTransferPlayer(lua_State * L);
    // XP2 declaration 0x27793f0
    static int32_t lGetConversionOutcome(lua_State * L);
    // XP2 declaration 0x2779400
    static int32_t lGetTurnsToConversion(lua_State * L);
    // XP2 declaration 0x2779410
    static int32_t lIsAlwaysFullyLoyal(lua_State * L);
    // XP2 declaration 0x2779420
    static int32_t lGetLoyaltyLevel(lua_State * L);
public:
    // Linux XP2 RVA 0x2779b40
    static const char* GetTypeName() { return "CacheCityCulturalIdentity"; }
};

} // namespace GameCore::Cache::Lua
