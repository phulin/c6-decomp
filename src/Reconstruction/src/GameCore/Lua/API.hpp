#pragma once

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.h"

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

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/lua_impl.inl"

struct HksObject;
struct lua_State;
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

// XP2 declaration 0x2775770
inline int hks_obj_isboolean(const HksObject * x);
// XP2 declaration 0x2d024b0
inline int hks_obj_isfunction(const HksObject * x);
// XP2 declaration 0x276ff20
inline int hks_obj_isnil(const HksObject * x);
// XP2 declaration 0x2773c20
inline int hks_obj_isstring(const HksObject * x);
// XP2 declaration 0x2775680
inline int hks_obj_istable(const HksObject * x);
// XP2 declaration 0x276efb0
inline void hks_obj_newboolean(int b, HksObject * ret);
// XP2 declaration 0x276db70
inline void hks_obj_newinteger(HksInteger n, HksObject * ret);
// XP2 declaration 0x2770340
inline void hks_obj_newlightuserdata(void * p, HksObject * ret);
// XP2 declaration 0x276db20
inline void hks_obj_newnil(HksObject * ret);
// XP2 declaration 0x2773d40
inline void hks_obj_newnumber(HksNumber n, HksObject * ret);
// XP2 declaration 0x276df50
inline void * hks_obj_touserdata(const HksObject * obj);
// XP2 declaration 0x276dd80
inline int hks_obj_type(const HksObject * obj);
// XP2 declaration 0x276dda0
inline void hksi_lua_getfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x276fff0
inline void hksi_lua_getglobal(lua_State * s, const char * k);
// XP2 declaration 0x276dca0
inline int hksi_lua_gettop(lua_State * s);
// XP2 declaration 0x276d7a0
inline void hksi_lua_insert(lua_State * s, int index);
// XP2 declaration 0x27756a0
inline int hksi_lua_isboolean(lua_State * s, int index);
// XP2 declaration 0x2d023e0
inline int hksi_lua_isfunction(lua_State * s, int index);
// XP2 declaration 0x276fe50
inline int hksi_lua_isnil(lua_State * s, int index);
// XP2 declaration 0x2770860
inline int hksi_lua_isnumber(lua_State * s, int index);
// XP2 declaration 0x2773b50
inline int hksi_lua_isstring(lua_State * s, int index);
// XP2 declaration 0x27755b0
inline int hksi_lua_istable(lua_State * s, int index);
// XP2 declaration 0x2d024e0
inline int hksi_lua_next(lua_State * s, int index);
// XP2 declaration 0x279e840
inline size_t hksi_lua_objlen(lua_State * s, int index);
// XP2 declaration 0x276db30
inline void hksi_lua_pop(lua_State * s, int n);
// XP2 declaration 0x276ef80
inline void hksi_lua_pushboolean(lua_State * s, int b);
// XP2 declaration 0x276db40
inline void hksi_lua_pushinteger(lua_State * s, HksInteger n);
// XP2 declaration 0x2770310
inline void hksi_lua_pushlightuserdata(lua_State * s, void * p);
// XP2 declaration 0x276d900
inline void hksi_lua_pushlstring(lua_State * s, const char * str, size_t l);
// XP2 declaration 0x276d8d0
inline void hksi_lua_pushnil(lua_State * s);
// XP2 declaration 0x2773d10
inline void hksi_lua_pushnumber(lua_State * s, HksNumber n);
// XP2 declaration 0x276d760
inline void hksi_lua_pushstring(lua_State * s, const char * str);
// XP2 declaration 0x27701a0
inline void hksi_lua_pushvalue(lua_State * s, int index);
// XP2 declaration 0x2770260
inline void hksi_lua_rawget(lua_State * s, int index);
// XP2 declaration 0x278af90
inline void hksi_lua_rawgeti(lua_State * s, int index, int n);
// XP2 declaration 0x2770000
inline void hksi_lua_rawset(lua_State * s, int index);
// XP2 declaration 0x276db80
inline void hksi_lua_rawseti(lua_State * s, int index, int n);
// XP2 declaration 0x2770350
inline void hksi_lua_remove(lua_State * s, int index);
// XP2 declaration 0x276d700
inline void hksi_lua_setfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x2770250
inline void hksi_lua_setglobal(lua_State * s, const char * k);
// XP2 declaration 0x27700c0
inline int hksi_lua_setmetatable(lua_State * s, int index);
// XP2 declaration 0x276d810
inline void hksi_lua_settable(lua_State * s, int index);
// XP2 declaration 0x276df80
inline void hksi_lua_settop(lua_State * s, int index);
// XP2 declaration 0x2773d50
inline int hksi_lua_toboolean(lua_State * s, int index);
// XP2 declaration 0x276e590
inline HksInteger hksi_lua_tointeger(lua_State * s, int index);
// XP2 declaration 0x27a19d0
inline HksNumber hksi_lua_tonumber(lua_State * s, int index);
// XP2 declaration 0x2773c40
inline const char * hksi_lua_tostring(lua_State * s, int index);
// XP2 declaration 0x276de80
inline void * hksi_lua_touserdata(lua_State * s, int index);
// XP2 declaration 0x276dcb0
inline int hksi_lua_type(lua_State * s, int index);
// XP2 declaration 0x276db10
inline hksSize hkss_stringLength(const char * str);
// XP2 declaration 0x276dc70
inline void lua_getfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x276ff40
inline void lua_getglobal(lua_State * s, const char * k);
// XP2 declaration 0x276dc40
inline int lua_gettop(lua_State * s);
// XP2 declaration 0x27754b0
inline int lua_isboolean(lua_State * s, int index);
// XP2 declaration 0x2d023d0
inline int lua_isfunction(lua_State * s, int index);
// XP2 declaration 0x276f990
inline int lua_isnil(lua_State * s, int index);
// XP2 declaration 0x2770850
inline int lua_isnumber(lua_State * s, int index);
// XP2 declaration 0x2773810
inline int lua_isstring(lua_State * s, int index);
// XP2 declaration 0x27754a0
inline int lua_istable(lua_State * s, int index);
// XP2 declaration 0x2d024d0
inline int lua_next(lua_State * s, int index);
// XP2 declaration 0x279b5b0
inline size_t lua_objlen(lua_State * s, int index);
// XP2 declaration 0x276ff60
inline void lua_pop(lua_State * s, int n);
// XP2 declaration 0x276ef10
inline void lua_pushboolean(lua_State * s, int b);
// XP2 declaration 0x276d690
inline void lua_pushinteger(lua_State * s, HksInteger n);
// XP2 declaration 0x276ffc0
inline void lua_pushlightuserdata(lua_State * s, void * p);
// XP2 declaration 0x2cc9c50
inline void lua_pushlstring(lua_State * s, const char * str, size_t l);
// XP2 declaration 0x276ffe0
inline void lua_pushnil(lua_State * s);
// XP2 declaration 0x2773830
inline void lua_pushnumber(lua_State * s, HksNumber n);
// XP2 declaration 0x276e4b0
inline void lua_pushstring(lua_State * s, const char * str);
// XP2 declaration 0x276ff90
inline void lua_pushvalue(lua_State * s, int index);
// XP2 declaration 0x276ffb0
inline void lua_rawget(lua_State * s, int index);
// XP2 declaration 0x278a420
inline void lua_rawgeti(lua_State * s, int index, int n);
// XP2 declaration 0x276ff70
inline void lua_rawset(lua_State * s, int index);
// XP2 declaration 0x276d6b0
inline void lua_rawseti(lua_State * s, int index, int n);
// XP2 declaration 0x276ffd0
inline void lua_remove(lua_State * s, int index);
// XP2 declaration 0x276d550
inline void lua_setfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x276ffa0
inline void lua_setglobal(lua_State * s, const char * k);
// XP2 declaration 0x276ff80
inline int lua_setmetatable(lua_State * s, int index);
// XP2 declaration 0x276dc90
inline void lua_settop(lua_State * s, int index);
// XP2 declaration 0x2773840
inline bool lua_toboolean(lua_State * s, int index);
// XP2 declaration 0x276e580
inline HksInteger lua_tointeger(lua_State * s, int index);
// XP2 declaration 0x27a19c0
inline HksNumber lua_tonumber(lua_State * s, int index);
// XP2 declaration 0x2773820
inline const char * lua_tostring(lua_State * s, int index);
// XP2 declaration 0x276dc80
inline void * lua_touserdata(lua_State * s, int index);
// XP2 declaration 0x276dc60
inline int lua_type(lua_State * s, int index);
