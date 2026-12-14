#pragma once

#include "GameCore/Lua/ScopedInstance.hpp"

#include <memory>

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class ScopedVirtualInstance : public MethodWrapper<Derived, InstanceType> {
public:
    // Linux XP2 template ScopedVirtualInstance.GetStartingArgIndex
    static constexpr int GetStartingArgIndex() { return 2; }

    // Linux XP2 template ScopedVirtualInstance.GetInstance
    static InstanceType* GetInstance(lua_State* L, int index, bool errorOnFail = true) {
        return detail::getScopedInstance<Derived, InstanceType>(L, index, errorOnFail);
    }

    // Linux XP2 template ScopedVirtualInstance.Push
    static void Push(lua_State* L, InstanceType* object) {
        detail::pushScopedInstance<Derived, true>(L, object);
    }

protected:
    inline static std::unique_ptr<Derived> ms_pkInitializer;
    template<class D, bool Virtual, class T>
    friend void detail::pushScopedInstance(lua_State*, T*);

    // Linux XP2 template ScopedVirtualInstance.DefaultHandleMissingInstance
    static void DefaultHandleMissingInstance(lua_State* L) {
        luaL_error(L, "Instance does not exist.");
    }
};

} // namespace GameCore::Lua
