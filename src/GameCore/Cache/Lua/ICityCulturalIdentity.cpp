#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/ICityCulturalIdentity.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2776b00
void ICityCulturalIdentity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2779b40
const char * ICityCulturalIdentity::GetTypeName() { return "CacheCityCulturalIdentity"; }

// Linux XP2 RVA 0x2776a90
void ICityCulturalIdentity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.cpp",
            31, 51, 0) ICityCulturalIdentity());
    }
}

// Linux XP2 RVA 0x2776b10
void ICityCulturalIdentity::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetLoyalty, 0, "lGetLoyalty", 0);
    lua_setfield(L, t, "GetLoyalty");
    hks_pushnamedcclosure(L, lGetMaxLoyalty, 0, "lGetMaxLoyalty", 0);
    lua_setfield(L, t, "GetMaxLoyalty");
    hks_pushnamedcclosure(L, lGetLoyaltyPerTurn, 0, "lGetLoyaltyPerTurn", 0);
    lua_setfield(L, t, "GetLoyaltyPerTurn");
    hks_pushnamedcclosure(L, lGetLoyaltyPerTurnFromIdentityPressureRatio, 0, "lGetLoyaltyPerTurnFromIdentityPressureRatio", 0);
    lua_setfield(L, t, "GetLoyaltyPerTurnFromIdentityPressureRatio");
    hks_pushnamedcclosure(L, lGetLoyaltyPerTurnStatus, 0, "lGetLoyaltyPerTurnStatus", 0);
    lua_setfield(L, t, "GetLoyaltyPerTurnStatus");
    hks_pushnamedcclosure(L, lGetPlayerIdentitiesInCity, 0, "lGetPlayerIdentitiesInCity", 0);
    lua_setfield(L, t, "GetPlayerIdentitiesInCity");
    hks_pushnamedcclosure(L, lGetCityIdentityPressures, 0, "lGetCityIdentityPressures", 0);
    lua_setfield(L, t, "GetCityIdentityPressures");
    hks_pushnamedcclosure(L, lGetGovernorIdentityPressures, 0, "lGetGovernorIdentityPressures", 0);
    lua_setfield(L, t, "GetGovernorIdentityPressures");
    hks_pushnamedcclosure(L, lGetIdentitySourcesBreakdown, 0, "lGetIdentitySourcesBreakdown", 0);
    lua_setfield(L, t, "GetIdentitySourcesBreakdown");
    hks_pushnamedcclosure(L, lGetIdentitySourcesDetailedBreakdown, 0, "lGetIdentitySourcesDetailedBreakdown", 0);
    lua_setfield(L, t, "GetIdentitySourcesDetailedBreakdown");
    hks_pushnamedcclosure(L, lGetPotentialTransferPlayer, 0, "lGetPotentialTransferPlayer", 0);
    lua_setfield(L, t, "GetPotentialTransferPlayer");
    hks_pushnamedcclosure(L, lGetConversionOutcome, 0, "lGetConversionOutcome", 0);
    lua_setfield(L, t, "GetConversionOutcome");
    hks_pushnamedcclosure(L, lGetTurnsToConversion, 0, "lGetTurnsToConversion", 0);
    lua_setfield(L, t, "GetTurnsToConversion");
    hks_pushnamedcclosure(L, lIsAlwaysFullyLoyal, 0, "lIsAlwaysFullyLoyal", 0);
    lua_setfield(L, t, "IsAlwaysFullyLoyal");
    hks_pushnamedcclosure(L, lGetLoyaltyLevel, 0, "lGetLoyaltyLevel", 0);
    lua_setfield(L, t, "GetLoyaltyLevel");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27793f0
int32 ICityCulturalIdentity::lGetConversionOutcome(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetConversionOutcome);
}

// Linux XP2 RVA 0x27793a0
int32 ICityCulturalIdentity::lGetLoyalty(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyalty);
}

// Linux XP2 RVA 0x2779420
int32 ICityCulturalIdentity::lGetLoyaltyLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyLevel);
}

// Linux XP2 RVA 0x27793c0
int32 ICityCulturalIdentity::lGetLoyaltyPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurn);
}

// Linux XP2 RVA 0x27793d0
int32 ICityCulturalIdentity::lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio);
}

// Linux XP2 RVA 0x27793b0
int32 ICityCulturalIdentity::lGetMaxLoyalty(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetMaxLoyalty);
}

// Linux XP2 RVA 0x27793e0
int32 ICityCulturalIdentity::lGetPotentialTransferPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetPotentialTransferPlayer);
}

// Linux XP2 RVA 0x2779400
int32 ICityCulturalIdentity::lGetTurnsToConversion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetTurnsToConversion);
}

// Linux XP2 RVA 0x2779410
int32 ICityCulturalIdentity::lIsAlwaysFullyLoyal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::IsAlwaysFullyLoyal);
}

} // namespace GameCore::Cache::Lua
