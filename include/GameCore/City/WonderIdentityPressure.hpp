#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2879e70 (implicit default constructor)
// Linux XP2 RVA 0x2879ec0 (implicit copy constructor)
// Linux XP2 RVA 0x287a000 (implicit move constructor)
// Linux XP2 RVA 0x287a040 (implicit copy assignment)
// Linux XP2 RVA 0x287a1d0 (implicit move assignment)
struct WonderIdentityPressure {
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eWonderOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromWonder;  // 0xc
};

} // namespace GameCore::City
