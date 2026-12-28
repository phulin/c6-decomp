#pragma once
#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGameDiplomacy::GetTypeName() { return "CacheGameDiplomacy"; }
}
namespace GameCore::Cache::Lua {
inline void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
