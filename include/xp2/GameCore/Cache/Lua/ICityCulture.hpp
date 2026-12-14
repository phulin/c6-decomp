#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityCulture : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture">> {
public:
    // XP2 declaration 0x2773e80
    static const char * GetTypeName();
    // XP2 declaration 0x2779c60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779cd0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779ce0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2779e30
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2779e60
    ICityCulture();
protected:
    // XP2 declaration 0x2779e80
    // DWARF: static int32 lGetTurnsUntilExpansion(lua_State * L);
    static int32_t lGetTurnsUntilExpansion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779e90
    // DWARF: static int32 lGetNextPlotCultureCost(lua_State * L);
    static int32_t lGetNextPlotCultureCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779ea0
    // DWARF: static int32 lGetNextPlot(lua_State * L);
    static int32_t lGetNextPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779eb0
    // DWARF: static int32 lGetCurrentCulture(lua_State * L);
    static int32_t lGetCurrentCulture(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779ec0
    // DWARF: static int32 lGetCultureYield(lua_State * L);
    static int32_t lGetCultureYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2779ed0
    // DWARF: static int32 lGetTourism(lua_State * L);
    static int32_t lGetTourism(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
