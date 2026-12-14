#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityCulture::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27155c0
    Variants1();
    // XP2 declaration 0x27155e0
    GameCore::CityCulture::Reflection::Variants1 & operator=(const GameCore::CityCulture::Reflection::Variants1 &);
private:
    int m_iTurnsUntilExpansion;  // 0x0
    int m_iNextPlotToAcquire;  // 0x4
    int m_iNextPlotCultureCost;  // 0x8
    GameCore::FixedPoint m_xCurrentCulture;  // 0xc
    GameCore::FixedPoint m_xCultureYield;  // 0x10
    int m_iTourism;  // 0x14
};

} // namespace xp2::GameCore::CityCulture::Reflection
