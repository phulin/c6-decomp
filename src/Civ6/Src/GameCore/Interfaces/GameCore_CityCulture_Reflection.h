#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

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
