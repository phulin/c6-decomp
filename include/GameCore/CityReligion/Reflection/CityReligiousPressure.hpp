#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityReligion::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x271fbc0 0x2720070 0x27201b0 0x2720980 0x2720ad0
class CityReligiousPressure {
public:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::ReligionTypes eReligionType;  // 0x8
    c6::FixedPointT<8> xReligiousPressureTotal;  // 0xc
    c6::FixedPointT<8> xReligiousPressureFromCity;  // 0x10
    c6::FixedPointT<8> xReligiousPressureFromTrade;  // 0x14
};

} // namespace GameCore::CityReligion::Reflection
