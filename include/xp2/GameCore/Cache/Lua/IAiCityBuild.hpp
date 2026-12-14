#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IAiCityBuild : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild">> {
public:
    // XP2 declaration 0x276d0b0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276d120
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276d130
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x276d1d0
    // DWARF: static int32 lGetImprovementRecommendations(lua_State * L);
    static int32_t lGetImprovementRecommendations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276d1f0
    // DWARF: static int32 lGetImprovementRecommendationsForBuilder(lua_State * L);
    static int32_t lGetImprovementRecommendationsForBuilder(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276d420
    // DWARF: static int32 lGetBuildRecommendations(lua_State * L);
    static int32_t lGetBuildRecommendations(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276d530
    IAiCityBuild();
    // XP2 declaration 0x276dc50
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
