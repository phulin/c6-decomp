#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

struct GovernorIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eGovernorOwner;
    GameCore::FixedPoint xIdentityPressureFromGovernor;
};

} // namespace GameCore::CityCulturalIdentity::Reflection
