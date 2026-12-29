#pragma once

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/lua_Integer.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/lua_Number.hpp"

struct HksObject;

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
HksObject hks_obj_newlstringhashed(lua_State*, const char*, std::size_t, unsigned int);
void hks_pushnamedcclosure(lua_State*, lua_CFunction, int, const char*, int);

namespace Lua::Details {
bool CCallWithErrorHandling(lua_State*, lua_CFunction, void*);
}

namespace Platform {
int strcmp(const char*, const char*);
}

namespace GameCore::Lua {
void PushScopedInstanceTypeName(lua_State*, int);
bool CheckScopedInstanceType(lua_State*, int, const char*);

namespace detail {
static constexpr int lightUserdata = 2;
static constexpr int table = 5;
}
}

#include "Reconstruction/inc/Lua/HavokInline.hpp"
