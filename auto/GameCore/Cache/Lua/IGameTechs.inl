#pragma once
#include "GameCore/Cache/Lua/IGameTechs.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGameTechs::GetTypeName() { return "CacheGameTechs"; }
}
namespace GameCore::Cache::Lua {
inline void IGameTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
