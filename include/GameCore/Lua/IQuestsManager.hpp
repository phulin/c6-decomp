#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IQuestsManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
    static void HandleMissingInstance(lua_State* L);
protected:
    // XP2 declaration 0x2cdf650
    static int32_t lHasActiveQuestFromPlayer(lua_State * L);
};

} // namespace GameCore::Lua
