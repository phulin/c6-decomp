#pragma once

#include "Types/HashTable.hpp"

namespace Types {

// Linux XP2 RVA 0x2bfd4b0
template<class T, unsigned int Pool, unsigned int Tag>
HashTable<T, Pool, Tag>::~HashTable() {
    delete[] this->m_pHashes;
    delete[] this->m_pValues;
}

} // namespace Types
