#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    void UnionWith(const THIS_t &);
    void SetAll();
    void ClearAll();
    uint CountBitsSet() const;
    uint Compact(uint *) const;
};

} // namespace Types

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
    void UnionWith(const THIS_t &);
    void SetAll();
    void ClearAll();
    uint CountBitsSet() const;
    uint Compact(uint *) const;
};

} // namespace Types
