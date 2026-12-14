#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnitRockBand : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand">> {
public:
    // XP2 declaration 0x27b43c0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27b4500
    // DWARF: static int32 lGetUnit(lua_State * L);
    static int32_t lGetUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4530
    // DWARF: static int32 lGetActivationHighlightPlots(lua_State * L);
    static int32_t lGetActivationHighlightPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4620
    // DWARF: static int32 lGetAreaHighlightPlots(lua_State * L);
    static int32_t lGetAreaHighlightPlots(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b4710
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27b4720
    // DWARF: static int32 lGetRockBandLevel(lua_State * L);
    static int32_t lGetRockBandLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4730
    // DWARF: static int32 lIsMaxLevel(lua_State * L);
    static int32_t lIsMaxLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4740
    // DWARF: static int32 lIsMaxPromotions(lua_State * L);
    static int32_t lIsMaxPromotions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4750
    // DWARF: static int32 lGetAlbumSales(lua_State * L);
    static int32_t lGetAlbumSales(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b48f0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
