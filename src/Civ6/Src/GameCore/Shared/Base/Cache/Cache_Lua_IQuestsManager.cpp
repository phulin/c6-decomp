#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IQuestsManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Quests_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aae20
void IQuestsManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IQuestsManager.cpp)", "Shared/Base/Cache/Cache_Lua_IQuestsManager.cpp"),
            25, 51, 0) IQuestsManager());
    }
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

#ifdef _MSC_VER

namespace GameCore::Cache::Lua {

int32 IQuestsManager::lGetActiveQuestName(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto actor = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto from = static_cast<PlayerTypes>(lua_tointeger(L, 3));
    const auto quest = static_cast<QuestTypes>(lua_tointeger(L, 4));
    const auto text = manager->GetActiveQuestName(actor, from, quest);
    lua_pushstring(L, text.c_str());
    return 1;
}

int32 IQuestsManager::lGetActiveQuestDescription(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto actor = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto from = static_cast<PlayerTypes>(lua_tointeger(L, 3));
    const auto quest = static_cast<QuestTypes>(lua_tointeger(L, 4));
    const auto text = manager->GetActiveQuestDescription(actor, from, quest);
    lua_pushstring(L, text.c_str());
    return 1;
}

int32 IQuestsManager::lGetActiveQuestReward(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto actor = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto from = static_cast<PlayerTypes>(lua_tointeger(L, 3));
    const auto quest = static_cast<QuestTypes>(lua_tointeger(L, 4));
    const auto text = manager->GetActiveQuestReward(actor, from, quest);
    lua_pushstring(L, text.c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aae90
void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
