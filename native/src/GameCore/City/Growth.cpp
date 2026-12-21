#include "GameCore/City/Growth.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x288c5d0
GameCore::City::Instance & Growth::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x271a250
const GameCore::City::Instance & Growth::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City

#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x288a2a0
void GameCore::City::Growth::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x288a250
Growth::~Growth() = default;

// Linux XP2 RVA 0x271a320
GameCore::FixedPoint Growth::GetFood() const {
    return m_xFood;
}

// Linux XP2 RVA 0x2420100
void Growth::ChangeOtherGrowthModifier(GameCore::FixedPoint xDelta) {
    m_xOtherGrowthModifier += xDelta;
}

// Linux XP2 RVA 0x2420df0
void Growth::ChangeHousingFromDistrictsModifer(int iModifier) {
    m_iHousingFromDistrictsModifier += iModifier;
}

// Linux XP2 RVA 0x28bdec0
void Growth::ChangeHousingFromStartingEraModifier(int iModifier) {
    m_iHousingFromStartingEraModifier += iModifier;
}

// Linux XP2 RVA 0x28bded0
void Growth::ChangeAmenitiesFromStartingEra(int iModifier) {
    m_iAmenitiesFromStartingEraModifier += iModifier;
}

// Linux XP2 RVA 0x2420cf0
void Growth::ChangeAmenitiesFromDistricts(int iModifier) {
    m_iAmenitiesFromDistrictsModifier += iModifier;
}

// Linux XP2 RVA 0x2bd3d00
int Growth::GetExtraAppeal() const {
    return m_iExtraAppeal;
}

// Linux XP2 RVA 0x2420020
void Growth::ChangeExtraAppeal(int iDelta) {
    m_iExtraAppeal += iDelta;
}

// Linux XP2 RVA 0x288a270
void Growth::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
}

// Linux XP2 RVA 0x288c010
int Growth::GetFeatureAppealModifier(GameCore::FeatureTypes eFeature) const {
    const auto it = FindFeatureAppealModifier(eFeature);
    return it == m_aFeatureAppealModifiers.end() ? 0 : it->m_iModifier;
}

// Linux XP2 RVA 0x288c040
FeatureAppealModifierArray::const_iterator Growth::FindFeatureAppealModifier(GameCore::FeatureTypes eFeature) const {
    auto it = m_aFeatureAppealModifiers.end();
    it = m_aFeatureAppealModifiers.begin();
    while (it != m_aFeatureAppealModifiers.end() && it->m_eFeature != eFeature) ++it;
    return it;
}

// Linux XP2 RVA 0x288c110
FeatureAppealModifierArray::iterator Growth::FindUpdateFeatureAppealModifier(GameCore::FeatureTypes eFeature) {
    auto it = m_aFeatureAppealModifiers.end();
    it = m_aFeatureAppealModifiers.begin();
    while (it != m_aFeatureAppealModifiers.end() && it->m_eFeature != eFeature) ++it;
    return it;
}

// Linux XP2 RVA 0x288ae70
GameCore::FixedPoint Growth::GetHappinessGrowthModifier() const {
    return Rules::Economic::Get().GetHappinessGrowthModifier(GetHappiness());
}

// Linux XP2 RVA 0x288b040
GameCore::FixedPoint Growth::GetOccupationGrowthModifier() const {
    return FixedPoint(Context::Globals::GetParameters()->CITY_GROWTH_OCCUPATION_MULTIPLIER());
}

// Linux XP2 RVA 0x288bf80
int Growth::GetAmenitiesLostFromWarWeariness() const {
    return Context::Globals::GetPlayer(GetCity().GetOwner()).GetDiplomacy().GetCityWarWeariness(m_pCity.get());
}

// Linux XP2 RVA 0x288bfe0
int Growth::GetAmenitiesNeeded() const {
    return Rules::Economic::Get().GetAmenitiesNeeded(GetCity().GetPopulation());
}

// Linux XP2 RVA 0x288aff0
GameCore::HappinessTypes Growth::GetHappiness() const {
    const int amenities = GetAmenities();
    auto & economic = Rules::Economic::Get();
    const int surplus = amenities - economic.GetAmenitiesNeeded(GetCity().GetPopulation());
    return Rules::Economic::Get().GetHappinessFromSurplusAmenities(surplus);
}

} // namespace GameCore::City

// Linux XP2 RVA 0x271a210
int GameCore::City::Growth::GetHousingFromCivics() const { return m_iHousingFromCivicsModifier; }

// Linux XP2 RVA 0x271a220
int GameCore::City::Growth::GetHousingFromGreatPeople() const { return m_iHousingFromGreatPeopleModifier; }

// Linux XP2 RVA 0x271a230
int GameCore::City::Growth::GetHousingFromStartingEra() const { return m_iHousingFromStartingEraModifier; }

// Linux XP2 RVA 0x271a240
int GameCore::City::Growth::GetHousingFromGreatWorks() const { return m_iHousingFromGreatWorksModifier; }

// Linux XP2 RVA 0x24232b0
void GameCore::City::Growth::ChangeHousingFromWaterModifer(int value) { this->m_iHousingFromWaterModifier += value; }

// Linux XP2 RVA 0x241fb10
void GameCore::City::Growth::ChangeHousingFromBuildingsModifer(int value) { this->m_iHousingFromBuildingsModifier += value; }

// Linux XP2 RVA 0x2421420
void GameCore::City::Growth::ChangeHousingFromImprovementsModifer(int value) { this->m_iHousingFromImprovementsModifier += value; }

// Linux XP2 RVA 0x24221d0
void GameCore::City::Growth::ChangeHousingFromCivicsModifier(int value) { this->m_iHousingFromCivicsModifier += value; }

// Linux XP2 RVA 0x2420230
void GameCore::City::Growth::ChangeHousingFromGreatPeopleModifier(int value) { this->m_iHousingFromGreatPeopleModifier += value; }

// Linux XP2 RVA 0x2420250
void GameCore::City::Growth::ChangeHousingFromGreatWorksModifier(int value) { this->m_iHousingFromGreatWorksModifier += value; }

// Linux XP2 RVA 0x271a270
int GameCore::City::Growth::GetAmenitiesFromCivics() const { return m_iAmenitiesFromCivicsModifier; }

// Linux XP2 RVA 0x271a280
int GameCore::City::Growth::GetAmenitiesFromGreatPeople() const { return m_iAmenitiesFromGreatPeopleModifier; }

// Linux XP2 RVA 0x271a290
int GameCore::City::Growth::GetAmenitiesFromCityStates() const { return m_iAmenitiesFromCityStatesModifier; }

// Linux XP2 RVA 0x271a2c0
int GameCore::City::Growth::GetAmenitiesFromNationalParks() const { return m_iAmenitiesFromNationalParksModifier; }

// Linux XP2 RVA 0x271a2a0
int GameCore::City::Growth::GetAmenitiesFromStartingEra() const { return m_iAmenitiesFromStartingEraModifier; }

// Linux XP2 RVA 0x271a2b0
int GameCore::City::Growth::GetAmenitiesFromImprovements() const { return m_iAmenitiesFromImprovementsModifier; }

// Linux XP2 RVA 0x271a2e0
int GameCore::City::Growth::GetAmenitiesFromGovernors() const { return m_iAmenitiesFromGovernorsModifier; }

// Linux XP2 RVA 0x271a2f0
int GameCore::City::Growth::GetAmenitiesFromDistricts() const { return m_iAmenitiesFromDistrictsModifier; }

// Linux XP2 RVA 0x271a300
int GameCore::City::Growth::GetAmenitiesFromNaturalWonders() const { return m_iAmenitiesFromNaturalWondersModifier; }

// Linux XP2 RVA 0x271a310
int GameCore::City::Growth::GetAmenitiesFromTraits() const { return m_iAmenitiesFromTraitsModifier; }

// Linux XP2 RVA 0x288c7a0
int GameCore::City::Growth::GetAmenitiesFromReligionAmenitiesFollowers() const { return m_iAmenitiesFromReligionFollowers; }

// Linux XP2 RVA 0x288c7b0
int GameCore::City::Growth::GetAmenitiesFromReligionMinimumFollowers() const { return m_iAmenitiesFromReligionMinimumFollowers; }

// Linux XP2 RVA 0x24200a0
void GameCore::City::Growth::ChangeAmenitiesFromEntertainmentModified(int value) { this->m_iAmenitiesFromEntertainmentModifier += value; }

// Linux XP2 RVA 0x271a260
int GameCore::City::Growth::GetAmenitiesFromEntertainmentModified() const { return m_iAmenitiesFromEntertainmentModifier; }

// Linux XP2 RVA 0x24221b0
void GameCore::City::Growth::ChangeAmenitiesFromCivics(int value) { this->m_iAmenitiesFromCivicsModifier += value; }

// Linux XP2 RVA 0x241ffe0
void GameCore::City::Growth::ChangeAmenitiesFromGreatPeople(int value) { this->m_iAmenitiesFromGreatPeopleModifier += value; }

// Linux XP2 RVA 0x241ffc0
void GameCore::City::Growth::ChangeAmenitiesFromCityStates(int value) { this->m_iAmenitiesFromCityStatesModifier += value; }

// Linux XP2 RVA 0x2420000
void GameCore::City::Growth::ChangeAmenitiesFromReligion(int value) { this->m_iAmenitiesFromReligionModifier += value; }

// Linux XP2 RVA 0x2a092b0
void GameCore::City::Growth::ChangeAmenitiesFromNationalParks(int value) { this->m_iAmenitiesFromNationalParksModifier += value; }

// Linux XP2 RVA 0x2428990
void GameCore::City::Growth::ChangeAmenitiesFromImprovements(int value) { this->m_iAmenitiesFromImprovementsModifier += value; }

// Linux XP2 RVA 0x24284b0
void GameCore::City::Growth::ChangeAmenitiesFromGovernors(int value) { this->m_iAmenitiesFromGovernorsModifier += value; }

// Linux XP2 RVA 0x242bfb0
void GameCore::City::Growth::ChangeAmenitiesFromNaturalWonders(int value) { this->m_iAmenitiesFromNaturalWondersModifier += value; }

// Linux XP2 RVA 0x2428ee0
void GameCore::City::Growth::ChangeAmenitiesFromTraits(int value) { this->m_iAmenitiesFromTraitsModifier += value; }

// Linux XP2 RVA 0x241f9b0
void GameCore::City::Growth::ChangeAddAmenityPerAdjacentLuxury(int value) { this->m_iAddAmenityPerAdjacentLuxury += value; }

// Linux XP2 RVA 0x242cb50
void GameCore::City::Growth::ChangeAmenitiesFromReligionAmenitiesFollowers(int value) { this->m_iAmenitiesFromReligionFollowers += value; }

// Linux XP2 RVA 0x242cb60
void GameCore::City::Growth::ChangeAmenitiesFromReligionMinimumFollowers(int value) { this->m_iAmenitiesFromReligionMinimumFollowers += value; }
