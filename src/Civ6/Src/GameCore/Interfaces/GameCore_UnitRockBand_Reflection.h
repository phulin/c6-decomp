#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::UnitRockBand::Reflection {

struct Variants1 {
    int m_iRockBandLevel = 1;
    int m_iAlbumSales = 0;
    bool m_bMaxLevel = false;
    bool m_bMaxPromotions = false;
    bool operator==(const GameCore::UnitRockBand::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitRockBand::Reflection
