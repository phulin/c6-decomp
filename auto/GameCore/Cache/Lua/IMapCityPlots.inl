#pragma once
#include "GameCore/Cache/Lua/IMapCityPlots.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IMapCityPlots::GetTypeName() { return "CityPlots"; }
}
namespace GameCore::Cache::Lua {
inline void IMapCityPlots::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
