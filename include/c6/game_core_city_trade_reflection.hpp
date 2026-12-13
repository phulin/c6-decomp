#pragma once

#if 0 // XP2 scaffold
// GameCore::CityTrade::Reflection::CityRouteInfo1
namespace GameCore::CityTrade::Reflection {
struct CityRouteInfo1 {
public:
    // XP2 declaration 0x27185a0
    ~CityRouteInfo1();
    // XP2 declaration 0x2721640
    GameCore::CityTrade::Reflection::CityRouteInfo1 & operator=(const GameCore::CityTrade::Reflection::CityRouteInfo1 &);
    // XP2 declaration 0x2721790
    CityRouteInfo1(const GameCore::CityTrade::Reflection::CityRouteInfo1 &);
    // XP2 declaration 0x2721960
    CityRouteInfo1(GameCore::CityTrade::Reflection::CityRouteInfo1 &&);
    // XP2 declaration 0x2721a80
    CityRouteInfo1();
    // XP2 declaration 0x2721c10
    GameCore::CityTrade::Reflection::CityRouteInfo1 & operator=(GameCore::CityTrade::Reflection::CityRouteInfo1 &&);
    GameCore::Player::CityID m_kOriginCity;  // offset 0x0
    GameCore::Player::CityID m_kDestinationCity;  // offset 0x8
    GameCore::Player::UnitID m_kTraderUnit;  // offset 0x10
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axOriginYields;  // offset 0x18
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axDestinationYields;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityTrade::Reflection::Variants1
namespace GameCore::CityTrade::Reflection {
struct Variants1 {
public:
    Types::StaticArray<bool, 64> m_bActiveTradingPosts;  // offset 0x0
    Types::StaticArray<bool, 64> m_bInactiveTradingPosts;  // offset 0x40
};
}
#endif // XP2 scaffold
