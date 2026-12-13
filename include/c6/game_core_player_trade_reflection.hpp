#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerTrade::Reflection::Variants1
namespace GameCore::PlayerTrade::Reflection {
struct Variants1 {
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
    int m_iNumOutgoingRoutes;  // offset 0x0
    int m_iOutgoingRouteCapacity;  // offset 0x4
    int m_iFavorPerTurnFromTradingPartners;  // offset 0x8
    int m_iLandRangeRefuel;  // offset 0xc
    int m_iWaterRangeRefuel;  // offset 0x10
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axInternationalYieldMultipliers;  // offset 0x18
};
}
#endif // XP2 scaffold
