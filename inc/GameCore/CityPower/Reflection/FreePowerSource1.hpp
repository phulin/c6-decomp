#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/FreePowerSourceTypes.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::CityPower::Reflection {

struct FreePowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::FreePowerSourceTypes m_eSource;
    int m_iNumUniqueSources;
    GameCore::PlotCoord m_kLocation;
};

} // namespace GameCore::CityPower::Reflection
