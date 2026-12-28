#pragma once
#include "GameCore/Cache/Lua/IPlayerDistricts.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
