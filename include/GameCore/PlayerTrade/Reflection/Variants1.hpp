#pragma once

#include "xp2/types.hpp"

#include "c6/fixed_point.hpp"
#include <EASTL/vector.h>

namespace GameCore::PlayerTrade::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27eefd0
    Variants1();
    // XP2 declaration 0x27eefe0
    ~Variants1();
    // XP2 declaration 0x27eeff0
    GameCore::PlayerTrade::Reflection::Variants1 & operator=(const GameCore::PlayerTrade::Reflection::Variants1 &);
    // XP2 declaration 0x27efa10
    Variants1(GameCore::PlayerTrade::Reflection::Variants1 &&);
    // XP2 declaration 0x27f0010
    Variants1(const GameCore::PlayerTrade::Reflection::Variants1 &);
private:
    int m_iNumOutgoingRoutes;  // 0x0
    int m_iOutgoingRouteCapacity;  // 0x4
    int m_iFavorPerTurnFromTradingPartners;  // 0x8
    int m_iLandRangeRefuel;  // 0xc
    int m_iWaterRangeRefuel;  // 0x10
    eastl::vector<c6::FixedPointT<8>> m_axInternationalYieldMultipliers;  // 0x18
};

} // namespace GameCore::PlayerTrade::Reflection
