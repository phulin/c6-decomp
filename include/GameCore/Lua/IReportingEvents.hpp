#pragma once

#include "GameCore/Lua/api.hpp"
#include "xp2/types.hpp"

namespace GameCore::Lua {

class IReportingEvents {
public:
    // XP2 declaration 0x2d3e8e0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2d3e8f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2d3e9b0
    static int32_t lSend(lua_State * L);
    // XP2 declaration 0x2d3eb60
    static int32_t lSendLuaEvent(lua_State * L);
};

} // namespace GameCore::Lua
