#pragma once
#include "GameCore/Cache/Lua/IMapPlotUnitList.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IMapPlotUnitList::GetTypeName() { return "CachePlotUnitList"; }
}
namespace GameCore::Cache::Lua {
inline void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
