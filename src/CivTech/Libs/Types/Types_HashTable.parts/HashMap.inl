#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable_Base.inl"
#include "Reconstruction/src/Platform/Memory.hpp"

namespace Types {

// Linux XP2 RVA 0x2bfd5e0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
const bool HashMap<Key, Value, Index, Pool, Tag>::Find(const Key& kKey, Value* pOut) const {
    INTERNAL_VALUE_T kInternalValue;
    // Linux XP2 RVA 0x2c03ae0
    auto Selector = [&kKey](const INTERNAL_VALUE_T& entry) { return kKey == entry.kKey; };
    const bool bFound = BASE_TYPE::Find(Index::Hash(kKey), &kInternalValue, Selector);
    if (bFound) *pOut = kInternalValue.kValue;
    return bFound;
}

// Linux XP2 RVA 0x2bfdab0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
const bool HashMap<Key, Value, Index, Pool, Tag>::Find(const Key& kKey) const {
    // Linux XP2 RVA 0x2c04580
    auto Selector = [&kKey](const INTERNAL_VALUE_T& entry) { return kKey == entry.kKey; };
    return BASE_TYPE::Find(Index::Hash(kKey), Selector);
}

// Linux XP2 RVA 0x2bfdb20
template<class Key, class Value, class Index, int Pool, unsigned Tag>
bool HashMap<Key, Value, Index, Pool, Tag>::Erase(const Key& kKey) {
    auto Selector = [&kKey](const INTERNAL_VALUE_T& entry) { return kKey == entry.kKey; };
    return BASE_TYPE::Erase(Index::Hash(kKey), nullptr, Selector);
}

// Linux XP2 RVA 0x2bfe380
template<class Key, class Value, class Index, int Pool, unsigned Tag>
HashMap<Key, Value, Index, Pool, Tag>::HashMap() : HashMap(0.7f) {}

// Linux XP2 RVA 0x2bfe390
template<class Key, class Value, class Index, int Pool, unsigned Tag>
HashMap<Key, Value, Index, Pool, Tag>::HashMap(float maxLoadFactor) : BASE_TYPE(), m_fMaxLoadFactor(maxLoadFactor) {}

// Linux XP2 RVA 0x2c041a0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
HashMap<Key, Value, Index, Pool, Tag>::~HashMap() {
    delete[] this->m_pHashes;
    delete[] this->m_pValues;
}

// Linux XP2 RVA 0x2bfeb10
template<class Key, class Value, class Index, int Pool, unsigned Tag>
HashMap<Key, Value, Index, Pool, Tag>::KEY_SELECTOR::KEY_SELECTOR(const Key kKey) : m_kKey(kKey) {}

// Linux XP2 RVA 0x2bfefa0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
bool HashMap<Key, Value, Index, Pool, Tag>::KEY_SELECTOR::operator()(const INTERNAL_VALUE_T kInternalValue) {
    return m_kKey == kInternalValue.kKey;
}

// Linux XP2 RVA 0x2bfdf50
template<class Key, class Value, class Index, int Pool, unsigned Tag>
HashMap<Key, Value, Index, Pool, Tag>::ConstHashMapForwardIterator::ConstHashMapForwardIterator(HashTableView<INTERNAL_VALUE_T> kView, uint iCurr)
    : ConstHashTableForwardIterator<INTERNAL_VALUE_T>(kView, iCurr) {}

// Linux XP2 RVA 0x2bfcb80
template<class Key, class Value, class Index, int Pool, unsigned Tag>
const Key& HashMap<Key, Value, Index, Pool, Tag>::ConstHashMapForwardIterator::key() const {
    return this->m_kView.m_pValues[this->m_iCurr].kKey;
}

// Linux XP2 RVA 0x2bfcb90
template<class Key, class Value, class Index, int Pool, unsigned Tag>
const Value& HashMap<Key, Value, Index, Pool, Tag>::ConstHashMapForwardIterator::value() const {
    return this->m_kView.m_pValues[this->m_iCurr].kValue;
}

// Linux XP2 RVA 0x2bfdbd0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
const Value& HashMap<Key, Value, Index, Pool, Tag>::ConstHashMapForwardIterator::operator*() const {
    return this->m_kView.m_pValues[this->m_iCurr].kValue;
}

// Linux XP2 RVA 0x2bfcae0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
typename HashMap<Key, Value, Index, Pool, Tag>::const_iterator HashMap<Key, Value, Index, Pool, Tag>::begin() const {
    return const_iterator(this->View(), 0);
}

// Linux XP2 RVA 0x2bfcb40
template<class Key, class Value, class Index, int Pool, unsigned Tag>
typename HashMap<Key, Value, Index, Pool, Tag>::const_iterator HashMap<Key, Value, Index, Pool, Tag>::end() const {
    return const_iterator(this->View(), this->m_nCapacity);
}

// Linux XP2 RVA 0x2bfe9a0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
bool HashMap<Key, Value, Index, Pool, Tag>::CanSet() {
    if (this->CalculateLoadFactor() > m_fMaxLoadFactor) return false;
    return this->m_nCapacity - this->m_nElements > 1;
}

// Linux XP2 RVA 0x2bfe9c0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
void HashMap<Key, Value, Index, Pool, Tag>::Resize(uint nResize) {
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
            2129, Pool, Tag) uint[this->m_nCapacity];
        this->m_pValues = new (Platform::GetMemBlockType(),
            C6_SRC_TYPES("Types_HashTable.h"),
            2130, Pool, Tag) INTERNAL_VALUE_T[this->m_nCapacity];
        this->CopyFrom(kOld);
    }
    delete[] kOld.m_pHashes;
    delete[] kOld.m_pValues;
}

// Linux XP2 RVA 0x2bfcc90
template<class Key, class Value, class Index, int Pool, unsigned Tag>
Value* HashMap<Key, Value, Index, Pool, Tag>::Set(const Key& kKey, Value kVal) {
    if (!CanSet()) Resize(std::max(2 * this->m_nCapacity, 4u));
    INTERNAL_VALUE_T kInternalValue;
    kInternalValue.kKey = kKey;
    kInternalValue.kValue = kVal;
    KEY_SELECTOR kSelector(kKey);
    return &this->template Set_Base<KEY_SELECTOR, true, true>(Index::Hash(kKey), kInternalValue, kSelector)->kValue;
}

// Linux XP2 RVA 0x2bfcad0
template<class Key, class Value, class Index, int Pool, unsigned Tag>
uint HashMap<Key, Value, Index, Pool, Tag>::size() const { return this->Size(); }

// Linux XP2 RVA 0x2bfdf20
template<class Key, class Value, class Index, int Pool, unsigned Tag>
uint HashMap<Key, Value, Index, Pool, Tag>::Size() const { return this->m_nElements; }

} // namespace Types
