#pragma once

#include "Types/ConstHashTableForwardIterator.hpp"

namespace Types {

// Linux XP2 RVA 0x2bfdfb0
template<class T>
ConstHashTableForwardIterator<T>::ConstHashTableForwardIterator(const HashTableView<T> view, const uint index)
    : m_iCurr(index), m_kView(view) {
    AdvanceIfNeeded();
}

// Linux XP2 RVA 0x2bfdfd0
template<class T>
void ConstHashTableForwardIterator<T>::AdvanceIfNeeded() {
    while (m_iCurr < m_kView.m_nCapacity && m_kView.m_pHashes[m_iCurr] == ~0u)
        ++m_iCurr;
}

// Linux XP2 RVA 0x2bfd8b0
template<class T>
const T& ConstHashTableForwardIterator<T>::operator*() const { return m_kView.m_pValues[m_iCurr]; }

// Linux XP2 RVA 0x2bfcbb0
template<class T>
ConstHashTableForwardIterator<T>& ConstHashTableForwardIterator<T>::operator++() {
    ++m_iCurr;
    AdvanceIfNeeded();
    return *this;
}

// Linux XP2 RVA 0x2bfe000
template<class T>
bool ConstHashTableForwardIterator<T>::operator==(const ConstHashTableForwardIterator& it) const {
    return m_iCurr == it.m_iCurr;
}

// Linux XP2 RVA 0x2bfcb20
template<class T>
bool ConstHashTableForwardIterator<T>::operator!=(const ConstHashTableForwardIterator& it) const {
    return !(it == *this);
}

// Linux XP2 RVA 0x2c2ccc0
template<class T>
const uint ConstHashTableForwardIterator<T>::key() const { return m_kView.m_pHashes[m_iCurr]; }

// Linux XP2 RVA 0x2c2ccd0
template<class T>
const T& ConstHashTableForwardIterator<T>::value() const { return m_kView.m_pValues[m_iCurr]; }

} // namespace Types
