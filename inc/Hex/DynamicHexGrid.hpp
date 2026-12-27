#pragma once

#include "Libraries.hpp"

#include "FGXInt2.hpp"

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
