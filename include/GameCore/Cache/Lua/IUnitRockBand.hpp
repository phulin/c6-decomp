#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitRockBand : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand> {
public:
    // XP2 declaration 0x27b43c0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27b4500
    static int32_t lGetUnit(lua_State * L);
    // XP2 declaration 0x27b4530
    static int32_t lGetActivationHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b4620
    static int32_t lGetAreaHighlightPlots(lua_State * L);
public:
    // Linux XP2 RVA 0x27b4710
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x27b4720
    static int32_t lGetRockBandLevel(lua_State * L);
    // XP2 declaration 0x27b4730
    static int32_t lIsMaxLevel(lua_State * L);
    // XP2 declaration 0x27b4740
    static int32_t lIsMaxPromotions(lua_State * L);
    // XP2 declaration 0x27b4750
    static int32_t lGetAlbumSales(lua_State * L);
public:
    // Linux XP2 RVA 0x27b48f0
    static const char* GetTypeName() { return "CacheUnitRockBand"; }
};

} // namespace GameCore::Cache::Lua
