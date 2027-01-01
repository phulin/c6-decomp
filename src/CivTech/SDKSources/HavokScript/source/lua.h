#pragma once

#include <cstddef>

#ifdef _MSC_VER
#define HKS_FORCEINLINE __forceinline
#else
#define HKS_FORCEINLINE inline __attribute__((always_inline))
#endif
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.h"

enum HksType { LUA_TNONE = -1, LUA_TNIL = 0, LUA_TBOOLEAN = 1, LUA_TLIGHTUSERDATA = 2, LUA_TNUMBER = 3, LUA_TSTRING = 4, LUA_TTABLE = 5, LUA_TFUNCTION = 6, LUA_TUSERDATA = 7, LUA_TTHREAD = 8, LUA_TUI64 = 11, LUA_TSTRUCT = 12, };

enum GCOperations { LUA_GCSTOP = 0, LUA_GCRESTART = 1, LUA_GCCOLLECT = 2, LUA_GCCOUNT = 3, LUA_GCCOUNTB = 4, LUA_GCSTEP = 5, LUA_GCSETPAUSE = 6, LUA_GCSETSTEPMUL = 7, LUA_GCCYCLES = 8, };

// XP2's C++ Lua entry points, including calls supplied by the host.
int lua_gc(lua_State*, int, int);
inline int lua_gettop(lua_State*);
inline void lua_settop(lua_State*, int);
inline void lua_remove(lua_State*, int);
inline void lua_pop(lua_State*, int);
inline void lua_pushvalue(lua_State*, int);
inline void lua_pushnil(lua_State*);
inline void lua_pushboolean(lua_State*, int);
inline void lua_pushinteger(lua_State*, lua_Integer);
inline void lua_pushnumber(lua_State*, lua_Number);
inline void lua_pushstring(lua_State*, const char*);
inline void lua_pushlightuserdata(lua_State*, void*);
inline int lua_type(lua_State*, int);
inline int lua_isfunction(lua_State*, int);
inline int lua_isnil(lua_State*, int);
inline int lua_isboolean(lua_State*, int);
inline int lua_isstring(lua_State*, int);
inline const char* lua_tostring(lua_State*, int);
inline void* lua_touserdata(lua_State*, int);
// XP2 0x2773840 converts the HKS integer result to bool.
inline bool lua_toboolean(lua_State*, int);
inline lua_Integer lua_tointeger(lua_State*, int);
inline lua_Number lua_tonumber(lua_State*, int);
void lua_createtable(lua_State*, int, int);
inline void lua_getglobal(lua_State*, const char*);
inline void lua_setglobal(lua_State*, const char*);
inline void lua_getfield(lua_State*, int, const char*);
inline void lua_setfield(lua_State*, int, const char*);
inline int lua_next(lua_State*, int);
inline void lua_rawget(lua_State*, int);
inline void lua_rawset(lua_State*, int);
inline void lua_rawseti(lua_State*, int, int);
inline int lua_isnumber(lua_State*, int);
int luaL_argerror(lua_State*, int, const char*);
const char* luaL_optlstring(lua_State*, int, const char*, std::size_t*);
const char* luaL_checklstring(lua_State*, int, std::size_t*);
lua_Integer luaL_checkinteger(lua_State*, int);
lua_Integer luaL_optinteger(lua_State*, int, lua_Integer);
void luaL_checktype(lua_State*, int, int);
void* lua_newuserdata(lua_State*, std::size_t);
inline void lua_rawgeti(lua_State*, int, int);
inline int lua_istable(lua_State*, int);
inline int lua_setmetatable(lua_State*, int);
int luaL_error(lua_State*, const char*, ...);
inline std::size_t lua_objlen(lua_State* L, int index);
inline void lua_pushlstring(lua_State* L, const char* text, std::size_t length);
HKS_FORCEINLINE void lua_pushlstring_forceinlined(lua_State* L, const char* text, std::size_t length);

#define lua_pushliteral(L, text) lua_pushlstring_forceinlined(L, "" text, sizeof(text) - 1)
int luaL_ref(lua_State* L, int table);
void luaL_unref(lua_State* L, int table, int reference);
inline int lua_equal(lua_State* L, int left, int right);
int lua_pcall(lua_State* L, int arguments, int results, int handler);
int lua_cpcall(lua_State* L, lua_CFunction function, void* data);

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/lua_impl.inl"
