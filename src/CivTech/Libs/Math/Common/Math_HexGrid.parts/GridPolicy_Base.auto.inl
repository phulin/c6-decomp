#pragma once
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
namespace Hex {
inline FGXInt2 GridPolicy_Base::GetDims() const { return m_i2Dims; }
}
namespace Hex {
inline bool GridPolicy_Base::IsIndexValid(const FGXInt2 & index) const {
    if (index.i < 0 || index.i >= m_i2Dims.i || index.j < 0 || index.j >= m_i2Dims.j) return false;
    return true;
}
}
