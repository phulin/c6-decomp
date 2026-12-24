#include "FixedPointT.inl"
#include "GameCore/City/CityReligiousPressure.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x271fbf0
GameCore::FixedPoint CityReligiousPressure::GetReligiousPressureTotal() const {
    return xReligiousPressureFromCity + xReligiousPressureFromTrade;
}

} // namespace GameCore::City
