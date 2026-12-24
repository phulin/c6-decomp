#pragma once

#include "HEXVec_i.hpp"

// Inlined at Linux XP2 0x26fa8fe (Math_Hex.h:383).
inline __attribute__((always_inline)) int HEXVec_i::dot(const HEXVec_i& rhs) const {
    return int(unsigned(i) * unsigned(rhs.i) + unsigned(j) * unsigned(rhs.j) +
               unsigned(k) * unsigned(rhs.k));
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
