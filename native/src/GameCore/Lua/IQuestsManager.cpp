#include "GameCore/Lua/IQuestsManager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55d0
const char * IQuestsManager::GetTypeName() { return "QuestsManager"; }

// Linux XP2 RVA 0x2cdf640
void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdf600
void IQuestsManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lHasActiveQuestFromPlayer, 0, "lHasActiveQuestFromPlayer", 0);
    lua_setfield(L, t, "HasActiveQuestFromPlayer");
}

} // namespace GameCore::Lua
