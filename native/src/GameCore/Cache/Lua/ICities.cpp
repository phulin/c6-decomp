#include "GameCore/Cache/Lua/ICities.hpp"
#include "GameCore/Cache/Map/CityContainer.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27709b0
void ICities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetCityInPlot, "GetCityInPlot");
    RegisterMethod(L, lGetPlotPurchaseCity, "GetPlotPurchaseCity");
    RegisterMethod(L, lGetPlotWorkingCity, "GetPlotWorkingCity");
}

// Linux XP2 RVA 0x2770fb0
const char * ICities::GetInstanceName() { return "Cities"; }

} // namespace GameCore::Cache::Lua
