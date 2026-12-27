#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"

namespace GameCore::CityCulture::Reflection {

struct Variants1 {
    int m_iTurnsUntilExpansion;
    int m_iNextPlotToAcquire;
    int m_iNextPlotCultureCost;
    GameCore::FixedPoint m_xCurrentCulture;
    GameCore::FixedPoint m_xCultureYield;
    int m_iTourism;
};

} // namespace GameCore::CityCulture::Reflection
