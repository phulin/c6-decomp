#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IQuestsManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IQuestsManager, GameCore::Quests::Manager">> {
public:
    // XP2 declaration 0x2cb55d0
    static const char * GetTypeName();
    // XP2 declaration 0x2cdf600
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2cdf640
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cdf650
    // DWARF: static int32 lHasActiveQuestFromPlayer(lua_State * L);
    static int32_t lHasActiveQuestFromPlayer(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
