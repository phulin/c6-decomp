#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0d40
int32 ICities::lIsCityInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    lua_pushboolean(L, GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr) && GameCore::Context::Globals::GetMap()->GetCities().GetCity(plotCoord).IsValid());
    return 1;
}

} // namespace GameCore::Lua
