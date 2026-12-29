#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IReportingEvents {
public:
    // XP2 declaration 0x2d3e8e0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2d3e8f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2d3e9b0
    static int32 lSend(lua_State * L);
    // XP2 declaration 0x2d3eb60
    static int32 lSendLuaEvent(lua_State * L);
};

} // namespace GameCore::Lua
