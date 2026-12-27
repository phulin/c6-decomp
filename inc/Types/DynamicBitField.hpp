#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace Types {

template<class UINT_T>
class DynamicBitField {
    enum  { BITS_PER_INT = 32, };
    using THIS_t = DynamicBitField;
protected:
    UINT_T * m_pBits;
    uint m_nInts;
public:
    // XP2 declaration 0x21c0f70
    static uint GetMemSizeNeeded(uint nBits);
    // XP2 declaration 0x21c0f50
    DynamicBitField();
    DynamicBitField(UINT_T *, uint);
    // XP2 declaration 0x21c0fa0
    void Init(UINT_T * pMemory, uint nBits);
    // XP2 declaration 0x21c0f80
    UINT_T GetBit(uint n) const;
    // XP2 declaration 0x21c0fd0
    void SetBit(uint n);
    void ClearBit(uint);
    void UnionWith(const DynamicBitField::THIS_t &);
    void SetAll();
    void ClearAll();
    uint CountBitsSet() const;
    uint Compact(uint *) const;
};

} // namespace Types
