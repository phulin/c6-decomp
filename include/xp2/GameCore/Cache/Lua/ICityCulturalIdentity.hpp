#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityCulturalIdentity : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">> {
public:
    // XP2 declaration 0x2776a90
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776b00
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776b10
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2776dc0
    // DWARF: static int32 lGetLoyaltyPerTurnStatus(lua_State * L);
    static int32_t lGetLoyaltyPerTurnStatus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776e10
    // DWARF: static int32 lGetPlayerIdentitiesInCity(lua_State * L);
    static int32_t lGetPlayerIdentitiesInCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776f50
    // DWARF: static int32 lGetCityIdentityPressures(lua_State * L);
    static int32_t lGetCityIdentityPressures(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2777130
    // DWARF: static int32 lGetGovernorIdentityPressures(lua_State * L);
    static int32_t lGetGovernorIdentityPressures(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2777290
    // DWARF: static int32 lGetIdentitySourcesBreakdown(lua_State * L);
    static int32_t lGetIdentitySourcesBreakdown(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2777b60
    // DWARF: static int32 lGetIdentitySourcesDetailedBreakdown(lua_State * L);
    static int32_t lGetIdentitySourcesDetailedBreakdown(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2779380
    ICityCulturalIdentity();
protected:
    // XP2 declaration 0x27793a0
    // DWARF: static int32 lGetLoyalty(lua_State * L);
    static int32_t lGetLoyalty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27793b0
    // DWARF: static int32 lGetMaxLoyalty(lua_State * L);
    static int32_t lGetMaxLoyalty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27793c0
    // DWARF: static int32 lGetLoyaltyPerTurn(lua_State * L);
    static int32_t lGetLoyaltyPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27793d0
    // DWARF: static int32 lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L);
    static int32_t lGetLoyaltyPerTurnFromIdentityPressureRatio(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27793e0
    // DWARF: static int32 lGetPotentialTransferPlayer(lua_State * L);
    static int32_t lGetPotentialTransferPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27793f0
    // DWARF: static int32 lGetConversionOutcome(lua_State * L);
    static int32_t lGetConversionOutcome(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779400
    // DWARF: static int32 lGetTurnsToConversion(lua_State * L);
    static int32_t lGetTurnsToConversion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779410
    // DWARF: static int32 lIsAlwaysFullyLoyal(lua_State * L);
    static int32_t lIsAlwaysFullyLoyal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779420
    // DWARF: static int32 lGetLoyaltyLevel(lua_State * L);
    static int32_t lGetLoyaltyLevel(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2779b40
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
