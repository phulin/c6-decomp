#pragma once
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/inc/Math/Functions.hpp"
namespace Hex {
inline HEXVec_i RoundToInt(const HEXVec& input) {
    HEXVec rounded;
    RoundArray(&rounded, &input, 1);
    return HEXVec_i(Math::float_to_int(rounded.x), Math::float_to_int(rounded.y));
}
}
namespace Hex {
inline HEXVec Round(const HEXVec& input) {
    HEXVec rounded;
    RoundArray(&rounded, &input, 1);
    return rounded;
}
}
