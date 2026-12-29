#pragma once

#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlotUnitList.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IMapPlotUnitList::GetTypeName() { return "PlotUnitList"; }
}
namespace GameCore::Lua {
inline void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
