#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IQuestsManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager">> {
public:
    // XP2 declaration 0x278b200
    static const char * GetTypeName();
    // XP2 declaration 0x27aae20
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aae90
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aaea0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27aaf60
    // DWARF: static int32 lGetActiveQuestName(lua_State * L);
    static int32_t lGetActiveQuestName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ab010
    // DWARF: static int32 lGetActiveQuestDescription(lua_State * L);
    static int32_t lGetActiveQuestDescription(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ab0c0
    // DWARF: static int32 lGetActiveQuestReward(lua_State * L);
    static int32_t lGetActiveQuestReward(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27ab170
    IQuestsManager();
protected:
    // XP2 declaration 0x27ab190
    // DWARF: static int32 lHasActiveQuestFromPlayer(lua_State * L);
    static int32_t lHasActiveQuestFromPlayer(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
