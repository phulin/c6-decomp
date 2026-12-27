#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::City {

struct WonderIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eWonderOwner;
    GameCore::FixedPoint xIdentityPressureFromWonder;
};

} // namespace GameCore::City
