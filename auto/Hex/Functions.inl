#pragma once
#include "Hex/Functions.hpp"
#include "HEXVec.hpp"
namespace Hex {
inline HEXVec Round(const HEXVec& input) {
    HEXVec rounded;
    RoundArray(&rounded, &input, 1);
    return rounded;
}
}
