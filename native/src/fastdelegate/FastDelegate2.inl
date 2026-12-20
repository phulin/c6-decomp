#pragma once

#include "fastdelegate/FastDelegate2.hpp"
#include "fastdelegate/detail/ClosurePtr.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x2053670
template<class A, class B, class R>
template<class C, class D>
FastDelegate2<A, B, R>::FastDelegate2(D* object, DesiredRetType (C::*method)(A, B)) {
    C* base = object;
    m_Closure.bindmemfunc(base, method);
}

// Linux XP2 RVA 0x2053bc0
template<class A, class B, class R>
R FastDelegate2<A, B, R>::operator()(A first, B second) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second);
}

} // namespace fastdelegate
