#pragma once
#include "GameCore/Lua/IWorldBuilderPlayerManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline const char * IWorldBuilderPlayerManager::GetTypeName() { return "WorldBuilderPlayerManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderPlayerManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
