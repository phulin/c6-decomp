#pragma once

#include "Libraries.hpp"

struct HEXVec_i;

#include "FGXInt2.hpp"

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
