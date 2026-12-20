#pragma once

#include "GameCore/Lua/ScopedInstance.hpp"
#include "GameCore/Lua/MethodWrapper.inl"

namespace GameCore::Lua {

namespace detail {
template<class Derived, class InstanceType>
InstanceType* getScopedInstance(lua_State* L, int index, bool errorOnFail) {
    const int top = lua_gettop(L);
    InstanceType* result = nullptr;
    if (CheckScopedInstanceType(L, index, Derived::GetTypeName())) {
        if (lua_type(L, index) == table) {
            lua_getfield(L, index, "__instance");
            if (lua_type(L, -1) == lightUserdata)
                result = static_cast<InstanceType*>(lua_touserdata(L, -1));
        }
        lua_settop(L, top);
    }
    if (!result && errorOnFail) {
        if (index == 1)
            luaL_error(L, "Not a valid instance.  Either the instance is NULL or you used '.' instead of ':'.");
        Derived::HandleMissingInstance(L);
    }
    return result;
}

template<class Derived, class InstanceType, class PushMethods>
void pushScopedInstance(lua_State* L, InstanceType* object, PushMethods pushMethods) {
    if (!object) {
        lua_pushnil(L);
        return;
    }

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
        pushMethods();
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
}
} // namespace detail

// Linux XP2 template ScopedInstance.GetStartingArgIndex
template<class Derived, class InstanceType>
const int ScopedInstance<Derived, InstanceType>::GetStartingArgIndex() {
    return PARAM_START_INDEX;
}

// Linux XP2 template ScopedInstance.GetInstance
template<class Derived, class InstanceType>
InstanceType* ScopedInstance<Derived, InstanceType>::GetInstance(lua_State* L, int idx, bool bErrorOnFail) {
    return detail::getScopedInstance<Derived, InstanceType>(L, idx, bErrorOnFail);
}

// Linux XP2 template ScopedInstance.Push
template<class Derived, class InstanceType>
void ScopedInstance<Derived, InstanceType>::Push(lua_State* L, InstanceType* object) {
    detail::pushScopedInstance<Derived>(L, object, [L] {
        Derived::PushMethods(L, lua_gettop(L));
    });
}

// Linux XP2 template ScopedInstance.DefaultHandleMissingInstance
template<class Derived, class InstanceType>
void ScopedInstance<Derived, InstanceType>::DefaultHandleMissingInstance(lua_State* L) {
    luaL_error(L, "Instance does not exist.");
}

} // namespace GameCore::Lua
