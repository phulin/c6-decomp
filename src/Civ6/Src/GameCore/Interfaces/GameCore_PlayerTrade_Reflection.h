#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::PlayerTrade::Reflection {

struct Variants1 {
    int m_iNumOutgoingRoutes;
    int m_iOutgoingRouteCapacity;
    int m_iFavorPerTurnFromTradingPartners;
    int m_iLandRangeRefuel;
    int m_iWaterRangeRefuel;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axInternationalYieldMultipliers;
};

} // namespace GameCore::PlayerTrade::Reflection
