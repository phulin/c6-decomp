#pragma once

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "GameCore/Lua/MethodWrapper.inl"
#include "GameCore/Lua/ScopedInstance.inl"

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
    return detail::getScopedInstance<Derived, InstanceType>(L, idx, bErrorOnFail);
}

// Linux XP2 template ScopedVirtualInstance.Push
template<class Derived, class InstanceType>
void ScopedVirtualInstance<Derived, InstanceType>::Push(lua_State* L, InstanceType* object) {
    detail::pushScopedInstance<Derived>(L, object, [L] {
        if (!ms_pkInitializer) Derived::Register(L);
        ms_pkInitializer->PushMethods(L, lua_gettop(L));
    });
}

// Linux XP2 template ScopedVirtualInstance.DefaultHandleMissingInstance
template<class Derived, class InstanceType>
void ScopedVirtualInstance<Derived, InstanceType>::DefaultHandleMissingInstance(lua_State* L) {
    luaL_error(L, "Instance does not exist.");
}

} // namespace GameCore::Lua
