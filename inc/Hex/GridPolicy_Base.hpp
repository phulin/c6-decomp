#pragma once

#include "Libraries.hpp"

#include "FGXInt2.hpp"
#include "TFGXInt2.hpp"

namespace Hex {

struct GridPolicy_Base {
    FGXInt2 m_i2Dims;
    // XP2 declaration 0x2d08470
    FGXInt2 GetDims() const;
    // XP2 declaration 0x2d08570
    bool IsIndexValid(const FGXInt2 & i2Index) const;
};

} // namespace Hex
