#pragma once
#include "GameCore/City/CityIdentityPressure.hpp"
namespace GameCore::City {
inline GameCore::FixedPoint CityIdentityPressure::GetIdentityPressureTotal() const {
    return xIdentityPressureFromOwnership + xIdentityPressureFromPopulation +
           xIdentityPressureFromAges + xIdentityPressureFromModifiers;
}
}
