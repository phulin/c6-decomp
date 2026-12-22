#include "HEXVec_i.hpp"

// Linux XP2 RVA 0x20df9f0
HEXVec_i::HEXVec_i(int ii, int jj) : i(ii), j(jj), k(int(0u - unsigned(ii) - unsigned(jj))) {}

// Linux XP2 RVA 0x2d06b60
HEXVec_i::HEXVec_i(const HEXVec_i& rhs) : i(rhs.i), j(rhs.j), k(rhs.k) {}

// Linux XP2 RVA 0x20e3300
HEXVec_i::HEXVec_i(int ii, int jj, int kk) : i(ii), j(jj), k(kk) {}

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
