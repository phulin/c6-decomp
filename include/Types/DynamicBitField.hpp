#pragma once

namespace Types {

// DWARF 0x01888f56, Types_BitField.h. Storage belongs to the caller.
template<class UINT_T> class DynamicBitField;

template<> class DynamicBitField<int> {
public:
    // Linux XP2 RVA 0x21c0f50
    DynamicBitField() : m_pBits(nullptr), m_nInts(0) {}

    // Linux XP2 RVA 0x21c0f70
    static unsigned GetMemSizeNeeded(unsigned bits) {
        return ((bits + 31u) >> 5) * 4u;
    }

    // Linux XP2 RVA 0x21c0fa0
    void Init(int* bits, unsigned count) {
        m_pBits = bits;
        m_nInts = (count + 31u) >> 5;
    }

    // Linux XP2 RVA 0x21c0f80
    int GetBit(unsigned bit) const {
        if ((bit >> 5) >= m_nInts) return 0;
        return m_pBits[bit >> 5] & int(1u << (bit & 31));
    }

    // Linux XP2 RVA 0x21c0fd0
    void SetBit(unsigned bit) {
        if ((bit >> 5) < m_nInts) m_pBits[bit >> 5] |= int(1u << (bit & 31));
    }

protected:
    int* m_pBits;
    unsigned m_nInts;
};

} // namespace Types
