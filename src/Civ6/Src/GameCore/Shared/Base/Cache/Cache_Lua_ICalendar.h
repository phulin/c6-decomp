#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICalendar {
public:
    // XP2 declaration 0x27703a0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x27703b0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27704b0
    static int32 lMakeYearStr(lua_State * L);
    // XP2 declaration 0x27705c0
    static int32 lMakeDateStr(lua_State * L);
    // XP2 declaration 0x27706d0
    static int32 lGetTurnYearForGame(lua_State * L);
    // XP2 declaration 0x2770790
    static int32 lGetTurnMonthForGame(lua_State * L);
};

} // namespace GameCore::Cache::Lua
