#include "HEXVecConstructors.inl"
#include "Hex/Functions.hpp"

#include "HEXVec.hpp"
#include "HEXVec_i.hpp"
#include "Math/Functions.hpp"

// Imported from the host at XP2 PLT 0x1e4ef90.
namespace Math { float round(float); }

namespace Hex {

// Linux XP2 RVA 0x2166be0
HEXVec_i RoundToInt(const HEXVec& input) {
    HEXVec rounded;
    RoundArray(&rounded, &input, 1);
    return HEXVec_i(Math::float_to_int(rounded.x), Math::float_to_int(rounded.y));
}

// Linux XP2 RVA 0x21679b0
HEXVec* RoundArray(HEXVec* output, const HEXVec* input, unsigned count) {
    for (unsigned i = 0; i < count; ++i) {
        HEXVec rounded;
        rounded.x = Math::round(input[i].x);
        rounded.y = Math::round(input[i].y);
        rounded.z = Math::round(input[i].z);
        const float sum = rounded.x + rounded.y + rounded.z;
        if (sum != 0.0f) {
            // Correct the coordinate furthest from its input, breaking ties in x, y, z order.
            HEXVec error;
            if (sum > 0.0f) {
                error.x = input[i].x - rounded.x;
                error.y = input[i].y - rounded.y;
                error.z = input[i].z - rounded.z;
            } else {
                error.x = rounded.x - input[i].x;
                error.y = rounded.y - input[i].y;
                error.z = rounded.z - input[i].z;
            }
            float smallest = error.x < error.y ? error.x : error.y;
            if (error.z < smallest) smallest = error.z;
            if (smallest == error.x) rounded.x = -(rounded.y + rounded.z);
            else if (smallest == error.y) rounded.y = -(rounded.x + rounded.z);
            else rounded.z = -(rounded.x + rounded.y);
        }
        output[i] = rounded;
    }
    return output;
}

// Linux XP2 RVA 0x2cfc3e0
HEXVec Round(const HEXVec& input) {
    HEXVec rounded;
    RoundArray(&rounded, &input, 1);
    return rounded;
}

} // namespace Hex
