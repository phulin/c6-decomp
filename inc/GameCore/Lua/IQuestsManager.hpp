#pragma once

#include "Libraries.hpp"

namespace GameCore::Quests { class Manager; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IQuestsManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager> {
public:
    // XP2 declaration 0x2cdf600
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdf640
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdf650
    static int32 lHasActiveQuestFromPlayer(lua_State * L);
};

} // namespace GameCore::Lua
