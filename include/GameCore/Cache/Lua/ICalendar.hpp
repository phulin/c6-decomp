#pragma once

#include "GameCore/Lua/api.hpp"
#include "xp2/types.hpp"

namespace GameCore::Cache::Lua {

class ICalendar {
public:
    // XP2 declaration 0x27703a0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x27703b0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27704b0
    static int32_t lMakeYearStr(lua_State * L);
    // XP2 declaration 0x27705c0
    static int32_t lMakeDateStr(lua_State * L);
    // XP2 declaration 0x27706d0
    static int32_t lGetTurnYearForGame(lua_State * L);
    // XP2 declaration 0x2770790
    static int32_t lGetTurnMonthForGame(lua_State * L);
};

} // namespace GameCore::Cache::Lua
