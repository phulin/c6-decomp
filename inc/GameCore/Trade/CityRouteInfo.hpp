#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/CityID.hpp"
#include "GameCore/Trade/Route.hpp"

namespace GameCore::Trade {

struct CityRouteInfo {
    GameCore::Trade::Route m_kRoute;
    GameCore::Player::CityID m_kOriginCity;
    GameCore::Player::CityID m_kDestinationCity;
};

} // namespace GameCore::Trade
