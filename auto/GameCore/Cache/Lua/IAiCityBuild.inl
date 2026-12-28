#pragma once
#include "GameCore/Cache/Lua/IAiCityBuild.hpp"
namespace GameCore::Cache::Lua {
inline const char * IAiCityBuild::GetTypeName() { return "CacheAiCityBuild"; }
}
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IAiCityBuild::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
