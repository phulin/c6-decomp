#pragma once

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace Types {

// Linux XP2 RVA 0x1ff5020
template<class T, class A>
Vector<T, A>::Vector(unsigned count) : m_nCurrSize(0), m_nPadding(0) {
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
    resize(count);
}

// Linux XP2 RVA 0x206bb10
template<class T, class A>
Vector<T, A>::Vector(unsigned count, const T& value) : m_nCurrSize(0), m_nPadding(0) {
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
    resize(count, value);
}

} // namespace Types
