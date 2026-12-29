#include "CivTech/Libs/Math/Common/Math_Scalar.h"
#include "CivTech/Libs/Math/SSE/Math_Scalar_SSE.h"

#include <cassert>
#include <limits>

int main() {
    using Math::float_to_int;
    using Float = std::numeric_limits<float>;
    constexpr int invalid = std::numeric_limits<int>::min();
    assert(float_to_int(3.75f) == 3);
    assert(float_to_int(-3.75f) == -3);
    assert(float_to_int(-0.0f) == 0);
    assert(float_to_int(0x1.fffffep30f) == 2147483520);
    assert(float_to_int(-0x1p31f) == invalid);
    assert(float_to_int(0x1p31f) == invalid);
    assert(float_to_int(-0x1.000002p31f) == invalid);
    assert(float_to_int(Float::infinity()) == invalid);
    assert(float_to_int(Float::quiet_NaN()) == invalid);
}
