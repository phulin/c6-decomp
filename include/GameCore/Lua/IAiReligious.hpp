#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IAiReligious : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious> {
public:
    // XP2 declaration 0x2ca0310
    static void PushMethods(lua_State * L, int t);
    // Linux XP2 RVA 0x2ca0350
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ca0360
    static int32_t lSetFavoredReligion(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca04f0
    static const char* GetTypeName() { return "AiReligious"; }
};

} // namespace GameCore::Lua
