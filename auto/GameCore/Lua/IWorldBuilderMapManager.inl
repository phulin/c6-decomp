#pragma once
#include "GameCore/Lua/IWorldBuilderMapManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline const char * IWorldBuilderMapManager::GetTypeName() { return "WorldBuilderMapManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderMapManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
