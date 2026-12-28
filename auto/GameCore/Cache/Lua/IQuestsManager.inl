#pragma once
#include "GameCore/Cache/Lua/IQuestsManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/Quests/Manager.hpp"
namespace GameCore::Cache::Lua {
inline const char * IQuestsManager::GetTypeName() { return "CacheQuestsManager"; }
}
namespace GameCore::Cache::Lua {
inline void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Quests::Manager::HasActiveQuestFromPlayer);
}
}
