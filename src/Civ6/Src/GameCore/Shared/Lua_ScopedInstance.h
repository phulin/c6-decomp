#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstanceHelpers.h"
#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class ScopedInstance : public GameCore::Lua::MethodWrapper<Derived, InstanceType> {
    enum  { INSTANCE_INDEX = 1, PARAM_START_INDEX = 2, };
public:
    // XP2 declaration 0x278a6e0
    // XP2 declaration 0x278a940
    // XP2 declaration 0x2798dd0
    // XP2 declaration 0x280e090
    // XP2 declaration 0x280e570
    // XP2 declaration 0x280f870
    // XP2 declaration 0x2812760
    // XP2 declaration 0x2814710
    // XP2 declaration 0x2ca2180
    // XP2 declaration 0x2ca23d0
    // XP2 declaration 0x2ca2620
    // XP2 declaration 0x2ca2870
    // XP2 declaration 0x2ca2ac0
    // XP2 declaration 0x2ca2d10
    // XP2 declaration 0x2ca4dd0
    // XP2 declaration 0x2ca96c0
    // XP2 declaration 0x2cab7c0
    // XP2 declaration 0x2cb3db0
    // XP2 declaration 0x2cb4270
    // XP2 declaration 0x2cb44c0
    // XP2 declaration 0x2cb4710
    // XP2 declaration 0x2cc4b00
    // XP2 declaration 0x2cc58d0
    // XP2 declaration 0x2cc9930
    // XP2 declaration 0x2cca580
    // XP2 declaration 0x2ccc7f0
    // XP2 declaration 0x2cced10
    // XP2 declaration 0x2cd10d0
    // XP2 declaration 0x2cd3650
    // XP2 declaration 0x2cd3b10
    // XP2 declaration 0x2cd3d60
    // XP2 declaration 0x2cd4490
    // XP2 declaration 0x2cd4bc0
    // XP2 declaration 0x2cd4e10
    // XP2 declaration 0x2cd52d0
    // XP2 declaration 0x2cd5520
    // XP2 declaration 0x2cd5770
    // XP2 declaration 0x2cd59c0
    // XP2 declaration 0x2cd5c10
    // XP2 declaration 0x2cd5e60
    // XP2 declaration 0x2cd6f80
    // XP2 declaration 0x2cdef30
    // XP2 declaration 0x2ce2f40
    // XP2 declaration 0x2ce3190
    // XP2 declaration 0x2ce33e0
    // XP2 declaration 0x2ce3640
    // XP2 declaration 0x2cea1b0
    // XP2 declaration 0x2d41260
    // XP2 declaration 0x2d414c0
    // XP2 declaration 0x2d41720
    // XP2 declaration 0x2d41980
    // XP2 declaration 0x2d41be0
    // XP2 declaration 0x2d41e40
    static void Push(lua_State * L, InstanceType * pkType);
    // XP2 declaration 0x277e890
    // XP2 declaration 0x2785db0
    // XP2 declaration 0x278b730
    // XP2 declaration 0x278e8c0
    // XP2 declaration 0x2796d20
    // XP2 declaration 0x27a7820
    // XP2 declaration 0x27b4770
    // XP2 declaration 0x27ba700
    // XP2 declaration 0x2c9f6b0
    // XP2 declaration 0x2c9fd30
    // XP2 declaration 0x2ca0410
    // XP2 declaration 0x2ca09a0
    // XP2 declaration 0x2ca3c20
    // XP2 declaration 0x2ca3d10
    // XP2 declaration 0x2ca4160
    // XP2 declaration 0x2ca45d0
    // XP2 declaration 0x2ca4cf0
    // XP2 declaration 0x2ca5650
    // XP2 declaration 0x2ca6370
    // XP2 declaration 0x2ca95d0
    // XP2 declaration 0x2ca9950
    // XP2 declaration 0x2cb2550
    // XP2 declaration 0x2cb50b0
    // XP2 declaration 0x2cbd910
    // XP2 declaration 0x2cc5380
    // XP2 declaration 0x2cc5ee0
    // XP2 declaration 0x2cca4a0
    // XP2 declaration 0x2ccaab0
    // XP2 declaration 0x2ccf610
    // XP2 declaration 0x2cd0210
    // XP2 declaration 0x2cd68f0
    // XP2 declaration 0x2cd71d0
    // XP2 declaration 0x2cd9c60
    // XP2 declaration 0x2cda2c0
    // XP2 declaration 0x2cda7e0
    // XP2 declaration 0x2cdbfc0
    // XP2 declaration 0x2cdd330
    // XP2 declaration 0x2cdde40
    // XP2 declaration 0x2cde4f0
    // XP2 declaration 0x2cdf180
    // XP2 declaration 0x2cdf520
    // XP2 declaration 0x2cdf720
    // XP2 declaration 0x2ce0f70
    // XP2 declaration 0x2ce3ed0
    // XP2 declaration 0x2ce4320
    // XP2 declaration 0x2ce47e0
    // XP2 declaration 0x2ce6100
    // XP2 declaration 0x2ce6710
    // XP2 declaration 0x2d40250
    // XP2 declaration 0x2d40930
    // XP2 declaration 0x2d45550
    // XP2 declaration 0x2d464c0
    // XP2 declaration 0x2d47ad0
    // XP2 declaration 0x2d48160
    static InstanceType * GetInstance(lua_State * L, int idx, bool bErrorOnFail = true);
    // XP2 declaration 0x278eb00
    // XP2 declaration 0x2c9f800
    // XP2 declaration 0x2c9fd20
    // XP2 declaration 0x2ca0400
    // XP2 declaration 0x2ca0990
    // XP2 declaration 0x2ca42b0
    // XP2 declaration 0x2ca45c0
    // XP2 declaration 0x2ca5090
    // XP2 declaration 0x2ca9aa0
    // XP2 declaration 0x2caae90
    // XP2 declaration 0x2cac220
    // XP2 declaration 0x2cbda60
    // XP2 declaration 0x2cc9d50
    // XP2 declaration 0x2cd7380
    // XP2 declaration 0x2cda420
    // XP2 declaration 0x2cdaa20
    // XP2 declaration 0x2cdc170
    // XP2 declaration 0x2cdd4e0
    // XP2 declaration 0x2cddff0
    // XP2 declaration 0x2cde640
    // XP2 declaration 0x2cdf710
    // XP2 declaration 0x2ce3910
    // XP2 declaration 0x2ce44b0
    // XP2 declaration 0x2ce62a0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x277e880
    // XP2 declaration 0x2785da0
    // XP2 declaration 0x278b720
    // XP2 declaration 0x278e8b0
    // XP2 declaration 0x2796d10
    // XP2 declaration 0x27b4760
    // XP2 declaration 0x27ba6f0
    // XP2 declaration 0x2c9f6a0
    // XP2 declaration 0x2c9fc60
    // XP2 declaration 0x2ca0370
    // XP2 declaration 0x2ca0900
    // XP2 declaration 0x2ca3c10
    // XP2 declaration 0x2ca4150
    // XP2 declaration 0x2ca4540
    // XP2 declaration 0x2ca4ce0
    // XP2 declaration 0x2ca55f0
    // XP2 declaration 0x2ca6360
    // XP2 declaration 0x2ca95c0
    // XP2 declaration 0x2caad80
    // XP2 declaration 0x2cac000
    // XP2 declaration 0x2cb2540
    // XP2 declaration 0x2cbd900
    // XP2 declaration 0x2cc5370
    // XP2 declaration 0x2cc5ed0
    // XP2 declaration 0x2cc9880
    // XP2 declaration 0x2cca490
    // XP2 declaration 0x2ccaaa0
    // XP2 declaration 0x2ccf600
    // XP2 declaration 0x2cd0200
    // XP2 declaration 0x2cd68e0
    // XP2 declaration 0x2cd6f70
    // XP2 declaration 0x2cd9c50
    // XP2 declaration 0x2cda2b0
    // XP2 declaration 0x2cda7d0
    // XP2 declaration 0x2cdbfb0
    // XP2 declaration 0x2cdd320
    // XP2 declaration 0x2cdde30
    // XP2 declaration 0x2cde4e0
    // XP2 declaration 0x2cdef20
    // XP2 declaration 0x2cdf510
    // XP2 declaration 0x2cdf660
    // XP2 declaration 0x2ce0f60
    // XP2 declaration 0x2ce2f30
    // XP2 declaration 0x2ce3ec0
    // XP2 declaration 0x2ce4310
    // XP2 declaration 0x2ce47d0
    // XP2 declaration 0x2ce60f0
    // XP2 declaration 0x2ce66b0
    // XP2 declaration 0x2d40240
    // XP2 declaration 0x2d40920
    // XP2 declaration 0x2d45540
    // XP2 declaration 0x2d464b0
    // XP2 declaration 0x2d47ac0
    // XP2 declaration 0x2d48150
    static void DefaultHandleMissingInstance(lua_State * L);
};

// Linux XP2 template ScopedInstance.GetStartingArgIndex
template<class Derived, class InstanceType>
const int ScopedInstance<Derived, InstanceType>::GetStartingArgIndex() {
    return PARAM_START_INDEX;
}

// Linux XP2 template ScopedInstance.GetInstance
template<class Derived, class InstanceType>
InstanceType* ScopedInstance<Derived, InstanceType>::GetInstance(lua_State* L, int idx, bool bErrorOnFail) {
    const int top = lua_gettop(L);
    bool missing = true;
    InstanceType* result = nullptr;
    if (CheckScopedInstanceType(L, idx, Derived::GetTypeName())) {
        if (lua_type(L, idx) == LUA_TTABLE) {
            lua_getfield(L, idx, "__instance");
            if (lua_type(L, -1) == LUA_TLIGHTUSERDATA) {
                result = static_cast<InstanceType*>(lua_touserdata(L, -1));
                if (result) missing = false;
            }
        }
        lua_settop(L, top);
    }
    if (missing && bErrorOnFail) {
        if (idx == 1)
            luaL_error(L, "Not a valid instance.  Either the instance is NULL or you used '.' instead of ':'.");
        Derived::HandleMissingInstance(L);
    }
    return result;
}

// Linux XP2 template ScopedInstance.Push
template<class Derived, class InstanceType>
void ScopedInstance<Derived, InstanceType>::Push(lua_State* L, InstanceType* object) {
    if (object) {
        lua_getglobal(L, Derived::GetTypeName());
        if (lua_isnil(L, -1)) {
            lua_pop(L, 1);
            lua_createtable(L, 0, 0);
            lua_pushstring(L, "__instances");
            lua_createtable(L, 0, 0);
            lua_createtable(L, 0, 0);
            lua_pushstring(L, "__mode");
            lua_pushstring(L, "v");
            lua_rawset(L, -3);
            lua_setmetatable(L, -2);
            lua_rawset(L, -3);
            lua_pushstring(L, "TypeName");
            lua_pushstring(L, Derived::GetTypeName());
            lua_rawset(L, -3);
            lua_pushvalue(L, -1);
            lua_setglobal(L, Derived::GetTypeName());
            Derived::PushMethods(L, lua_gettop(L));
        }

        const int type = lua_gettop(L);
        lua_pushstring(L, "__instances");
        lua_rawget(L, -2);
        const int instances = lua_gettop(L);
        lua_pushlightuserdata(L, object);
        lua_rawget(L, -2);
        if (lua_isnil(L, -1)) {
            lua_pop(L, 1);
            lua_createtable(L, 0, 1);
            lua_pushlightuserdata(L, object);
            lua_setfield(L, -2, "__instance");

            lua_createtable(L, 0, 1);
            lua_pushstring(L, "__index");
            lua_pushvalue(L, type);
            lua_rawset(L, -3);
            lua_setmetatable(L, -2);

            lua_pushlightuserdata(L, object);
            lua_pushvalue(L, -2);
            lua_rawset(L, instances);
        }
        lua_remove(L, instances);
        lua_remove(L, type);
    } else {
        lua_pushnil(L);
    }
}

// Linux XP2 template ScopedInstance.DefaultHandleMissingInstance
template<class Derived, class InstanceType>
void ScopedInstance<Derived, InstanceType>::DefaultHandleMissingInstance(lua_State* L) {
    luaL_error(L, "Instance does not exist.");
}

} // namespace GameCore::Lua

struct lua_State;

namespace GameCore::Lua {

// XP2 declaration 0x2d482b0
bool CheckScopedInstanceType(lua_State * L, int index, const char * szType);
// XP2 declaration 0x2d48270
void PushScopedInstanceTypeName(lua_State * L, int index);

} // namespace GameCore::Lua
