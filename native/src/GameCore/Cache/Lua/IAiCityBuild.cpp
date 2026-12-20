#include "GameCore/Cache/Lua/IAiCityBuild.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276d120
void IAiCityBuild::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276dc50
const char * IAiCityBuild::GetTypeName() { return "CacheAiCityBuild"; }

// Linux XP2 RVA 0x276d0b0
void IAiCityBuild::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IAiCityBuild>();
}

// Linux XP2 RVA 0x276d130
void IAiCityBuild::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetImprovementRecommendations, 0, "lGetImprovementRecommendations", 0);
    lua_setfield(L, t, "GetImprovementRecommendations");
    hks_pushnamedcclosure(L, lGetImprovementRecommendationsForBuilder, 0, "lGetImprovementRecommendationsForBuilder", 0);
    lua_setfield(L, t, "GetImprovementRecommendationsForBuilder");
    hks_pushnamedcclosure(L, lGetBuildRecommendations, 0, "lGetBuildRecommendations", 0);
    lua_setfield(L, t, "GetBuildRecommendations");
}

} // namespace GameCore::Cache::Lua
