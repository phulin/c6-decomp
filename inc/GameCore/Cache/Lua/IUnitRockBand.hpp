#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Unit { class RockBand; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitRockBand : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand> {
public:
    // XP2 declaration 0x27b43c0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27b4710
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27b48f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27b4500
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x27b4720
    static int32 lGetRockBandLevel(lua_State * L);
    // XP2 declaration 0x27b4750
    static int32 lGetAlbumSales(lua_State * L);
    // XP2 declaration 0x27b4730
    static int32 lIsMaxLevel(lua_State * L);
    // XP2 declaration 0x27b4740
    static int32 lIsMaxPromotions(lua_State * L);
    // XP2 declaration 0x27b4530
    static int32 lGetActivationHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b4620
    static int32 lGetAreaHighlightPlots(lua_State * L);
};

} // namespace GameCore::Cache::Lua
