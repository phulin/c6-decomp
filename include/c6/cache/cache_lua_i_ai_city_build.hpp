#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IAiCityBuild
namespace GameCore::Cache::Lua {
class IAiCityBuild : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild> {
public:
    // XP2 declaration 0x276d530
    IAiCityBuild();
    // XP2 declaration 0x276d0b0
    static void Register(lua_State * L);
    // XP2 declaration 0x276d130
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x276d120
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x276dc50
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x276d1d0
    static int32 lGetImprovementRecommendations(lua_State * L);
    // XP2 declaration 0x276d1f0
    static int32 lGetImprovementRecommendationsForBuilder(lua_State * L);
    // XP2 declaration 0x276d420
    static int32 lGetBuildRecommendations(lua_State * L);
};
}
#endif // XP2 scaffold
