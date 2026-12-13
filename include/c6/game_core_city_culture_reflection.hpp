#pragma once

#if 0 // XP2 scaffold
// GameCore::CityCulture::Reflection::Variants1
namespace GameCore::CityCulture::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27155c0
    Variants1();
    // XP2 declaration 0x27155e0
    GameCore::CityCulture::Reflection::Variants1 & operator=(const GameCore::CityCulture::Reflection::Variants1 &);
    int m_iTurnsUntilExpansion;  // offset 0x0
    int m_iNextPlotToAcquire;  // offset 0x4
    int m_iNextPlotCultureCost;  // offset 0x8
    GameCore::FixedPoint m_xCurrentCulture;  // offset 0xc
    GameCore::FixedPoint m_xCultureYield;  // offset 0x10
    int m_iTourism;  // offset 0x14
};
}
#endif // XP2 scaffold
