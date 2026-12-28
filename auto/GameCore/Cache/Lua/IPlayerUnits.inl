#pragma once
#include "GameCore/Cache/Lua/IPlayerUnits.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IPlayerUnits::GetTypeName() { return "CachePlayerUnits"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
