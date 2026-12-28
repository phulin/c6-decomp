#pragma once
#include "GameCore/Cache/Lua/IInfluenceMap.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IInfluenceMap::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IInfluenceMap::GetTypeName() { return "CacheInfluenceMap"; }
}
