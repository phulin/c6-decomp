#pragma once
#include "GameCore/Cache/Lua/IGameNationalParks.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGameNationalParks::GetTypeName() { return "CacheGameNationalParks"; }
}
namespace GameCore::Cache::Lua {
inline void IGameNationalParks::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
