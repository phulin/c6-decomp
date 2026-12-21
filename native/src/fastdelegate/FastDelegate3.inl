#pragma once

#include "fastdelegate/FastDelegate3.hpp"

namespace fastdelegate {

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

} // namespace fastdelegate
