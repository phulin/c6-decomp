#pragma once
#include "GameCore/Lua/IMapPlotUnitList.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline const char * IMapPlotUnitList::GetTypeName() { return "PlotUnitList"; }
}
namespace GameCore::Lua {
inline void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
