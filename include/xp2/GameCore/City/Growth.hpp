#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Growth {
public:
    // XP2 declaration 0x288c220
    void RestoreVisualState();
    // XP2 declaration 0x288c230
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    GameCore::City::FeatureAppealModifierArray m_aFeatureAppealModifiers;  // 0x8
    int m_iHousingFromWaterModifier;  // 0x20
    int m_iHousingFromBuildingsModifier;  // 0x24
    int m_iHousingFromImprovementsModifier;  // 0x28
    int m_iHousingFromDistrictsModifier;  // 0x2c
    int m_iHousingFromCivicsModifier;  // 0x30
    int m_iHousingFromGreatPeopleModifier;  // 0x34
    int m_iHousingFromStartingEraModifier;  // 0x38
    int m_iHousingFromGreatWorksModifier;  // 0x3c
    int m_iAmenitiesFromEntertainmentModifier;  // 0x40
    int m_iAmenitiesFromCivicsModifier;  // 0x44
    int m_iAmenitiesFromGreatPeopleModifier;  // 0x48
    int m_iAmenitiesFromCityStatesModifier;  // 0x4c
    int m_iAmenitiesFromReligionModifier;  // 0x50
    int m_iAmenitiesFromNationalParksModifier;  // 0x54
    int m_iAmenitiesFromStartingEraModifier;  // 0x58
    int m_iAmenitiesFromImprovementsModifier;  // 0x5c
    int m_iAmenitiesFromGovernorsModifier;  // 0x60
    int m_iAmenitiesFromDistrictsModifier;  // 0x64
    int m_iAmenitiesFromNaturalWondersModifier;  // 0x68
    int m_iAmenitiesFromTraitsModifier;  // 0x6c
    int m_iAmenitiesFromReligionFollowers;  // 0x70
    int m_iAmenitiesFromReligionMinimumFollowers;  // 0x74
    int m_iExtraAppeal;  // 0x78
    bool m_bUniversalFreshWaterHousingBonus;  // 0x7c
    GameCore::FixedPoint m_xFood;  // 0x80
    GameCore::FixedPoint m_xOtherGrowthModifier;  // 0x84
    int m_iTurnLastNotifiedStarvation;  // 0x88
    int m_iTurnLastNotifiedFoodFocus;  // 0x8c
    int m_iTurnLastNotifiedNeedHousing;  // 0x90
    int m_iTurnLastNotifiedNeedAmenities;  // 0x94
    int m_iNoFreshWaterHousing;  // 0x98
    int m_iAddAmenityPerAdjacentLuxury;  // 0x9c
};

} // namespace xp2::GameCore::City
