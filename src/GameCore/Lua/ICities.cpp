#include "GameCore/Lua/ICities.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/ICities.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0cd0
void ICities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lIsCityInPlot, "IsCityInPlot");
    RegisterMethod(L, lGetCityInPlot, "GetCityInPlot");
    RegisterMethod(L, lGetPlotPurchaseCity, "GetPlotPurchaseCity");
    RegisterMethod(L, lGetPlotWorkingCity, "GetPlotWorkingCity");
    RegisterMethod(L, lDestroyCity, "DestroyCity");
}

// Linux XP2 RVA 0x2ce94e0
const char * ICities::GetInstanceName() { return "Cities"; }

} // namespace GameCore::Lua
