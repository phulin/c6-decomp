#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/MethodWrapper.hpp"

#include <memory>

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class StaticVirtualInstance : public MethodWrapper<Derived, InstanceType> {
public:
    // Linux XP2 template StaticVirtualInstance.GetStartingArgIndex
    static constexpr int GetStartingArgIndex() { return 1; }

    // Linux XP2 template StaticVirtualInstance.RegisterMethods
    static void RegisterMethods(lua_State* L) {
        detail::registerProtected(L, pRegister);
    }

protected:
    // XP1/XP2 initializers share this slot. Preserve the concrete deleter
    // without inserting a new virtual destructor ahead of the method slot.
    inline static std::shared_ptr<Derived> ms_pkInitializer;

    // Linux XP2 template StaticVirtualInstance.RegisterMethod
    static void RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
        detail::setMethod(L, -2, funcName, func);
    }

    // Linux XP2 template StaticVirtualInstance.pRegister
    static int pRegister(lua_State* L) {
        detail::pushGlobalTable(L, Derived::GetInstanceName());
        if (!ms_pkInitializer) Derived::Register(L);
        ms_pkInitializer->RegisterMembers(L);
        return 0;
    }
};

} // namespace GameCore::Lua
