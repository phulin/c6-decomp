#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.parts/MethodWrapper.inl"

namespace GameCore::Lua {

template<class Derived, class InstanceType>
std::unique_ptr<Derived> StaticVirtualInstance<Derived, InstanceType>::ms_pkInitializer;

// Linux XP2 template StaticVirtualInstance.GetStartingArgIndex
template<class Derived, class InstanceType>
const int StaticVirtualInstance<Derived, InstanceType>::GetStartingArgIndex() {
    return PARAM_START_INDEX;
}

// Linux XP2 template StaticVirtualInstance.RegisterMethods
template<class Derived, class InstanceType>
void StaticVirtualInstance<Derived, InstanceType>::RegisterMethods(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 template StaticVirtualInstance.RegisterMethod
template<class Derived, class InstanceType>
void StaticVirtualInstance<Derived, InstanceType>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    hks_pushnamedcclosure(L, func, 0, "func", 0);
    lua_setfield(L, -2, funcName);
}

// Linux XP2 template StaticVirtualInstance.pRegister
template<class Derived, class InstanceType>
int StaticVirtualInstance<Derived, InstanceType>::pRegister(lua_State* L) {
    const char* name = Derived::GetInstanceName();
    lua_getglobal(L, name);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, name);
    }
    if (!ms_pkInitializer) Derived::Register(L);
    ms_pkInitializer->RegisterMembers(L);
    return 0;
}

} // namespace GameCore::Lua
