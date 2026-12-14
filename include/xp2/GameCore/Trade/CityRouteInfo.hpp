#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

class CityRouteInfo {
public:
    // XP2 declaration 0x2bfd7c0
    ~CityRouteInfo();
private:
    xp2::Type<"GameCore::Trade::Route"> m_kRoute;  // 0x0
    xp2::Type<"GameCore::Player::CityID"> m_kOriginCity;  // 0x70
    xp2::Type<"GameCore::Player::CityID"> m_kDestinationCity;  // 0x78
};

} // namespace xp2::GameCore::Trade
