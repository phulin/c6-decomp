#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityTrade::Reflection {

class CityRouteInfo1 {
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
private:
    xp2::Type<"GameCore::Player::CityID"> m_kOriginCity;  // 0x0
    xp2::Type<"GameCore::Player::CityID"> m_kDestinationCity;  // 0x8
    xp2::Type<"GameCore::Player::UnitID"> m_kTraderUnit;  // 0x10
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axOriginYields;  // 0x18
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_axDestinationYields;  // 0x38
};

} // namespace xp2::GameCore::CityTrade::Reflection
