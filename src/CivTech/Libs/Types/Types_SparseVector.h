#pragma once

namespace Types {

template<class T>
struct SparseVectorNodePolicy {
    bool m_bDeleted;
    unsigned int uiNext;
    T data;
    // XP2 declaration 0x27bbbe0
    SparseVectorNodePolicy();
    SparseVectorNodePolicy(const T &);
    SparseVectorNodePolicy(T &&);
    // XP2 declaration 0x27bbbd0
    unsigned int SV_GetNext() const;
    // XP2 declaration 0x27bbcd0
    void SV_SetNext(unsigned int uiNodeIndex);
    // XP2 declaration 0x27bbcb0
    bool SV_GetDeleted() const;
    // XP2 declaration 0x27bbbc0
    void SV_SetDeleted(bool bDeleted);
    // XP2 declaration 0x27bbcc0
    void SV_Free();
};

} // namespace Types

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Types {

template<class T, class TLinearAlloc>
class SparseVector {
    using VectorType = ::Types::Vector<T, TLinearAlloc >;
    static const unsigned int ms_uiAnchorNodeIndex = 268435455;
protected:
    unsigned int m_uiFirstEmpty;
    unsigned int m_uiSize;
    VectorType m_vec;
public:
    // XP2 declaration 0x27bb690
    // XP2 declaration 0x2d4da40
    // XP2 declaration 0x2d56e60
    SparseVector();
    SparseVector(unsigned int);
    // XP2 declaration 0x27bb6a0
    // XP2 declaration 0x2d4d8e0
    // XP2 declaration 0x2d56d50
    ~SparseVector();
    // XP2 declaration 0x27bb6b0
    void Reserve(unsigned int uiResSize);
    // XP2 declaration 0x2d4de50
    // XP2 declaration 0x2d57270
    unsigned int Alloc(const T & x);
    unsigned int Alloc(T &&);
    // XP2 declaration 0x27bb6e0
    unsigned int Alloc();
    unsigned int Recycle(const T &);
    // XP2 declaration 0x27bb780
    bool is_element_valid(unsigned int uiIndex) const;
    unsigned int size() const;
    unsigned int max_active_index() const;
    unsigned int capacity() const;
    // XP2 declaration 0x27bb6c0
    // XP2 declaration 0x2d4d8c0
    // XP2 declaration 0x2d56d30
    void clear();
    // XP2 declaration 0x27bb760
    void destroy();
    // XP2 declaration 0x27bb7d0
    void Free(unsigned int uiIndex);
    // XP2 declaration 0x2d4dd50
    // XP2 declaration 0x2d57100
    bool FreeIfDeleted(unsigned int uiIndex);
    void operator=(const SparseVector &);
    // XP2 declaration 0x27bb7c0
    // XP2 declaration 0x2d4db30
    // XP2 declaration 0x2d56f50
    T & operator[](unsigned int ui);
    // XP2 declaration 0x2d571e0
    const T & operator[](unsigned int ui) const;
    unsigned int CalcIndex(const void *) const;
    const byte * GetStoragePtr() const;
    unsigned int GetActiveStorageSize() const;
};

} // namespace Types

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
    unsigned uiPos;
    if (m_uiFirstEmpty == ms_uiAnchorNodeIndex) {
        uiPos = m_vec.size();
        unsigned uiIndex = m_vec.push_back();
        m_vec[uiIndex].SV_SetDeleted(false);
    } else {
        uiPos = m_uiFirstEmpty;
        T* pTemp = &m_vec[uiPos];
        m_uiFirstEmpty = pTemp->SV_GetNext();
        ::new (pTemp) T();
        pTemp->SV_SetDeleted(false);
    }
    ++m_uiSize;
    return uiPos;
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
    if (uiIndex < m_uiFirstEmpty) {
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

namespace Types {

template<class T, class A>
const T& SparseVector<T, A>::operator[](unsigned index) const { return m_vec[index]; }

} // namespace Types
