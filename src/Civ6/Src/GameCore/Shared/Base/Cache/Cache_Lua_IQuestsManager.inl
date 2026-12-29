#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IQuestsManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Quests_Manager.h"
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
