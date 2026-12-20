#pragma once

#include "GameCore/Lua/StaticInstance.hpp"
#include "GameCore/Lua/MethodWrapper.inl"

namespace GameCore::Lua {

// Linux XP2 template StaticInstance.GetStartingArgIndex
template<class Derived, class InstanceType>
const int StaticInstance<Derived, InstanceType>::GetStartingArgIndex() {
    return 1;
}

// Linux XP2 template StaticInstance.Register
template<class Derived, class InstanceType>
void StaticInstance<Derived, InstanceType>::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 template StaticInstance.RegisterMethod
template<class Derived, class InstanceType>
void StaticInstance<Derived, InstanceType>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    hks_pushnamedcclosure(L, func, 0, "func", 0);
    lua_setfield(L, -2, funcName);
}

// Linux XP2 template StaticInstance.pRegister
template<class Derived, class InstanceType>
int StaticInstance<Derived, InstanceType>::pRegister(lua_State* L) {
    detail::pushGlobalTable(L, Derived::GetInstanceName());
    Derived::RegisterMembers(L);
    return 0;
}

} // namespace GameCore::Lua
