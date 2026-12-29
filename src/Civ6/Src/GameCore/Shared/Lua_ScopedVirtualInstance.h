#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstanceHelpers.h"
#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class ScopedVirtualInstance : public GameCore::Lua::MethodWrapper<Derived, InstanceType> {
    enum  { INSTANCE_INDEX = 1, PARAM_START_INDEX = 2, };
protected:
    static std::unique_ptr<Derived, std::default_delete<Derived> > ms_pkInitializer;
public:
    // XP2 declaration 0x276f720
    // XP2 declaration 0x2770c70
    // XP2 declaration 0x2771f00
    // XP2 declaration 0x2772180
    // XP2 declaration 0x2772400
    // XP2 declaration 0x2772680
    // XP2 declaration 0x27728f0
    // XP2 declaration 0x2772b70
    // XP2 declaration 0x2772df0
    // XP2 declaration 0x2773070
    // XP2 declaration 0x27732f0
    // XP2 declaration 0x2773570
    // XP2 declaration 0x277a710
    // XP2 declaration 0x2788850
    // XP2 declaration 0x2788ad0
    // XP2 declaration 0x2788d50
    // XP2 declaration 0x2788fd0
    // XP2 declaration 0x2789250
    // XP2 declaration 0x27894d0
    // XP2 declaration 0x2789750
    // XP2 declaration 0x27899d0
    // XP2 declaration 0x2789c50
    // XP2 declaration 0x2789ed0
    // XP2 declaration 0x278a150
    // XP2 declaration 0x27990f0
    // XP2 declaration 0x27993f0
    // XP2 declaration 0x279b5d0
    // XP2 declaration 0x279b9a0
    // XP2 declaration 0x279bc10
    // XP2 declaration 0x279be80
    // XP2 declaration 0x279c0f0
    // XP2 declaration 0x279c360
    // XP2 declaration 0x279c5d0
    // XP2 declaration 0x279c840
    // XP2 declaration 0x279cab0
    // XP2 declaration 0x279cd20
    // XP2 declaration 0x279cf90
    // XP2 declaration 0x279d200
    // XP2 declaration 0x279d470
    // XP2 declaration 0x279d6e0
    // XP2 declaration 0x279d950
    // XP2 declaration 0x279dbc0
    // XP2 declaration 0x279de30
    // XP2 declaration 0x279e0a0
    // XP2 declaration 0x279e310
    // XP2 declaration 0x27a45a0
    // XP2 declaration 0x27aa4f0
    // XP2 declaration 0x27ae1b0
    // XP2 declaration 0x27ae430
    // XP2 declaration 0x27ae6b0
    // XP2 declaration 0x27ae930
    // XP2 declaration 0x27aebb0
    // XP2 declaration 0x280db50
    // XP2 declaration 0x280e2f0
    // XP2 declaration 0x280ee00
    // XP2 declaration 0x2ca1070
    // XP2 declaration 0x2cb4000
    // XP2 declaration 0x2cb4960
    // XP2 declaration 0x2cb4bd0
    // XP2 declaration 0x2cb4e40
    // XP2 declaration 0x2cd33c0
    // XP2 declaration 0x2cd38a0
    // XP2 declaration 0x2cd3fb0
    // XP2 declaration 0x2cd4220
    // XP2 declaration 0x2cd46e0
    // XP2 declaration 0x2cd4950
    // XP2 declaration 0x2cd5060
    // XP2 declaration 0x2cea4f0
    // XP2 declaration 0x2cea860
    static void Push(lua_State * L, InstanceType * pkType);
    // XP2 declaration 0x276d560
    // XP2 declaration 0x276e3d0
    // XP2 declaration 0x276edf0
    // XP2 declaration 0x276f640
    // XP2 declaration 0x2771e20
    // XP2 declaration 0x27753c0
    // XP2 declaration 0x2776140
    // XP2 declaration 0x2776930
    // XP2 declaration 0x2779430
    // XP2 declaration 0x2779ee0
    // XP2 declaration 0x277a620
    // XP2 declaration 0x277af80
    // XP2 declaration 0x277ba20
    // XP2 declaration 0x277c820
    // XP2 declaration 0x277f520
    // XP2 declaration 0x277feb0
    // XP2 declaration 0x2786960
    // XP2 declaration 0x278a5c0
    // XP2 declaration 0x278bb60
    // XP2 declaration 0x278c390
    // XP2 declaration 0x278ee90
    // XP2 declaration 0x278f780
    // XP2 declaration 0x278fde0
    // XP2 declaration 0x2792020
    // XP2 declaration 0x2795f50
    // XP2 declaration 0x2796600
    // XP2 declaration 0x2797380
    // XP2 declaration 0x2797820
    // XP2 declaration 0x2799e40
    // XP2 declaration 0x279a250
    // XP2 declaration 0x279b840
    // XP2 declaration 0x279f190
    // XP2 declaration 0x27a0e80
    // XP2 declaration 0x27a2fb0
    // XP2 declaration 0x27a37c0
    // XP2 declaration 0x27a44c0
    // XP2 declaration 0x27a4d80
    // XP2 declaration 0x27a5030
    // XP2 declaration 0x27a5610
    // XP2 declaration 0x27a6af0
    // XP2 declaration 0x27a7740
    // XP2 declaration 0x27a7f20
    // XP2 declaration 0x27a8a20
    // XP2 declaration 0x27a9190
    // XP2 declaration 0x27a96d0
    // XP2 declaration 0x27a9da0
    // XP2 declaration 0x27aa760
    // XP2 declaration 0x27aad40
    // XP2 declaration 0x27ab1a0
    // XP2 declaration 0x27ac690
    // XP2 declaration 0x27af900
    // XP2 declaration 0x27b01a0
    // XP2 declaration 0x27b08f0
    // XP2 declaration 0x27b0fd0
    // XP2 declaration 0x27b4a90
    // XP2 declaration 0x2ca12f0
    // XP2 declaration 0x2cb1b50
    // XP2 declaration 0x2cb7a50
    // XP2 declaration 0x2cbd260
    // XP2 declaration 0x2cbf280
    // XP2 declaration 0x2cd32d0
    // XP2 declaration 0x2cd7e40
    // XP2 declaration 0x2cd9130
    // XP2 declaration 0x2cd9a40
    // XP2 declaration 0x2cd9f70
    // XP2 declaration 0x2cdc4c0
    // XP2 declaration 0x2cdca20
    // XP2 declaration 0x2cdda70
    static InstanceType * GetInstance(lua_State * L, int idx, bool bErrorOnFail = true);
    // XP2 declaration 0x276e550
    // XP2 declaration 0x276fa90
    // XP2 declaration 0x2776290
    // XP2 declaration 0x2776a80
    // XP2 declaration 0x277aa40
    // XP2 declaration 0x277f7c0
    // XP2 declaration 0x2780040
    // XP2 declaration 0x27821d0
    // XP2 declaration 0x278c4f0
    // XP2 declaration 0x278f900
    // XP2 declaration 0x278ff30
    // XP2 declaration 0x2792b60
    // XP2 declaration 0x2796780
    // XP2 declaration 0x27a1280
    // XP2 declaration 0x27a3170
    // XP2 declaration 0x27a4a30
    // XP2 declaration 0x27a4d70
    // XP2 declaration 0x27a5760
    // XP2 declaration 0x27a7ab0
    // XP2 declaration 0x27a8070
    // XP2 declaration 0x27a8cf0
    // XP2 declaration 0x27a92f0
    // XP2 declaration 0x27ab320
    // XP2 declaration 0x27ac970
    // XP2 declaration 0x2ca3010
    // XP2 declaration 0x2cb7a40
    // XP2 declaration 0x2cbf3d0
    // XP2 declaration 0x2cd8000
    // XP2 declaration 0x2cd9280
    // XP2 declaration 0x2cda0c0
    // XP2 declaration 0x2cdcb70
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x276d540
    // XP2 declaration 0x276e360
    // XP2 declaration 0x276ede0
    // XP2 declaration 0x276f580
    // XP2 declaration 0x2771d40
    // XP2 declaration 0x27753b0
    // XP2 declaration 0x2776080
    // XP2 declaration 0x2776900
    // XP2 declaration 0x2779390
    // XP2 declaration 0x2779e70
    // XP2 declaration 0x277a5c0
    // XP2 declaration 0x277af70
    // XP2 declaration 0x277b7c0
    // XP2 declaration 0x277f4b0
    // XP2 declaration 0x277fe80
    // XP2 declaration 0x2781d60
    // XP2 declaration 0x2786940
    // XP2 declaration 0x278bb50
    // XP2 declaration 0x278c320
    // XP2 declaration 0x278ee80
    // XP2 declaration 0x278f710
    // XP2 declaration 0x278fda0
    // XP2 declaration 0x2791ff0
    // XP2 declaration 0x2795f40
    // XP2 declaration 0x2796580
    // XP2 declaration 0x27972d0
    // XP2 declaration 0x2797810
    // XP2 declaration 0x2799e30
    // XP2 declaration 0x279a240
    // XP2 declaration 0x279b590
    // XP2 declaration 0x279f180
    // XP2 declaration 0x27a0c10
    // XP2 declaration 0x27a2e00
    // XP2 declaration 0x27a37b0
    // XP2 declaration 0x27a4420
    // XP2 declaration 0x27a4cc0
    // XP2 declaration 0x27a5020
    // XP2 declaration 0x27a54a0
    // XP2 declaration 0x27a6a40
    // XP2 declaration 0x27a7720
    // XP2 declaration 0x27a7e30
    // XP2 declaration 0x27a8960
    // XP2 declaration 0x27a90e0
    // XP2 declaration 0x27a9620
    // XP2 declaration 0x27a9d90
    // XP2 declaration 0x27aa4d0
    // XP2 declaration 0x27aad30
    // XP2 declaration 0x27ab180
    // XP2 declaration 0x27ac5b0
    // XP2 declaration 0x27ade30
    // XP2 declaration 0x27af8f0
    // XP2 declaration 0x27b0150
    // XP2 declaration 0x27b08e0
    // XP2 declaration 0x27b0f70
    // XP2 declaration 0x27b4a80
    // XP2 declaration 0x2ca2140
    // XP2 declaration 0x2cb1b40
    // XP2 declaration 0x2cb79a0
    // XP2 declaration 0x2cbd1d0
    // XP2 declaration 0x2cbe0b0
    // XP2 declaration 0x2cbf1d0
    // XP2 declaration 0x2cd32c0
    // XP2 declaration 0x2cd7c80
    // XP2 declaration 0x2cd8fb0
    // XP2 declaration 0x2cd9a30
    // XP2 declaration 0x2cd9ec0
    // XP2 declaration 0x2cdc4b0
    // XP2 declaration 0x2cdc9c0
    // XP2 declaration 0x2cdd9f0
    static void DefaultHandleMissingInstance(lua_State * L);
};

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

namespace GameCore::Lua {

template<class Derived, class InstanceType>
std::unique_ptr<Derived> ScopedVirtualInstance<Derived, InstanceType>::ms_pkInitializer;

// Linux XP2 template ScopedVirtualInstance.GetStartingArgIndex
template<class Derived, class InstanceType>
const int ScopedVirtualInstance<Derived, InstanceType>::GetStartingArgIndex() {
    return PARAM_START_INDEX;
}

// Linux XP2 template ScopedVirtualInstance.GetInstance
template<class Derived, class InstanceType>
InstanceType* ScopedVirtualInstance<Derived, InstanceType>::GetInstance(lua_State* L, int idx, bool bErrorOnFail) {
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

// Linux XP2 template ScopedVirtualInstance.Push
template<class Derived, class InstanceType>
void ScopedVirtualInstance<Derived, InstanceType>::Push(lua_State* L, InstanceType* object) {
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
            if (!ms_pkInitializer) Derived::Register(L);
            ms_pkInitializer->PushMethods(L, lua_gettop(L));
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

// Linux XP2 template ScopedVirtualInstance.DefaultHandleMissingInstance
template<class Derived, class InstanceType>
void ScopedVirtualInstance<Derived, InstanceType>::DefaultHandleMissingInstance(lua_State* L) {
    luaL_error(L, "Instance does not exist.");
}

} // namespace GameCore::Lua
