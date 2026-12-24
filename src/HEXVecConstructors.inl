#pragma once

#include "HEXVec_i.hpp"

// Linux XP2 RVA 0x20df9f0
inline HEXVec_i::HEXVec_i(int ii, int jj) : i(ii), j(jj), k(int(0u - unsigned(ii) - unsigned(jj))) {}

// Linux XP2 RVA 0x20e3300
inline HEXVec_i::HEXVec_i(int ii, int jj, int kk) : i(ii), j(jj), k(kk) {}
