#pragma once
#include "Hex/SquareGridPolicyX_OptionalWrapX.hpp"
#include "HEXVec_i.inl"
#include "Hex/SquareGridPolicyX_OptionalWrapX.inl"
inline FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(const HEXVec_i pos) const {
    HEXVec_i grid(pos);
    grid.i = int(unsigned(grid.i) + unsigned(grid.j >> 1));
    return {grid.i, grid.j};
}
namespace Hex {
inline SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()
    : m_bWrapX(false) {}
}
namespace Hex {
inline HEXVec_i SquareGridPolicyX_OptionalWrapX::ToHexFromGrid(FGXInt2 pos) const {
    HEXVec_i hex(int(unsigned(pos.i) - unsigned(pos.j >> 1)), pos.j);
    return HEXVec_i(hex.i, hex.j);
}
}
namespace Hex {
inline bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const FGXInt2 & pos) const {
    return IsIndexValid(ToIndexFromGrid(pos));
}
}
namespace Hex {
inline bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const HEXVec_i & pos) const {
    return IsIndexValid(ToIndexFromHex(pos));
}
}
inline FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromHex(const HEXVec_i pos) const {
    return ToIndexFromGrid(ToGridFromHex(pos));
}
