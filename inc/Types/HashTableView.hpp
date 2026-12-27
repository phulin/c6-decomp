#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace Types {

template<class VALUE_T>
struct HashTableView {
    uint m_nCapacity;
    uint m_nElements;
    uint * m_pHashes;
    VALUE_T* m_pValues;
    HashTableView();
    // XP2 declaration 0x28e96f0
    // XP2 declaration 0x2bfdf80
    // XP2 declaration 0x2c03b30
    // XP2 declaration 0x2c2cd50
    HashTableView(uint nCapacity, uint nElements, uint * pHashes, VALUE_T* pValues);
    // XP2 declaration 0x28e9710
    // XP2 declaration 0x2bfdfa0
    // XP2 declaration 0x2c03b50
    // XP2 declaration 0x2c2cd70
    void Reset(uint nCapacity, uint nElements, uint * pHashes, VALUE_T* pValues);
    uint size() const;
    uint Size() const;
    bool Empty() const;
    uint Capacity() const;
};

} // namespace Types
