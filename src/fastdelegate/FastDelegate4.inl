#pragma once

#include "fastdelegate/FastDelegate4.hpp"
#include "fastdelegate/detail/ClosurePtr.inl"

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

} // namespace fastdelegate
