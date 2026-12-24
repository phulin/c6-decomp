#include "HEXVecConstructors.inl"
#include "HEXVec_i.inl"

// Linux XP2 RVA 0x2d076e0
HEXVec_i::HEXVec_i() : i(0), j(0), k(0) {}

// Linux XP2 RVA 0x2d06b30
HEXVec_i HEXVec_i::operator+=(const HEXVec_i& rhs) {
    const unsigned sumI = unsigned(rhs.i) + unsigned(i);
    i = int(sumI);
    const unsigned sumJ = unsigned(rhs.j) + unsigned(j);
    j = int(sumJ);
    k = int(0u - sumI - sumJ);
    return *this;
}
