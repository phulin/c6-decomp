#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerStats.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813fe0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_IPlayerStats.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_IPlayerStats.cpp"),
            19, 51, 0) IPlayerStats());
    }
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

// Linux XP2 RVA 0x2814170
int32 IPlayerStats::lGetDiplomaticVictoryPoints(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetDiplomaticVictoryPoints().Value().AsInt());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2

#ifdef _MSC_VER

namespace GameCore::Cache::Lua::XP2 {

int32 IPlayerStats::lGetDiplomaticVictoryPointsTooltip(lua_State* L) {
    auto* stats = GetInstance(L, 1, true);
    std::string text;
    stats->GetDiplomaticVictoryPoints().GenerateToolTip(0, text);
    lua_pushstring(L, text.c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
#endif
