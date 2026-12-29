#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapCityPlots.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IMapCityPlots::GetTypeName() { return "CityPlots"; }
}
namespace GameCore::Cache::Lua {
inline void IMapCityPlots::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
