#pragma once
#include "GameCore/Lua/IWorldBuilderCityManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IWorldBuilderCityManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IWorldBuilderCityManager::GetTypeName() { return "WorldBuilderCityManager"; }
}
