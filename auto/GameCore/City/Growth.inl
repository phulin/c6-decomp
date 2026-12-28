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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "AutoVariable/ToString.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/City/GrowthCity.inl"
#include "GameCore/ParentPtr.inl"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/BuildingRegionalRange.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Math.inl"
#include "GameCore/Optional.inl"
namespace GameCore::City {
inline GameCore::City::Instance & Growth::EditCity() {
    return *m_pCity;
}
}
inline void GameCore::City::Growth::DoFoundCity() {
}
namespace GameCore::City {
inline FeatureAppealModifierArray::iterator Growth::FindUpdateFeatureAppealModifier(GameCore::FeatureTypes eFeature) {
    auto it = m_aFeatureAppealModifiers.end();
    it = m_aFeatureAppealModifiers.begin();
    while (it != m_aFeatureAppealModifiers.end() && it->m_eFeature != eFeature) ++it;
    return it;
}
}
inline int GameCore::City::Growth::GetAmenitiesFromReligionAmenitiesFollowers() const { return m_iAmenitiesFromReligionFollowers; }
inline int GameCore::City::Growth::GetAmenitiesFromReligionMinimumFollowers() const { return m_iAmenitiesFromReligionMinimumFollowers; }
namespace GameCore::City {
inline void Growth::BroadcastPopulationChange() {
    GameCore::Reporting::Event::Send(
        0x10419f1fu, GetCity().GetComponentID(), GetCity().GetPopulation());
}
}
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
namespace GameCore::City {
inline AutoVariableString Growth::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_xFood=%i, m_iOtherGrowthModifier=%i",
        m_xFood.AsInt(), (m_xOtherGrowthModifier * 100).AsInt());
    text += ", m_aFeatureAppealModifiers=";
    text << m_aFeatureAppealModifiers;
    return text;
}
}
