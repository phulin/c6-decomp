#pragma once

#include "Libraries.hpp"

#include "Types/ForwardIterator.hpp"
#include "Types/HashTableView.hpp"
#include "uint.hpp"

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
    HashTableForwardIterator::THIS_TYPE & operator++();
    HashTableForwardIterator::THIS_TYPE & operator--();
    HashTableForwardIterator::THIS_TYPE operator++(int);
    HashTableForwardIterator::THIS_TYPE operator--(int);
    // XP2 declaration 0x28e9750
    // XP2 declaration 0x2c03b90
    bool operator==(const HashTableForwardIterator::THIS_TYPE & it) const;
    // XP2 declaration 0x28e8d00
    // XP2 declaration 0x2bfd720
    bool operator!=(const HashTableForwardIterator::THIS_TYPE & it) const;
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
