#pragma once

#include "HEXVec_i.hpp"

// Inlined at Linux XP2 0x2a44b99 (Math_Hex.h:419).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator+(const HEXVec_i& rhs) const {
    return HEXVec_i(i + rhs.i, j + rhs.j, k + rhs.k);
}

// Inlined at Linux XP2 0x2a44b7d (Math_Hex.h:426).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator*(int rhs) const {
    return HEXVec_i(i * rhs, j * rhs);
}
