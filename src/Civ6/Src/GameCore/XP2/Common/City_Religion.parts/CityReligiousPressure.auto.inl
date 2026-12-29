#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
namespace GameCore::City {
inline GameCore::FixedPoint CityReligiousPressure::GetReligiousPressureTotal() const {
    return xReligiousPressureFromCity + xReligiousPressureFromTrade;
}
}
