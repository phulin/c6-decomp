#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class CityContainer; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICities : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer> {
public:
    // XP2 declaration 0x2770920
    static void Register(lua_State * L);
    // XP2 declaration 0x2770fb0
    static const char * GetInstanceName();
    // XP2 declaration 0x2770990
    static GameCore::Cache::Map::CityContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x27709b0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2770a00
    static int32 lGetCityInPlot(lua_State * L);
    // XP2 declaration 0x2770ac0
    static int32 lGetPlotPurchaseCity(lua_State * L);
    // XP2 declaration 0x2770b50
    static int32 lGetPlotWorkingCity(lua_State * L);
};

inline const char * ICities::GetInstanceName() { return "Cities"; }
}
