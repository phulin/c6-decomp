#include "Math/Scalar.hpp"

#include <bit>
#include <limits>

namespace Math {

// Linux XP2 RVA 0x2d08500
unsigned char count_bits_set(unsigned int bits) {
    return static_cast<unsigned char>(std::popcount(bits));
}

// Linux XP2 RVA 0x2167b40
int float_to_int(float value) {
    // CVTTSS2SI returns the integer indefinite for masked invalid conversions.
    if (value >= -0x1p31f && value < 0x1p31f) return static_cast<int>(value);
    return std::numeric_limits<int>::min();
}

} // namespace Math
