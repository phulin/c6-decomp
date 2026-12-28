#pragma once
#include "GameCore/Cache/Lua/IWorldCongress.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IWorldCongress::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IWorldCongress::GetTypeName() { return "CacheCongressManager"; }
}
