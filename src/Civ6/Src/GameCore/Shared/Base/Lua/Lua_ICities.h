#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class CityContainer; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICities : public GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer> {
public:
    // XP2 declaration 0x2ce94e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ca0cb0
    static GameCore::Map::CityContainer * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca0cd0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ca0d40
    static int32 lIsCityInPlot(lua_State * L);
    // XP2 declaration 0x2ca0dc0
    static int32 lGetCityInPlot(lua_State * L);
    // XP2 declaration 0x2ca0e50
    static int32 lGetPlotPurchaseCity(lua_State * L);
    // XP2 declaration 0x2ca0ee0
    static int32 lGetPlotWorkingCity(lua_State * L);
    // XP2 declaration 0x2ca0f70
    static int32 lDestroyCity(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * ICities::GetInstanceName() { return "Cities"; }
}
