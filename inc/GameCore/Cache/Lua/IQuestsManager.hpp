#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Quests { class Manager; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IQuestsManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager> {
public:
    // XP2 declaration 0x27aae20
    static void Register(lua_State * L);
    // XP2 declaration 0x27aaea0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27aae90
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b200
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27ab190
    static int32 lHasActiveQuestFromPlayer(lua_State * L);
    // XP2 declaration 0x27aaf60
    static int32 lGetActiveQuestName(lua_State * L);
    // XP2 declaration 0x27ab010
    static int32 lGetActiveQuestDescription(lua_State * L);
    // XP2 declaration 0x27ab0c0
    static int32 lGetActiveQuestReward(lua_State * L);
};

} // namespace GameCore::Cache::Lua
