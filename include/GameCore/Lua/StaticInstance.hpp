#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/MethodWrapper.hpp"

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class StaticInstance : public MethodWrapper<Derived, InstanceType> {
public:
    // Linux XP2 template StaticInstance.GetStartingArgIndex
    static constexpr int GetStartingArgIndex() { return 1; }

    // Linux XP2 template StaticInstance.Register
    static void Register(lua_State* L) {
        detail::registerProtected(L, pRegister);
    }

protected:
    // Linux XP2 template StaticInstance.RegisterMethod
    static void RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
        detail::setMethod(L, -2, funcName, func);
    }

    // Linux XP2 template StaticInstance.pRegister
    static int pRegister(lua_State* L) {
        detail::pushGlobalTable(L, Derived::GetInstanceName());
        Derived::RegisterMembers(L);
        return 0;
    }
};

} // namespace GameCore::Lua
