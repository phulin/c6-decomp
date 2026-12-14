#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua {

class IReportingEvents {
public:
    // XP2 declaration 0x2d3e8e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2d3e8f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3e9b0
    // DWARF: static int32 lSend(lua_State * L);
    static int32_t lSend(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3eb60
    // DWARF: static int32 lSendLuaEvent(lua_State * L);
    static int32_t lSendLuaEvent(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
