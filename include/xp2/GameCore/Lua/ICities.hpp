#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class ICities : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::ICities, GameCore::Map::CityContainer">> {
public:
    // XP2 declaration 0x2ca0cb0
    // DWARF: static GameCore::Map::CityContainer * GetInstance(lua_State *, int);
    static GameCore::Map::CityContainer * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ca0cd0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca0d40
    // DWARF: static int32 lIsCityInPlot(lua_State * L);
    static int32_t lIsCityInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0dc0
    // DWARF: static int32 lGetCityInPlot(lua_State * L);
    static int32_t lGetCityInPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0e50
    // DWARF: static int32 lGetPlotPurchaseCity(lua_State * L);
    static int32_t lGetPlotPurchaseCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0ee0
    // DWARF: static int32 lGetPlotWorkingCity(lua_State * L);
    static int32_t lGetPlotWorkingCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca0f70
    // DWARF: static int32 lDestroyCity(lua_State * L);
    static int32_t lDestroyCity(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce94e0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
