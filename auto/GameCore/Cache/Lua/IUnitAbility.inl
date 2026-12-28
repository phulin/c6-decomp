#pragma once
#include "GameCore/Cache/Lua/IUnitAbility.hpp"
namespace GameCore::Cache::Lua {
inline const char * IUnitAbility::GetTypeName() { return "CacheUnitAbility"; }
}
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
