#pragma once
#include "GameCore/Cache/Lua/IGameHistoryManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IGameHistoryManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IGameHistoryManager::GetTypeName() { return "CacheGameHistoryManager"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGameHistoryManager::lGetMomentCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::History::Manager::GetMomentCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameHistoryManager::lGetMomentType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::History::Manager::GetMomentType);
}
}
