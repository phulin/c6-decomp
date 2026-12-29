#pragma once

#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include <algorithm>
#include <cstdlib>

// Inlined at Linux XP2 0x26fa8fe and 0x21cee55 (Math_Hex.h:383).
// XP2 uses signed products and sums for plot-coordinate differences.
inline __attribute__((always_inline)) int HEXVec_i::dot(const HEXVec_i& rhs) const {
    return i * rhs.i + j * rhs.j + k * rhs.k;
}

// Inlined at Linux XP2 0x2a44b99 (Math_Hex.h:419).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator+(const HEXVec_i& rhs) const {
    return HEXVec_i(i + rhs.i, j + rhs.j, k + rhs.k);
}

// Inlined at Linux XP2 0x26f1659 and 0x26f49b7 (Math_Hex.h:433).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator-(const HEXVec_i& rhs) const {
    return HEXVec_i(int(unsigned(i) - unsigned(rhs.i)), int(unsigned(j) - unsigned(rhs.j)),
                    int(unsigned(k) - unsigned(rhs.k)));
}

// Inlined at Linux XP2 0x21cece1 (Math_Hex.h:388-391).
inline __attribute__((always_inline)) int HEXVec_i::hex_length() const {
    const int a = std::abs(i);
    const int b = std::abs(j);
    const int c = std::abs(k);
    const int ab = a + b;
    const int ac = a + c;
    const int bc = b + c;
    return std::min(std::min(bc, ac), ab);
}

// Inlined at Linux XP2 0x21cecdc (Math_Hex.h:394).
inline __attribute__((always_inline)) int HEXVec_i::hex_distance(const HEXVec_i & rhs) const {
    return (*this - rhs).hex_length();
}

// Inlined at Linux XP2 0x2a44b7d (Math_Hex.h:426).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator*(int rhs) const {
    return HEXVec_i(i * rhs, j * rhs);
}

// Linux XP2 RVA 0x2d06b60
inline HEXVec_i::HEXVec_i(const HEXVec_i& rhs) : i(rhs.i), j(rhs.j), k(rhs.k) {}

// Inlined at Linux XP2 0x2d05736 (Math_Hex.h:399-401).
inline __attribute__((always_inline)) void HEXVec_i::set(int rhsX, int rhsY) {
    i = rhsX;
    j = rhsY;
    k = int(0u - unsigned(i) - unsigned(j));
}
