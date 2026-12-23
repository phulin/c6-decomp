#pragma once

#include "Types/SparseVector.hpp"
#include "Types/SparseVectorNodePolicy.hpp"
#include "Types/Vector.inl"
#include <new>

namespace Types {

// Linux XP2 RVA 0x27bb690
template<class T, class A>
SparseVector<T, A>::SparseVector() : m_uiFirstEmpty(ms_uiAnchorNodeIndex), m_uiSize(0) {}

// Linux XP2 RVA 0x27bb6a0
template<class T, class A>
SparseVector<T, A>::~SparseVector() = default;

// Linux XP2 RVA 0x27bb6c0
template<class T, class A>
void SparseVector<T, A>::clear() {
    m_uiFirstEmpty = ms_uiAnchorNodeIndex;
    m_vec.clear();
    m_uiSize = 0;
}

// Linux XP2 RVA 0x27bb6e0
template<class T, class A>
unsigned SparseVector<T, A>::Alloc() {
    unsigned index = m_uiFirstEmpty;
    if (index == ms_uiAnchorNodeIndex) {
        index = m_vec.size();
        m_vec[m_vec.push_back()].SV_SetDeleted(false);
    } else {
        auto& node = m_vec[index];
        m_uiFirstEmpty = node.SV_GetNext();
        ::new (&node) T();
        node.SV_SetDeleted(false);
    }
    ++m_uiSize;
    return index;
}

// Linux XP2 RVA 0x2d4de50
template<class T, class A>
unsigned SparseVector<T, A>::Alloc(const T& value) {
    unsigned index = m_uiFirstEmpty;
    if (index == ms_uiAnchorNodeIndex) {
        index = m_vec.size();
        m_vec[m_vec.push_back(value)].SV_SetDeleted(false);
    } else {
        auto& node = m_vec[index];
        m_uiFirstEmpty = node.SV_GetNext();
        node.~T();
        ::new (&node) T(value);
        node.SV_SetDeleted(false);
    }
    ++m_uiSize;
    return index;
}

// Linux XP2 RVA 0x27bbbc0
template<class T>
void SparseVectorNodePolicy<T>::SV_SetDeleted(bool deleted) {
    m_bDeleted = deleted;
}

// Linux XP2 RVA 0x27bbbd0
template<class T>
unsigned SparseVectorNodePolicy<T>::SV_GetNext() const {
    return uiNext;
}

// Linux XP2 RVA 0x27bbbe0
template<class T>
SparseVectorNodePolicy<T>::SparseVectorNodePolicy() = default;

} // namespace Types
