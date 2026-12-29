#pragma once

#include "CivTech/Libs/Types/Types_BitField.h"

namespace Types {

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
