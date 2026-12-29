#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableView.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/Functions.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/NullSelector.inl"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"

#include <utility>

namespace Types {

// Linux XP2 RVA 0x2bfd810
template<class Value>
typename HashTable_Base<Value>::const_iterator HashTable_Base<Value>::begin() const { return const_iterator(View(), 0); }

// Linux XP2 RVA 0x2bfd850
template<class Value>
typename HashTable_Base<Value>::const_iterator HashTable_Base<Value>::end() const { return const_iterator(View(), m_nCapacity); }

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

// Linux XP2 RVA 0x2c40f60
template<class Value>
template<class Selector>
const bool HashTable_Base<Value>::Find(uint nHash, Value** ppOut, Selector kSelector) const {
    uint nSlot = HashTable_Internal::FindFirstSlot(m_nCapacity, m_pHashes, nHash, m_nMaxProbe);
    if (nSlot == ~0u) return false;
    while (m_pHashes[nSlot] != ~0u) {
        if (m_pHashes[nSlot] == nHash && kSelector(m_pValues[nSlot])) {
            *ppOut = &m_pValues[nSlot];
            return true;
        }
        nSlot = (nSlot + 1) % m_nCapacity;
    }
    return false;
}

// Linux XP2 RVA 0x2c40f50
template<class Value>
const bool HashTable_Base<Value>::Find(uint nHash, Value** ppOut) const {
    return Find(nHash, ppOut, NullSelector<Value>());
}

// Linux XP2 RVA 0x2c41020
template<class Value>
template<class Selector>
bool HashTable_Base<Value>::Erase(uint nHash, Value* pOut, Selector kSelector) {
    if (nHash == ~0u || m_nElements == 0) return false;
    uint nSlot = HashTable_Internal::MapToRange32(nHash, m_nCapacity);
    while (m_pHashes[nSlot] != ~0u) {
        if (m_pHashes[nSlot] == nHash && kSelector(m_pValues[nSlot])) {
            if (pOut) *pOut = m_pValues[nSlot];
            EraseSlot(nSlot);
            return true;
        }
        nSlot = (nSlot + 1) % m_nCapacity;
    }
    return false;
}

// Linux XP2 RVA 0x2c41010
template<class Value>
bool HashTable_Base<Value>::Erase(uint nHash) {
    return Erase(nHash, nullptr, NullSelector<Value>());
}

// Empties a slot, then moves the entries after it back towards their places.
// Linux XP2 RVA 0x2c410e0
template<class Value>
void HashTable_Base<Value>::EraseSlot(uint nSlot) {
    if (nSlot >= m_nCapacity) return;
    m_pHashes[nSlot] = ~0u;
    --m_nElements;
    nSlot = (nSlot + 1) % m_nCapacity;
    while (m_pHashes[nSlot] != ~0u) {
        const uint nHash = m_pHashes[nSlot];
        Value kVal = m_pValues[nSlot];
        m_pHashes[nSlot] = ~0u;
        --m_nElements;
        Set_Base<NullSelector<Value>, false, true>(nHash, kVal, NullSelector<Value>());
        nSlot = (nSlot + 1) % m_nCapacity;
    }
    if (m_nElements == 0) m_nMaxProbe = 0;
}

// Linux XP2 RVA 0x2c41170
template<class Value>
const bool HashTable_Base<Value>::Find(uint nHash) const {
    return Find(nHash, NullSelector<Value>());
}

// Linux XP2 RVA 0x2bfdf30
// Linux XP2 RVA 0x2c03af0
template<class Value>
HashTableView<Value> HashTable_Base<Value>::View() const {
    return HashTableView<Value>(m_nCapacity, m_nElements, m_pHashes, m_pValues);
}

// Linux XP2 RVA 0x2bfdb90
// Linux XP2 RVA 0x2bfedd0
template<class Value>
void HashTable_Base<Value>::Clear() {
    m_nElements = 0;
    m_nMaxProbe = 0;
    for (size_t index = 0; index < m_nCapacity; ++index) m_pHashes[index] = ~0u;
}

// Linux XP2 RVA 0x2bfe7d0
// Linux XP2 RVA 0x2bfed30
template<class Value>
float HashTable_Base<Value>::CalculateLoadFactor() const {
    return static_cast<float>(m_nElements) / static_cast<float>(m_nCapacity);
}

// Linux XP2 RVA 0x2bfe7f0
// Linux XP2 RVA 0x2bfed50
template<class Value>
void HashTable_Base<Value>::CopyFrom(const HashTable_Base& kSrc) {
    Clear();
    if (kSrc.m_nElements == 0) return;
    for (uint index = 0; index < kSrc.m_nCapacity; ++index) {
        const uint nHash = kSrc.m_pHashes[index];
        if (nHash != ~0u)
            Set_Base<NullSelector<Value>, false, true>(nHash, kSrc.m_pValues[index], NullSelector<Value>());
    }
}

// Robin Hood insertion: an entry far from its preferred slot displaces a closer one.
// The result is the last slot written, which holds the new value only if nothing moved.
// Linux XP2 RVA 0x2bfe650
// Linux XP2 RVA 0x2bfe840
// Linux XP2 RVA 0x2bfeb20
// Linux XP2 RVA 0x2bfee00
template<class Value>
template<class Selector, bool Replace, bool Unused>
Value* HashTable_Base<Value>::Set_Base(uint nHash, Value kVal, Selector kSelector) {
    if (nHash == ~0u) return nullptr;
    if (m_nCapacity - m_nElements < 2) return nullptr;
    uint nSlot = HashTable_Internal::MapToRange32(nHash, m_nCapacity);
    uint nProbe = 0;
    while (true) {
        if (m_pHashes[nSlot] == ~0u) {
            m_pValues[nSlot] = kVal;
            m_pHashes[nSlot] = nHash;
            ++m_nElements;
            Value* const pOut = &m_pValues[nSlot];
            m_nMaxProbe = Platform::Max(m_nMaxProbe, nProbe);
            return pOut;
        }
        if (Replace && m_pHashes[nSlot] == nHash && kSelector(m_pValues[nSlot])) {
            m_pValues[nSlot] = kVal;
            Value* const pOut = &m_pValues[nSlot];
            m_nMaxProbe = Platform::Max(m_nMaxProbe, nProbe);
            return pOut;
        }
        const uint nOther = m_pHashes[nSlot];
        const uint nLength = HashTable_Internal::ProbeLength(
            HashTable_Internal::MapToRange32(nOther, m_nCapacity), nSlot, m_nCapacity);
        if (nLength < nProbe) {
            std::swap(m_pValues[nSlot], kVal);
            m_pHashes[nSlot] = nHash;
            m_nMaxProbe = Platform::Max(m_nMaxProbe, nProbe);
            nProbe = nLength;
            nHash = nOther;
        }
        ++nProbe;
        nSlot = (nSlot + 1) % m_nCapacity;
    }
}

// Linux XP2 RVA 0x2c04630
template<class Value>
const bool HashTable_Base<Value>::Find(uint nHash, Value* pOut) const { return Find(nHash, pOut, NullSelector<Value>()); }

} // namespace Types
