#pragma once

#include "GameCore/Lua/MethodWrapper.hpp"

#include <cstring>

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d48270
inline void PushScopedInstanceTypeName(lua_State* L, int index) {
    if (lua_type(L, index) == detail::table)
        lua_getfield(L, index, "TypeName");
    else
        lua_pushnil(L);
}

// Linux XP2 RVA 0x2d482b0
inline bool CheckScopedInstanceType(lua_State* L, int index, const char* type) {
    PushScopedInstanceTypeName(L, index);
    const bool match = lua_isstring(L, -1) && std::strcmp(lua_tolstring(L, -1, nullptr), type) == 0;
    lua_settop(L, -2);
    return match;
}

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

template<class Derived, bool Virtual, class InstanceType>
void pushScopedInstance(lua_State* L, InstanceType* object) {
    if (!object) {
        lua_pushnil(L);
        return;
    }

    lua_getfield(L, globals, Derived::GetTypeName());
    if (lua_type(L, -1) == nil) {
        lua_settop(L, -2);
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
        lua_setfield(L, globals, Derived::GetTypeName());
        if constexpr (Virtual) {
            if (!Derived::ms_pkInitializer) Derived::Register(L);
            Derived::ms_pkInitializer->PushMethods(L, lua_gettop(L));
        } else {
            Derived::PushMethods(L, lua_gettop(L));
        }
    }

    const int type = lua_gettop(L);
    lua_pushstring(L, "__instances");
    lua_rawget(L, -2);
    const int instances = lua_gettop(L);
    lua_pushlightuserdata(L, object);
    lua_rawget(L, -2);
    if (lua_type(L, -1) == nil) {
        lua_settop(L, -2);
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

template<class Derived, class InstanceType>
class ScopedInstance : public MethodWrapper<Derived, InstanceType> {
public:
    // Linux XP2 template ScopedInstance.GetStartingArgIndex
    static constexpr int GetStartingArgIndex() { return 2; }

    // Linux XP2 template ScopedInstance.GetInstance
    static InstanceType* GetInstance(lua_State* L, int index, bool errorOnFail = true) {
        return detail::getScopedInstance<Derived, InstanceType>(L, index, errorOnFail);
    }

    // Linux XP2 template ScopedInstance.Push
    static void Push(lua_State* L, InstanceType* object) {
        detail::pushScopedInstance<Derived, false>(L, object);
    }

protected:
    // Linux XP2 template ScopedInstance.DefaultHandleMissingInstance
    static void DefaultHandleMissingInstance(lua_State* L) {
        luaL_error(L, "Instance does not exist.");
    }
};

} // namespace GameCore::Lua
