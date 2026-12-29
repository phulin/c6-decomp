#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ClosurePtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ImplicitCast.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x2a51fc0
template<class A, class B, class R>
FastDelegate2<A, B, R>::FastDelegate2() {
    clear();
}

// Linux XP2 RVA 0x2a53500
template<class A, class B, class R>
void FastDelegate2<A, B, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x294a270
template<class A, class B, class R>
FastDelegate2<A, B, R>::FastDelegate2(const FastDelegate2& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a51f10
template<class A, class B, class R>
FastDelegate2<A, B, R>::FastDelegate2(DesiredRetType (*function)(A, B)) {
    bind(function);
}

// Linux XP2 RVA 0x2053670
template<class A, class B, class R>
template<class C, class D>
FastDelegate2<A, B, R>::FastDelegate2(D* object, DesiredRetType (C::*method)(A, B)) {
    m_Closure.bindmemfunc(detail::implicit_cast<C*>(object), method);
}

// Linux XP2 RVA 0x2053bc0
template<class A, class B, class R>
R FastDelegate2<A, B, R>::operator()(A first, B second) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second);
}

// Linux XP2 RVA 0x294a140
template<class A, class B, class R>
void FastDelegate2<A, B, R>::operator=(const FastDelegate2& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a52040
template<class A, class B, class R>
void FastDelegate2<A, B, R>::operator=(DesiredRetType (*function)(A, B)) {
    bind(function);
}

// Linux XP2 RVA 0x278b270
template<class A, class B, class R>
void FastDelegate2<A, B, R>::bind(DesiredRetType (*function)(A, B)) {
    m_Closure.bindstaticfunc(this, &FastDelegate2::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x2a52180
template<class A, class B, class R>
FastDelegate2<A, B, R>::operator unspecified_bool_type() const {
    return empty() ? nullptr : &SafeBoolStruct::m_nonzero;
}

// Linux XP2 RVA 0x2a536f0
template<class A, class B, class R>
bool FastDelegate2<A, B, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x278b2d0
template<class A, class B, class R>
R FastDelegate2<A, B, R>::InvokeStaticFunction(A first, B second) const {
    return (*m_Closure.GetStaticFunction())(first, second);
}

} // namespace fastdelegate
