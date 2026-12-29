#pragma once
#include "Reconstruction/inc/Math/Functions.hpp"
namespace Math {
inline int float_to_int(float value) {
    // XP2 Math_Scalar_SSE.h uses the masked invalid-conversion result for NaN and overflow.
    return _mm_cvttss_si32(_mm_set_ss(value));
}
}
namespace Math {
inline unsigned char count_bits_set(unsigned int v) {
    v -= (v >> 1) & 0x55555555u;
    v = (v & 0x33333333u) + ((v >> 2) & 0x33333333u);
    v = (v + (v >> 4)) & 0x0f0f0f0fu;
    return static_cast<unsigned char>((v * 0x01010101u) >> 24);
}
}
