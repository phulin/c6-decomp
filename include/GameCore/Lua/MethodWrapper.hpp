#pragma once

#include "GameCore/Lua/Args/Functions.hpp"

#include <tuple>
#include <utility>

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class MethodWrapper {
protected:
    // Linux XP2 template MethodWrapper.BasicLuaMethodConst
    template<class R, class... A>
    static int BasicLuaMethod(lua_State* L, R (InstanceType::*func)(A...) const) {
        return invoke<R, A...>(L, func, std::index_sequence_for<A...>{});
    }

    // Linux XP2 template MethodWrapper.BasicLuaMethod
    template<class R, class... A>
    static int BasicLuaMethod(lua_State* L, R (InstanceType::*func)(A...)) {
        return invoke<R, A...>(L, func, std::index_sequence_for<A...>{});
    }

private:
    template<class R, class... A, class Method, std::size_t... I>
    static int invoke(lua_State* L, Method func, std::index_sequence<I...>) {
        int index = 0;
        if constexpr (sizeof...(A) != 0) index = Derived::GetStartingArgIndex();
        InstanceType* object = Derived::GetInstance(L, 1);
        // List initialization sequences the Lua conversions left to right.
        std::tuple<A...> args{Args::toValue<A>(L, index + static_cast<int>(I))...};
        return std::apply([&](auto... values) {
            if constexpr (std::is_void_v<R>) {
                (object->*func)(values...);
                return 0;
            } else {
                Args::pushValue<R>(L, (object->*func)(values...));
                return 1;
            }
        }, args);
    }
};

} // namespace GameCore::Lua
