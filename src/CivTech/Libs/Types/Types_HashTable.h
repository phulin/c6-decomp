#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

} // namespace Types

namespace Types {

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

} // namespace Types

namespace Types {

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

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

} // namespace Types

namespace Types {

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

} // namespace Types

namespace Types {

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
