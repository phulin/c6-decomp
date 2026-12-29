#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IQuestsManager.h"
namespace GameCore::Lua {
inline const char * IQuestsManager::GetTypeName() { return "QuestsManager"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
namespace GameCore::Lua {
inline void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Quests::Manager::HasActiveQuestFromPlayer);
}
}
