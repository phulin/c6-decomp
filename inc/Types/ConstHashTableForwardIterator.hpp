#pragma once

#include "Libraries.hpp"

#include "Types/ForwardIterator.hpp"
#include "Types/HashTableView.hpp"
#include "uint.hpp"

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
    ConstHashTableForwardIterator::THIS_TYPE & operator++();
    ConstHashTableForwardIterator::THIS_TYPE & operator--();
    ConstHashTableForwardIterator::THIS_TYPE operator++(int);
    ConstHashTableForwardIterator::THIS_TYPE operator--(int);
    // XP2 declaration 0x2bfe000
    // XP2 declaration 0x2c04130
    // XP2 declaration 0x2c2cdb0
    bool operator==(const ConstHashTableForwardIterator::THIS_TYPE & it) const;
    // XP2 declaration 0x2bfcb20
    // XP2 declaration 0x2bfd890
    // XP2 declaration 0x2c2cca0
    bool operator!=(const ConstHashTableForwardIterator::THIS_TYPE & it) const;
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
