#include "Hex/GridPolicy_Base.hpp"

namespace Hex {

// Linux XP2 RVA 0x2d074f0
GridPolicy_Base::GridPolicy_Base() = default;

// Linux XP2 RVA 0x2d08470
FGXInt2 GridPolicy_Base::GetDims() const { return m_i2Dims; }

// Linux XP2 RVA 0x2d08570
bool GridPolicy_Base::IsIndexValid(const FGXInt2& index) const {
    return index.i >= 0 && index.i < m_i2Dims.i && index.j >= 0 && index.j < m_i2Dims.j;
}

} // namespace Hex

// Linux XP2 RVA 0x2d076e0
HEXVec_i::HEXVec_i() : i(0), j(0), k(0) {}

// Linux XP2 RVA 0x20df9f0
HEXVec_i::HEXVec_i(int ii, int jj) : i(ii), j(jj), k(int(0u - unsigned(ii) - unsigned(jj))) {}

// Linux XP2 RVA 0x2d06b60
HEXVec_i::HEXVec_i(const HEXVec_i& other) : i(other.i), j(other.j), k(other.k) {}

// Linux XP2 RVA 0x20e3300
HEXVec_i::HEXVec_i(int ii, int jj, int kk) : i(ii), j(jj), k(kk) {}

// Linux XP2 RVA 0x2d06b30
HEXVec_i HEXVec_i::operator+=(const HEXVec_i& rhs) {
    i = int(unsigned(i) + unsigned(rhs.i));
    j = int(unsigned(j) + unsigned(rhs.j));
    k = int(0u - unsigned(i) - unsigned(j));
    return *this;
}
