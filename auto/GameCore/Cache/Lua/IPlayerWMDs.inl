#pragma once
#include "GameCore/Cache/Lua/IPlayerWMDs.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IPlayerWMDs::GetTypeName() { return "CachePlayerWMDs"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
