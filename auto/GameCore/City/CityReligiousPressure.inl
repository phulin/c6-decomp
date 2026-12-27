#pragma once
#include "GameCore/City/CityReligiousPressure.hpp"
namespace GameCore::City {
inline GameCore::FixedPoint CityReligiousPressure::GetReligiousPressureTotal() const {
    return xReligiousPressureFromCity + xReligiousPressureFromTrade;
}
}
