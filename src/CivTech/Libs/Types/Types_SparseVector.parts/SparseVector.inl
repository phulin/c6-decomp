#pragma once

#include "CivTech/Libs/Types/Types_SparseVector.h"
#include "CivTech/Libs/Types/Types_SparseVector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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

// Linux XP2 RVA 0x27bbcb0
template<class T>
bool SparseVectorNodePolicy<T>::SV_GetDeleted() const { return m_bDeleted; }

// Linux XP2 RVA 0x27bbcd0
template<class T>
void SparseVectorNodePolicy<T>::SV_SetNext(unsigned uiNodeIndex) { uiNext = uiNodeIndex; }

// Linux XP2 RVA 0x27bbcc0
template<class T>
void SparseVectorNodePolicy<T>::SV_Free() {}

// Linux XP2 RVA 0x27bb6b0
template<class T, class A>
void SparseVector<T, A>::Reserve(unsigned uiResSize) { m_vec.reserve(uiResSize); }

// Linux XP2 RVA 0x27bb760
template<class T, class A>
void SparseVector<T, A>::destroy() {
    clear();
    m_vec.deallocate();
}

// Linux XP2 RVA 0x27bb780
template<class T, class A>
bool SparseVector<T, A>::is_element_valid(unsigned uiIndex) const {
    return uiIndex < m_vec.size() && !m_vec[uiIndex].SV_GetDeleted();
}

// Linux XP2 RVA 0x27bb7c0
template<class T, class A>
T& SparseVector<T, A>::operator[](unsigned ui) { return m_vec[ui]; }

// The free nodes form a list. Keep the lowest one at its head.
// Linux XP2 RVA 0x27bb7d0
template<class T, class A>
void SparseVector<T, A>::Free(unsigned uiIndex) {
    T& node = m_vec[uiIndex];
    node.SV_Free();
    node.SV_SetDeleted(true);
    if (m_uiFirstEmpty > uiIndex) {
        node.SV_SetNext(m_uiFirstEmpty);
        m_uiFirstEmpty = uiIndex;
    } else {
        T& first = m_vec[m_uiFirstEmpty];
        node.SV_SetNext(first.SV_GetNext());
        first.SV_SetNext(uiIndex);
    }
    --m_uiSize;
}

// Linux XP2 RVA 0x2d4dd50
template<class T, class A>
bool SparseVector<T, A>::FreeIfDeleted(unsigned uiIndex) {
    T& node = m_vec[uiIndex];
    if (!node.SV_GetDeleted()) return false;
    if (m_uiFirstEmpty > uiIndex) {
        node.SV_SetNext(m_uiFirstEmpty);
        m_uiFirstEmpty = uiIndex;
    } else {
        T& first = m_vec[m_uiFirstEmpty];
        node.SV_SetNext(first.SV_GetNext());
        first.SV_SetNext(uiIndex);
    }
    --m_uiSize;
    return true;
}

} // namespace Types
