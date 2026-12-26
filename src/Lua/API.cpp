#include "GameCore/Lua/API.hpp"
#include "HksObject.hpp"
#include "HksObjectType.hpp"
#include "HksType.hpp"
#include "hks/HksGlobal.hpp"
#include "hks/UserData.hpp"
#include "hks/cclosure.hpp"
#include "lua_State.hpp"

#include <cstring>

// The parts of the Havok Script C API that its headers define inline, which the
// game library compiles for itself. The engine behind them belongs to the host.
void hks_obj_settable(lua_State*, const HksObject*, const HksObject*, const HksObject*);
void hks_obj_rawset(lua_State*, const HksObject*, const HksObject*, const HksObject*);
void hks_obj_rawget(lua_State*, const HksObject*, const HksObject*, HksObject*);
void hks_obj_rawseti(lua_State*, const HksObject*, int, const HksObject*);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
void hks_obj_next(lua_State*, const HksObject*, HksObject*, HksObject*);
void hks_obj_setmetatable(lua_State*, const HksObject*, const HksObject*);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int hks_obj_isnumber(lua_State*, const HksObject*);
lua_Number hks_obj_tonumber(lua_State*, const HksObject*);
const char* hks_obj_tolstring(lua_State*, HksObject*, std::size_t*);
std::size_t hks_obj_objlen(lua_State*, const HksObject*);

void lua_setfield(lua_State* L, int index, const char* name);
void lua_pushinteger(lua_State* L, lua_Integer value);
void lua_rawseti(lua_State* L, int index, int position);
void hksi_lua_setfield(lua_State* L, int index, const char* name);
void hksi_lua_pushstring(lua_State* L, const char* text);
void hksi_lua_insert(lua_State* L, int index);
void hksi_lua_settable(lua_State* L, int index);
void hksi_lua_pushnil(lua_State* L);
void hksi_lua_pushlstring(lua_State* L, const char* text, std::size_t length);
std::size_t hkss_stringLength(const char* text);
void hks_obj_newnil(HksObject* object);
void hksi_lua_pop(lua_State* L, int count);
void hksi_lua_pushinteger(lua_State* L, lua_Integer value);
void hks_obj_newinteger(int value, HksObject* object);
void hksi_lua_rawseti(lua_State* L, int index, int position);
int lua_gettop(lua_State* L);
int lua_type(lua_State* L, int index);
void lua_getfield(lua_State* L, int index, const char* name);
void*lua_touserdata(lua_State* L, int index);
void lua_settop(lua_State* L, int index);
int hksi_lua_gettop(lua_State* L);
int hksi_lua_type(lua_State* L, int index);
int hks_obj_type(const HksObject*);
void hksi_lua_getfield(lua_State* L, int index, const char* name);
void*hksi_lua_touserdata(lua_State* L, int index);
void*hks_obj_touserdata(const HksObject*);
void hksi_lua_settop(lua_State* L, int index);
void lua_pushstring(lua_State* L, const char* text);
lua_Integer lua_tointeger(lua_State* L, int index);
lua_Integer hksi_lua_tointeger(lua_State* L, int index);
void lua_pushboolean(lua_State* L, int value);
void hksi_lua_pushboolean(lua_State* L, int value);
void hks_obj_newboolean(int value, HksObject* object);
int lua_isnil(lua_State* L, int index);
int hksi_lua_isnil(lua_State* L, int index);
int hks_obj_isnil(const HksObject*);
void lua_getglobal(lua_State* L, const char* name);
void lua_pop(lua_State* L, int count);
void lua_rawset(lua_State* L, int index);
int lua_setmetatable(lua_State* L, int index);
void lua_pushvalue(lua_State* L, int index);
void lua_setglobal(lua_State* L, const char* name);
void lua_rawget(lua_State* L, int index);
void lua_pushlightuserdata(lua_State* L, void* pointer);
void lua_remove(lua_State* L, int index);
void lua_pushnil(lua_State* L);
void hksi_lua_getglobal(lua_State* L, const char* name);
void hksi_lua_rawset(lua_State* L, int index);
int hksi_lua_setmetatable(lua_State* L, int index);
void hksi_lua_pushvalue(lua_State* L, int index);
void hksi_lua_setglobal(lua_State* L, const char* name);
void hksi_lua_rawget(lua_State* L, int index);
void hksi_lua_pushlightuserdata(lua_State* L, void* pointer);
void hks_obj_newlightuserdata(void* pointer, HksObject* object);
void hksi_lua_remove(lua_State* L, int index);
int lua_isnumber(lua_State* L, int index);
int hksi_lua_isnumber(lua_State* L, int index);
int lua_isstring(lua_State* L, int index);
const char*lua_tostring(lua_State* L, int index);
void lua_pushnumber(lua_State* L, lua_Number value);
bool lua_toboolean(lua_State* L, int index);
int hksi_lua_isstring(lua_State* L, int index);
int hks_obj_isstring(const HksObject*);
const char*hksi_lua_tostring(lua_State* L, int index);
void hksi_lua_pushnumber(lua_State* L, lua_Number value);
void hks_obj_newnumber(lua_Number value, HksObject* object);
int hksi_lua_toboolean(lua_State* L, int index);
int lua_istable(lua_State* L, int index);
int lua_isboolean(lua_State* L, int index);
int hksi_lua_istable(lua_State* L, int index);
int hks_obj_istable(const HksObject*);
int hksi_lua_isboolean(lua_State* L, int index);
int hks_obj_isboolean(const HksObject*);
void lua_rawgeti(lua_State* L, int index, int position);
void hksi_lua_rawgeti(lua_State* L, int index, int position);
std::size_t lua_objlen(lua_State* L, int index);
std::size_t hksi_lua_objlen(lua_State* L, int index);
lua_Number lua_tonumber(lua_State* L, int index);
lua_Number hksi_lua_tonumber(lua_State* L, int index);
void lua_pushlstring(lua_State* L, const char* text, std::size_t length);
int lua_isfunction(lua_State* L, int index);
int hksi_lua_isfunction(lua_State* L, int index);
int hks_obj_isfunction(const HksObject*);
int lua_next(lua_State* L, int index);
int hksi_lua_next(lua_State* L, int index);

// Linux XP2 RVA 0x276d550
void lua_setfield(lua_State* L, int index, const char* name) {
    hksi_lua_setfield(L, index, name);
}

// Linux XP2 RVA 0x276d690
void lua_pushinteger(lua_State* L, lua_Integer value) {
    hksi_lua_pushinteger(L, value);
}

// Linux XP2 RVA 0x276d6b0
void lua_rawseti(lua_State* L, int index, int position) {
    hksi_lua_rawseti(L, index, position);
}

// Linux XP2 RVA 0x276dc40
int lua_gettop(lua_State* L) {
    return hksi_lua_gettop(L);
}

// Linux XP2 RVA 0x276dc60
int lua_type(lua_State* L, int index) {
    return hksi_lua_type(L, index);
}

// Linux XP2 RVA 0x276dc70
void lua_getfield(lua_State* L, int index, const char* name) {
    hksi_lua_getfield(L, index, name);
}

// Linux XP2 RVA 0x276dc80
void*lua_touserdata(lua_State* L, int index) {
    return hksi_lua_touserdata(L, index);
}

// Linux XP2 RVA 0x276dc90
void lua_settop(lua_State* L, int index) {
    hksi_lua_settop(L, index);
}

// Linux XP2 RVA 0x276e4b0
void lua_pushstring(lua_State* L, const char* text) {
    hksi_lua_pushstring(L, text);
}

// Linux XP2 RVA 0x276e580
lua_Integer lua_tointeger(lua_State* L, int index) {
    return hksi_lua_tointeger(L, index);
}

// Linux XP2 RVA 0x276ef10
void lua_pushboolean(lua_State* L, int value) {
    hksi_lua_pushboolean(L, value);
}

// Linux XP2 RVA 0x276f990
int lua_isnil(lua_State* L, int index) {
    return hksi_lua_isnil(L, index);
}

// Linux XP2 RVA 0x276ff40
void lua_getglobal(lua_State* L, const char* name) {
    hksi_lua_getglobal(L, name);
}

// Linux XP2 RVA 0x276ff60
void lua_pop(lua_State* L, int count) {
    hksi_lua_pop(L, count);
}

// Linux XP2 RVA 0x276ff70
void lua_rawset(lua_State* L, int index) {
    hksi_lua_rawset(L, index);
}

// Linux XP2 RVA 0x276ff80
int lua_setmetatable(lua_State* L, int index) {
    return hksi_lua_setmetatable(L, index);
}

// Linux XP2 RVA 0x276ff90
void lua_pushvalue(lua_State* L, int index) {
    hksi_lua_pushvalue(L, index);
}

// Linux XP2 RVA 0x276ffa0
void lua_setglobal(lua_State* L, const char* name) {
    hksi_lua_setglobal(L, name);
}

// Linux XP2 RVA 0x276ffb0
void lua_rawget(lua_State* L, int index) {
    hksi_lua_rawget(L, index);
}

// Linux XP2 RVA 0x276ffc0
void lua_pushlightuserdata(lua_State* L, void* pointer) {
    hksi_lua_pushlightuserdata(L, pointer);
}

// Linux XP2 RVA 0x276ffd0
void lua_remove(lua_State* L, int index) {
    hksi_lua_remove(L, index);
}

// Linux XP2 RVA 0x276ffe0
void lua_pushnil(lua_State* L) {
    hksi_lua_pushnil(L);
}

// Linux XP2 RVA 0x2770850
int lua_isnumber(lua_State* L, int index) {
    return hksi_lua_isnumber(L, index);
}

// Linux XP2 RVA 0x2773810
int lua_isstring(lua_State* L, int index) {
    return hksi_lua_isstring(L, index);
}

// Linux XP2 RVA 0x2773820
const char*lua_tostring(lua_State* L, int index) {
    return hksi_lua_tostring(L, index);
}

// Linux XP2 RVA 0x2773830
void lua_pushnumber(lua_State* L, lua_Number value) {
    hksi_lua_pushnumber(L, value);
}

// Linux XP2 RVA 0x2773840
bool lua_toboolean(lua_State* L, int index) {
    return hksi_lua_toboolean(L, index) != 0;
}

// Linux XP2 RVA 0x27754a0
int lua_istable(lua_State* L, int index) {
    return hksi_lua_istable(L, index);
}

// Linux XP2 RVA 0x27754b0
int lua_isboolean(lua_State* L, int index) {
    return hksi_lua_isboolean(L, index);
}

// Linux XP2 RVA 0x278a420
void lua_rawgeti(lua_State* L, int index, int position) {
    hksi_lua_rawgeti(L, index, position);
}

// Linux XP2 RVA 0x279b5b0
std::size_t lua_objlen(lua_State* L, int index) {
    return hksi_lua_objlen(L, index);
}

// Linux XP2 RVA 0x27a19c0
lua_Number lua_tonumber(lua_State* L, int index) {
    return hksi_lua_tonumber(L, index);
}

// Linux XP2 RVA 0x2cc9c50
void lua_pushlstring(lua_State* L, const char* text, std::size_t length) {
    hksi_lua_pushlstring(L, text, length);
}

// Linux XP2 RVA 0x2d023d0
int lua_isfunction(lua_State* L, int index) {
    return hksi_lua_isfunction(L, index);
}

// Linux XP2 RVA 0x2d024d0
int lua_next(lua_State* L, int index) {
    return hksi_lua_next(L, index);
}
