#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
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
