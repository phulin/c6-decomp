#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Map/UnitContainer.inl"
#include "Types/Vector.hpp"
#include "Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Lua/IUnits.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IUnits.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce6870
void IUnits::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lAreUnitsInPlot, "AreUnitsInPlot");
    RegisterMethod(L, lAreUnitsInPlotLayerID, "AreUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitCountInPlot, "GetUnitCountInPlot");
    RegisterMethod(L, lGetUnitCountInPlotLayerID, "GetUnitCountInPlotLayerID");
    RegisterMethod(L, lGetUnitByIndexInPlot, "GetUnitByIndexInPlot");
    RegisterMethod(L, lGetUnitsInPlot, "GetUnitsInPlot");
    RegisterMethod(L, lGetUnitsInPlotLayerID, "GetUnitsInPlotLayerID");
}



} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce6910
int32 IUnits::lAreUnitsInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    lua_pushboolean(L, GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr) && GameCore::Context::Globals::GetMap()->GetUnits().GetUnitCount(plotCoord) > 0);
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce6a60
int32 IUnits::lGetUnitCountInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    lua_pushinteger(L, (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr) ? GameCore::Context::Globals::GetMap()->GetUnits().GetUnitCount(plotCoord) : 0));
    return 1;
}

} // namespace GameCore::Lua
