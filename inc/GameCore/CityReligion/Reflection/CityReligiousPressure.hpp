#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::CityReligion::Reflection {

struct CityReligiousPressure {
    GameCore::Player::CityID kCityID;
    GameCore::ReligionTypes eReligionType;
    GameCore::FixedPoint xReligiousPressureTotal;
    GameCore::FixedPoint xReligiousPressureFromCity;
    GameCore::FixedPoint xReligiousPressureFromTrade;
};

} // namespace GameCore::CityReligion::Reflection
