#include "Hex/SquareGridPolicyX_OptionalWrapX.hpp"
#include "HEXVec_i.hpp"
#include "TFGXInt2.inl"

// Linux XP2 RVA 0x2d073c0
void Hex::SquareGridPolicyX_OptionalWrapX::SetWrapX(bool bWrapX) {
    this->m_bWrapX = bWrapX;
}

namespace Hex {

// Linux XP2 RVA 0x2d074d0
SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()
    : m_bWrapX(false) {}

// Linux XP2 RVA 0x2d083a0
HEXVec_i SquareGridPolicyX_OptionalWrapX::ToHexFromGrid(FGXInt2 pos) const {
    return {int(unsigned(pos.i) - unsigned(pos.j >> 1)), pos.j};
}

// Linux XP2 RVA 0x2d08410
FGXInt2 SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(FGXInt2 pos) const {
    if (m_bWrapX) {
        // XP2 adds 16 widths until nonnegative, then takes the remainder.
        // For map widths this gives the same result in one division.
        pos.i %= m_i2Dims.i;
        if (pos.i < 0) pos.i += m_i2Dims.i;
    }
    return pos;
}

// Linux XP2 RVA 0x2d084c0
bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const FGXInt2 & pos) const {
    return IsIndexValid(ToIndexFromGrid(pos));
}

// Linux XP2 RVA 0x2d09260
bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const HEXVec_i & pos) const {
    return IsIndexValid(ToIndexFromHex(pos));
}

} // namespace Hex

// Linux XP2 RVA 0x2d08540
FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(const HEXVec_i pos) const {
    HEXVec_i grid(pos);
    grid.i = int(unsigned(grid.i) + unsigned(grid.j >> 1));
    return {grid.i, grid.j};
}

// Linux XP2 RVA 0x2d08480
FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromHex(const HEXVec_i pos) const {
    return ToIndexFromGrid(ToGridFromHex(pos));
}
