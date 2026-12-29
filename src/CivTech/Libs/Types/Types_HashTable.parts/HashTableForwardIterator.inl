#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"

namespace Types {

// Linux XP2 RVA 0x28e96d0
template<class T>
HashTableForwardIterator<T>::HashTableForwardIterator(HashTableView<T> view, uint index)
    : m_iCurr(index), m_kView(view) {
    AdvanceIfNeeded();
}

// Linux XP2 RVA 0x28e8cc0
template<class T>
typename HashTable_Base<T>::iterator HashTable_Base<T>::begin() {
    return iterator(View(), 0);
}

// Linux XP2 RVA 0x28e8d20
template<class T>
typename HashTable_Base<T>::iterator HashTable_Base<T>::end() {
    return iterator(View(), m_nCapacity);
}

// Linux XP2 RVA 0x28e9720
template<class T>
void HashTableForwardIterator<T>::AdvanceIfNeeded() {
    while (m_iCurr < m_kView.m_nCapacity && m_kView.m_pHashes[m_iCurr] == ~0u)
        ++m_iCurr;
}

// Linux XP2 RVA 0x28e8d80
template<class T>
HashTableForwardIterator<T>& HashTableForwardIterator<T>::operator++() {
    ++m_iCurr;
    AdvanceIfNeeded();
    return *this;
}

// Linux XP2 RVA 0x28e8d70
template<class T>
T& HashTableForwardIterator<T>::value() const {
    return m_kView.m_pValues[m_iCurr];
}

// Linux XP2 RVA 0x2bfd740
template<class T>
T& HashTableForwardIterator<T>::operator*() const {
    return m_kView.m_pValues[m_iCurr];
}

// Linux XP2 RVA 0x28e8d00
template<class T>
bool HashTableForwardIterator<T>::operator!=(const HashTableForwardIterator& it) const {
    return !(it == *this);
}

// Linux XP2 RVA 0x28e9750
template<class T>
bool HashTableForwardIterator<T>::operator==(const HashTableForwardIterator& it) const {
    return m_iCurr == it.m_iCurr;
}

} // namespace Types
