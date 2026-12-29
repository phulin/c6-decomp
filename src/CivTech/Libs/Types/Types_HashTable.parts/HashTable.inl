#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable_Base.inl"
#include "Reconstruction/src/Platform/Memory.hpp"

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

// Linux XP2 RVA 0x2bfe560
template<class T, unsigned int Pool, unsigned int Tag>
bool HashTable<T, Pool, Tag>::CanSet() {
    if (this->CalculateLoadFactor() > m_fMaxLoadFactor) return false;
    return this->m_nCapacity - this->m_nElements > 1;
}

// Linux XP2 RVA 0x2bfe580
template<class T, unsigned int Pool, unsigned int Tag>
void HashTable<T, Pool, Tag>::Resize(uint nResize) {
    BASE_TYPE kOld = *this;
    this->m_nCapacity = 0;
    this->m_nElements = 0;
    this->m_nMaxProbe = 0;
    this->m_pHashes = nullptr;
    this->m_pValues = nullptr;
    if (nResize != 0) {
        this->m_nCapacity = nResize;
        this->m_pHashes = new (Platform::GetMemBlockType(),
            C6_SRC_TYPES("Types_HashTable.h"),
            2428, Pool, Tag) uint[this->m_nCapacity];
        this->m_pValues = new (Platform::GetMemBlockType(),
            C6_SRC_TYPES("Types_HashTable.h"),
            2429, Pool, Tag) T[this->m_nCapacity];
        this->CopyFrom(kOld);
    }
    delete[] kOld.m_pHashes;
    delete[] kOld.m_pValues;
}

// Linux XP2 RVA 0x2bfcc40
template<class T, unsigned int Pool, unsigned int Tag>
T* HashTable<T, Pool, Tag>::Set(uint nHash, T kVal) {
    if (!CanSet()) Resize(std::max(2 * this->m_nCapacity, 4u));
    return this->template Set_Base<NullSelector<T>, true, true>(nHash, kVal, NullSelector<T>());
}

// Linux XP2 RVA 0x2c2c680
template<class T, unsigned int Pool, unsigned int Tag>
void HashTable<T, Pool, Tag>::Reserve(uint nElements) {
    const uint needed = HashTable_Internal::CalculateNecessaryCapacity(nElements, m_fMaxLoadFactor);
    Resize(this->m_nCapacity > needed ? this->m_nCapacity : needed);
}

// Linux XP2 RVA 0x2c2c6a0
template<class T, unsigned int Pool, unsigned int Tag>
typename HashTable<T, Pool, Tag>::EmplaceResult HashTable<T, Pool, Tag>::Emplace(uint nHash, T kVal) {
    EmplaceResult result;
    result.pOut = nullptr;
    if (Find(nHash, &result.pOut)) {
        result.bAdded = false;
    } else {
        result.pOut = Set(nHash, kVal);
        result.bAdded = true;
    }
    return result;
}

// Linux XP2 RVA 0x2c2c720
template<class T, unsigned int Pool, unsigned int Tag>
bool HashTable<T, Pool, Tag>::Erase(uint32 nHash) { return BASE_TYPE::Erase(nHash); }

// Linux XP2 RVA 0x2bfdb00
template<class T, unsigned int Pool, unsigned int Tag>
const bool HashTable<T, Pool, Tag>::Find(uint nHash, T* pOut) const { return BASE_TYPE::Find(nHash, pOut); }

// Linux XP2 RVA 0x2c2c710
template<class T, unsigned int Pool, unsigned int Tag>
const bool HashTable<T, Pool, Tag>::Find(uint nHash, T** ppOut) const { return BASE_TYPE::Find(nHash, ppOut); }

// Linux XP2 RVA 0x2c2c730
template<class T, unsigned int Pool, unsigned int Tag>
const bool HashTable<T, Pool, Tag>::Find(uint nHash) const { return BASE_TYPE::Find(nHash); }

// Linux XP2 RVA 0x28e8d60
template<class T, unsigned int Pool, unsigned int Tag>
uint HashTable<T, Pool, Tag>::size() const { return Size(); }

// Linux XP2 RVA 0x2c2cd00
template<class T, unsigned int Pool, unsigned int Tag>
uint HashTable<T, Pool, Tag>::Size() const { return this->m_nElements; }

// Linux XP2 RVA 0x2c2c700
template<class T, unsigned int Pool, unsigned int Tag>
bool HashTable<T, Pool, Tag>::Empty() const { return Size() == 0; }

// Linux XP2 RVA 0x2c32040
template<class T, unsigned int Pool, unsigned int Tag>
HashTable<T, Pool, Tag>& HashTable<T, Pool, Tag>::operator=(const HashTable& rhs) {
    if (this != &rhs) this->CopyFrom(rhs);
    return *this;
}

} // namespace Types
