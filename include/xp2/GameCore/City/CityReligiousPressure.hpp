#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class CityReligiousPressure {
public:
    // XP2 declaration 0x271fbf0
    GameCore::FixedPoint GetReligiousPressureTotal() const;
    // XP2 declaration 0x28c53a0
    CityReligiousPressure();
    // XP2 declaration 0x28c5ab0
    CityReligiousPressure(const GameCore::City::CityReligiousPressure &);
    // XP2 declaration 0x28c5c10
    CityReligiousPressure(GameCore::City::CityReligiousPressure &&);
    // XP2 declaration 0x28c5c60
    GameCore::City::CityReligiousPressure & operator=(const GameCore::City::CityReligiousPressure &);
    // XP2 declaration 0x28c5df0
    GameCore::City::CityReligiousPressure & operator=(GameCore::City::CityReligiousPressure &&);
private:
    xp2::Type<"GameCore::Player::CityID"> kCityID;  // 0x0
    GameCore::ReligionTypes eReligionType;  // 0x8
    GameCore::FixedPoint xReligiousPressureFromCity;  // 0xc
    GameCore::FixedPoint xReligiousPressureFromTrade;  // 0x10
};

} // namespace xp2::GameCore::City
