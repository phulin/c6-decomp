#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::City {

class CityReligiousPressure {
public:
    c6::FixedPointT<8> GetReligiousPressureTotal() const;
    CityReligiousPressure();
    CityReligiousPressure(const GameCore::City::CityReligiousPressure &);
    CityReligiousPressure(GameCore::City::CityReligiousPressure &&);
    GameCore::City::CityReligiousPressure & operator=(const GameCore::City::CityReligiousPressure &);
    GameCore::City::CityReligiousPressure & operator=(GameCore::City::CityReligiousPressure &&);
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::ReligionTypes eReligionType;  // 0x8
    c6::FixedPointT<8> xReligiousPressureFromCity;  // 0xc
    c6::FixedPointT<8> xReligiousPressureFromTrade;  // 0x10
};

} // namespace GameCore::City
