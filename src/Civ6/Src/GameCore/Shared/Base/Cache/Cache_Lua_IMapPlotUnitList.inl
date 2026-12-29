#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IMapPlotUnitList::GetTypeName() { return "CachePlotUnitList"; }
}
namespace GameCore::Cache::Lua {
inline void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
