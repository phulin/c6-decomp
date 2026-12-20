#include "GameCore/Cache/Lua/XP2/IPlayerStats.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813fe0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerStats>();
}

// Linux XP2 RVA 0x2814050
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerStats::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetDiplomaticVictoryPoints, 0, "lGetDiplomaticVictoryPoints", 0);
    lua_setfield(L, t, "GetDiplomaticVictoryPoints");
    hks_pushnamedcclosure(L, lGetDiplomaticVictoryPointsTooltip, 0, "lGetDiplomaticVictoryPointsTooltip", 0);
    lua_setfield(L, t, "GetDiplomaticVictoryPointsTooltip");
    hks_pushnamedcclosure(L, lGetScienceVictoryPoints, 0, "lGetScienceVictoryPoints", 0);
    lua_setfield(L, t, "GetScienceVictoryPoints");
    hks_pushnamedcclosure(L, lGetScienceVictoryPointsPerTurn, 0, "lGetScienceVictoryPointsPerTurn", 0);
    lua_setfield(L, t, "GetScienceVictoryPointsPerTurn");
    hks_pushnamedcclosure(L, lGetScienceVictoryPointsTotalNeeded, 0, "lGetScienceVictoryPointsTotalNeeded", 0);
    lua_setfield(L, t, "GetScienceVictoryPointsTotalNeeded");
    hks_pushnamedcclosure(L, lGetHasRevivedPlayer, 0, "lGetHasRevivedPlayer", 0);
    lua_setfield(L, t, "GetHasRevivedPlayer");
}

} // namespace GameCore::Cache::Lua::XP2
