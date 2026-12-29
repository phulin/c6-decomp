#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
namespace GameCore::City {
inline GameCore::FixedPoint CityIdentityPressure::GetIdentityPressureTotal() const {
    return xIdentityPressureFromOwnership + xIdentityPressureFromPopulation +
           xIdentityPressureFromAges + xIdentityPressureFromModifiers;
}
}
