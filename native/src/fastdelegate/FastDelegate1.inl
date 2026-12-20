#pragma once

#include "fastdelegate/FastDelegate1.hpp"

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

} // namespace fastdelegate
