#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2713220 0x2714440 0x2714570 0x27151b0 0x27152e0
class GreatWorkIdentityPressure {
public:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eGreatWorkOwner;  // 0x8
    c6::FixedPointT<8> xIdentityPressureFromGreatWork;  // 0xc
};

} // namespace GameCore::CityCulturalIdentity::Reflection
