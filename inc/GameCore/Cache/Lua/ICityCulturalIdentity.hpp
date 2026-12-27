#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City { class CulturalIdentity; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class ICityCulturalIdentity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity> {
public:
    // XP2 declaration 0x2776a90
    static void Register(lua_State * L);
    // XP2 declaration 0x2776b10
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2776b00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2779b40
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27793a0
    static int32 lGetLoyalty(lua_State * L);
    // XP2 declaration 0x27793b0
    static int32 lGetMaxLoyalty(lua_State * L);
    // XP2 declaration 0x27793c0
    static int32 lGetLoyaltyPerTurn(lua_State * L);
    // XP2 declaration 0x27793d0
    static int32 lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L);
    // XP2 declaration 0x2776dc0
    static int32 lGetLoyaltyPerTurnStatus(lua_State * L);
    // XP2 declaration 0x2776e10
    static int32 lGetPlayerIdentitiesInCity(lua_State * L);
    // XP2 declaration 0x2776f50
    static int32 lGetCityIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777130
    static int32 lGetGovernorIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777290
    static int32 lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2777b60
    static int32 lGetIdentitySourcesDetailedBreakdown(lua_State * L);
    // XP2 declaration 0x27793e0
    static int32 lGetPotentialTransferPlayer(lua_State * L);
    // XP2 declaration 0x27793f0
    static int32 lGetConversionOutcome(lua_State * L);
    // XP2 declaration 0x2779400
    static int32 lGetTurnsToConversion(lua_State * L);
    // XP2 declaration 0x2779410
    static int32 lIsAlwaysFullyLoyal(lua_State * L);
    // XP2 declaration 0x2779420
    static int32 lGetLoyaltyLevel(lua_State * L);
};

} // namespace GameCore::Cache::Lua
