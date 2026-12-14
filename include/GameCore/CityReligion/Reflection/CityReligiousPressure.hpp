#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityReligion::Reflection {

class CityReligiousPressure {
public:
    // XP2 declaration 0x271fbc0
    CityReligiousPressure();
    // XP2 declaration 0x2720070
    GameCore::CityReligion::Reflection::CityReligiousPressure & operator=(const GameCore::CityReligion::Reflection::CityReligiousPressure &);
    // XP2 declaration 0x27201b0
    CityReligiousPressure(const GameCore::CityReligion::Reflection::CityReligiousPressure &);
    // XP2 declaration 0x2720980
    CityReligiousPressure(GameCore::CityReligion::Reflection::CityReligiousPressure &&);
    // XP2 declaration 0x2720ad0
    GameCore::CityReligion::Reflection::CityReligiousPressure & operator=(GameCore::CityReligion::Reflection::CityReligiousPressure &&);
private:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::ReligionTypes eReligionType;  // 0x8
    GameCore::FixedPoint xReligiousPressureTotal;  // 0xc
    GameCore::FixedPoint xReligiousPressureFromCity;  // 0x10
    GameCore::FixedPoint xReligiousPressureFromTrade;  // 0x14
};

} // namespace GameCore::CityReligion::Reflection
