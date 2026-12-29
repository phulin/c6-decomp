#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct HEXVec_i;

#include "CivTech/Libs/Types/Types_BaseMath.h"

namespace Hex {

template<class T, class GRID_POLICY_T>
struct HexGridData : public GRID_POLICY_T {
    using DATA_T = T;
    T * m_pData;
    // XP2 declaration 0x2d07490
    // XP2 declaration 0x2d1b570
    // XP2 declaration 0x2d1cec0
    HexGridData();
    HexGridData(T *, FGXInt2);
    void Reset(T *, FGXInt2);
    // XP2 declaration 0x2d085b0
    // XP2 declaration 0x2d1b2e0
    // XP2 declaration 0x2d1de80
    T & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d08590
    // XP2 declaration 0x2d1b280
    // XP2 declaration 0x2d1ddd0
    T & GetValue(FGXInt2 i2Pos) const;
    // XP2 declaration 0x2d085c0
    // XP2 declaration 0x2d1ddf0
    T & GetValue(const HEXVec_i & hiPos) const;
    // XP2 declaration 0x2d08450
    // XP2 declaration 0x2d1de60
    void SetValueFromIndex(const int i, const int j, const T & kVal);
    // XP2 declaration 0x2d083e0
    // XP2 declaration 0x2d1dee0
    void SetValue(FGXInt2 i2Pos, const T & kVal);
    // XP2 declaration 0x2d1dd90
    void SetValue(const HEXVec_i & hiPos, const T & kVal);
    // XP2 declaration 0x2d07770
    // XP2 declaration 0x2d1d060
    void SetAll(const T & kVal);
};

} // namespace Hex

namespace Hex {

struct GridPolicy_Base {
    FGXInt2 m_i2Dims;
    // XP2 declaration 0x2d08470
    FGXInt2 GetDims() const;
    // XP2 declaration 0x2d08570
    bool IsIndexValid(const FGXInt2 & i2Index) const;
};

} // namespace Hex

struct HEXVec_i;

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

namespace Hex {

template<class HEX_GRID, class MEM_HOOK>
class DynamicHexGrid : public HEX_GRID {
public:
    using DATA_T = typename HEX_GRID::DATA_T;
private:
    MEM_HOOK m_kMemHook;
    int m_nAllocated;
public:
    // XP2 declaration 0x2d07250
    // XP2 declaration 0x2d1b190
    // XP2 declaration 0x2d1cce0
    DynamicHexGrid();
    DynamicHexGrid(const FGXInt2 &, MEM_HOOK);
    // XP2 declaration 0x2d07450
    // XP2 declaration 0x2d1b530
    // XP2 declaration 0x2d1ce80
    ~DynamicHexGrid();
    void SetMemHook(MEM_HOOK);
    // XP2 declaration 0x2d07300
    // XP2 declaration 0x2d1b1c0
    // XP2 declaration 0x2d1cd40
    void Resize(const FGXInt2 & i2Dims);
    void Destroy();
};

} // namespace Hex
