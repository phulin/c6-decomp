#include "GameCore/Cache/Lua/IQuestsManager.hpp"
#include "GameCore/Cache/Quests/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b200
const char * IQuestsManager::GetTypeName() { return "CacheQuestsManager"; }

// Linux XP2 RVA 0x27aae90
void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27aae20
void IQuestsManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IQuestsManager>();
}

// Linux XP2 RVA 0x27aaea0
void IQuestsManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lHasActiveQuestFromPlayer, 0, "lHasActiveQuestFromPlayer", 0);
    lua_setfield(L, t, "HasActiveQuestFromPlayer");
    hks_pushnamedcclosure(L, lGetActiveQuestName, 0, "lGetActiveQuestName", 0);
    lua_setfield(L, t, "GetActiveQuestName");
    hks_pushnamedcclosure(L, lGetActiveQuestDescription, 0, "lGetActiveQuestDescription", 0);
    lua_setfield(L, t, "GetActiveQuestDescription");
    hks_pushnamedcclosure(L, lGetActiveQuestReward, 0, "lGetActiveQuestReward", 0);
    lua_setfield(L, t, "GetActiveQuestReward");
}

} // namespace GameCore::Cache::Lua
