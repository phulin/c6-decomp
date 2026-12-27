#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::City {

struct CityReligiousPressure {
    GameCore::Player::CityID kCityID;
    GameCore::ReligionTypes eReligionType;
    GameCore::FixedPoint xReligiousPressureFromCity;
    GameCore::FixedPoint xReligiousPressureFromTrade;
    // XP2 declaration 0x271fbf0
    GameCore::FixedPoint GetReligiousPressureTotal() const;
};

} // namespace GameCore::City
