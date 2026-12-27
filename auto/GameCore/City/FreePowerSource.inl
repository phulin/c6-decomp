#pragma once
#include "GameCore/City/FreePowerSource.hpp"
namespace GameCore::City {
inline FreePowerSource::FreePowerSource(GameCore::FixedPoint xAmount, GameCore::FreePowerSourceTypes eSource, int iNumUniqueSources, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_iNumUniqueSources(iNumUniqueSources), m_kLocation(kLocation) {}
}
namespace GameCore::City {
inline FreePowerSource::FreePowerSource()
    : FreePowerSource(FixedPoint(0), FreePowerSourceTypes::NO_FREE_POWER_SOURCE_TYPE, 0, PlotCoord()) {}
}
