#pragma once

#include <cstddef>

// Lua 5.1 ABI subset. The engine's sugar for globals, pop and tostring
// corresponds to macros in the public API. No VM is linked by the simulator.
struct lua_State;
using lua_CFunction = int (*)(lua_State*);

extern "C" {
int lua_gettop(lua_State*);
void lua_settop(lua_State*, int);
void lua_remove(lua_State*, int);
void lua_pushvalue(lua_State*, int);
void lua_pushnil(lua_State*);
void lua_pushboolean(lua_State*, int);
void lua_pushinteger(lua_State*, std::ptrdiff_t);
void lua_pushnumber(lua_State*, double);
void lua_pushstring(lua_State*, const char*);
void lua_pushlightuserdata(lua_State*, void*);
int lua_type(lua_State*, int);
int lua_isstring(lua_State*, int);
const char* lua_tolstring(lua_State*, int, std::size_t*);
void* lua_touserdata(lua_State*, int);
int lua_toboolean(lua_State*, int);
std::ptrdiff_t lua_tointeger(lua_State*, int);
double lua_tonumber(lua_State*, int);
void lua_createtable(lua_State*, int, int);
void lua_getfield(lua_State*, int, const char*);
void lua_setfield(lua_State*, int, const char*);
void lua_rawget(lua_State*, int);
void lua_rawset(lua_State*, int);
int lua_setmetatable(lua_State*, int);
int luaL_error(lua_State*, const char*, ...);
}

namespace GameCore::Lua::detail {
inline constexpr int globals = -10002;
inline constexpr int nil = 0;
inline constexpr int lightUserdata = 2;
inline constexpr int table = 5;

inline void pushGlobalTable(lua_State* L, const char* name) {
    lua_getfield(L, globals, name);
    if (lua_type(L, -1) == nil) {
        lua_settop(L, -2);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setfield(L, globals, name);
    }
}
} // namespace GameCore::Lua::detail
