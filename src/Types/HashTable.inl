#pragma once

#include "Types/HashTable.hpp"

namespace Types {

// Linux XP2 RVA 0x28e8bb0
// Linux XP2 RVA 0x2bfd440
// Linux XP2 RVA 0x2c313a0
template<class T, unsigned int Pool, unsigned int Tag>
HashTable<T, Pool, Tag>::HashTable() : HashTable(0.7f) {}

// Linux XP2 RVA 0x28e8e50
// Linux XP2 RVA 0x2c03980
// Linux XP2 RVA 0x2c31e70
template<class T, unsigned int Pool, unsigned int Tag>
HashTable<T, Pool, Tag>::HashTable(float maxLoadFactor)
    : BASE_TYPE(), m_fMaxLoadFactor(maxLoadFactor) {}

// Linux XP2 RVA 0x2bfd4b0
template<class T, unsigned int Pool, unsigned int Tag>
HashTable<T, Pool, Tag>::~HashTable() {
    delete[] this->m_pHashes;
    delete[] this->m_pValues;
}

} // namespace Types
