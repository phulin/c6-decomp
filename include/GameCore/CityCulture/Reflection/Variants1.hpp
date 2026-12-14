#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"

namespace GameCore::CityCulture::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x27155e0
class Variants1 {
public:
    Variants1();
    int m_iTurnsUntilExpansion;  // 0x0
    int m_iNextPlotToAcquire;  // 0x4
    int m_iNextPlotCultureCost;  // 0x8
    c6::FixedPointT<8> m_xCurrentCulture;  // 0xc
    c6::FixedPointT<8> m_xCultureYield;  // 0x10
    int m_iTourism;  // 0x14
};

} // namespace GameCore::CityCulture::Reflection
