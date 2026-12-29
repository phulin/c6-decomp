#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

struct FeatureAppealModifier {
    GameCore::FeatureTypes m_eFeature;
    int m_iModifier;
    // XP2 declaration 0x288a120
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct FeatureAppealModifier; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City {

using FeatureAppealModifierArray = ::Types::Vector<GameCore::City::FeatureAppealModifier, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

class AutoVariableString;
namespace GameCore::City { struct FeatureAppealModifier; }
namespace GameCore::City { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::City { class Growth; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Growth &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Growth &);
}

namespace GameCore::City {

class Growth {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Growth &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Growth &);
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    GameCore::City::FeatureAppealModifierArray m_aFeatureAppealModifiers;
    int m_iHousingFromWaterModifier;
    int m_iHousingFromBuildingsModifier;
    int m_iHousingFromImprovementsModifier;
    int m_iHousingFromDistrictsModifier;
    int m_iHousingFromCivicsModifier;
    int m_iHousingFromGreatPeopleModifier;
    int m_iHousingFromStartingEraModifier;
    int m_iHousingFromGreatWorksModifier;
    int m_iAmenitiesFromEntertainmentModifier;
    int m_iAmenitiesFromCivicsModifier;
    int m_iAmenitiesFromGreatPeopleModifier;
    int m_iAmenitiesFromCityStatesModifier;
    int m_iAmenitiesFromReligionModifier;
    int m_iAmenitiesFromNationalParksModifier;
    int m_iAmenitiesFromStartingEraModifier;
    int m_iAmenitiesFromImprovementsModifier;
    int m_iAmenitiesFromGovernorsModifier;
    int m_iAmenitiesFromDistrictsModifier;
    int m_iAmenitiesFromNaturalWondersModifier;
    int m_iAmenitiesFromTraitsModifier;
    int m_iAmenitiesFromReligionFollowers;
    int m_iAmenitiesFromReligionMinimumFollowers;
    int m_iExtraAppeal;
    bool m_bUniversalFreshWaterHousingBonus;
    GameCore::FixedPoint m_xFood;
    GameCore::FixedPoint m_xOtherGrowthModifier;
    int m_iTurnLastNotifiedStarvation;
    int m_iTurnLastNotifiedFoodFocus;
    int m_iTurnLastNotifiedNeedHousing;
    int m_iTurnLastNotifiedNeedAmenities;
    int m_iNoFreshWaterHousing;
    int m_iAddAmenityPerAdjacentLuxury;
public:
    // XP2 declaration 0x288a180
    Growth();
    // XP2 declaration 0x288a250
    ~Growth();
    // XP2 declaration 0x288a270
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x288c5d0
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x271a250
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x288a2a0
    void DoFoundCity();
    // XP2 declaration 0x288a2b0
    void DoCityGrowth();
    // XP2 declaration 0x271a320
    GameCore::FixedPoint GetFood() const;
    // XP2 declaration 0x288ac90
    int GetTurnsUntilGrowth() const;
    // XP2 declaration 0x288ada0
    int GetTurnsUntilStarvation() const;
    // XP2 declaration 0x288a790
    GameCore::FixedPoint GetFoodSurplus() const;
    // XP2 declaration 0x288a810
    GameCore::FixedPoint GetOverallGrowthModifier() const;
    // XP2 declaration 0x288ab20
    GameCore::FixedPoint GetHousingGrowthModifier() const;
    // XP2 declaration 0x288af10
    GameCore::FixedPoint GetLoyaltyGrowthModifier() const;
    // XP2 declaration 0x288ae70
    GameCore::FixedPoint GetHappinessGrowthModifier() const;
    // XP2 declaration 0x288aeb0
    GameCore::FixedPoint GetOtherGrowthModifier() const;
    // XP2 declaration 0x288b040
    GameCore::FixedPoint GetOccupationGrowthModifier() const;
    void SetOtherGrowthModifier(GameCore::FixedPoint);
    // XP2 declaration 0x2420100
    void ChangeOtherGrowthModifier(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x288a900
    void AddGrowth(GameCore::FixedPoint xGrowth);
    // XP2 declaration 0x288b060
    bool HasDroughtPrevention() const;
    // XP2 declaration 0x288af70
    int GetHousing() const;
    // XP2 declaration 0x288b250
    int GetHousingFromWater() const;
    // XP2 declaration 0x288b340
    int GetHousingFromBuildings() const;
    // XP2 declaration 0x288b3f0
    int GetHousingFromImprovements() const;
    // XP2 declaration 0x288b560
    int GetHousingFromDistricts() const;
    // XP2 declaration 0x271a210
    int GetHousingFromCivics() const;
    // XP2 declaration 0x271a220
    int GetHousingFromGreatPeople() const;
    // XP2 declaration 0x271a230
    int GetHousingFromStartingEra() const;
    // XP2 declaration 0x271a240
    int GetHousingFromGreatWorks() const;
    // XP2 declaration 0x288c670
    bool GetNoFreshWaterHousing() const;
    void ChangeUniversalFreshWaterHousingBonus(bool);
    // XP2 declaration 0x24232b0
    void ChangeHousingFromWaterModifer(int iModifier);
    // XP2 declaration 0x241fb10
    void ChangeHousingFromBuildingsModifer(int iModifier);
    // XP2 declaration 0x2421420
    void ChangeHousingFromImprovementsModifer(int iModifier);
    // XP2 declaration 0x2420df0
    void ChangeHousingFromDistrictsModifer(int iModifier);
    // XP2 declaration 0x24221d0
    void ChangeHousingFromCivicsModifier(int iModifier);
    // XP2 declaration 0x2420230
    void ChangeHousingFromGreatPeopleModifier(int iModifier);
    // XP2 declaration 0x28bdec0
    void ChangeHousingFromStartingEraModifier(int iModifier);
    // XP2 declaration 0x2420250
    void ChangeHousingFromGreatWorksModifier(int iModifier);
    // XP2 declaration 0x24214c0
    void ChangeNoFreshWaterHousing(int iModifier);
    // XP2 declaration 0x288b7a0
    int AdjustHousingForAppeal(GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrict, int iOriginalHousing) const;
    // XP2 declaration 0x288ab70
    int GetAmenities() const;
    // XP2 declaration 0x288b850
    int GetAmenitiesFromLuxuries() const;
    // XP2 declaration 0x288b9e0
    int GetAmenitiesFromEntertainment() const;
    // XP2 declaration 0x271a270
    int GetAmenitiesFromCivics() const;
    // XP2 declaration 0x271a280
    int GetAmenitiesFromGreatPeople() const;
    // XP2 declaration 0x271a290
    int GetAmenitiesFromCityStates() const;
    // XP2 declaration 0x288beb0
    int GetAmenitiesFromReligion() const;
    // XP2 declaration 0x271a2c0
    int GetAmenitiesFromNationalParks() const;
    // XP2 declaration 0x271a2a0
    int GetAmenitiesFromStartingEra() const;
    // XP2 declaration 0x271a2b0
    int GetAmenitiesFromImprovements() const;
    // XP2 declaration 0x271a2e0
    int GetAmenitiesFromGovernors() const;
    // XP2 declaration 0x271a2f0
    int GetAmenitiesFromDistricts() const;
    // XP2 declaration 0x271a300
    int GetAmenitiesFromNaturalWonders() const;
    // XP2 declaration 0x271a310
    int GetAmenitiesFromTraits() const;
    // XP2 declaration 0x288c720
    bool GetAddAmenityPerAdjacentLuxury() const;
    // XP2 declaration 0x288bf80
    int GetAmenitiesLostFromWarWeariness() const;
    // XP2 declaration 0x288bfe0
    int GetAmenitiesNeeded() const;
    // XP2 declaration 0x288c7a0
    int GetAmenitiesFromReligionAmenitiesFollowers() const;
    // XP2 declaration 0x288c7b0
    int GetAmenitiesFromReligionMinimumFollowers() const;
    // XP2 declaration 0x24200a0
    void ChangeAmenitiesFromEntertainmentModified(int iModifier);
    // XP2 declaration 0x271a260
    int GetAmenitiesFromEntertainmentModified() const;
    // XP2 declaration 0x24221b0
    void ChangeAmenitiesFromCivics(int iModifier);
    // XP2 declaration 0x241ffe0
    void ChangeAmenitiesFromGreatPeople(int iModifier);
    // XP2 declaration 0x241ffc0
    void ChangeAmenitiesFromCityStates(int iModifier);
    // XP2 declaration 0x2420000
    void ChangeAmenitiesFromReligion(int iModifier);
    // XP2 declaration 0x2a092b0
    void ChangeAmenitiesFromNationalParks(int iModifier);
    // XP2 declaration 0x28bded0
    void ChangeAmenitiesFromStartingEra(int iModifier);
    // XP2 declaration 0x2428990
    void ChangeAmenitiesFromImprovements(int iModifier);
    // XP2 declaration 0x24284b0
    void ChangeAmenitiesFromGovernors(int iModifier);
    // XP2 declaration 0x2420cf0
    void ChangeAmenitiesFromDistricts(int iModifier);
    // XP2 declaration 0x242bfb0
    void ChangeAmenitiesFromNaturalWonders(int iModifier);
    // XP2 declaration 0x2428ee0
    void ChangeAmenitiesFromTraits(int iModifier);
    // XP2 declaration 0x241f9b0
    void ChangeAddAmenityPerAdjacentLuxury(int iModifier);
    // XP2 declaration 0x242cb50
    void ChangeAmenitiesFromReligionAmenitiesFollowers(int iModifier);
    // XP2 declaration 0x242cb60
    void ChangeAmenitiesFromReligionMinimumFollowers(int iModifier);
    // XP2 declaration 0x288aff0
    GameCore::HappinessTypes GetHappiness() const;
    // XP2 declaration 0x288b6c0
    bool HasAqueduct() const;
    // XP2 declaration 0x2bd3d00
    int GetExtraAppeal() const;
    // XP2 declaration 0x2420020
    void ChangeExtraAppeal(int iDelta);
    // XP2 declaration 0x288c010
    int GetFeatureAppealModifier(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x288c090
    void ChangeFeatureAppealModifier(GameCore::FeatureTypes eFeature, int iChange);
    // XP2 declaration 0x288c160
    void RemoveFeatureAppealModifier(GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x288c1c0
    void BroadcastPopulationChange();
    // XP2 declaration 0x288c220
    void RestoreVisualState();
    // XP2 declaration 0x288c230
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x288c040
    ::Types::Vector<GameCore::City::FeatureAppealModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator FindFeatureAppealModifier(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x288c110
    ::Types::Vector<GameCore::City::FeatureAppealModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator FindUpdateFeatureAppealModifier(GameCore::FeatureTypes eFeature);
};

// Linux XP2 RVA 0x271a250
inline const GameCore::City::Instance & Growth::GetCity() const {
    return *m_pCity;
}

inline GameCore::FixedPoint Growth::GetFood() const {
    return m_xFood;
}
}
namespace GameCore::City {
inline void Growth::ChangeOtherGrowthModifier(GameCore::FixedPoint xDelta) {
    m_xOtherGrowthModifier += xDelta;
}
}
namespace GameCore::City {
inline void Growth::ChangeHousingFromDistrictsModifer(int iModifier) {
    m_iHousingFromDistrictsModifier += iModifier;
}
}
namespace GameCore::City {
inline void Growth::ChangeHousingFromStartingEraModifier(int iModifier) {
    m_iHousingFromStartingEraModifier += iModifier;
}
}
namespace GameCore::City {
inline void Growth::ChangeAmenitiesFromStartingEra(int iModifier) {
    m_iAmenitiesFromStartingEraModifier += iModifier;
}
}
namespace GameCore::City {
inline void Growth::ChangeAmenitiesFromDistricts(int iModifier) {
    m_iAmenitiesFromDistrictsModifier += iModifier;
}
}
namespace GameCore::City {
inline int Growth::GetExtraAppeal() const {
    return m_iExtraAppeal;
}
}
namespace GameCore::City {
inline void Growth::ChangeExtraAppeal(int iDelta) {
    m_iExtraAppeal += iDelta;
}
}
inline int GameCore::City::Growth::GetHousingFromCivics() const { return m_iHousingFromCivicsModifier; }
inline int GameCore::City::Growth::GetHousingFromGreatPeople() const { return m_iHousingFromGreatPeopleModifier; }
inline int GameCore::City::Growth::GetHousingFromStartingEra() const { return m_iHousingFromStartingEraModifier; }
inline int GameCore::City::Growth::GetHousingFromGreatWorks() const { return m_iHousingFromGreatWorksModifier; }
inline void GameCore::City::Growth::ChangeHousingFromWaterModifer(int value) { this->m_iHousingFromWaterModifier += value; }
inline void GameCore::City::Growth::ChangeHousingFromBuildingsModifer(int value) { this->m_iHousingFromBuildingsModifier += value; }
inline void GameCore::City::Growth::ChangeHousingFromImprovementsModifer(int value) { this->m_iHousingFromImprovementsModifier += value; }
inline void GameCore::City::Growth::ChangeHousingFromCivicsModifier(int value) { this->m_iHousingFromCivicsModifier += value; }
inline void GameCore::City::Growth::ChangeHousingFromGreatPeopleModifier(int value) { this->m_iHousingFromGreatPeopleModifier += value; }
inline void GameCore::City::Growth::ChangeHousingFromGreatWorksModifier(int value) { this->m_iHousingFromGreatWorksModifier += value; }
inline int GameCore::City::Growth::GetAmenitiesFromCivics() const { return m_iAmenitiesFromCivicsModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromGreatPeople() const { return m_iAmenitiesFromGreatPeopleModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromCityStates() const { return m_iAmenitiesFromCityStatesModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromNationalParks() const { return m_iAmenitiesFromNationalParksModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromStartingEra() const { return m_iAmenitiesFromStartingEraModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromImprovements() const { return m_iAmenitiesFromImprovementsModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromGovernors() const { return m_iAmenitiesFromGovernorsModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromDistricts() const { return m_iAmenitiesFromDistrictsModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromNaturalWonders() const { return m_iAmenitiesFromNaturalWondersModifier; }
inline int GameCore::City::Growth::GetAmenitiesFromTraits() const { return m_iAmenitiesFromTraitsModifier; }
namespace GameCore::City {
inline void Growth::ChangeNoFreshWaterHousing(int iModifier) {
    ++m_iNoFreshWaterHousing;
}
}
inline void GameCore::City::Growth::ChangeAmenitiesFromEntertainmentModified(int value) { this->m_iAmenitiesFromEntertainmentModifier += value; }
inline int GameCore::City::Growth::GetAmenitiesFromEntertainmentModified() const { return m_iAmenitiesFromEntertainmentModifier; }
inline void GameCore::City::Growth::ChangeAmenitiesFromCivics(int value) { this->m_iAmenitiesFromCivicsModifier += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromGreatPeople(int value) { this->m_iAmenitiesFromGreatPeopleModifier += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromCityStates(int value) { this->m_iAmenitiesFromCityStatesModifier += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromReligion(int value) { this->m_iAmenitiesFromReligionModifier += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromImprovements(int value) { this->m_iAmenitiesFromImprovementsModifier += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromGovernors(int value) { this->m_iAmenitiesFromGovernorsModifier += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromNaturalWonders(int value) { this->m_iAmenitiesFromNaturalWondersModifier += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromTraits(int value) { this->m_iAmenitiesFromTraitsModifier += value; }
inline void GameCore::City::Growth::ChangeAddAmenityPerAdjacentLuxury(int value) { this->m_iAddAmenityPerAdjacentLuxury += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromReligionAmenitiesFollowers(int value) { this->m_iAmenitiesFromReligionFollowers += value; }
inline void GameCore::City::Growth::ChangeAmenitiesFromReligionMinimumFollowers(int value) { this->m_iAmenitiesFromReligionMinimumFollowers += value; }
namespace GameCore::City {
inline GameCore::City::Instance & Growth::EditCity() {
    return *m_pCity;
}
}

inline int GameCore::City::Growth::GetAmenitiesFromReligionAmenitiesFollowers() const { return m_iAmenitiesFromReligionFollowers; }
inline int GameCore::City::Growth::GetAmenitiesFromReligionMinimumFollowers() const { return m_iAmenitiesFromReligionMinimumFollowers; }

namespace GameCore::City {
inline bool Growth::GetNoFreshWaterHousing() const {
    return m_iNoFreshWaterHousing > 0;
}
}
namespace GameCore::City {
inline bool Growth::GetAddAmenityPerAdjacentLuxury() const {
    return m_iAddAmenityPerAdjacentLuxury > 0;
}
}

// Linux XP2 RVA 0x2a092b0
inline void GameCore::City::Growth::ChangeAmenitiesFromNationalParks(int value) {
    m_iAmenitiesFromNationalParksModifier += value;
}
