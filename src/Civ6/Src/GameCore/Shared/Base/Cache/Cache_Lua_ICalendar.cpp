#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICalendar.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27705c0
int32 ICalendar::lMakeDateStr(lua_State * L) {
    GameCore::EraTypes result;
    const auto value = lua_tointeger(L, 1);
    const auto value2 = luaL_optinteger(L, 2, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetCalendarType()));
    const auto value3 = luaL_optinteger(L, 3, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetGameSpeedType()));
    const auto startEra = GameCore::Context::Globals::GetConfiguration()->GetStartEra();
    if (lua_gettop(L) >= 4) {
        result = static_cast<GameCore::EraTypes>((lua_isnumber(L, 4) != 0 ? lua_tointeger(L, 4) : static_cast<HksInteger>(startEra)));
    } else {
        result = startEra;
    }
    Localization::String string;
    GameCore::Game::Calendar::MakeDateStr(string, value, static_cast<GameCore::CalendarTypes>(value2), static_cast<GameCore::GameSpeedTypes>(value3), result, false);
    lua_pushstring(L, string.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x27704b0
int32 ICalendar::lMakeYearStr(lua_State * L) {
    GameCore::EraTypes result;
    const auto value = lua_tointeger(L, 1);
    const auto value2 = luaL_optinteger(L, 2, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetCalendarType()));
    const auto value3 = luaL_optinteger(L, 3, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetGameSpeedType()));
    const auto startEra = GameCore::Context::Globals::GetConfiguration()->GetStartEra();
    if (lua_gettop(L) >= 4) {
        result = static_cast<GameCore::EraTypes>((lua_isnumber(L, 4) != 0 ? lua_tointeger(L, 4) : static_cast<HksInteger>(startEra)));
    } else {
        result = startEra;
    }
    Localization::String string;
    GameCore::Game::Calendar::MakeYearStr(string, value, static_cast<GameCore::CalendarTypes>(value2), static_cast<GameCore::GameSpeedTypes>(value3), result, false);
    lua_pushstring(L, string.toUTF8());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2770790
int32 ICalendar::lGetTurnMonthForGame(lua_State * L) {
    GameCore::EraTypes result;
    const auto value = lua_tointeger(L, 1);
    const auto value2 = luaL_optinteger(L, 2, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetCalendarType()));
    const auto value3 = luaL_optinteger(L, 3, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetGameSpeedType()));
    const auto startEra = GameCore::Context::Globals::GetConfiguration()->GetStartEra();
    if (lua_gettop(L) >= 4) {
        result = static_cast<GameCore::EraTypes>((lua_isnumber(L, 4) != 0 ? lua_tointeger(L, 4) : static_cast<HksInteger>(startEra)));
    } else {
        result = startEra;
    }
    lua_pushinteger(L, GameCore::Game::Calendar::GetTurnMonthForGame(value, static_cast<GameCore::CalendarTypes>(value2), static_cast<GameCore::GameSpeedTypes>(value3), result));
    return 1;
}

// Linux XP2 RVA 0x27706d0
int32 ICalendar::lGetTurnYearForGame(lua_State * L) {
    GameCore::EraTypes result;
    const auto value = lua_tointeger(L, 1);
    const auto value2 = luaL_optinteger(L, 2, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetCalendarType()));
    const auto value3 = luaL_optinteger(L, 3, static_cast<int>(GameCore::Context::Globals::GetConfiguration()->GetGameSpeedType()));
    const auto startEra = GameCore::Context::Globals::GetConfiguration()->GetStartEra();
    if (lua_gettop(L) >= 4) {
        result = static_cast<GameCore::EraTypes>((lua_isnumber(L, 4) != 0 ? lua_tointeger(L, 4) : static_cast<HksInteger>(startEra)));
    } else {
        result = startEra;
    }
    lua_pushinteger(L, GameCore::Game::Calendar::GetTurnYearForGame(value, static_cast<GameCore::CalendarTypes>(value2), static_cast<GameCore::GameSpeedTypes>(value3), result));
    return 1;
}

} // namespace GameCore::Cache::Lua
