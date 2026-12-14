#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class ICities : public GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer> {
public:
    // XP2 declaration 0x2ca0cb0
    static GameCore::Map::CityContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca0cd0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca0d40
    static int32_t lIsCityInPlot(lua_State * L);
    // XP2 declaration 0x2ca0dc0
    static int32_t lGetCityInPlot(lua_State * L);
    // XP2 declaration 0x2ca0e50
    static int32_t lGetPlotPurchaseCity(lua_State * L);
    // XP2 declaration 0x2ca0ee0
    static int32_t lGetPlotWorkingCity(lua_State * L);
    // XP2 declaration 0x2ca0f70
    static int32_t lDestroyCity(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce94e0
    static const char* GetInstanceName() { return "Cities"; }
};

} // namespace GameCore::Lua
