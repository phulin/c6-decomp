#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IQuestsManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager> {
public:
    // Linux XP2 RVA 0x278b200
    static const char* GetTypeName() { return "CacheQuestsManager"; }
    // XP2 declaration 0x27aae20
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27aae90
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27aaea0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27aaf60
    static int32_t lGetActiveQuestName(lua_State * L);
    // XP2 declaration 0x27ab010
    static int32_t lGetActiveQuestDescription(lua_State * L);
    // XP2 declaration 0x27ab0c0
    static int32_t lGetActiveQuestReward(lua_State * L);
public:
    // XP2 declaration 0x27ab170
    IQuestsManager();
protected:
    // XP2 declaration 0x27ab190
    static int32_t lHasActiveQuestFromPlayer(lua_State * L);
};

} // namespace GameCore::Cache::Lua
