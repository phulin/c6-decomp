#pragma once
#include "GameCore/Cache/Lua/IGameFalloutManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
namespace GameCore::Cache::Lua {
inline void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IGameFalloutManager::GetTypeName() { return "CacheGameFalloutManager"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGameFalloutManager::lGetFalloutDamageOverride(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Fallout::Manager::GetFalloutDamageOverride);
}
}
