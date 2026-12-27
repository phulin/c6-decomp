#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

struct CityIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::FixedPoint xIdentityPressureTotal;
    GameCore::FixedPoint xIdentityPressureFromOwnership;
    GameCore::FixedPoint xIdentityPressureFromPopulation;
    GameCore::FixedPoint xIdentityPressureFromAges;
    GameCore::FixedPoint xIdentityPressureFromModifiers;
};

} // namespace GameCore::CityCulturalIdentity::Reflection
