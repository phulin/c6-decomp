#pragma once

#include "Types/HashMap.hpp"
#include "Types/HashTable_Base.inl"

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

} // namespace Types
