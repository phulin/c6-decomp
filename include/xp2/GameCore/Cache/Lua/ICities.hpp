#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICities : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer">> {
public:
    // XP2 declaration 0x2770920
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2770990
    // DWARF: static GameCore::Cache::Map::CityContainer * GetInstance(lua_State *, int);
    static GameCore::Cache::Map::CityContainer * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x27709b0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2770a00
    // DWARF: static int32 lGetCityInPlot(lua_State * L);
    static int32_t lGetCityInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2770ac0
    // DWARF: static int32 lGetPlotPurchaseCity(lua_State * L);
    static int32_t lGetPlotPurchaseCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2770b50
    // DWARF: static int32 lGetPlotWorkingCity(lua_State * L);
    static int32_t lGetPlotWorkingCity(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2770be0
    ICities();
    // XP2 declaration 0x2770fb0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
