#pragma once

#include "XP2/Types.hpp"

template<class T>
struct TFGXInt2 {
    T i, j;

    // Linux XP2 RVA 0x2d07500
    TFGXInt2() : i(0), j(0) {}
    // Linux XP2 RVA 0x2d06b20
    TFGXInt2(T ii, T jj) : i(ii), j(jj) {}
    // Linux XP2 RVA 0x2d074e0
    void set(T ii, T jj) { i = ii; j = jj; }
};
using FGXInt2 = TFGXInt2<int>;

struct HEXVec_i {
    int i, j, k;

    // Linux XP2 RVA 0x2d076e0
    HEXVec_i() : i(0), j(0), k(0) {}
    // Linux XP2 RVA 0x20df9f0
    HEXVec_i(int ii, int jj) : i(ii), j(jj), k(int(0u - unsigned(ii) - unsigned(jj))) {}
    // Linux XP2 RVA 0x2d06b60
    HEXVec_i(const HEXVec_i& other) : i(other.i), j(other.j), k(other.k) {}
};

namespace Hex {

class GridPolicy_Base {
public:
    GridPolicy_Base();
    FGXInt2 GetDims() const;
    bool IsIndexValid(const FGXInt2& i2Index) const;

    FGXInt2 m_i2Dims;  // 0x0
};

} // namespace Hex
