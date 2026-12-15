#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2879980 (implicit default constructor)
// Linux XP2 RVA 0x28799d0 (implicit copy constructor)
// Linux XP2 RVA 0x2879b10 (implicit move constructor)
// Linux XP2 RVA 0x2879b50 (implicit copy assignment)
// Linux XP2 RVA 0x2879cd0 (implicit move assignment)
struct GreatWorkIdentityPressure {
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eGreatWorkOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromGreatWork;  // 0xc
};

} // namespace GameCore::City
