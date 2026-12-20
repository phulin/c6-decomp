#include "HEXVec_i.hpp"

// Linux XP2 RVA 0x20df9f0
HEXVec_i::HEXVec_i(int ii, int jj) : i(ii), j(jj), k(int(0u - unsigned(ii) - unsigned(jj))) {}

// Linux XP2 RVA 0x2d06b60
HEXVec_i::HEXVec_i(const HEXVec_i& rhs) : i(rhs.i), j(rhs.j), k(rhs.k) {}
