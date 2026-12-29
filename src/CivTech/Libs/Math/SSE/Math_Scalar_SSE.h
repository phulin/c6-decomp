#pragma once

namespace Math {

inline int float_to_int(float value) {
    // XP2 Math_Scalar_SSE.h uses the masked invalid-conversion result for NaN and overflow.
    return _mm_cvttss_si32(_mm_set_ss(value));
}

} // namespace Math

#include "Reconstruction/inc/Libraries.hpp"

namespace Math {

// XP2 declaration 0x2167b40
int float_to_int(float pFloat);

} // namespace Math
