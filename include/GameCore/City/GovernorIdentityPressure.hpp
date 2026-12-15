#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2879450 (implicit default constructor)
// Linux XP2 RVA 0x28794e0 (implicit copy constructor)
// Linux XP2 RVA 0x2879620 (implicit move constructor)
// Linux XP2 RVA 0x2879660 (implicit copy assignment)
// Linux XP2 RVA 0x28797e0 (implicit move assignment)
struct GovernorIdentityPressure {
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eGovernorOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromGovernor;  // 0xc
};

} // namespace GameCore::City
