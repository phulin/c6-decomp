#include "Hex/GridPolicy_Base.hpp"

namespace Hex {

// Linux XP2 RVA 0x2d08470
FGXInt2 GridPolicy_Base::GetDims() const { return m_i2Dims; }

// Linux XP2 RVA 0x2d08570
bool GridPolicy_Base::IsIndexValid(const FGXInt2 & index) const {
    if (index.i < 0 || index.i >= m_i2Dims.i || index.j < 0 || index.j >= m_i2Dims.j) return false;
    return true;
}

} // namespace Hex
