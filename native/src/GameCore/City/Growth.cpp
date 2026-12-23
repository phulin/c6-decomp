#include "Types/VectorLifetime.inl"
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
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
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
#include "../../../../include/Platform/Math.hpp"
#include "GameCore/Optional.inl"
#include <algorithm>
#include <functional>

namespace GameCore { extern YieldTypes YIELD_FOOD; }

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

namespace GameCore::City {

// Linux XP2 RVA 0x24214c0
void Growth::ChangeNoFreshWaterHousing(int iModifier) {
    ++m_iNoFreshWaterHousing;
}

// Linux XP2 RVA 0x288a180
Growth::Growth()
    : m_pCity(),
      m_aFeatureAppealModifiers(),
      m_xFood(),
      m_xOtherGrowthModifier() {
    m_xFood = 0;
    m_xOtherGrowthModifier = 0;
    m_iHousingFromWaterModifier = 0;
    m_iHousingFromBuildingsModifier = 0;
    m_iHousingFromImprovementsModifier = 0;
    m_iHousingFromDistrictsModifier = 0;
    m_iHousingFromCivicsModifier = 0;
    m_iHousingFromGreatPeopleModifier = 0;
    m_iHousingFromStartingEraModifier = 0;
    m_iHousingFromGreatWorksModifier = 0;
    m_iAmenitiesFromEntertainmentModifier = 0;
    m_iAmenitiesFromCivicsModifier = 0;
    m_iAmenitiesFromGreatPeopleModifier = 0;
    m_iAmenitiesFromCityStatesModifier = 0;
    m_iAmenitiesFromReligionModifier = 0;
    m_iAmenitiesFromNationalParksModifier = 0;
    m_iAmenitiesFromStartingEraModifier = 0;
    m_iAmenitiesFromImprovementsModifier = 0;
    m_iAmenitiesFromGovernorsModifier = 0;
    m_iAmenitiesFromDistrictsModifier = 0;
    m_iAmenitiesFromNaturalWondersModifier = 0;
    m_iAmenitiesFromTraitsModifier = 0;
    m_iNoFreshWaterHousing = 0;
    m_iAddAmenityPerAdjacentLuxury = 0;
    m_iAmenitiesFromReligionFollowers = 0;
    m_iAmenitiesFromReligionMinimumFollowers = 0;
    m_iTurnLastNotifiedStarvation = -2147483647 - 1;
    m_iTurnLastNotifiedFoodFocus = -2147483647 - 1;
    m_iTurnLastNotifiedNeedHousing = -2147483647 - 1;
    m_iTurnLastNotifiedNeedAmenities = -2147483647 - 1;
    m_iExtraAppeal = 0;
    m_bUniversalFreshWaterHousingBonus = false;
    m_aFeatureAppealModifiers.clear();
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x288a2b0
void Growth::DoCityGrowth() {
    GameCore::FixedPoint xTurnRate = GetFoodSurplus();
    if (xTurnRate > GameCore::FixedPoint(0)) {
        xTurnRate *= GetOverallGrowthModifier();
    }
    AddGrowth(xTurnRate);

    int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (xTurnRate < GameCore::FixedPoint(0)) {
        if (iCurrentTurn >= m_iTurnLastNotifiedStarvation + 10) {
            m_iTurnLastNotifiedStarvation = iCurrentTurn;
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_CITY_STARVING_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_CITY_STARVING_SUMMARY");
            szSummary << GetCity().GetName();
            const auto eOwner = GetCity().GetOwner();
            GameCore::Reporting::Notification::Send(
                eOwner, GameCore::Reporting::Notification::Type(0xba4af0fbu),
                GetCity().GetComponentID(), szMessage, szSummary);
        }
    } else if (xTurnRate == GameCore::FixedPoint(0) && !m_pCity->GetCitizens().IsYieldFavored(GameCore::YIELD_FOOD)) {
        if (iCurrentTurn >= m_iTurnLastNotifiedFoodFocus + 10) {
            m_iTurnLastNotifiedFoodFocus = iCurrentTurn;
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_CITY_FOOD_FOCUS_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_CITY_FOOD_FOCUS_SUMMARY");
            szSummary << GetCity().GetName();
            const auto eOwner = GetCity().GetOwner();
            GameCore::Reporting::Notification::Send(
                eOwner, GameCore::Reporting::Notification::Type(0x9b27fd19u),
                GetCity().GetComponentID(), szMessage, szSummary);
        }
    }

    if (GetHousingGrowthModifier() < GameCore::FixedPoint(1) &&
        iCurrentTurn >= m_iTurnLastNotifiedNeedHousing + 10) {
        m_iTurnLastNotifiedNeedHousing = iCurrentTurn;
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_HOUSING_PREVENTING_GROWTH_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_HOUSING_PREVENTING_GROWTH_SUMMARY");
        szSummary << GetCity().GetName();
        const auto eOwner = GetCity().GetOwner();
        GameCore::Reporting::Notification::Send(
            eOwner, GameCore::Reporting::Notification::Type(0x9efbc217u),
            GetCity().GetComponentID(), szMessage, szSummary);
    }

    if (GetAmenities() < GameCore::Rules::Economic::Get().GetAmenitiesNeeded(GetCity().GetPopulation()) &&
        iCurrentTurn >= m_iTurnLastNotifiedNeedAmenities + 10) {
        m_iTurnLastNotifiedNeedAmenities = iCurrentTurn;
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_CITY_LOW_AMENITIES_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_CITY_LOW_AMENITIES_SUMMARY");
        szSummary << GetCity().GetName();
        const auto eOwner = GetCity().GetOwner();
        GameCore::Reporting::Notification::Send(
            eOwner, GameCore::Reporting::Notification::Type(0xffad0d16u),
            GetCity().GetComponentID(), szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x288a790
GameCore::FixedPoint Growth::GetFoodSurplus() const {
    const GameCore::FixedPoint xSurplus = GetCity().GetYield(GameCore::YIELD_FOOD);
    return xSurplus - GameCore::FixedPoint(
        GameCore::Rules::Economic::Get().GetFoodConsumption(GetCity().GetPopulation()));
}

// Linux XP2 RVA 0x288a810
GameCore::FixedPoint Growth::GetOverallGrowthModifier() const {
    GameCore::FixedPoint xGrowth(1);
    xGrowth += GetHappinessGrowthModifier() / GameCore::FixedPoint(100);
    xGrowth += GetOtherGrowthModifier();
    if (xGrowth < GameCore::FixedPoint(0)) {
        xGrowth = 0;
    } else {
        xGrowth *= GetHousingGrowthModifier();
        xGrowth *= GetLoyaltyGrowthModifier();
    }
    return xGrowth;
}

// Linux XP2 RVA 0x288a900
void Growth::AddGrowth(GameCore::FixedPoint xGrowth) {
    m_xFood += xGrowth;
    const GameCore::FixedPoint xFood = GetFood();
    GameCore::FixedPoint xGrowthThreshold(
        GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()));
    if (xFood >= xGrowthThreshold) {
        m_xFood -= GameCore::FixedPoint(
            GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()));
        EditCity().ChangePopulation(1);
        if (m_xFood > GameCore::FixedPoint(
                GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()))) {
            m_xFood = GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()) - 1;
        }
    } else {
        const GameCore::FixedPoint xFood = GetFood();
        const GameCore::FixedPoint xZero(0);
        if (xFood < xZero) {
            if (GetCity().GetPopulation() >= 2) {
                EditCity().ChangePopulation(-1);
                const GameCore::FixedPoint xGrowthThreshold = GameCore::FixedPoint(
                    GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation())) + xGrowth;
                m_xFood = Platform::Max(xGrowthThreshold, GameCore::FixedPoint(0));
            } else {
                m_xFood = 0;
            }
        }
    }
}

// Linux XP2 RVA 0x288ab20
GameCore::FixedPoint Growth::GetHousingGrowthModifier() const {
    auto & kEconomic = GameCore::Rules::Economic::Get();
    return kEconomic.GetHousingSurplusReduction(GetHousing() - GetCity().GetPopulation());
}

// Linux XP2 RVA 0x288ab70
int Growth::GetAmenities() const {
    int iReturnValue = 0;
    if (GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xc7762424u)) {
        const GameCore::Player::Instance & kPlayer =
            GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
        iReturnValue = GetAmenitiesFromLuxuries();
        iReturnValue += GetAmenitiesFromEntertainment();
        iReturnValue += GetAmenitiesFromEntertainmentModified();
        iReturnValue += GetAmenitiesFromCivics();
        iReturnValue += GetAmenitiesFromGreatPeople();
        iReturnValue += GetAmenitiesFromCityStates();
        iReturnValue += GetAmenitiesFromReligion();
        iReturnValue += GetAmenitiesFromNationalParks();
        iReturnValue += GetAmenitiesFromStartingEra();
        iReturnValue += GetAmenitiesFromImprovements();
        iReturnValue += GetAmenitiesFromGovernors();
        iReturnValue += GetAmenitiesFromDistricts();
        iReturnValue += GetAmenitiesFromNaturalWonders();
        iReturnValue += GetAmenitiesFromTraits();
        iReturnValue -= GetAmenitiesLostFromWarWeariness();
        iReturnValue -= kPlayer.GetTreasury().GetBankruptcyAmenities();
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x288ac90
int Growth::GetTurnsUntilGrowth() const {
    const GameCore::FixedPoint xFoodSurplus = GetFoodSurplus();
    if (xFoodSurplus > GameCore::FixedPoint(0)) {
        const GameCore::FixedPoint xFoodGainPerTurn = xFoodSurplus * GetOverallGrowthModifier();
        if (xFoodGainPerTurn <= GameCore::FixedPoint(0)) return -1;
    const GameCore::FixedPoint xGrowthThreshold(
        GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()));
        const GameCore::FixedPoint xRemainingGrowthThreshold = xGrowthThreshold - GetFood();
    return (xRemainingGrowthThreshold / xFoodGainPerTurn).Ceil();
    }
    return -1;
}

// Linux XP2 RVA 0x288ada0
int Growth::GetTurnsUntilStarvation() const {
    const GameCore::FixedPoint xFoodSurplus = GetFoodSurplus();
    if (xFoodSurplus < GameCore::FixedPoint(0)) {
        if (GetCity().GetPopulation() >= 2) {
            const GameCore::FixedPoint xFood = GetFood();
            const GameCore::FixedPoint xFoodLossPerTurn = -xFoodSurplus;
            if (xFood != GameCore::FixedPoint(0)) {
                return (xFood / xFoodLossPerTurn).Ceil();
            }
            return 1;
        }
    }
    return -1;
}

// Linux XP2 RVA 0x288aeb0
GameCore::FixedPoint Growth::GetOtherGrowthModifier() const {
    const auto * pconfig = GameCore::Context::Globals::GetConfiguration();
    const int iGrowthRate = GameCore::Player::Initializer::GetGrowthRate(*pconfig);
    const float fGrowthRate = static_cast<float>(iGrowthRate) * 0.01f;
    const GameCore::FixedPoint xGrowthRate(fGrowthRate);
    const GameCore::FixedPoint xGrowthReturn = m_xOtherGrowthModifier + xGrowthRate;
    return xGrowthReturn;
}

// Linux XP2 RVA 0x288af10
GameCore::FixedPoint Growth::GetLoyaltyGrowthModifier() const {
    GameCore::FixedPoint xLoyaltyGrowthMod(1);
    const GameCore::LoyaltyLevels eLoyaltyLevel = m_pCity->GetCulturalIdentity().GetLoyaltyLevel();
    if (eLoyaltyLevel != GameCore::LoyaltyLevels(-1)) {
        const auto & kLoyaltyLevels = GameCore::Definitions::GetLoyaltyLevelDefinitions();
        xLoyaltyGrowthMod = kLoyaltyLevels.At(static_cast<uint32_t>(eLoyaltyLevel))->GetGrowthChange();
    }
    return xLoyaltyGrowthMod;
}

// Linux XP2 RVA 0x288af70
int Growth::GetHousing() const {
    int iHousing = GetHousingFromWater();
    iHousing += GetHousingFromBuildings();
    iHousing += GetHousingFromImprovements();
    iHousing += GetHousingFromDistricts();
    iHousing += GetHousingFromCivics();
    iHousing += GetHousingFromGreatPeople();
    iHousing += GetHousingFromStartingEra();
    iHousing += GetHousingFromGreatWorks();
    return std::max(0, iHousing);
}

// Linux XP2 RVA 0x288b060
bool Growth::HasDroughtPrevention() const {
    const auto & kDistrictInfo = GameCore::Definitions::GetDistrictDefinitions();
    const auto & kDistrictXP2Info = GameCore::Definitions::GetDistrict_XP2Definitions();
    for (auto * pkXPInfo : kDistrictXP2Info) {
        if (!pkXPInfo->IsPreventsDrought()) continue;
        const auto * pkDistrictDef = kDistrictInfo.Find(pkXPInfo->GetDistrictTypeHash());
        if (!pkDistrictDef) continue;
        const GameCore::DistrictTypes eDistrict =
            static_cast<GameCore::DistrictTypes>(pkDistrictDef->GetCollectionIndex());
        if (m_pCity->GetDistricts().HasDistrict(eDistrict, true, true)) return true;
    }

    const auto & kImprovementInfo = GameCore::Definitions::GetImprovementDefinitions();
    const auto & kImprovementXP2Info = GameCore::Definitions::GetImprovement_XP2Definitions();
    for (auto * pkXPInfo : kImprovementXP2Info) {
        if (!pkXPInfo->IsPreventsDrought()) continue;
        const auto * pkImprovementDef = kImprovementInfo.Find(pkXPInfo->GetImprovementTypeHash());
        if (!pkImprovementDef) continue;
        const GameCore::ImprovementTypes eImprovement =
            static_cast<GameCore::ImprovementTypes>(pkImprovementDef->GetCollectionIndex());
        const int iNumPlotsAroundCity = GameCore::City::CityHexspace::GetNumPlots();
        for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
            const GameCore::Map::Plot::Instance * pPlot =
                GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), iI);
            if (!pPlot) continue;
            const auto & kOwningCityID = pPlot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * pOwningCity = GameCore::City::CManager::GetCity(kOwningCityID);
            if (!pOwningCity || pOwningCity->GetID() != GetCity().GetID()) continue;
            if (pPlot->GetImprovementType() != eImprovement || pPlot->IsImprovementPillaged()) continue;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x288b250
int Growth::GetHousingFromWater() const {
    int iHousing = GameCore::Context::Globals::GetParameters()->CITY_POPULATION_NO_WATER();
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const GameCore::Map::Plot::Instance * pkPlot = GetCity().GetPlot();
    if (!pkPlot) return 0;

    if (!GetNoFreshWaterHousing()) {
        if (kPlayer.GetCities().HasCitiesFreshWaterHousingBonus() || pkPlot->IsFreshWater()) {
            iHousing = GameCore::Context::Globals::GetParameters()->CITY_POPULATION_RIVER_LAKE();
        } else if (pkPlot->IsCoastalLand(-1)) {
            iHousing = GameCore::Context::Globals::GetParameters()->CITY_POPULATION_COAST();
        }
    }
    if (HasAqueduct()) {
        iHousing += GameCore::Context::Globals::GetParameters()->CITY_POPULATION_AQUEDUCT_BOOST();
        iHousing = std::max(iHousing,
            GameCore::Context::Globals::GetParameters()->CITY_POPULATION_AQUEDUCT_MIN());
    }
    return iHousing + m_iHousingFromWaterModifier;
}

// Linux XP2 RVA 0x288b340
int Growth::GetHousingFromBuildings() const {
    int iTotalBuildingHousing = 0;
    const GameCore::Definition::BuildingCollection & kBuildings =
        GameCore::Definitions::GetBuildingDefinitions();
    if (static_cast<int>(kBuildings.GetCount()) > 0) {
        int iI = 0;
        do {
            const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(iI);
            if (GetCity().GetBuildings().HasBuilding(eBuilding) &&
                !GetCity().GetBuildings().IsPillaged(eBuilding)) {
                const auto * pkBuilding = kBuildings.At(static_cast<uint32_t>(eBuilding));
                int iPopulation = pkBuilding->GetHousing();
                if (iPopulation < 0) iPopulation = 0;
                iTotalBuildingHousing += iPopulation;
            }
            ++iI;
        } while (iI < static_cast<int>(kBuildings.GetCount()));
    }
    return iTotalBuildingHousing + m_iHousingFromBuildingsModifier;
}

// Linux XP2 RVA 0x288b3f0
int Growth::GetHousingFromImprovements() const {
    const GameCore::Definition::ImprovementCollection & kImprovementInfo =
        GameCore::Definitions::GetImprovementDefinitions();
    int iNumPlotsAroundCity = GameCore::City::CityHexspace::GetNumPlots();
    int iTotalImprovementHousing = 0;
    int iDivisor = -1;
    if (iNumPlotsAroundCity > 0) {
        int iI = 0;
        do {
            const GameCore::Map::Plot::Instance * pPlot =
                GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), iI);
            if (pPlot) {
                const GameCore::City::Instance * pWorkingCity =
                    GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(pPlot->GetLocation());
                if (pWorkingCity && pWorkingCity->GetID() == GetCity().GetID() &&
                    pWorkingCity->GetOwner() == GetCity().GetOwner()) {
                    GameCore::ImprovementTypes eImprovement = pPlot->GetImprovementType();
                    if (eImprovement != GameCore::ImprovementTypes(-1) && !pPlot->IsImprovementPillaged()) {
                        const int iImprovementHousing =
                            kImprovementInfo.At(static_cast<uint32_t>(eImprovement))->GetHousing();
                        if (iImprovementHousing > 0) {
                            iTotalImprovementHousing += iImprovementHousing;
                            int iTempDivisor =
                                kImprovementInfo.At(static_cast<uint32_t>(eImprovement))->GetTilesRequired();
                            iDivisor = iTempDivisor;
                        }
                    }
                }
            }
            ++iI;
        } while (iI != iNumPlotsAroundCity);
    }
    if (iDivisor > 1) iTotalImprovementHousing /= iDivisor;
    return iTotalImprovementHousing + m_iHousingFromImprovementsModifier;
}

// Linux XP2 RVA 0x288b560
int Growth::GetHousingFromDistricts() const {
    const auto & kDistrictInfo = GameCore::Definitions::GetDistrictDefinitions();
    const auto & kPlayerDistricts =
        GameCore::Context::Globals::GetPlayer(GetCity().GetOwner()).GetDistricts();
    const auto & kCityDistricts = GetCity().GetDistricts();
    const int housingPerDistrict = GetCity().GetHousingPerDistrict();
    int iTotalDistrictHousing =
        kCityDistricts.GetNumDistricts(true, true, false, true, true) * housingPerDistrict;
    for (const unsigned int * it = kCityDistricts.Begin(); it != kCityDistricts.End(); ++it) {
        GameCore::District::Instance * pkDistrict = kPlayerDistricts.Find(*it);
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->IsPillaged()) continue;
        const auto * pkDistrictInfo = kDistrictInfo.Find(pkDistrict->GetTypeHash());
        const int iHousing = pkDistrictInfo->GetHousing();
        if (iHousing == 0) continue;
        iTotalDistrictHousing += AdjustHousingForAppeal(
            pkDistrict->GetLocation(), static_cast<GameCore::DistrictTypes>(pkDistrictInfo->GetCollectionIndex()), iHousing);
    }
    return iTotalDistrictHousing + m_iHousingFromDistrictsModifier;
}

// Linux XP2 RVA 0x288b6c0
bool Growth::HasAqueduct() const {
    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const GameCore::Map::Plot::Instance * pkAdjPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
            GetCity().GetLocation(), static_cast<GameCore::DirectionTypes>(iDirection));
        if (!pkAdjPlot) continue;
        const GameCore::DistrictTypes eDistrict = pkAdjPlot->GetCityAttributes().GetDistrictType();
        if (eDistrict == GameCore::DistrictTypes(-1)) continue;
        const GameCore::District::Instance * pkDistrict =
            GameCore::City::CManager::GetDistrictAt(pkAdjPlot->GetLocation());
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->IsPillaged()) continue;
        if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(eDistrict))->IsAqueduct()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x288b7a0
int Growth::AdjustHousingForAppeal(
    GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrict, int iOriginalHousing) const {
    int iNewHousing = iOriginalHousing;
    const int iAppeal = GameCore::Context::Globals::GetMap()->GetPlot(kLocation)->GetAppeal();
    const auto & kDistricts = GameCore::Definitions::GetDistrictDefinitions();
    const auto & distRef = kDistricts.At(static_cast<uint32_t>(eDistrict))->GetAppealHousingChangeReference();
    for (const auto & appeal : distRef) {
        if (iAppeal >= appeal->GetMinimumValue()) {
            iNewHousing += appeal->GetAppealChange();
            break;
        }
    }
    return iNewHousing;
}

// Linux XP2 RVA 0x288b850
int Growth::GetAmenitiesFromLuxuries() const {
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    int iReturn = kPlayer.GetResources().GetLuxuries(m_pCity.get());
    if (GetAddAmenityPerAdjacentLuxury()) {
        int iLuxuryCount = 0;
        const GameCore::Map::Instance * pMap = GameCore::Context::Globals::GetMap();
        const GameCore::Map::Plot::Instance * pCityPlot = m_pCity.get()->GetPlot();
        const auto checkNeighbor = [&iLuxuryCount, &kResources](const GameCore::Map::Plot::Instance * pPlot) {
            if (!pPlot) return;
            const GameCore::ResourceTypes eResource = pPlot->GetResourceType();
            if (eResource == GameCore::ResourceTypes(-1)) return;
            const auto * pkResource = kResources.Find(static_cast<uint32_t>(eResource));
            if (pkResource->GetResourceClassTypeHash() == 0xa9f06a65u) ++iLuxuryCount;
        };
        pMap->IterateRing(pCityPlot, 1, checkNeighbor);
        iReturn += iLuxuryCount;
    }

    if (m_pCity.get()->GetResources().GetExtraAmenityModifier() > 0) {
        for (auto * kRes : kResources) {
            if (kRes->GetResourceClassTypeHash() != 0xa9f06a65u) continue;
            const GameCore::ResourceTypes eResource =
                static_cast<GameCore::ResourceTypes>(kRes->GetCollectionIndex());
            if (m_pCity.get()->GetResources().CountLocalResourceTypes(eResource, true) > 0) {
                iReturn += m_pCity.get()->GetResources().GetExtraAmenityModifier();
            }
        }
    }
    return iReturn;
}

// Linux XP2 RVA 0x288b9e0
int Growth::GetAmenitiesFromEntertainment() const {
    int iTotalEntertainment = 0;
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const GameCore::Definition::BuildingCollection & kBuildings =
        GameCore::Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        const int iEntertainment =
            kBuildings.At(static_cast<uint32_t>(iI))->GetEntertainment();
        const auto * const pkBuildingXP2Info =
            GameCore::Definitions::GetBuilding_XP2Definitions().Find(
            kBuildings.At(static_cast<uint32_t>(iI))->GetBuildingTypeHash());
        int iEntertainmentBonusWithPower = 0;
        if (pkBuildingXP2Info) iEntertainmentBonusWithPower = pkBuildingXP2Info->GetEntertainmentBonusWithPower();
        if (iEntertainment <= 0 && iEntertainmentBonusWithPower <= 0) continue;

        const int iRange = kBuildings.At(static_cast<uint32_t>(iI))->GetRegionalRange();
        if (iRange > 0) {
            int iBestEntertainmentFromRegional = 0;
            auto city = kPlayer.GetCities().Begin();
            for (; city != kPlayer.GetCities().End(); ++city) {
                const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(iI);
                if (!city.operator->()->GetBuildings().HasBuilding(eBuilding)) continue;
                if (city.operator->()->GetBuildings().IsPillaged(eBuilding)) continue;
                const int iPlotIndex = city.operator->()->GetBuildings().GetBuildingLocation(eBuilding);
                const GameCore::Map::Plot::Instance * pkPlot =
                    GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
                const GameCore::District::Instance *const pkPlotDistrict =
                    GameCore::City::CManager::GetDistrict(pkPlot->GetCityAttributes().GetDistrict());
                const int iExtraRegionalRange = pkPlotDistrict ? pkPlotDistrict->GetExtraRegionalRange() : 0;
                if (GameCore::Context::Globals::GetMap()->GetPlotDistance(
                        pkPlot->GetLocation(), GetCity().GetLocation()) > iRange + iExtraRegionalRange) continue;

                int iEntertainmentFromRegional = iEntertainment;
                if (city.operator->()->GetPower().IsFullyPowered()) iEntertainmentFromRegional += iEntertainmentBonusWithPower;
                if (pkPlotDistrict) iEntertainmentFromRegional += pkPlotDistrict->GetExtraRegionalEntertainment();
                iBestEntertainmentFromRegional = std::max(iEntertainmentFromRegional, iBestEntertainmentFromRegional);
            }
            iTotalEntertainment += iBestEntertainmentFromRegional;
        } else if (GetCity().GetBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(iI)) &&
                   !GetCity().GetBuildings().IsPillaged(static_cast<GameCore::BuildingTypes>(iI))) {
            int iBuildingEntertainment = iEntertainment;
            if (GetCity().GetPower().IsFullyPowered()) iBuildingEntertainment += iEntertainmentBonusWithPower;
            iTotalEntertainment += iBuildingEntertainment;
        }
    }

    const GameCore::Definition::DistrictCollection & kDistricts =
        GameCore::Definitions::GetDistrictDefinitions();
    for (int iI = 0; iI < static_cast<int>(kDistricts.GetCount()); ++iI) {
        GameCore::DistrictTypes eDistrict =
            static_cast<GameCore::DistrictTypes>(kDistricts.At(iI)->GetCollectionIndex());
        if (!GetCity().GetDistricts().HasDistrict(eDistrict, true, false)) continue;
        if (GetCity().GetDistricts().AreAllPillaged(eDistrict)) continue;
        const GameCore::District::Instance * pkDistrict = GetCity().GetDistricts().GetDistrict(eDistrict, false);
        int iEntertainment = pkDistrict->GetExtraEntertainment();
        iEntertainment += iTotalEntertainment;
        int iDistrictEntertainment = kDistricts.At(iI)->GetEntertainment();
        if (iDistrictEntertainment < 0) iDistrictEntertainment = 0;
        iTotalEntertainment = iEntertainment + iDistrictEntertainment;
    }

    GameCore::ProjectTypes eActiveProject = GetCity().GetBuildQueue().GetCurrentProductionProject();
    if (eActiveProject != GameCore::ProjectTypes(-1)) {
        const auto * const pkProjectInfo =
            GameCore::Definitions::GetProjectDefinitions().At(static_cast<uint32_t>(eActiveProject));
        if (pkProjectInfo) {
            if (pkProjectInfo->GetAmenitiesWhileActive().IsValid()) {
                iTotalEntertainment += pkProjectInfo->GetAmenitiesWhileActive().Get();
            }
        }
    }
    return iTotalEntertainment;
}

// Linux XP2 RVA 0x288beb0
int Growth::GetAmenitiesFromReligion() const {
    const int iBaseAmenities = m_iAmenitiesFromReligionModifier;
    if (GetAmenitiesFromReligionAmenitiesFollowers() <= 0 || GetAmenitiesFromReligionMinimumFollowers() <= 0) {
        return iBaseAmenities;
    }
    const auto & kCollection = GameCore::Definitions::GetReligionDefinitions();
    int iNumReligions = 0;
    for (auto * pkReligion : kCollection) {
        const GameCore::ReligionTypes eReligion =
            static_cast<GameCore::ReligionTypes>(pkReligion->GetCollectionIndex());
        const int iFollowers = GetCity().GetReligion().GetNumFollowers(eReligion);
        if (iFollowers >= GetAmenitiesFromReligionMinimumFollowers()) ++iNumReligions;
    }
    return iBaseAmenities + GetAmenitiesFromReligionAmenitiesFollowers() * iNumReligions;
}

// Linux XP2 RVA 0x288c090
void Growth::ChangeFeatureAppealModifier(GameCore::FeatureTypes eFeature, int iChange) {
    GameCore::City::FeatureAppealModifierArray::iterator it = FindUpdateFeatureAppealModifier(eFeature);
    const auto end = m_aFeatureAppealModifiers.end();
    if (it == end) {
        GameCore::City::FeatureAppealModifier kModifier{eFeature, iChange};
        m_aFeatureAppealModifiers.push_back(kModifier);
    } else {
        iChange += it->m_iModifier;
        if (iChange == 0) {
            RemoveFeatureAppealModifier(eFeature);
        } else {
            it->m_iModifier = iChange;
        }
    }
}

// Linux XP2 RVA 0x288c160
void Growth::RemoveFeatureAppealModifier(GameCore::FeatureTypes eFeature) {
    auto it = FindUpdateFeatureAppealModifier(eFeature);
    if (m_aFeatureAppealModifiers.size() == 1) {
        m_aFeatureAppealModifiers.clear();
    } else {
        const auto kModifier = m_aFeatureAppealModifiers[m_aFeatureAppealModifiers.size() - 1];
        m_aFeatureAppealModifiers.pop_back();
        *it = kModifier;
    }
}

// Linux XP2 RVA 0x288c1c0
void Growth::BroadcastPopulationChange() {
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x10419f1fu), GetCity().GetComponentID(), GetCity().GetPopulation());
}

// Linux XP2 RVA 0x288c670
bool Growth::GetNoFreshWaterHousing() const {
    return m_iNoFreshWaterHousing > 0;
}

// Linux XP2 RVA 0x288c720
bool Growth::GetAddAmenityPerAdjacentLuxury() const {
    return m_iAddAmenityPerAdjacentLuxury > 0;
}

} // namespace GameCore::City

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
