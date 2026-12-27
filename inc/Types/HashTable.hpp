#pragma once

#include "Libraries.hpp"

#include "Types/HashTable_Base.hpp"
#include "uint.hpp"
#include "uint32.hpp"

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
    HashTable::EmplaceResult Emplace(uint nHash, VALUE_T kVal);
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
