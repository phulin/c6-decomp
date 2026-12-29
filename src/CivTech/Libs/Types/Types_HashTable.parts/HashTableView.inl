#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"

namespace Types {

// Linux XP2 RVA 0x2bfdf80
// Linux XP2 RVA 0x2c03b30
template<class T>
HashTableView<T>::HashTableView(uint capacity, uint elements, uint* hashes, T* values)
    : m_nCapacity(0), m_nElements(0), m_pHashes(nullptr), m_pValues(nullptr) {
    Reset(capacity, elements, hashes, values);
}

// Linux XP2 RVA 0x2bfdfa0
// Linux XP2 RVA 0x2c03b50
template<class T>
void HashTableView<T>::Reset(uint capacity, uint elements, uint* hashes, T* values) {
    m_nCapacity = capacity;
    m_nElements = elements;
    m_pHashes = hashes;
    m_pValues = values;
}

} // namespace Types
