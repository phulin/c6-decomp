#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IPlayerCulture.hpp"

namespace xp2::GameCore::Lua::XP1 {

class IPlayerCulture : private GameCore::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x2ceaad0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceab40
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2ceab80
    IPlayerCulture();
protected:
    // XP2 declaration 0x2ceaba0
    // DWARF: static int32 lGetPolicyToUnlock(lua_State * L);
    static int32_t lGetPolicyToUnlock(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua::XP1
