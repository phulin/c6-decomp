#pragma once

#include <cstddef>
#include <stdexcept>

// Lua 5.1 ABI subset. The engine's sugar for globals, pop and tostring
// corresponds to macros in the public API. No VM is linked by the simulator.
struct lua_State;
using lua_CFunction = int (*)(lua_State*);

extern "C" {
void lua_pushcclosure(lua_State*, lua_CFunction, int);
int lua_cpcall(lua_State*, lua_CFunction, void*);
int lua_checkstack(lua_State*, int);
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
void luaL_checktype(lua_State*, int, int);
void* lua_newuserdata(lua_State*, std::size_t);
int lua_getmetatable(lua_State*, int);
lua_CFunction lua_tocfunction(lua_State*, int);
int lua_isnumber(lua_State*, int);
int lua_next(lua_State*, int);
void lua_rawgeti(lua_State*, int, int);
std::size_t lua_objlen(lua_State*, int);
void lua_rawseti(lua_State*, int, int);
std::ptrdiff_t luaL_optinteger(lua_State*, int, std::ptrdiff_t);
std::ptrdiff_t luaL_checkinteger(lua_State*, int);
const char* luaL_checklstring(lua_State*, int, std::size_t*);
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
inline constexpr int userdata = 7;

// CCallWithErrorHandling is a host boundary. Keep the call protected and
// restore the stack before reporting an error to the embedding application.
void registerProtected(lua_State* L, lua_CFunction callback);

void setMethod(lua_State* L, int tableIndex, const char* field,
               lua_CFunction callback, int upvalues = 0);

void pushGlobalTable(lua_State* L, const char* name, int capacity = 0);
} // namespace GameCore::Lua::detail
