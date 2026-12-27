#pragma once

#include "Libraries.hpp"

#include "Types/ConstHashTableForwardIterator.hpp"
#include "Types/HashTableView.hpp"
#include "Types/HashTable_Base.hpp"
#include "Types/_HashMapValueType.hpp"
#include "uint.hpp"

namespace Types {

template<class KEY_T, class VALUE_T, class INDEX_FUNC_T, int ePool, unsigned int nTag>
struct HashMap : protected ::Types::HashTable_Base<::Types::_HashMapValueType<KEY_T, VALUE_T> > {
    class HashMapForwardIterator;
    struct EmplaceResult;
    class KEY_SELECTOR;
    class ConstHashMapForwardIterator;
    using INTERNAL_VALUE_T = ::Types::_HashMapValueType<KEY_T, VALUE_T>;
    using BASE_TYPE = ::Types::HashTable_Base<::Types::_HashMapValueType<KEY_T, VALUE_T> >;
    using iterator = HashMap::HashMapForwardIterator;
    using const_iterator = HashMap::ConstHashMapForwardIterator;
    class KEY_SELECTOR {
    public:
        const KEY_T m_kKey;
        // XP2 declaration 0x2bfeb10
        KEY_SELECTOR(const KEY_T kKey);
        // XP2 declaration 0x2bfefa0
        bool operator()(const HashMap::INTERNAL_VALUE_T kInternalValue);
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
    HashMap::iterator begin();
    // XP2 declaration 0x2bfcae0
    HashMap::const_iterator begin() const;
    HashMap::iterator end();
    // XP2 declaration 0x2bfcb40
    HashMap::const_iterator end() const;
    // XP2 declaration 0x2bfcc90
    VALUE_T* Set(const KEY_T & kKey, VALUE_T kVal);
    HashMap::EmplaceResult Emplace(const KEY_T &, VALUE_T);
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
    HashMap::iterator Erase(HashMap::iterator);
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
