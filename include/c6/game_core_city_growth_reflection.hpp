#pragma once

#if 0 // XP2 scaffold
// GameCore::CityGrowth::Reflection::Variants1
namespace GameCore::CityGrowth::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2718080
    Variants1();
    // XP2 declaration 0x271a340
    GameCore::CityGrowth::Reflection::Variants1 & operator=(const GameCore::CityGrowth::Reflection::Variants1 &);
    int m_iTurnsUntilGrowth;  // offset 0x0
    int m_iTurnsUntilStarvation;  // offset 0x4
    GameCore::FixedPoint m_xFoodSurplus;  // offset 0x8
    GameCore::FixedPoint m_xHousingGrowthModifier;  // offset 0xc
    GameCore::FixedPoint m_xHappinessGrowthModifier;  // offset 0x10
    GameCore::FixedPoint m_xOtherGrowthModifier;  // offset 0x14
    GameCore::FixedPoint m_xOccupationGrowthModifier;  // offset 0x18
    GameCore::FixedPoint m_xLoyaltyGrowthModifier;  // offset 0x1c
    GameCore::FixedPoint m_xOverallGrowthModifier;  // offset 0x20
    int m_iHousing;  // offset 0x24
    int m_iHousingFromWater;  // offset 0x28
    int m_iHousingFromBuildings;  // offset 0x2c
    int m_iHousingFromImprovements;  // offset 0x30
    int m_iHousingFromDistricts;  // offset 0x34
    int m_iHousingFromCivics;  // offset 0x38
    int m_iHousingFromGreatPeople;  // offset 0x3c
    int m_iHousingFromStartingEra;  // offset 0x40
    int m_iHousingFromGreatWorks;  // offset 0x44
    int m_iAmenitiesNeeded;  // offset 0x48
    int m_iAmenities;  // offset 0x4c
    int m_iAmenitiesFromLuxuries;  // offset 0x50
    int m_iAmenitiesFromEntertainment;  // offset 0x54
    int m_iAmenitiesFromCivics;  // offset 0x58
    int m_iAmenitiesFromGreatPeople;  // offset 0x5c
    int m_iAmenitiesFromCityStates;  // offset 0x60
    int m_iAmenitiesFromReligion;  // offset 0x64
    int m_iAmenitiesFromNationalParks;  // offset 0x68
    int m_iAmenitiesFromStartingEra;  // offset 0x6c
    int m_iAmenitiesFromImprovements;  // offset 0x70
    int m_iAmenitiesLostFromWarWeariness;  // offset 0x74
    int m_iAmenitiesLostFromBankruptcy;  // offset 0x78
    int m_iAmenitiesFromGovernors;  // offset 0x7c
    int m_iAmenitiesFromDistricts;  // offset 0x80
    int m_iAmenitiesFromNaturalWonders;  // offset 0x84
    int m_iAmenitiesFromTraits;  // offset 0x88
    GameCore::HappinessTypes m_eHappiness;  // offset 0x8c
    GameCore::FixedPoint m_xHappinessNonFoodYieldModifier;  // offset 0x90
    GameCore::FixedPoint m_xFood;  // offset 0x94
    int m_iGrowthThreshold;  // offset 0x98
};
}
#endif // XP2 scaffold
