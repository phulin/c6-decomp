#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICityCulturalIdentity.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280fc00
void ICityCulturalIdentity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_ICityCulturalIdentity.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_ICityCulturalIdentity.cpp"),
            24, 51, 0) ICityCulturalIdentity());
    }
}

// Linux XP2 RVA 0x280fc70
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

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280ff20
int32 ICityCulturalIdentity::lGetIdentitySourcesBreakdown(lua_State* L) {
    return IdentitySources(L, *GetInstance(L, 1, true), false, true);
}

// Linux XP2 RVA 0x2810830
int32 ICityCulturalIdentity::lGetIdentitySourcesDetailedBreakdown(lua_State* L) {
    return IdentitySources(L, *GetInstance(L, 1, true), true, true);
}

} // namespace GameCore::Cache::Lua::XP2
