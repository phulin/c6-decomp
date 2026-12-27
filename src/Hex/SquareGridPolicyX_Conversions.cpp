#include "Hex/SquareGridPolicyX_OptionalWrapX.hpp"
#include "HEXVec_i.inl"
#include "TFGXInt2.inl"

// Linux XP2 RVA 0x2d08540
FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(const HEXVec_i pos) const {
    HEXVec_i grid(pos);
    grid.i = int(unsigned(grid.i) + unsigned(grid.j >> 1));
    return {grid.i, grid.j};
}
