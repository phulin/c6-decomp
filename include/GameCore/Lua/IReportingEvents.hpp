#pragma once

#include "GameCore/Lua/API.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Lua {

class IReportingEvents {
public:
    static void Register(lua_State * L);
protected:
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2d3e9b0
    static int32_t lSend(lua_State * L);
    // XP2 declaration 0x2d3eb60
    static int32_t lSendLuaEvent(lua_State * L);
};

} // namespace GameCore::Lua
