#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::City {

struct GreatWorkIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eGreatWorkOwner;
    GameCore::FixedPoint xIdentityPressureFromGreatWork;
};

} // namespace GameCore::City
