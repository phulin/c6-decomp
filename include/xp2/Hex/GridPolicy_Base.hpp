#pragma once

#include "xp2/types.hpp"

namespace xp2::Hex {

class GridPolicy_Base {
public:
    // XP2 declaration 0x2d074f0
    GridPolicy_Base();
    // XP2 declaration 0x2d08470
    // DWARF: FGXInt2 GetDims() const;
    xp2::Type<"FGXInt2"> GetDims() const;
    // XP2 declaration 0x2d08570
    // DWARF: bool IsIndexValid(const FGXInt2 & i2Index) const;
    bool IsIndexValid(const xp2::Type<"FGXInt2"> & i2Index) const;
private:
    xp2::Type<"FGXInt2"> m_i2Dims;  // 0x0
};

} // namespace xp2::Hex
