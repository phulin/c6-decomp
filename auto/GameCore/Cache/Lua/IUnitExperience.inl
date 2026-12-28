#pragma once
#include "GameCore/Cache/Lua/IUnitExperience.hpp"
namespace GameCore::Cache::Lua {
inline const char * IUnitExperience::GetTypeName() { return "CacheUnitExperience"; }
}
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
