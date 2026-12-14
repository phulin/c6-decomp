#pragma once

#include "xp2/types.hpp"
#include "Hex/GridPolicy_Base.hpp"

namespace Hex {

class SquareGridPolicyX_OptionalWrapX : public Hex::GridPolicy_Base {
public:
    void SetWrapX(bool bWrapX);
    SquareGridPolicyX_OptionalWrapX();
    HEXVec_i ToHexFromGrid(FGXInt2 i2Pos) const;
    FGXInt2 ToIndexFromGrid(FGXInt2 i2Grid) const;
    FGXInt2 ToIndexFromHex(const HEXVec_i hiPos) const;
    bool IsPositionValid(const FGXInt2& i2Pos) const;
    FGXInt2 ToGridFromHex(const HEXVec_i hiPos) const;
    bool IsPositionValid(const HEXVec_i& hiPos) const;
private:
    bool m_bWrapX;  // 0x8
};

} // namespace Hex
