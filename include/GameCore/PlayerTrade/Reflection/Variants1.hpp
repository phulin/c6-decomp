#pragma once

#include "xp2/types.hpp"

#include "c6/fixed_point.hpp"
#include <EASTL/vector.h>

namespace GameCore::PlayerTrade::Reflection {

class Variants1 {
public:
    Variants1();
    ~Variants1();
    Variants1& operator=(const Variants1&);
    Variants1(Variants1&&);
    Variants1(const Variants1&);

    int m_iNumOutgoingRoutes;  // 0x0
    int m_iOutgoingRouteCapacity;  // 0x4
    int m_iFavorPerTurnFromTradingPartners;  // 0x8
    int m_iLandRangeRefuel;  // 0xc
    int m_iWaterRangeRefuel;  // 0x10
    eastl::vector<c6::FixedPointT<8>> m_axInternationalYieldMultipliers;  // 0x18
};

} // namespace GameCore::PlayerTrade::Reflection
