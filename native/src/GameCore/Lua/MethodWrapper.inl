#pragma once

#include "GameCore/Lua/MethodWrapper.hpp"
#include "GameCore/Lua/Args/Functions.inl"

namespace GameCore::Lua {

namespace detail {
template<class Derived, class R, class... A, class Method, std::size_t... I>
int32 invokeMember(lua_State* L, Method func, std::index_sequence<I...>) {
    int first = 0;
    if constexpr (sizeof...(A) != 0) first = Derived::GetStartingArgIndex();
    auto* object = [L] {
        // The generated scoped declarations omit the default error flag.
        if constexpr (std::is_invocable_v<decltype(&Derived::GetInstance), lua_State*, int, bool>)
            return Derived::GetInstance(L, 1, true);
        else
            return Derived::GetInstance(L, 1);
    }();

    // List initialization sequences the Lua conversions left to right.
    std::tuple<A...> args{Args::toValue<A>(L, first + static_cast<int>(I))...};
    return std::apply([&](const auto&... values) {
        if constexpr (std::is_void_v<R>) {
            (object->*func)(values...);
            return 0;
        } else {
            Args::pushValue<R>(L, (object->*func)(values...));
            return 1;
        }
    }, args);
}
} // namespace detail

// Linux XP2 template MethodWrapper.BasicLuaMethodConst
template<class Derived, class InstanceType>
template<class R>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)() const) {
    return detail::invokeMember<Derived, R>(L, func, std::make_index_sequence<0>{});
}

template<class Derived, class InstanceType>
template<class R, class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1) const) {
    return detail::invokeMember<Derived, R, A1>(L, func, std::make_index_sequence<1>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2) const) {
    return detail::invokeMember<Derived, R, A1, A2>(L, func, std::make_index_sequence<2>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3) const) {
    return detail::invokeMember<Derived, R, A1, A2, A3>(L, func, std::make_index_sequence<3>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4) const) {
    return detail::invokeMember<Derived, R, A1, A2, A3, A4>(L, func, std::make_index_sequence<4>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5) const) {
    return detail::invokeMember<Derived, R, A1, A2, A3, A4, A5>(L, func, std::make_index_sequence<5>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5, class A6>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5, A6) const) {
    return detail::invokeMember<Derived, R, A1, A2, A3, A4, A5, A6>(L, func, std::make_index_sequence<6>{});
}

// Linux XP2 template MethodWrapper.BasicLuaMethod
template<class Derived, class InstanceType>
template<class R>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)()) {
    return detail::invokeMember<Derived, R>(L, func, std::make_index_sequence<0>{});
}

template<class Derived, class InstanceType>
template<class R, class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1)) {
    return detail::invokeMember<Derived, R, A1>(L, func, std::make_index_sequence<1>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2)) {
    return detail::invokeMember<Derived, R, A1, A2>(L, func, std::make_index_sequence<2>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4)) {
    return detail::invokeMember<Derived, R, A1, A2, A3, A4>(L, func, std::make_index_sequence<4>{});
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5)) {
    return detail::invokeMember<Derived, R, A1, A2, A3, A4, A5>(L, func, std::make_index_sequence<5>{});
}

template<class Derived, class InstanceType>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)()) {
    return detail::invokeMember<Derived, void>(L, func, std::make_index_sequence<0>{});
}

template<class Derived, class InstanceType>
template<class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1)) {
    return detail::invokeMember<Derived, void, A1>(L, func, std::make_index_sequence<1>{});
}

template<class Derived, class InstanceType>
template<class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2)) {
    return detail::invokeMember<Derived, void, A1, A2>(L, func, std::make_index_sequence<2>{});
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3)) {
    return detail::invokeMember<Derived, void, A1, A2, A3>(L, func, std::make_index_sequence<3>{});
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3, A4)) {
    return detail::invokeMember<Derived, void, A1, A2, A3, A4>(L, func, std::make_index_sequence<4>{});
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3, A4, A5)) {
    return detail::invokeMember<Derived, void, A1, A2, A3, A4, A5>(L, func, std::make_index_sequence<5>{});
}

} // namespace GameCore::Lua
