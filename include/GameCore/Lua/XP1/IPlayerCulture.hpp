#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"

namespace GameCore::Lua::XP1 {

class IPlayerCulture : private GameCore::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x2ceaad0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceab40
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ceab80
    IPlayerCulture();
protected:
    // XP2 declaration 0x2ceaba0
    static int32_t lGetPolicyToUnlock(lua_State * L);
};

} // namespace GameCore::Lua::XP1
