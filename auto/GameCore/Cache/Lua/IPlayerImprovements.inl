#pragma once
#include "GameCore/Cache/Lua/IPlayerImprovements.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IPlayerImprovements::GetTypeName() { return "CachePlayerImprovements"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerImprovements::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
