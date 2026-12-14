#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICalendar {
public:
    // XP2 declaration 0x27703a0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27703b0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27704b0
    // DWARF: static int32 lMakeYearStr(lua_State * L);
    static int32_t lMakeYearStr(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27705c0
    // DWARF: static int32 lMakeDateStr(lua_State * L);
    static int32_t lMakeDateStr(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27706d0
    // DWARF: static int32 lGetTurnYearForGame(lua_State * L);
    static int32_t lGetTurnYearForGame(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2770790
    // DWARF: static int32 lGetTurnMonthForGame(lua_State * L);
    static int32_t lGetTurnMonthForGame(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
