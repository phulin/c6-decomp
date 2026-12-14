#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IAiCityBuild : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild> {
public:
    // XP2 declaration 0x276d0b0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x276d120
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x276d130
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x276d1d0
    static int32_t lGetImprovementRecommendations(lua_State * L);
    // XP2 declaration 0x276d1f0
    static int32_t lGetImprovementRecommendationsForBuilder(lua_State * L);
    // XP2 declaration 0x276d420
    static int32_t lGetBuildRecommendations(lua_State * L);
public:
    // XP2 declaration 0x276d530
    IAiCityBuild();
    // Linux XP2 RVA 0x276dc50
    static const char* GetTypeName() { return "CacheAiCityBuild"; }
};

} // namespace GameCore::Cache::Lua
