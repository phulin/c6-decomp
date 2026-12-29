#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"

namespace Types {

// Linux XP2 RVA 0x26c6e70
template<class T, class A>
Vector<T, A>::Vector() : m_nCurrSize(0), m_nPadding(0) {
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
}

// Linux XP2 RVA 0x2007590
template<class T, class A>
Vector<T, A>::Vector(const A& kAlloc) : A(kAlloc), m_nCurrSize(0), m_nPadding(0) {
    m_kBlock.pBlock = nullptr;
    m_kBlock.nElements = 0;
}

// Linux XP2 RVA 0x26c64e0
template<class T, class A>
Vector<T, A>::~Vector() {
    Destroy(m_kBlock.pBlock, m_nCurrSize);
    this->FreeLinearBlock(m_kBlock);
}

// Linux XP2 RVA 0x26c6510
template<class T, class A>
void Vector<T, A>::Destroy(T* elements, unsigned count) {
    for (unsigned i = 0; i < count; ++i) elements[i].~T();
}

} // namespace Types
