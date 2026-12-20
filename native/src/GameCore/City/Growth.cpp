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
#include "GameCore/City/Growth.hpp"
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

// Linux XP2 RVA 0x288c5d0
GameCore::City::Instance & Growth::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x271a250
const GameCore::City::Instance & Growth::GetCity() const {
    return *m_pCity;
}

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
    auto it = m_aFeatureAppealModifiers.begin();
    while (it != m_aFeatureAppealModifiers.end() && it->m_eFeature != eFeature) ++it;
    return it;
}

// Linux XP2 RVA 0x288c110
FeatureAppealModifierArray::iterator Growth::FindUpdateFeatureAppealModifier(GameCore::FeatureTypes eFeature) {
    auto it = m_aFeatureAppealModifiers.begin();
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
    const int needed = Rules::Economic::Get().GetAmenitiesNeeded(GetCity().GetPopulation());
    return Rules::Economic::Get().GetHappinessFromSurplusAmenities(amenities - needed);
}

} // namespace GameCore::City
