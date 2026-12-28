#pragma once
#include "GameCore/Lua/IQuestsManager.hpp"
namespace GameCore::Lua {
inline const char * IQuestsManager::GetTypeName() { return "QuestsManager"; }
}
#include "lua_State.hpp"
#include "GameCore/Quests/Manager.hpp"
namespace GameCore::Lua {
inline void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Quests::Manager::HasActiveQuestFromPlayer);
}
}
