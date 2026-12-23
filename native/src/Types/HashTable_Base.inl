#pragma once

#include "Types/HashTable_Base.hpp"
#include "Types/HashTable_Internal/Functions.inl"

namespace Types {

// Linux XP2 RVA 0x2c03a30
template<class Value>
template<class Selector>
const bool HashTable_Base<Value>::Find(uint nHash, Value* pOut, Selector kSelector) const {
    uint nSlot = HashTable_Internal::FindFirstSlot(m_nCapacity, m_pHashes, nHash, m_nMaxProbe);
    if (nSlot == ~0u) return false;
    while (m_pHashes[nSlot] != ~0u) {
        if (m_pHashes[nSlot] == nHash && kSelector(m_pValues[nSlot])) {
            *pOut = m_pValues[nSlot];
            return true;
        }
        nSlot = (nSlot + 1) % m_nCapacity;
    }
    return false;
}

// Linux XP2 RVA 0x2c044f0
template<class Value>
template<class Selector>
const bool HashTable_Base<Value>::Find(uint nHash, Selector kSelector) const {
    uint nSlot = HashTable_Internal::FindFirstSlot(m_nCapacity, m_pHashes, nHash, m_nMaxProbe);
    if (nSlot == ~0u) return false;
    while (m_pHashes[nSlot] != ~0u) {
        if (m_pHashes[nSlot] == nHash && kSelector(m_pValues[nSlot])) return true;
        nSlot = (nSlot + 1) % m_nCapacity;
    }
    return false;
}

} // namespace Types
