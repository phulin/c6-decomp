#pragma once

#include "XP2/Types.hpp"

namespace GameCore::UnitRockBand::Reflection {

class Variants1 {
public:
    Variants1();
    int m_iRockBandLevel;  // 0x0
    int m_iAlbumSales;  // 0x4
    bool m_bMaxLevel;  // 0x8
    bool m_bMaxPromotions;  // 0x9
};

} // namespace GameCore::UnitRockBand::Reflection
