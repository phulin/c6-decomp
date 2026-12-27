#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace Types {

template<class UINT_T, UINT_T BITS>
class StaticBitField {
    enum  { BITS_PER_INT = 32, INT_COUNT = 1, };
    using THIS_t = StaticBitField;
public:
    alignas(16) UINT_T m_ints[1];
    UINT_T GetBit(uint) const;
    // XP2 declaration 0x21ad350
    void SetBit(uint n);
    void ClearBit(uint);
    void UnionWith(const StaticBitField::THIS_t &);
    void SetAll();
    void ClearAll();
    uint CountBitsSet() const;
    uint Compact(uint *) const;
};

} // namespace Types
