#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::City {

struct CityIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::FixedPoint xIdentityPressureFromOwnership;
    GameCore::FixedPoint xIdentityPressureFromPopulation;
    GameCore::FixedPoint xIdentityPressureFromAges;
    GameCore::FixedPoint xIdentityPressureFromModifiers;
    // XP2 declaration 0x27130a0
    GameCore::FixedPoint GetIdentityPressureTotal() const;
};

} // namespace GameCore::City
