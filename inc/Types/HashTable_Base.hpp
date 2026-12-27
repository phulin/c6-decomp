#pragma once

#include "Libraries.hpp"

#include "Types/ArrayWrapper.hpp"
#include "Types/ConstHashTableForwardIterator.hpp"
#include "Types/HashTableForwardIterator.hpp"
#include "Types/HashTableView.hpp"
#include "uint.hpp"

namespace Types {

template<class VALUE_T>
struct HashTable_Base {
    using iterator = ::Types::HashTableForwardIterator<VALUE_T>;
    using const_iterator = ::Types::ConstHashTableForwardIterator<VALUE_T>;
    uint m_nCapacity{};
    uint m_nElements{};
    uint m_nMaxProbe{};
    uint * m_pHashes{};
    VALUE_T* m_pValues{};
    // XP2 declaration 0x2c04630
    const bool Find(uint nHash, VALUE_T* pOut) const;
    // XP2 declaration 0x28e9210
    // XP2 declaration 0x2c40f50
    const bool Find(uint nHash, VALUE_T** ppOut) const;
    // XP2 declaration 0x2c41170
    const bool Find(uint nHash) const;
    VALUE_T* Set(uint, VALUE_T);
    HashTable_Base::iterator Erase(HashTable_Base::iterator);
    bool Erase(uint, VALUE_T*);
    // XP2 declaration 0x28e93b0
    // XP2 declaration 0x2c04890
    // XP2 declaration 0x2c41010
    bool Erase(uint nHash);
    // XP2 declaration 0x28e9480
    // XP2 declaration 0x2c047c0
    // XP2 declaration 0x2c04960
    // XP2 declaration 0x2c410e0
    void EraseSlot(uint nSlot);
    // XP2 declaration 0x28e9000
    // XP2 declaration 0x2bfe7f0
    // XP2 declaration 0x2bfed50
    // XP2 declaration 0x2c2d0c0
    void CopyFrom(const HashTable_Base & kSrc);
    // XP2 declaration 0x28e9050
    // XP2 declaration 0x2bfdb90
    // XP2 declaration 0x2bfedd0
    // XP2 declaration 0x2c2c150
    void Clear();
    // XP2 declaration 0x28e9690
    // XP2 declaration 0x2bfe7d0
    // XP2 declaration 0x2bfed30
    // XP2 declaration 0x2c2d0a0
    float CalculateLoadFactor() const;
    void CalculateRunLengthHistogram(::Types::ArrayWrapper<unsigned int>) const;
    uint CalculateMaxProbeLength() const;
    // XP2 declaration 0x28e8cc0
    // XP2 declaration 0x2bfd6a0
    HashTable_Base::iterator begin();
    // XP2 declaration 0x2bfd810
    // XP2 declaration 0x2c2cc60
    HashTable_Base::const_iterator begin() const;
    // XP2 declaration 0x28e8d20
    // XP2 declaration 0x2bfd6e0
    HashTable_Base::iterator end();
    // XP2 declaration 0x2bfd850
    // XP2 declaration 0x2c2cc20
    HashTable_Base::const_iterator end() const;
    // XP2 declaration 0x28e96b0
    // XP2 declaration 0x2bfdf30
    // XP2 declaration 0x2c03af0
    // XP2 declaration 0x2c2cd10
    ::Types::HashTableView<VALUE_T> View() const;
    // XP2 declaration 0x2c03a30
    // XP2 declaration 0x2c04640
    template<class MethodT0>
    const bool Find(uint nHash, VALUE_T* pOut, MethodT0 kSelector) const;
    // XP2 declaration 0x28e9080
    // XP2 declaration 0x28e9530
    // XP2 declaration 0x2bfe650
    // XP2 declaration 0x2bfe840
    // XP2 declaration 0x2bfeb20
    // XP2 declaration 0x2bfee00
    // XP2 declaration 0x2c2cf40
    // XP2 declaration 0x2c2d110
    template<class MethodT0, auto MethodT1, auto MethodT2>
    VALUE_T* Set_Base(uint nHash, VALUE_T kVal, MethodT0 kSelector);
    // XP2 declaration 0x28e93c0
    // XP2 declaration 0x2c046f0
    // XP2 declaration 0x2c048a0
    // XP2 declaration 0x2c41020
    template<class MethodT0>
    bool Erase(uint nHash, VALUE_T* pOut, MethodT0 kSelector);
    // XP2 declaration 0x2c044f0
    // XP2 declaration 0x2c41180
    template<class MethodT0>
    const bool Find(uint nHash, MethodT0 kSelector) const;
    // XP2 declaration 0x28e9220
    // XP2 declaration 0x2c40f60
    template<class MethodT0>
    const bool Find(uint nHash, VALUE_T ** ppOut, MethodT0 kSelector) const;
};

} // namespace Types
