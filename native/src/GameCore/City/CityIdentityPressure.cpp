#include "FixedPointT.inl"
#include "GameCore/City/CityIdentityPressure.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x27130a0
GameCore::FixedPoint CityIdentityPressure::GetIdentityPressureTotal() const {
    return xIdentityPressureFromOwnership + xIdentityPressureFromPopulation +
           xIdentityPressureFromAges + xIdentityPressureFromModifiers;
}

} // namespace GameCore::City
