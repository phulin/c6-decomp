#pragma once
#include "GameCore/Lua/IWorldBuilderModManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline const char * IWorldBuilderModManager::GetTypeName() { return "WorldBuilderModManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderModManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
