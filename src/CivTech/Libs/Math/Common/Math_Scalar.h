#pragma once

namespace Math {

// Imported from the host at XP2 PLT 0x1e4ef90.
float round(float);

inline unsigned char count_bits_set(unsigned int v) {
    v -= (v >> 1) & 0x55555555u;
    v = (v & 0x33333333u) + ((v >> 2) & 0x33333333u);
    v = (v + (v >> 4)) & 0x0f0f0f0fu;
    return static_cast<unsigned char>((v * 0x01010101u) >> 24);
}

} // namespace Math

#include "Reconstruction/inc/Libraries.hpp"

namespace Math {

// XP2 declaration 0x2d08500
unsigned char count_bits_set(unsigned int v);

} // namespace Math
