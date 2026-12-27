#pragma once
#include "GameCore/City/Growth.hpp"
namespace GameCore::City {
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
