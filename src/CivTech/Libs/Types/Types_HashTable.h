#pragma once

#include <cstddef>
#include <memory>

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"

namespace Types::HashTable_Internal {

// XP2 declaration 0x28e8ea0
uint32 CalculateNecessaryCapacity(uint32 nElements, float fLoadFactor);
// XP2 declaration 0x28e92d0
uint32 FindFirstSlot(uint32 nCapacity, const uint32 * pHashes, uint32 nHash, uint32 nMaxProbes);
// XP2 declaration 0x28e91c0
uint32 MapToRange32(uint32 x, uint32 N);
// XP2 declaration 0x28e91f0
uint32 ProbeLength(uint32 index, uint32 slot, uint32 nCapacity);

} // namespace Types::HashTable_Internal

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

#include "CivTech/Libs/Types/Types_Iterator.h"

namespace Types {

template<class VALUE_T>
class HashTableForwardIterator : public ::Types::ForwardIterator<VALUE_T> {
    template<class> friend struct HashTable_Base;
    using THIS_TYPE = HashTableForwardIterator;
protected:
    uint m_iCurr;
    ::Types::HashTableView<VALUE_T> m_kView;
public:
    HashTableForwardIterator();
    // XP2 declaration 0x2bfd740
    VALUE_T& operator*() const;
    VALUE_T* operator->() const;
    // XP2 declaration 0x28e8d70
    VALUE_T& value() const;
    const uint key() const;
    // XP2 declaration 0x28e8d80
    // XP2 declaration 0x2bfd7d0
    THIS_TYPE & operator++();
    THIS_TYPE & operator--();
    THIS_TYPE operator++(int);
    THIS_TYPE operator--(int);
    // XP2 declaration 0x28e9750
    // XP2 declaration 0x2c03b90
    bool operator==(const THIS_TYPE & it) const;
    // XP2 declaration 0x28e8d00
    // XP2 declaration 0x2bfd720
    bool operator!=(const THIS_TYPE & it) const;
    uint GetIndex();
protected:
    // XP2 declaration 0x28e96d0
    // XP2 declaration 0x2c03b10
    HashTableForwardIterator(::Types::HashTableView<VALUE_T> kView, uint iCurr);
    // XP2 declaration 0x28e9720
    // XP2 declaration 0x2c03b60
    void AdvanceIfNeeded();
};

template<class VALUE_T>
class ConstHashTableForwardIterator : public ::Types::ForwardIterator<VALUE_T> {
    template<class> friend struct HashTable_Base;
    using THIS_TYPE = ConstHashTableForwardIterator;
protected:
    uint m_iCurr;
    ::Types::HashTableView<VALUE_T> m_kView;
public:
    ConstHashTableForwardIterator();
    // XP2 declaration 0x2bfd8b0
    const VALUE_T & operator*() const;
    const VALUE_T * operator->() const;
    // XP2 declaration 0x2c2ccd0
    const VALUE_T & value() const;
    // XP2 declaration 0x2c2ccc0
    const uint key() const;
    // XP2 declaration 0x2bfcbb0
    // XP2 declaration 0x2bfd8c0
    // XP2 declaration 0x2c2cce0
    THIS_TYPE & operator++();
    THIS_TYPE & operator--();
    THIS_TYPE operator++(int);
    THIS_TYPE operator--(int);
    // XP2 declaration 0x2bfe000
    // XP2 declaration 0x2c04130
    // XP2 declaration 0x2c2cdb0
    bool operator==(const THIS_TYPE & it) const;
    // XP2 declaration 0x2bfcb20
    // XP2 declaration 0x2bfd890
    // XP2 declaration 0x2c2cca0
    bool operator!=(const THIS_TYPE & it) const;
    uint GetIndex();
protected:
    // XP2 declaration 0x2bfdfb0
    // XP2 declaration 0x2c040e0
    // XP2 declaration 0x2c2cd30
    ConstHashTableForwardIterator(const ::Types::HashTableView<VALUE_T> kView, const uint iCurr);
    // XP2 declaration 0x2bfdfd0
    // XP2 declaration 0x2c04100
    // XP2 declaration 0x2c2cd80
    void AdvanceIfNeeded();
};

template<class VALUE_T>
struct NullSelector {
    // XP2 declaration 0x28e93a0
    // XP2 declaration 0x2bfe990
    // XP2 declaration 0x2c2d250
    bool operator()(const VALUE_T & kValue);
};

} // namespace Types

#include "CivTech/Libs/Types/Types_Array.h"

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
    iterator Erase(iterator);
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
    iterator begin();
    // XP2 declaration 0x2bfd810
    // XP2 declaration 0x2c2cc60
    const_iterator begin() const;
    // XP2 declaration 0x28e8d20
    // XP2 declaration 0x2bfd6e0
    iterator end();
    // XP2 declaration 0x2bfd850
    // XP2 declaration 0x2c2cc20
    const_iterator end() const;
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
    template<class MethodT0, bool MethodT1, bool MethodT2>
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

namespace Types::Indexing {

struct uint64ToIndex {
    // XP2 declaration 0x2bfefb0
    static uint32 Hash(uint64 nUint);
};

} // namespace Types::Indexing

namespace Types {

template<class KEY_T, class VALUE_T>
struct _HashMapValueType {
    KEY_T kKey;
    VALUE_T kValue;
};

template<class KEY_T, class VALUE_T, class INDEX_FUNC_T, int ePool, unsigned int nTag>
struct HashMap : protected ::Types::HashTable_Base<::Types::_HashMapValueType<KEY_T, VALUE_T> > {
    class HashMapForwardIterator;
    struct EmplaceResult;
    class KEY_SELECTOR;
    class ConstHashMapForwardIterator;
    using INTERNAL_VALUE_T = ::Types::_HashMapValueType<KEY_T, VALUE_T>;
    using BASE_TYPE = ::Types::HashTable_Base<::Types::_HashMapValueType<KEY_T, VALUE_T> >;
    using iterator = HashMapForwardIterator;
    using const_iterator = ConstHashMapForwardIterator;
    class KEY_SELECTOR {
    public:
        const KEY_T m_kKey;
        // XP2 declaration 0x2bfeb10
        KEY_SELECTOR(const KEY_T kKey);
        // XP2 declaration 0x2bfefa0
        bool operator()(const INTERNAL_VALUE_T kInternalValue);
    };
    class ConstHashMapForwardIterator : public ::Types::ConstHashTableForwardIterator<::Types::_HashMapValueType<KEY_T, VALUE_T> > {
        ConstHashMapForwardIterator();
    public:
        // XP2 declaration 0x2bfdbd0
        const VALUE_T & operator*() const;
        const VALUE_T * operator->() const;
        // XP2 declaration 0x2bfcb90
        const VALUE_T & value() const;
        // XP2 declaration 0x2bfcb80
        const KEY_T & key() const;
        // XP2 declaration 0x2bfdf50
        ConstHashMapForwardIterator(::Types::HashTableView<::Types::_HashMapValueType<KEY_T, VALUE_T> > kView, uint iCurr);
    };
private:
    float m_fMaxLoadFactor;
public:
    // XP2 declaration 0x2bfe380
    HashMap();
    // XP2 declaration 0x2bfe390
    HashMap(float fMaxLoadFactor);
    // XP2 declaration 0x2c04380
    HashMap(const HashMap & kRHS);
    // XP2 declaration 0x2c041a0
    ~HashMap();
    HashMap & operator=(const HashMap &);
    iterator begin();
    // XP2 declaration 0x2bfcae0
    const_iterator begin() const;
    iterator end();
    // XP2 declaration 0x2bfcb40
    const_iterator end() const;
    // XP2 declaration 0x2bfcc90
    VALUE_T* Set(const KEY_T & kKey, VALUE_T kVal);
    EmplaceResult Emplace(const KEY_T &, VALUE_T);
    // XP2 declaration 0x2bfe9a0
    bool CanSet();
    // XP2 declaration 0x2bfd5e0
    const bool Find(const KEY_T & kKey, VALUE_T* pOut) const;
    const bool Find(const KEY_T &, VALUE_T**) const;
    // XP2 declaration 0x2bfdab0
    const bool Find(const KEY_T & kKey) const;
    // XP2 declaration 0x2bfdb20
    bool Erase(const KEY_T & kKey);
    bool Erase(const KEY_T &, VALUE_T*);
    iterator Erase(iterator);
    void Free();
    void Reserve(uint);
    void Trim();
    // XP2 declaration 0x2bfcad0
    uint size() const;
    // XP2 declaration 0x2bfdf20
    uint Size() const;
    bool Empty() const;
    void SetMaxLoadFactor(float);
    uint capacity() const;
private:
    // XP2 declaration 0x2bfe9c0
    void Resize(uint nResize);
};

template<class VALUE_T, unsigned int ePool, unsigned int nTag>
struct HashTable : protected ::Types::HashTable_Base<VALUE_T> {
    using ::Types::HashTable_Base<VALUE_T>::begin;
    using ::Types::HashTable_Base<VALUE_T>::end;
    using ::Types::HashTable_Base<VALUE_T>::Clear;
    struct EmplaceResult;
    using BASE_TYPE = ::Types::HashTable_Base<VALUE_T>;
    struct EmplaceResult {
        bool bAdded;
        VALUE_T * pOut;
    };
private:
    float m_fMaxLoadFactor;
public:
    // XP2 declaration 0x28e8bb0
    // XP2 declaration 0x2bfd440
    // XP2 declaration 0x2c313a0
    HashTable();
    // XP2 declaration 0x28e8e50
    // XP2 declaration 0x2c03980
    // XP2 declaration 0x2c31e70
    HashTable(float fMaxLoadFactor);
    HashTable(const HashTable &);
    // XP2 declaration 0x28e8de0
    // XP2 declaration 0x2bfd4b0
    // XP2 declaration 0x2c31ec0
    ~HashTable();
    // XP2 declaration 0x2c32040
    HashTable & operator=(const HashTable & other);
    // XP2 declaration 0x28e8c80
    // XP2 declaration 0x2bfcc40
    // XP2 declaration 0x2c2ce10
    VALUE_T* Set(uint nHash, VALUE_T kVal);
    // XP2 declaration 0x28e8c20
    // XP2 declaration 0x2c2c6a0
    EmplaceResult Emplace(uint nHash, VALUE_T kVal);
    // XP2 declaration 0x28e9510
    // XP2 declaration 0x2bfe560
    // XP2 declaration 0x2c2ce50
    bool CanSet();
    // XP2 declaration 0x2bfdb00
    const bool Find(uint nHash, VALUE_T* pOut) const;
    // XP2 declaration 0x28e9200
    // XP2 declaration 0x2c2c710
    const bool Find(uint nHash, VALUE_T** ppOut) const;
    // XP2 declaration 0x2c2c730
    const bool Find(uint nHash) const;
    // XP2 declaration 0x28e8c70
    // XP2 declaration 0x2bfdb50
    // XP2 declaration 0x2c2c720
    bool Erase(uint32 nHash);
    bool Erase(uint32, VALUE_T*);
    typename ::Types::HashTable_Base<VALUE_T>::iterator Erase(typename ::Types::HashTable_Base<VALUE_T>::iterator);
    void Free();
    // XP2 declaration 0x28e8bc0
    // XP2 declaration 0x2c2c680
    void Reserve(uint nElements);
    void Trim();
    // XP2 declaration 0x28e8d60
    // XP2 declaration 0x2bfde50
    // XP2 declaration 0x2c2cc10
    uint size() const;
    // XP2 declaration 0x28e9760
    // XP2 declaration 0x2c05090
    // XP2 declaration 0x2c2cd00
    uint Size() const;
    // XP2 declaration 0x2c2c700
    bool Empty() const;
    uint capacity() const;
    void SetMaxLoadFactor(float);
private:
    // XP2 declaration 0x28e8f30
    // XP2 declaration 0x2bfe580
    // XP2 declaration 0x2c2ce70
    void Resize(uint nResize);
};

} // namespace Types

#include <algorithm>
#include <cmath>

namespace Types::HashTable_Internal {

// Linux XP2 RVA 0x28e91c0
inline uint32 MapToRange32(uint32 x, uint32 N) {
    const uint32 mixed = x * 0x7f4a7c15u;
    return static_cast<uint32>((static_cast<uint64>(mixed) * N) >> 32);
}

// How far a slot lies past the preferred one, going round the end of the table.
// Linux XP2 RVA 0x28e91f0
inline uint32 ProbeLength(uint32 index, uint32 slot, uint32 nCapacity) {
    return slot >= index ? slot - index : nCapacity - index + slot;
}

// The smallest capacity that keeps this many elements within the load factor.
// Linux XP2 RVA 0x28e8ea0
inline uint32 CalculateNecessaryCapacity(uint32 nElements, float fLoadFactor) {
    if (!nElements) return 0;
    const float fElements = static_cast<float>(nElements);
    uint32 nCapacity = static_cast<uint32>(floorf(1.0f / fLoadFactor * fElements)) - 1;
    while (fElements / nCapacity > fLoadFactor) ++nCapacity;

    nCapacity = nElements + 1 > nCapacity ? nElements + 1 : nCapacity;
    return nCapacity > 4 ? nCapacity : 4;
}

// Linux XP2 RVA 0x28e92d0
inline uint32 FindFirstSlot(uint32 nCapacity, const uint32* pHashes, uint32 nHash, uint32 nMaxProbes) {
    if (!nCapacity || nHash == ~0u) return ~0u;

    const uint32 first = MapToRange32(nHash, nCapacity);
    uint32 probe_count = 0;
    uint32 aSlot[4];
    aSlot[3] = first + 3;
    aSlot[2] = first + 2;
    aSlot[1] = first + 1;
    aSlot[0] = first;
    uint32 ret_value;
    // XP2 probes four consecutive slots per pass, preferring the first match.
    do {
        aSlot[3] = std::min(aSlot[3] - nCapacity, aSlot[3]);
        aSlot[2] = std::min(aSlot[2] - nCapacity, aSlot[2]);
        aSlot[1] = std::min(aSlot[1] - nCapacity, aSlot[1]);
        aSlot[0] = std::min(aSlot[0] - nCapacity, aSlot[0]);

        ret_value = ~0u;
        if (pHashes[aSlot[3]] == nHash) ret_value = aSlot[3];
        if (pHashes[aSlot[2]] == nHash) ret_value = aSlot[2];
        if (pHashes[aSlot[1]] == nHash) ret_value = aSlot[1];
        if (pHashes[aSlot[0]] == nHash) ret_value = aSlot[0];

        aSlot[3] += 4;
        aSlot[2] += 4;
        aSlot[1] += 4;
        aSlot[0] += 4;
        probe_count += 4;
    } while (probe_count <= nMaxProbes && ret_value == ~0u);
    return ret_value;
}

} // namespace Types::HashTable_Internal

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

// Linux XP2 RVA 0x28e96d0
template<class T>
HashTableForwardIterator<T>::HashTableForwardIterator(HashTableView<T> view, uint index)
    : m_iCurr(index), m_kView(view) {
    AdvanceIfNeeded();
}

// Linux XP2 RVA 0x28e8cc0
template<class T>
typename HashTable_Base<T>::iterator HashTable_Base<T>::begin() {
    return iterator(View(), 0);
}

// Linux XP2 RVA 0x28e8d20
template<class T>
typename HashTable_Base<T>::iterator HashTable_Base<T>::end() {
    return iterator(View(), m_nCapacity);
}

// Linux XP2 RVA 0x28e9720
template<class T>
void HashTableForwardIterator<T>::AdvanceIfNeeded() {
    while (m_iCurr < m_kView.m_nCapacity && m_kView.m_pHashes[m_iCurr] == ~0u)
        ++m_iCurr;
}

// Linux XP2 RVA 0x28e8d80
template<class T>
HashTableForwardIterator<T>& HashTableForwardIterator<T>::operator++() {
    ++m_iCurr;
    AdvanceIfNeeded();
    return *this;
}

// Linux XP2 RVA 0x28e8d70
template<class T>
T& HashTableForwardIterator<T>::value() const {
    return m_kView.m_pValues[m_iCurr];
}

// Linux XP2 RVA 0x2bfd740
template<class T>
T& HashTableForwardIterator<T>::operator*() const {
    return m_kView.m_pValues[m_iCurr];
}

// Linux XP2 RVA 0x28e8d00
template<class T>
bool HashTableForwardIterator<T>::operator!=(const HashTableForwardIterator& it) const {
    return !(it == *this);
}

// Linux XP2 RVA 0x28e9750
template<class T>
bool HashTableForwardIterator<T>::operator==(const HashTableForwardIterator& it) const {
    return m_iCurr == it.m_iCurr;
}

// Linux XP2 RVA 0x2bfdfb0
template<class T>
ConstHashTableForwardIterator<T>::ConstHashTableForwardIterator(const HashTableView<T> view, const uint index)
    : m_iCurr(index), m_kView(view) {
    AdvanceIfNeeded();
}

// Linux XP2 RVA 0x2bfdfd0
template<class T>
void ConstHashTableForwardIterator<T>::AdvanceIfNeeded() {
    while (m_iCurr < m_kView.m_nCapacity && m_kView.m_pHashes[m_iCurr] == ~0u)
        ++m_iCurr;
}

// Linux XP2 RVA 0x2bfd8b0
template<class T>
const T& ConstHashTableForwardIterator<T>::operator*() const { return m_kView.m_pValues[m_iCurr]; }

// Linux XP2 RVA 0x2bfcbb0
template<class T>
ConstHashTableForwardIterator<T>& ConstHashTableForwardIterator<T>::operator++() {
    ++m_iCurr;
    AdvanceIfNeeded();
    return *this;
}

// Linux XP2 RVA 0x2bfe000
template<class T>
bool ConstHashTableForwardIterator<T>::operator==(const ConstHashTableForwardIterator& it) const {
    return m_iCurr == it.m_iCurr;
}

// Linux XP2 RVA 0x2bfcb20
template<class T>
bool ConstHashTableForwardIterator<T>::operator!=(const ConstHashTableForwardIterator& it) const {
    return !(it == *this);
}

// Linux XP2 RVA 0x2c2ccc0
template<class T>
const uint ConstHashTableForwardIterator<T>::key() const { return m_kView.m_pHashes[m_iCurr]; }

// Linux XP2 RVA 0x2c2ccd0
template<class T>
const T& ConstHashTableForwardIterator<T>::value() const { return m_kView.m_pValues[m_iCurr]; }

// Linux XP2 RVA 0x2bfe990
template<class T>
bool NullSelector<T>::operator()(const T&) { return true; }

} // namespace Types

#include "CivTech/Libs/Platform/Windows/Platform_Math.h"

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
    for (uint index = 0; index < m_nCapacity; ++index) m_pHashes[index] = ~0u;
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
            m_nMaxProbe = m_nMaxProbe > nProbe ? m_nMaxProbe : nProbe;
            return pOut;
        }
        if (Replace && m_pHashes[nSlot] == nHash && kSelector(m_pValues[nSlot])) {
            m_pValues[nSlot] = kVal;
            Value* const pOut = &m_pValues[nSlot];
            m_nMaxProbe = m_nMaxProbe > nProbe ? m_nMaxProbe : nProbe;
            return pOut;
        }
        const uint nOther = m_pHashes[nSlot];
        const uint nLength = HashTable_Internal::ProbeLength(
            HashTable_Internal::MapToRange32(nOther, m_nCapacity), nSlot, m_nCapacity);
        if (nLength < nProbe) {
            std::swap(m_pValues[nSlot], kVal);
            m_pHashes[nSlot] = nHash;
            m_nMaxProbe = m_nMaxProbe > nProbe ? m_nMaxProbe : nProbe;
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

namespace Types::Indexing {

// Linux XP2 RVA 0x2bfefb0
inline uint32 uint64ToIndex::Hash(uint64 nUint) {
    return static_cast<uint32>(nUint) ^ static_cast<uint32>(nUint >> 32);
}

} // namespace Types::Indexing

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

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
    if (this->m_nCapacity - this->m_nElements < 2) return false;
    return true;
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
            C6_SOURCE_FILE(R"(CivTech\Libs\Types\Types_HashTable.h)", "CivTech/Libs/Types/Types_HashTable.h"),
            2129, Pool, Tag) uint[this->m_nCapacity];
        this->m_pValues = new (Platform::GetMemBlockType(),
            C6_SOURCE_FILE(R"(CivTech\Libs\Types\Types_HashTable.h)", "CivTech/Libs/Types/Types_HashTable.h"),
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
    if (this->m_nCapacity - this->m_nElements < 2) return false;
    return true;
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
            C6_SOURCE_FILE(R"(CivTech\Libs\Types\Types_HashTable.h)", "CivTech/Libs/Types/Types_HashTable.h"),
            2428, Pool, Tag) uint[this->m_nCapacity];
        this->m_pValues = new (Platform::GetMemBlockType(),
            C6_SOURCE_FILE(R"(CivTech\Libs\Types\Types_HashTable.h)", "CivTech/Libs/Types/Types_HashTable.h"),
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

#ifdef _MSC_VER
namespace Types {

// Linux XP2 0x2c04380. Preserve the probe sequence, including empty slots.
// The graph owns the edges, so copies of the index share their edge pointers.
template<class Key, class Value, class Index, int Pool, unsigned Tag>
HashMap<Key, Value, Index, Pool, Tag>::HashMap(
    const HashMap& rhs) : BASE_TYPE(), m_fMaxLoadFactor(rhs.m_fMaxLoadFactor) {
    m_nCapacity = rhs.m_nCapacity;
    m_nElements = rhs.m_nElements;
    m_nMaxProbe = rhs.m_nMaxProbe;
    if (!m_nCapacity) return;
    const char* file = C6_SOURCE_FILE(R"(CivTech\Libs\Types\Types_HashTable.h)", "CivTech/Libs/Types/Types_HashTable.h");
    std::unique_ptr<INTERNAL_VALUE_T[]> values(new (Platform::GetMemBlockType(), file,
        1793, Pool, Tag) INTERNAL_VALUE_T[m_nCapacity]);
    m_pHashes = new (Platform::GetMemBlockType(), file, 1794, Pool, Tag) uint[m_nCapacity];
    m_pValues = values.release();
    for (uint j = 0; j < m_nCapacity; ++j) m_pHashes[j] = rhs.m_pHashes[j];
    for (uint j = 0; j < m_nCapacity; ++j) m_pValues[j] = rhs.m_pValues[j];
}

} // namespace Types
#endif
