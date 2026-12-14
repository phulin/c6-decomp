#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityGrowth::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2718080
    Variants1();
    // XP2 declaration 0x271a340
    GameCore::CityGrowth::Reflection::Variants1 & operator=(const GameCore::CityGrowth::Reflection::Variants1 &);
private:
    int m_iTurnsUntilGrowth;  // 0x0
    int m_iTurnsUntilStarvation;  // 0x4
    GameCore::FixedPoint m_xFoodSurplus;  // 0x8
    GameCore::FixedPoint m_xHousingGrowthModifier;  // 0xc
    GameCore::FixedPoint m_xHappinessGrowthModifier;  // 0x10
    GameCore::FixedPoint m_xOtherGrowthModifier;  // 0x14
    GameCore::FixedPoint m_xOccupationGrowthModifier;  // 0x18
    GameCore::FixedPoint m_xLoyaltyGrowthModifier;  // 0x1c
    GameCore::FixedPoint m_xOverallGrowthModifier;  // 0x20
    int m_iHousing;  // 0x24
    int m_iHousingFromWater;  // 0x28
    int m_iHousingFromBuildings;  // 0x2c
    int m_iHousingFromImprovements;  // 0x30
    int m_iHousingFromDistricts;  // 0x34
    int m_iHousingFromCivics;  // 0x38
    int m_iHousingFromGreatPeople;  // 0x3c
    int m_iHousingFromStartingEra;  // 0x40
    int m_iHousingFromGreatWorks;  // 0x44
    int m_iAmenitiesNeeded;  // 0x48
    int m_iAmenities;  // 0x4c
    int m_iAmenitiesFromLuxuries;  // 0x50
    int m_iAmenitiesFromEntertainment;  // 0x54
    int m_iAmenitiesFromCivics;  // 0x58
    int m_iAmenitiesFromGreatPeople;  // 0x5c
    int m_iAmenitiesFromCityStates;  // 0x60
    int m_iAmenitiesFromReligion;  // 0x64
    int m_iAmenitiesFromNationalParks;  // 0x68
    int m_iAmenitiesFromStartingEra;  // 0x6c
    int m_iAmenitiesFromImprovements;  // 0x70
    int m_iAmenitiesLostFromWarWeariness;  // 0x74
    int m_iAmenitiesLostFromBankruptcy;  // 0x78
    int m_iAmenitiesFromGovernors;  // 0x7c
    int m_iAmenitiesFromDistricts;  // 0x80
    int m_iAmenitiesFromNaturalWonders;  // 0x84
    int m_iAmenitiesFromTraits;  // 0x88
    GameCore::HappinessTypes m_eHappiness;  // 0x8c
    GameCore::FixedPoint m_xHappinessNonFoodYieldModifier;  // 0x90
    GameCore::FixedPoint m_xFood;  // 0x94
    int m_iGrowthThreshold;  // 0x98
};

} // namespace xp2::GameCore::CityGrowth::Reflection
