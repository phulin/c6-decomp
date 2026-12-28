#pragma once
#include "GameCore/Cache/Lua/IPlayerVisibility.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IPlayerVisibility::GetTypeName() { return "CachePlayerVisibility"; }
}
