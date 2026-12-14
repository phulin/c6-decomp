#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICities : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer> {
public:
    // XP2 declaration 0x2770920
    static void Register(lua_State * L);
    // XP2 declaration 0x2770990
    static GameCore::Cache::Map::CityContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x27709b0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2770a00
    static int32_t lGetCityInPlot(lua_State * L);
    // XP2 declaration 0x2770ac0
    static int32_t lGetPlotPurchaseCity(lua_State * L);
    // XP2 declaration 0x2770b50
    static int32_t lGetPlotWorkingCity(lua_State * L);
public:
    // XP2 declaration 0x2770be0
    ICities();
    // Linux XP2 RVA 0x2770fb0
    static const char* GetInstanceName() { return "Cities"; }
};

} // namespace GameCore::Cache::Lua
