#pragma once

#include "Libraries.hpp"

struct HEXVec_i;

#include "FGXInt2.hpp"
#include "Hex/GridPolicy_Base.hpp"

namespace Hex {

struct SquareGridPolicyX_OptionalWrapX : public ::Hex::GridPolicy_Base {
private:
    bool m_bWrapX;
public:
    // XP2 declaration 0x2d074d0
    SquareGridPolicyX_OptionalWrapX();
    // XP2 declaration 0x2d083a0
    HEXVec_i ToHexFromGrid(FGXInt2 i2Pos) const;
    // XP2 declaration 0x2d08540
    FGXInt2 ToGridFromHex(const HEXVec_i hiPos) const;
    // XP2 declaration 0x2d08480
    FGXInt2 ToIndexFromHex(const HEXVec_i hiPos) const;
    // XP2 declaration 0x2d08410
    FGXInt2 ToIndexFromGrid(FGXInt2 i2Grid) const;
    // XP2 declaration 0x2d09260
    bool IsPositionValid(const HEXVec_i & hiPos) const;
    // XP2 declaration 0x2d084c0
    bool IsPositionValid(const FGXInt2 & i2Pos) const;
    // XP2 declaration 0x2d073c0
    void SetWrapX(bool bWrapX);
    bool GetWrapX() const;
};

} // namespace Hex
