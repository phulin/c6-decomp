#include "GameCore/Cache/Lua/ICalendar.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27703a0
void ICalendar::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x27703b0
int ICalendar::pRegister(lua_State* L) {
    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -1);
    lua_setglobal(L, "Calendar");
    hks_pushnamedcclosure(L, lMakeYearStr, 0, "lMakeYearStr", 0);
    lua_setfield(L, -2, "MakeYearStr");
    hks_pushnamedcclosure(L, lMakeDateStr, 0, "lMakeDateStr", 0);
    lua_setfield(L, -2, "MakeDateStr");
    hks_pushnamedcclosure(L, lGetTurnYearForGame, 0, "lGetTurnYearForGame", 0);
    lua_setfield(L, -2, "GetTurnYearForGame");
    hks_pushnamedcclosure(L, lGetTurnMonthForGame, 0, "lGetTurnMonthForGame", 0);
    lua_setfield(L, -2, "GetTurnMonthForGame");
    lua_pop(L, 1);
    return 0;
}

} // namespace GameCore::Cache::Lua
