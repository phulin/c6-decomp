#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ClosurePtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ImplicitCast.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x2c66c70
template<class A, class B, class C, class R>
template<class MethodType, class ObjectType>
FastDelegate3<A, B, C, R>::FastDelegate3(ObjectType* object, DesiredRetType (MethodType::*method)(A, B, C)) {
    m_Closure.bindmemfunc(detail::implicit_cast<MethodType*>(object), method);
}

// Linux XP2 RVA 0x2706fb0
template<class A, class B, class C, class R>
FastDelegate3<A, B, C, R>::FastDelegate3(DesiredRetType (*function)(A, B, C)) {
    bind(function);
}

// Linux XP2 RVA 0x2724570
template<class A, class B, class C, class R>
FastDelegate3<A, B, C, R>::FastDelegate3(const FastDelegate3& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2725640
template<class A, class B, class C, class R>
void FastDelegate3<A, B, C, R>::operator=(const FastDelegate3& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2708530
template<class A, class B, class C, class R>
void FastDelegate3<A, B, C, R>::bind(DesiredRetType (*function)(A, B, C)) {
    m_Closure.bindstaticfunc(this, &FastDelegate3::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x2724730
template<class A, class B, class C, class R>
R FastDelegate3<A, B, C, R>::operator()(A first, B second, C third) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second, third);
}

// Linux XP2 RVA 0x2724720
template<class A, class B, class C, class R>
bool FastDelegate3<A, B, C, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x2708590
template<class A, class B, class C, class R>
R FastDelegate3<A, B, C, R>::InvokeStaticFunction(A first, B second, C third) const {
    return (*m_Closure.GetStaticFunction())(first, second, third);
}

} // namespace fastdelegate
