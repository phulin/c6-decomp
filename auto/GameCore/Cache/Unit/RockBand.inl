#pragma once
#include "GameCore/Cache/Unit/RockBand.hpp"
#include "GameCore/Unit/RockBand.hpp"
#ifndef _MSC_VER
namespace GameCore::Cache::Unit {
inline int RockBand::GetRockBandLevel() const {
    return m_Variants.m_iRockBandLevel;
}
}
namespace GameCore::Cache::Unit {
inline int RockBand::GetAlbumSales() const {
    return m_Variants.m_iAlbumSales;
}
}
#endif
