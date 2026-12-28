#include "GameCore/Lua/IQuestsManager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IQuestsManager.cpp.h"

namespace GameCore::Lua {



// Linux XP2 RVA 0x2cdf640
void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdf600
void IQuestsManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lHasActiveQuestFromPlayer, 0, "lHasActiveQuestFromPlayer", 0);
    lua_setfield(L, t, "HasActiveQuestFromPlayer");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf650
int32 IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Quests::Manager::HasActiveQuestFromPlayer);
}

} // namespace GameCore::Lua
