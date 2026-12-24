#include "FixedPointT.inl"
#include "GameCore/City/FreePowerSource.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0170
FreePowerSource::FreePowerSource(GameCore::FixedPoint xAmount, GameCore::FreePowerSourceTypes eSource, int iNumUniqueSources, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_iNumUniqueSources(iNumUniqueSources), m_kLocation(kLocation) {}

// Linux XP2 RVA 0x28c0a60
FreePowerSource::FreePowerSource()
    : FreePowerSource(FixedPoint(0), FreePowerSourceTypes::NO_FREE_POWER_SOURCE_TYPE, 0, PlotCoord()) {}

} // namespace GameCore::City
