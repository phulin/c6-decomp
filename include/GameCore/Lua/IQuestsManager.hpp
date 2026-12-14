#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IQuestsManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager> {
public:
    // Linux XP2 RVA 0x2cb55d0
    static const char* GetTypeName() { return "QuestsManager"; }
    // XP2 declaration 0x2cdf600
    static void PushMethods(lua_State * L, int t);
    // Linux XP2 RVA 0x2cdf640
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cdf650
    static int32_t lHasActiveQuestFromPlayer(lua_State * L);
};

} // namespace GameCore::Lua
