#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2713180 0x2714150 0x2714280 0x2714e30 0x2714f60
class GovernorIdentityPressure {
public:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eGovernorOwner;  // 0x8
    c6::FixedPointT<8> xIdentityPressureFromGovernor;  // 0xc
};

} // namespace GameCore::CityCulturalIdentity::Reflection
