#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::UnitRockBand::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2808180
    Variants1();
private:
    int m_iRockBandLevel;  // 0x0
    int m_iAlbumSales;  // 0x4
    bool m_bMaxLevel;  // 0x8
    bool m_bMaxPromotions;  // 0x9
};

} // namespace xp2::GameCore::UnitRockBand::Reflection
