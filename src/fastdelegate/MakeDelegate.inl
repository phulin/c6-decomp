#pragma once

#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/FastDelegate4.hpp"
#include "fastdelegate/FastDelegate5.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x203b980
template<class MethodType, class ObjectType, class A, class B, class R>
FastDelegate2<A, B, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B)) {
    return FastDelegate2<A, B, R>(object, method);
}

// Linux XP2 RVA 0x2ceeaa0
template<class MethodType, class ObjectType, class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B, C, D, E)) {
    return FastDelegate5<A, B, C, D, E, R>(object, method);
}

// Linux XP2 RVA 0x2cec410
template<class MethodType, class ObjectType, class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B, C, D)) {
    return FastDelegate4<A, B, C, D, R>(object, method);
}

} // namespace fastdelegate
