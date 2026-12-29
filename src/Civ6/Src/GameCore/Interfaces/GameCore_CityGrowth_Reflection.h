#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::CityGrowth::Reflection {

struct Variants1 {
    int m_iTurnsUntilGrowth;
    int m_iTurnsUntilStarvation;
    GameCore::FixedPoint m_xFoodSurplus;
    GameCore::FixedPoint m_xHousingGrowthModifier;
    GameCore::FixedPoint m_xHappinessGrowthModifier;
    GameCore::FixedPoint m_xOtherGrowthModifier;
    GameCore::FixedPoint m_xOccupationGrowthModifier;
    GameCore::FixedPoint m_xLoyaltyGrowthModifier;
    GameCore::FixedPoint m_xOverallGrowthModifier;
    int m_iHousing;
    int m_iHousingFromWater;
    int m_iHousingFromBuildings;
    int m_iHousingFromImprovements;
    int m_iHousingFromDistricts;
    int m_iHousingFromCivics;
    int m_iHousingFromGreatPeople;
    int m_iHousingFromStartingEra;
    int m_iHousingFromGreatWorks;
    int m_iAmenitiesNeeded;
    int m_iAmenities;
    int m_iAmenitiesFromLuxuries;
    int m_iAmenitiesFromEntertainment;
    int m_iAmenitiesFromCivics;
    int m_iAmenitiesFromGreatPeople;
    int m_iAmenitiesFromCityStates;
    int m_iAmenitiesFromReligion;
    int m_iAmenitiesFromNationalParks;
    int m_iAmenitiesFromStartingEra;
    int m_iAmenitiesFromImprovements;
    int m_iAmenitiesLostFromWarWeariness;
    int m_iAmenitiesLostFromBankruptcy;
    int m_iAmenitiesFromGovernors;
    int m_iAmenitiesFromDistricts;
    int m_iAmenitiesFromNaturalWonders;
    int m_iAmenitiesFromTraits;
    GameCore::HappinessTypes m_eHappiness;
    GameCore::FixedPoint m_xHappinessNonFoodYieldModifier;
    GameCore::FixedPoint m_xFood;
    int m_iGrowthThreshold;
};

} // namespace GameCore::CityGrowth::Reflection
