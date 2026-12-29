#pragma once
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
inline HEXVec_i::HEXVec_i() : i(0), j(0), k(0) {}
inline HEXVec_i HEXVec_i::operator+=(const HEXVec_i& rhs) {
    const unsigned sumI = unsigned(rhs.i) + unsigned(i);
    i = int(sumI);
    const unsigned sumJ = unsigned(rhs.j) + unsigned(j);
    j = int(sumJ);
    k = int(0u - sumI - sumJ);
    return *this;
}
