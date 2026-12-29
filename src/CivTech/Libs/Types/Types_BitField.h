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

// Linux XP2 RVA 0x21ad350
template<class T, T BITS>
void StaticBitField<T, BITS>::SetBit(uint n) {
    m_ints[n / BITS_PER_INT] |= 1u << (n % BITS_PER_INT);
}

// Linux XP2 RVA 0x21c0f50
template<class T>
DynamicBitField<T>::DynamicBitField() : m_pBits(nullptr), m_nInts(0) {}

// Linux XP2 RVA 0x21c0f70
template<class T>
uint DynamicBitField<T>::GetMemSizeNeeded(uint nBits) {
    return ((nBits + BITS_PER_INT - 1) / BITS_PER_INT) * sizeof(T);
}

// Linux XP2 RVA 0x21c0fa0
template<class T>
void DynamicBitField<T>::Init(T* pMemory, uint nBits) {
    m_pBits = pMemory;
    m_nInts = (nBits + BITS_PER_INT - 1) / BITS_PER_INT;
}

// Linux XP2 RVA 0x21c0f80
template<class T>
T DynamicBitField<T>::GetBit(uint n) const {
    return m_pBits[n / BITS_PER_INT] & (1u << (n % BITS_PER_INT));
}

// Linux XP2 RVA 0x21c0fd0
template<class T>
void DynamicBitField<T>::SetBit(uint n) {
    m_pBits[n / BITS_PER_INT] |= 1u << (n % BITS_PER_INT);
}

} // namespace Types
