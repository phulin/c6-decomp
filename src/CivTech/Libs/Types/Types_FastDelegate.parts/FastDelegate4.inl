#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ClosurePtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ImplicitCast.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x294a0b0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::FastDelegate4() {
    clear();
}

// Linux XP2 RVA 0x294b8a0
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x294a1b0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::FastDelegate4(const FastDelegate4& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a51df0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::FastDelegate4(DesiredRetType (*function)(A, B, C, D)) {
    bind(function);
}

// Linux XP2 RVA 0x294b3d0
template<class A, class B, class C, class D, class R>
template<class X, class Y>
FastDelegate4<A, B, C, D, R>::FastDelegate4(Y* object, DesiredRetType (X::*method)(A, B, C, D)) {
    m_Closure.bindmemfunc(detail::implicit_cast<X*>(object), method);
}

// Linux XP2 RVA 0x294aaf0
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::operator=(const FastDelegate4& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a52010
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::operator=(DesiredRetType (*function)(A, B, C, D)) {
    bind(function);
}

// Linux XP2 RVA 0x2a52f00
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::bind(DesiredRetType (*function)(A, B, C, D)) {
    m_Closure.bindstaticfunc(this, &FastDelegate4::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x294afc0
template<class A, class B, class C, class D, class R>
R FastDelegate4<A, B, C, D, R>::operator()(A first, B second, C third, D fourth) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second, third, fourth);
}

// Linux XP2 RVA 0x294afa0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::operator unspecified_bool_type() const {
    return empty() ? nullptr : &SafeBoolStruct::m_nonzero;
}

// Linux XP2 RVA 0x2a523b0
template<class A, class B, class C, class D, class R>
bool FastDelegate4<A, B, C, D, R>::operator!=(StaticFunctionPtr function) {
    return !m_Closure.IsEqualToStaticFuncPtr(function);
}

// Linux XP2 RVA 0x294b020
template<class A, class B, class C, class D, class R>
bool FastDelegate4<A, B, C, D, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x2a52f60
template<class A, class B, class C, class D, class R>
R FastDelegate4<A, B, C, D, R>::InvokeStaticFunction(A first, B second, C third, D fourth) const {
    return (*m_Closure.GetStaticFunction())(first, second, third, fourth);
}

} // namespace fastdelegate
