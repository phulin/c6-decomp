#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustActiveBuildingProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustAddAmenityPerAdjacentLuxury.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustAllBuildingProductionModifier.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityAlwaysLoyal.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityAttacksPerTurn.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityGrowth.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityHappinessGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityHappinessYield.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityTourism.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityYieldPerPopulation.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustDistrictAdjacentNaturalWonderProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustDistrictBuildingProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustNoFreshWaterHousing.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustProjectProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustReligionAmenitiesForMinimumFollowers.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustTradeRouteYieldToOthers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustWonderAdjacentNaturalWonderProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_EnableUnitFaithPurchase.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GrantCityLoyalty.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantCityTradingPost.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantCityYieldBuildingCreated.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantProductionInCity.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23447d0
bool AdjustActiveBuildingProduction::Apply(GameEffects::CityReference object) {
    auto& queue = object->EditBuildQueue();
    if (queue.GetCurrentProductionBuilding() == m_Building)
        queue.ChangeProductionModifier(m_Building, m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x23448b0
bool AdjustAddAmenityPerAdjacentLuxury::Apply(GameEffects::CityReference object) {
    const bool addAmenity = m_AddAmenity;
    auto& growth = object->EditGrowth();
    if (addAmenity) growth.ChangeAddAmenityPerAdjacentLuxury(1);
    else growth.ChangeAddAmenityPerAdjacentLuxury(-1);
    return true;
}

// Linux XP2 RVA 0x23448e0
bool AdjustAddAmenityPerAdjacentLuxury::Remove(GameEffects::CityReference object) {
    const bool addAmenity = m_AddAmenity;
    auto& growth = object->EditGrowth();
    if (addAmenity) growth.ChangeAddAmenityPerAdjacentLuxury(-1);
    else growth.ChangeAddAmenityPerAdjacentLuxury(1);
    return true;
}

// Linux XP2 RVA 0x23a1760
bool AdjustAllBuildingProductionModifier::Apply(GameEffects::CityReference object) {
    auto& queue = object->EditBuildQueue();
    if (m_bIsWonder) queue.ChangeBuildingProductionModifier(m_Amount);
    else queue.ChangeBuildingNonWonderProductionModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a1790
bool AdjustAllBuildingProductionModifier::Remove(GameEffects::CityReference object) {
    auto& queue = object->EditBuildQueue();
    if (m_bIsWonder) queue.ChangeBuildingProductionModifier(-m_Amount);
    else queue.ChangeBuildingNonWonderProductionModifier(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2960
bool AdjustCityAlwaysLoyal::Apply(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeCountAlwaysLoyalFlags(b_AlwaysLoyal);
    return true;
}

// Linux XP2 RVA 0x23a2980
bool AdjustCityAlwaysLoyal::Remove(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeCountAlwaysLoyalFlags(-b_AlwaysLoyal);
    return true;
}

// Linux XP2 RVA 0x23a2b20
bool AdjustCityAttacksPerTurn::Apply(GameEffects::CityReference object) {
    object->ChangeAttacksPerTurn(m_Amount);
    object->EditDistrict().ChangeRemainingAttackCount(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2b60
bool AdjustCityAttacksPerTurn::Remove(GameEffects::CityReference object) {
    object->ChangeAttacksPerTurn(-m_Amount);
    object->EditDistrict().ChangeRemainingAttackCount(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x2346c50
bool AdjustCityGrowth::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeOtherGrowthModifier(GameCore::FixedPoint(static_cast<float>(m_Amount) * 0.01f));
    return true;
}

// Linux XP2 RVA 0x2346c90
bool AdjustCityGrowth::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeOtherGrowthModifier(GameCore::FixedPoint(static_cast<float>(m_Amount) * -0.01f));
    return true;
}

// Linux XP2 RVA 0x2346de0
bool AdjustCityHappinessGreatPerson::Apply(GameEffects::CityReference object) {
    object->AddCityHappinessModifier(m_eHappiness, GameCore::YieldTypes(-1), m_eGreatPersonClassType, 0, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2346e10
bool AdjustCityHappinessGreatPerson::Remove(GameEffects::CityReference object) {
    object->RemoveCityHappinessModifier(m_eHappiness, GameCore::YieldTypes(-1), m_eGreatPersonClassType, 0, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2346f50
bool AdjustCityHappinessYield::Apply(GameEffects::CityReference object) {
    object->AddCityHappinessModifier(m_eHappiness, m_eYieldType, GameCore::GreatPersonClassTypes(-1), m_iAmount, 0);
    return true;
}

// Linux XP2 RVA 0x2346f80
bool AdjustCityHappinessYield::Remove(GameEffects::CityReference object) {
    object->RemoveCityHappinessModifier(m_eHappiness, m_eYieldType, GameCore::GreatPersonClassTypes(-1), m_iAmount, 0);
    return true;
}

// Linux XP2 RVA 0x23a3dc0
bool AdjustCityTourism::Apply(GameEffects::CityReference object, int modifierId) {
    object->EditCulture().ChangeTourism(m_eImprovement, m_eGreatWorkObject, m_bAffectsWonders,
                                       m_bAffectsReligiousTourism, m_iScalingFactor, modifierId);
    return true;
}

// Linux XP2 RVA 0x23a3e00
bool AdjustCityTourism::Remove(GameEffects::CityReference object, int modifierId) {
    object->EditCulture().ChangeTourism(m_eImprovement, m_eGreatWorkObject, m_bAffectsWonders,
                                       m_bAffectsReligiousTourism, -m_iScalingFactor, modifierId);
    return true;
}

// Linux XP2 RVA 0x23a3e40
bool AdjustCityTourism::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* city = subject ? subject->EditCity() : nullptr;
    if (!city) return false;
    Apply(city, modifierId);
    return true;
}

// Linux XP2 RVA 0x23a3e80
bool AdjustCityTourism::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* city = subject ? subject->EditCity() : nullptr;
    if (!city) return false;
    Remove(city, modifierId);
    return true;
}

// Linux XP2 RVA 0x23a4110
bool AdjustCityYieldPerPopulation::Apply(GameEffects::CityReference object) {
    object->ChangeExtraYieldPerPopulation(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a4150
bool AdjustCityYieldPerPopulation::Remove(GameEffects::CityReference object) {
    object->ChangeExtraYieldPerPopulation(m_Yield, GameCore::FixedPoint(-m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cfda0
bool AdjustDistrictAdjacentNaturalWonderProduction::Apply(GameEffects::CityReference object) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        object->EditBuildQueue().ChangeDistrictAdjacentNaturalWonderProductionModifier(m_ProductionModifier, m_Feature);
    return true;
}

// Linux XP2 RVA 0x23cfdd0
bool AdjustDistrictAdjacentNaturalWonderProduction::Remove(GameEffects::CityReference object) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        object->EditBuildQueue().ChangeDistrictAdjacentNaturalWonderProductionModifier(
            -m_ProductionModifier, m_Feature);
    return true;
}

// Linux XP2 RVA 0x23cfff0
bool AdjustDistrictBuildingProduction::Apply(GameEffects::CityReference object) {
    if (m_DistrictType != GameCore::DistrictTypes(-1))
        object->EditBuildQueue().AddDistrictBuildingModifier(m_DistrictType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d0020
bool AdjustDistrictBuildingProduction::Remove(GameEffects::CityReference object) {
    if (m_DistrictType != GameCore::DistrictTypes(-1))
        object->EditBuildQueue().RemoveDistrictBuildingModifier(m_DistrictType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234ddb0
bool AdjustNoFreshWaterHousing::Apply(GameEffects::CityReference object) {
    const bool noHousing = m_NoHousing;
    auto& growth = object->EditGrowth();
    if (noHousing) growth.ChangeNoFreshWaterHousing(1);
    else growth.ChangeNoFreshWaterHousing(-1);
    return true;
}

// Linux XP2 RVA 0x234dde0
bool AdjustNoFreshWaterHousing::Remove(GameEffects::CityReference object) {
    const bool noHousing = m_NoHousing;
    auto& growth = object->EditGrowth();
    if (noHousing) growth.ChangeNoFreshWaterHousing(-1);
    else growth.ChangeNoFreshWaterHousing(1);
    return true;
}

// Linux XP2 RVA 0x23a85b0
bool AdjustProjectProduction::Apply(GameEffects::CityReference object) {
    if (m_ProjectType != GameCore::ProjectTypes(-1))
        object->EditBuildQueue().ChangeProductionModifier(m_ProjectType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a85e0
bool AdjustProjectProduction::Remove(GameEffects::CityReference object) {
    if (m_ProjectType != GameCore::ProjectTypes(-1))
        object->EditBuildQueue().ChangeProductionModifier(m_ProjectType,
            -m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d65e0
bool AdjustReligionAmenitiesForMinimumFollowers::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromReligionAmenitiesFollowers(m_Amenities);
    object->EditGrowth().ChangeAmenitiesFromReligionMinimumFollowers(m_Followers);
    return true;
}

// Linux XP2 RVA 0x23d6620
bool AdjustReligionAmenitiesForMinimumFollowers::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromReligionAmenitiesFollowers(-m_Amenities);
    object->EditGrowth().ChangeAmenitiesFromReligionMinimumFollowers(-m_Followers);
    return true;
}

// Linux XP2 RVA 0x23d8940
bool AdjustWonderAdjacentNaturalWonderProduction::Apply(GameEffects::CityReference object) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        object->EditBuildQueue().ChangeWonderAdjacentNaturalWonderProductionModifier(m_amount, m_Feature);
    return true;
}

// Linux XP2 RVA 0x23d8970
bool AdjustWonderAdjacentNaturalWonderProduction::Remove(GameEffects::CityReference object) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        object->EditBuildQueue().ChangeWonderAdjacentNaturalWonderProductionModifier(
            -m_amount, m_Feature);
    return true;
}

// Linux XP2 RVA 0x23ae190
bool GrantCityLoyalty::Apply(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeLoyalty(m_Amount);
    return false;
}

// Linux XP2 RVA 0x2369d80
bool GrantCityTradingPost::Apply(GameEffects::CityReference object) {
    object->EditTrade().SetHasConstructedTradingPost(object->GetOwner(), true);
    return false;
}

// Linux XP2 RVA 0x2369ef0
bool GrantCityYieldBuildingCreated::Apply(GameEffects::CityReference object) {
    object->ChangeYieldPerBuildingComplete(m_Yield, m_BuildingProductionPercent);
    if (m_bIncludeWonder) object->ChangeYieldPerWonderComplete(m_Yield, m_BuildingProductionPercent);
    return true;
}

// Linux XP2 RVA 0x2369f30
bool GrantCityYieldBuildingCreated::Remove(GameEffects::CityReference object) {
    object->ChangeYieldPerBuildingComplete(m_Yield, -m_BuildingProductionPercent);
    if (m_bIncludeWonder) object->ChangeYieldPerWonderComplete(m_Yield, -m_BuildingProductionPercent);
    return true;
}

// Linux XP2 RVA 0x236c6f0
bool GrantProductionInCity::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().AddProgress(GameCore::FixedPoint(m_Amount), GameCore::FixedPoint(int(m_KeepOverflow)), true);
    return true;
}

// Linux XP2 RVA 0x23a8e50
bool AdjustTradeRouteYieldToOthers::Apply(GameEffects::CityReference object) {
    if (m_bDomestic) object->EditTrade().ChangeFlatYieldBonusToOthersForDomestic(m_YieldType, m_Amount);
    else object->EditTrade().ChangeFlatYieldBonusToOthers(m_YieldType, m_Amount);
    return false;
}

// Linux XP2 RVA 0x23a8ec0
bool AdjustTradeRouteYieldToOthers::Remove(GameEffects::CityReference object) {
    if (m_bDomestic) object->EditTrade().ChangeFlatYieldBonusToOthersForDomestic(m_YieldType, -m_Amount);
    else object->EditTrade().ChangeFlatYieldBonusToOthers(m_YieldType, -m_Amount);
    return false;
}

// Linux XP2 RVA 0x23697c0
bool EnableUnitFaithPurchase::Apply(GameEffects::CityReference object) {
    object->EditGold().SetUnitFaithPurchaseByTag(m_szTag, true);
    return true;
}

// Linux XP2 RVA 0x23697f0
bool EnableUnitFaithPurchase::Remove(GameEffects::CityReference object) {
    object->EditGold().SetUnitFaithPurchaseByTag(m_szTag, false);
    return true;
}

} // namespace GameEffects::Effects
