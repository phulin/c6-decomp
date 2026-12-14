#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"

namespace GameCore::Lua::XP1 {

class IPlayerCulture : private GameCore::Lua::IPlayerCulture {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
    IPlayerCulture();
protected:
    // XP2 declaration 0x2ceaba0
    static int32_t lGetPolicyToUnlock(lua_State * L);
};

} // namespace GameCore::Lua::XP1
