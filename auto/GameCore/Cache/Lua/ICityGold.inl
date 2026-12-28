#pragma once
#include "GameCore/Cache/Lua/ICityGold.hpp"
namespace GameCore::Cache::Lua {
inline const char * ICityGold::GetTypeName() { return "CacheCityGold"; }
}
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void ICityGold::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
