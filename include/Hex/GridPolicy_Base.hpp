#pragma once

#include "XP2/Types.hpp"

#include <type_traits>

template<class T>
struct TFGXInt2 {
    T i, j;

    // Linux XP2 RVA 0x2d08df0
    TFGXInt2& operator+=(const TFGXInt2& rhs) {
        using Unsigned = std::make_unsigned_t<T>;
        i = static_cast<T>(Unsigned(i) + Unsigned(rhs.i));
        j = static_cast<T>(Unsigned(j) + Unsigned(rhs.j));
        return *this;
    }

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

    HEXVec_i();
    HEXVec_i(int ii, int jj);
    HEXVec_i(int ii, int jj, int kk);
    HEXVec_i operator+=(const HEXVec_i& rhs);
    HEXVec_i(const HEXVec_i& other);
    HEXVec_i& operator=(const HEXVec_i&) = default;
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
