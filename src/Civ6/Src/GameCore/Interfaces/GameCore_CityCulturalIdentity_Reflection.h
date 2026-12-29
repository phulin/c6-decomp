#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::CityCulturalIdentity::Reflection {

struct PlayerIdentityPresence {
    GameCore::PlayerTypes ePlayer;
    GameCore::FixedPoint xIdentityTotal;
    GameCore::FixedPoint xIdentityPerTurn;
};

} // namespace GameCore::CityCulturalIdentity::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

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

namespace GameCore::CityCulturalIdentity::Reflection {

struct GovernorIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eGovernorOwner;
    GameCore::FixedPoint xIdentityPressureFromGovernor;
};

} // namespace GameCore::CityCulturalIdentity::Reflection

namespace GameCore::CityCulturalIdentity::Reflection {

struct GreatWorkIdentityPressure {
    GameCore::Player::CityID kCityID;
    GameCore::PlayerTypes eGreatWorkOwner;
    GameCore::FixedPoint xIdentityPressureFromGreatWork;
};

} // namespace GameCore::CityCulturalIdentity::Reflection
