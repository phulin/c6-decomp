#pragma once
#include "GameCore/Cache/Lua/IPlayerCities.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IPlayerCities::GetTypeName() { return "CachePlayerCities"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
