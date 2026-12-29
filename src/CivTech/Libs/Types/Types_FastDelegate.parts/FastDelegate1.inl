#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ClosurePtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ImplicitCast.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x1fcdb40
template<class A, class R>
FastDelegate1<A, R>::FastDelegate1() {
    clear();
}

// Linux XP2 RVA 0x1fcdb70
template<class A, class R>
void FastDelegate1<A, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x2706fe0
template<class A, class R>
FastDelegate1<A, R>::FastDelegate1(DesiredRetType (*function)(A)) {
    bind(function);
}

// Linux XP2 RVA 0x27245a0
template<class A, class R>
FastDelegate1<A, R>::FastDelegate1(const FastDelegate1& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2bbc350
template<class A, class R>
template<class MethodType, class ObjectType>
FastDelegate1<A, R>::FastDelegate1(ObjectType* object, DesiredRetType (MethodType::*method)(A)) {
    m_Closure.bindmemfunc(detail::implicit_cast<MethodType*>(object), method);
}

// Linux XP2 RVA 0x2725650
template<class A, class R>
void FastDelegate1<A, R>::operator=(const FastDelegate1& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x216f5a0
template<class A, class R>
void FastDelegate1<A, R>::bind(DesiredRetType (*function)(A)) {
    m_Closure.bindstaticfunc(this, &FastDelegate1::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x25220d0
template<class A, class R>
R FastDelegate1<A, R>::operator()(A first) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first);
}

// Linux XP2 RVA 0x2724780
template<class A, class R>
bool FastDelegate1<A, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x216f600
template<class A, class R>
R FastDelegate1<A, R>::InvokeStaticFunction(A first) const {
    return (*m_Closure.GetStaticFunction())(first);
}

} // namespace fastdelegate
