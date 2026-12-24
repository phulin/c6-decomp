#pragma once

#include "fastdelegate/FastDelegate5.hpp"
#include "fastdelegate/detail/ClosurePtr.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x2a51f60
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5() {
    clear();
}

// Linux XP2 RVA 0x2a534d0
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x294a240
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5(const FastDelegate5& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a51e80
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5(DesiredRetType (*function)(A, B, C, D, E)) {
    bind(function);
}

// Linux XP2 RVA 0x2ceeab0
template<class A, class B, class C, class D, class E, class R>
template<class MethodType, class ObjectType>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5(ObjectType* object, DesiredRetType (MethodType::*method)(A, B, C, D, E)) {
    MethodType* base = object;
    m_Closure.bindmemfunc(base, method);
}

} // namespace fastdelegate
