#pragma once

#include "xp2/types.hpp"
#include "xp2/Hex/GridPolicy_Base.hpp"

namespace xp2::Hex {

class SquareGridPolicyX_OptionalWrapX : public Hex::GridPolicy_Base {
public:
    // XP2 declaration 0x2d073c0
    void SetWrapX(bool bWrapX);
    // XP2 declaration 0x2d074d0
    SquareGridPolicyX_OptionalWrapX();
    // XP2 declaration 0x2d083a0
    // DWARF: HEXVec_i ToHexFromGrid(FGXInt2 i2Pos) const;
    xp2::Type<"HEXVec_i"> ToHexFromGrid(xp2::Type<"FGXInt2"> i2Pos) const;
    // XP2 declaration 0x2d08410
    // DWARF: FGXInt2 ToIndexFromGrid(FGXInt2 i2Grid) const;
    xp2::Type<"FGXInt2"> ToIndexFromGrid(xp2::Type<"FGXInt2"> i2Grid) const;
    // XP2 declaration 0x2d08480
    // DWARF: FGXInt2 ToIndexFromHex(const HEXVec_i hiPos) const;
    xp2::Type<"FGXInt2"> ToIndexFromHex(const xp2::Type<"HEXVec_i"> hiPos) const;
    // XP2 declaration 0x2d084c0
    // DWARF: bool IsPositionValid(const FGXInt2 & i2Pos) const;
    bool IsPositionValid(const xp2::Type<"FGXInt2"> & i2Pos) const;
    // XP2 declaration 0x2d08540
    // DWARF: FGXInt2 ToGridFromHex(const HEXVec_i hiPos) const;
    xp2::Type<"FGXInt2"> ToGridFromHex(const xp2::Type<"HEXVec_i"> hiPos) const;
    // XP2 declaration 0x2d09260
    // DWARF: bool IsPositionValid(const HEXVec_i & hiPos) const;
    bool IsPositionValid(const xp2::Type<"HEXVec_i"> & hiPos) const;
private:
    bool m_bWrapX;  // 0x8
};

} // namespace xp2::Hex
