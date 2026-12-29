#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ClosurePtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ImplicitCast.inl"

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
    m_Closure.bindmemfunc(detail::implicit_cast<MethodType*>(object), method);
}

// Linux XP2 RVA 0x294ab20
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::operator=(const FastDelegate5& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x294ab00
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::operator=(DesiredRetType (*function)(A, B, C, D, E)) {
    bind(function);
}

// Linux XP2 RVA 0x294b450
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::bind(DesiredRetType (*function)(A, B, C, D, E)) {
    m_Closure.bindstaticfunc(this, &FastDelegate5::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x2a522b0
template<class A, class B, class C, class D, class E, class R>
R FastDelegate5<A, B, C, D, E, R>::operator()(A first, B second, C third, D fourth, E fifth) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second, third, fourth, fifth);
}

// Linux XP2 RVA 0x2a52440
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::operator unspecified_bool_type() const {
    return empty() ? nullptr : &SafeBoolStruct::m_nonzero;
}

// Linux XP2 RVA 0x2a522a0
template<class A, class B, class C, class D, class E, class R>
bool FastDelegate5<A, B, C, D, E, R>::operator==(StaticFunctionPtr function) {
    return m_Closure.IsEqualToStaticFuncPtr(function);
}

// Linux XP2 RVA 0x2a52980
template<class A, class B, class C, class D, class E, class R>
bool FastDelegate5<A, B, C, D, E, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x294b4b0
template<class A, class B, class C, class D, class E, class R>
R FastDelegate5<A, B, C, D, E, R>::InvokeStaticFunction(A first, B second, C third, D fourth, E fifth) const {
    return (*m_Closure.GetStaticFunction())(first, second, third, fourth, fifth);
}

} // namespace fastdelegate
