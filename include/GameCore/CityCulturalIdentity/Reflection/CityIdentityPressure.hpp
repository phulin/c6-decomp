#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2713060 0x2713e10 0x2713f60 0x2714a60 0x2714bc0
class CityIdentityPressure {
public:
    GameCore::Player::CityID kCityID;  // 0x0
    FixedPointT<8> xIdentityPressureTotal;  // 0x8
    FixedPointT<8> xIdentityPressureFromOwnership;  // 0xc
    FixedPointT<8> xIdentityPressureFromPopulation;  // 0x10
    FixedPointT<8> xIdentityPressureFromAges;  // 0x14
    FixedPointT<8> xIdentityPressureFromModifiers;  // 0x18
};

} // namespace GameCore::CityCulturalIdentity::Reflection
