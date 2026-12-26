#pragma once

#include "Types/StaticBitField.hpp"

namespace Types {

// Linux XP2 RVA 0x21ad350
template<class T, T BITS>
void StaticBitField<T, BITS>::SetBit(uint n) {
    m_ints[n / BITS_PER_INT] |= 1u << (n % BITS_PER_INT);
}

} // namespace Types
