#pragma once

#if 0 // XP2 scaffold
// GameCore::UnitRockBand::Reflection::Variants1
namespace GameCore::UnitRockBand::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2808180
    Variants1();
    int m_iRockBandLevel;  // offset 0x0
    int m_iAlbumSales;  // offset 0x4
    bool m_bMaxLevel;  // offset 0x8
    bool m_bMaxPromotions;  // offset 0x9
    // No separate body
    bool operator==(const GameCore::UnitRockBand::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
