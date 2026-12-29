#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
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
