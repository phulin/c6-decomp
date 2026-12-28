#pragma once
#include "GameCore/Lua/IPlayerDistricts.hpp"
namespace GameCore::Lua {
inline const char * IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }
}
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IPlayerDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
