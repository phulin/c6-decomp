#pragma once

#include "CivTech/Libs/Math/Common/Math_HexGrid.h"

namespace Hex {

// Linux XP2 RVA 0x2d08410
inline FGXInt2 SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(FGXInt2 pos) const {
    if (m_bWrapX) {
        while (pos.i < 0) {
            pos.i += m_i2Dims.i << 4;
        }
        pos.i %= m_i2Dims.i;
    }
    return pos;
}

} // namespace Hex
