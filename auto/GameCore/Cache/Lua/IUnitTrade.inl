#pragma once
#include "GameCore/Cache/Lua/IUnitTrade.hpp"
namespace GameCore::Cache::Lua {
inline const char * IUnitTrade::GetTypeName() { return "CacheUnitTrade"; }
}
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IUnitTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
