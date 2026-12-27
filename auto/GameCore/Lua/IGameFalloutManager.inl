#pragma once
#include "GameCore/Lua/IGameFalloutManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IGameFalloutManager::GetTypeName() { return "GameFalloutManager"; }
}
