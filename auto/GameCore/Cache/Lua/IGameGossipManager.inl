#pragma once
#include "GameCore/Cache/Lua/IGameGossipManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGameGossipManager::GetTypeName() { return "CacheGameGossipManager"; }
}
namespace GameCore::Cache::Lua {
inline void IGameGossipManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
