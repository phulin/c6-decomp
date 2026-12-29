#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.parts/MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"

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
        if (lua_type(L, idx) == detail::table) {
            lua_getfield(L, idx, "__instance");
            if (lua_type(L, -1) == detail::lightUserdata) {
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
