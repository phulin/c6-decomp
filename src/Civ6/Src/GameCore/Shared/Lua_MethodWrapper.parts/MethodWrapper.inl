#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Reconstruction/src/GameCore/Lua/Args/Functions.inl"

namespace GameCore::Lua {

// Linux XP2 template MethodWrapper.BasicLuaMethodConst
template<class Derived, class InstanceType>
template<class R>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)() const) {
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)());
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5, class A6>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5, A6) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4)), Args::convert<A6>(Args::read<A6>(L, first + 5))));
    return 1;
}

// Linux XP2 template MethodWrapper.BasicLuaMethod
template<class Derived, class InstanceType>
template<class R>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)()) {
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)());
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4))));
    return 1;
}

template<class Derived, class InstanceType>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)() const) {
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)();
    return 0;
}

template<class Derived, class InstanceType>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)()) {
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)();
    return 0;
}

template<class Derived, class InstanceType>
template<class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3, A4)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3, A4, A5)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4)));
    return 0;
}

} // namespace GameCore::Lua
