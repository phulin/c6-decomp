#pragma once

#include "Types/Vector.inl"

namespace Types {

// Linux XP2 RVA 0x1ff5020
template<class T, class A>
Vector<T, A>::Vector(unsigned count) : m_nCurrSize(0), m_nPadding(0) {
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
    resize(count);
}

} // namespace Types
