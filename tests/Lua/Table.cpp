#include "Lua/Table.hpp"
#include "GameCore/Lua/API.hpp"
#include <stdexcept>

void checkLuaTable(lua_State* L) {
    static_assert(sizeof(Lua::Table) == 16 && sizeof(Lua::Table::iterator) == 40);
    auto check = [](bool ok) { if (!ok) throw std::logic_error("Lua registry or iterator mismatch"); };
    const int base = lua_gettop(L);
    lua_pushinteger(L, 47);
    Lua::Table invalid(L, -1);
    check(invalid.begin() == invalid.end() && Lua::Value().GetAs<int>() == 0);
    lua_createtable(L, 2, 0);
    Lua::Table table(L, -1), alias(L, -1);
    check(table.begin() == table.end() && table.end() != invalid.end());
    lua_pushnumber(L, -4.75);
    lua_rawseti(L, -2, 1);
    lua_pushstring(L, "31");
    lua_rawseti(L, -2, 2);
    lua_settop(L, base + 1);
    {
        auto it = table.begin();
        auto copy = it;
        auto snapshot = it->second;
        check(it == alias.begin() && it != table.end() && it->first.GetAs<int>() == 1);
        check(it->second.GetAs<int>() == -4 && &++it == &it && it != copy);
        check(it->first.GetAs<int>() == 2 && static_cast<int>(it->second) == 31);
        check(copy->second.GetAs<int>() == -4 && ++it == table.end());
        check(it->first.GetAs<int>() == 0 && it->second.GetAs<int>() == 0);
        copy = it;
        check(copy == it && snapshot.GetAs<int>() == -4 && ++it == table.end());
    }
    check(lua_gettop(L) == base + 1 && lua_tointeger(L, -1) == 47);
    lua_settop(L, base);
}
