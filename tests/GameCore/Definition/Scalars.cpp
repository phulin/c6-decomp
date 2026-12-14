#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/Building_ResourceCost.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/Yield.hpp"

#include <limits>
#include <stdexcept>

namespace {
template<class Row, class Value>
void check_get(Value Row::*field, Value (Row::*get)() const, const char* rva) {
    Row row;
    for (Value value : {std::numeric_limits<Value>::max(), Value{}, std::numeric_limits<Value>::lowest(), Value{1}}) {
        row.*field = value;
        if ((row.*get)() != value) throw std::runtime_error(rva);
    }
}

template<class Row, class Value>
void check_set(Value Row::*field, void (Row::*set)(Value), const char* rva) {
    Row row;
    for (Value value : {std::numeric_limits<Value>::max(), Value{}, std::numeric_limits<Value>::lowest(), Value{1}}) {
        (row.*set)(value);
        if (row.*field != value) throw std::runtime_error(rva);
    }
}
}

namespace {
void check_rows() {
    using namespace GameCore::Definition;
    const auto check = [](bool value, const char* label) {
        if (!value) throw std::runtime_error(label);
    };
    {
        Alliance row;
        check(!row.GetTypeName(), "0x231abc0 null");
        row.m_AllianceType = "";
        check(row.GetTypeName() == row.m_AllianceType->c_str(), "0x231abc0 empty");
        row.m_AllianceType = "value";
        check(row.GetTypeName() == row.m_AllianceType->c_str(), "0x231abc0");
    }
    {
        Building row;
        check(!row.IsCoast(), "0x2a3e340 default");
        row.m_Coast = false;
        check(row.IsCoast() == false, "0x2a3e340");
        row.m_Coast = true;
        check(row.IsCoast() == true, "0x2a3e340 true");
        check(!row.IsAdjacentCapital(), "0x2a3e3b0 default");
        row.m_AdjacentCapital = false;
        check(row.IsAdjacentCapital() == false, "0x2a3e3b0");
        row.m_AdjacentCapital = true;
        check(row.IsAdjacentCapital() == true, "0x2a3e3b0 true");
        check(!row.IsUnlocksGovernmentPolicy(), "0x2a81050 default");
        row.m_UnlocksGovernmentPolicy = false;
        check(row.IsUnlocksGovernmentPolicy() == false, "0x2a81050");
        row.m_UnlocksGovernmentPolicy = true;
        check(row.IsUnlocksGovernmentPolicy() == true, "0x2a81050 true");
    }
    {
        CivicPrereq row;
        check(row.m_Civic.empty(), "CivicPrereq constructor");
        row.SetCivic("abc");
        check(row.m_Civic == "abc", "0x21ef600");
        row.SetCivic(nullptr);
        check(row.m_Civic.empty(), "0x21ef600 clear");
        check(row.m_PrereqCivic.empty(), "CivicPrereq constructor");
        row.SetPrereqCivic("abc");
        check(row.m_PrereqCivic == "abc", "0x21ef620");
        row.SetPrereqCivic(nullptr);
        check(row.m_PrereqCivic.empty(), "0x21ef620 clear");
    }
    {
        CivicRandomCost row;
        check(row.m_CivicType.empty(), "CivicRandomCost constructor");
        row.SetCivicType("abc");
        check(row.m_CivicType == "abc", "0x21ef720");
        row.SetCivicType(nullptr);
        check(row.m_CivicType.empty(), "0x21ef720 clear");
    }
    {
        Civic_XP2 row;
        check(row.m_CivicType.empty(), "Civic_XP2 constructor");
        row.SetCivicType("abc");
        check(row.m_CivicType == "abc" && row.m_CivicTypeHash == 0xcadbbe3du, "0x21ef810");
        row.SetCivicType(nullptr);
        check(row.m_CivicType.empty() && !row.m_CivicTypeHash, "0x21ef810 clear");
        row.m_RandomPrereqs = true;
        row.SetIsHiddenUntilPrereqComplete(true);
        check(row.m_HiddenUntilPrereqComplete && row.m_RandomPrereqs, "0x2229930");
        row.SetIsHiddenUntilPrereqComplete(false);
        check(!row.m_HiddenUntilPrereqComplete && row.m_RandomPrereqs, "0x2229930");
        row.m_HiddenUntilPrereqComplete = true;
        row.SetIsRandomPrereqs(true);
        check(row.m_RandomPrereqs && row.m_HiddenUntilPrereqComplete, "0x2229940");
        row.SetIsRandomPrereqs(false);
        check(!row.m_RandomPrereqs && row.m_HiddenUntilPrereqComplete, "0x2229940");
    }
    {
        CivilizationLevel row;
        check(!row.IsCanAnnexTilesWithCulture(), "0x2882d40 default");
        row.m_CanAnnexTilesWithCulture = false;
        check(row.IsCanAnnexTilesWithCulture() == false, "0x2882d40");
        row.m_CanAnnexTilesWithCulture = true;
        check(row.IsCanAnnexTilesWithCulture() == true, "0x2882d40 true");
    }
    {
        DiplomaticAction row;
        check(!row.GetInitiatorPrereqTech(), "0x2ab6f10 null");
        row.m_InitiatorPrereqTech = "";
        check(row.GetInitiatorPrereqTech() == row.m_InitiatorPrereqTech->c_str(), "0x2ab6f10 empty");
        row.m_InitiatorPrereqTech = "value";
        check(row.GetInitiatorPrereqTech() == row.m_InitiatorPrereqTech->c_str(), "0x2ab6f10");
        check(!row.IsAgreement(), "0x2c6daa0 default");
        row.m_Agreement = false;
        check(row.IsAgreement() == false, "0x2c6daa0");
        row.m_Agreement = true;
        check(row.IsAgreement() == true, "0x2c6daa0 true");
    }
    {
        District row;
        check(!row.IsAdjacentToLand(), "0x2a3e280 default");
        row.m_AdjacentToLand = false;
        check(row.IsAdjacentToLand() == false, "0x2a3e280");
        row.m_AdjacentToLand = true;
        check(row.IsAdjacentToLand() == true, "0x2a3e280 true");
    }
    {
        EmergencyScoreSource row;
        check(!row.GetFromProject(), "0x29388c0 null");
        row.m_FromProject = "";
        check(row.GetFromProject() == row.m_FromProject->c_str(), "0x29388c0 empty");
        row.m_FromProject = "value";
        check(row.GetFromProject() == row.m_FromProject->c_str(), "0x29388c0");
        check(!row.IsAttackedEnemyCity(), "0x2938920 default");
        row.m_AttackedEnemyCity = false;
        check(row.IsAttackedEnemyCity() == false, "0x2938920");
        row.m_AttackedEnemyCity = true;
        check(row.IsAttackedEnemyCity() == true, "0x2938920 true");
    }
    {
        Happiness row;
        check(!row.GetNonFoodYieldModifier(), "0x242d330 default");
        row.m_NonFoodYieldModifier = -0.25f;
        check(row.GetNonFoodYieldModifier() == -0.25f, "0x242d330");
        check(!row.GetGrowthModifier(), "0x2be58b0 default");
        row.m_GrowthModifier = -0.25f;
        check(row.GetGrowthModifier() == -0.25f, "0x2be58b0");
    }
    {
        Improvement row;
        check(!row.IsAdjacentSeaResource(), "0x2a3e1e0 default");
        row.m_AdjacentSeaResource = false;
        check(row.IsAdjacentSeaResource() == false, "0x2a3e1e0");
        row.m_AdjacentSeaResource = true;
        check(row.IsAdjacentSeaResource() == true, "0x2a3e1e0 true");
    }
    {
        Map row;
        check(&row.GetGreatPersonClassesReference() == &row.m_GreatPersonClassesReference, "0x29d4120");
    }
    {
        Notification row;
        check(!row.GetSummary(), "0x2d2e840 null");
        row.m_Summary = "";
        check(row.GetSummary() == row.m_Summary->c_str(), "0x2d2e840 empty");
        row.m_Summary = "value";
        check(row.GetSummary() == row.m_Summary->c_str(), "0x2d2e840");
    }
    {
        Policy row;
        check(!row.IsRequiresGovernmentUnlock(), "0x2a80e60 default");
        row.m_RequiresGovernmentUnlock = false;
        check(row.IsRequiresGovernmentUnlock() == false, "0x2a80e60");
        row.m_RequiresGovernmentUnlock = true;
        check(row.IsRequiresGovernmentUnlock() == true, "0x2a80e60 true");
    }
    {
        Project_XP2 row;
        check(!row.IsFullyPoweredWhileActive(), "0x28c0310 default");
        row.m_FullyPoweredWhileActive = false;
        check(row.IsFullyPoweredWhileActive() == false, "0x28c0310");
        row.m_FullyPoweredWhileActive = true;
        check(row.IsFullyPoweredWhileActive() == true, "0x28c0310 true");
    }
    {
        RealismSetting row;
        check(!row.GetRealismSettingTypeHash(), "0x29aabc0 default");
        row.m_RealismSettingTypeHash = 123;
        check(row.GetRealismSettingTypeHash() == 123, "0x29aabc0");
    }
    {
        TechnologyPrereq row;
        check(row.m_PrereqTech.empty(), "TechnologyPrereq constructor");
        row.SetPrereqTech("abc");
        check(row.m_PrereqTech == "abc", "0x22198e0");
        row.SetPrereqTech(nullptr);
        check(row.m_PrereqTech.empty(), "0x22198e0 clear");
        check(row.m_Technology.empty(), "TechnologyPrereq constructor");
        row.SetTechnology("abc");
        check(row.m_Technology == "abc", "0x2219900");
        row.SetTechnology(nullptr);
        check(row.m_Technology.empty(), "0x2219900 clear");
    }
    {
        TechnologyRandomCost row;
        check(row.m_TechnologyType.empty(), "TechnologyRandomCost constructor");
        row.SetTechnologyType("abc");
        check(row.m_TechnologyType == "abc", "0x22199e0");
        row.SetTechnologyType(nullptr);
        check(row.m_TechnologyType.empty(), "0x22199e0 clear");
    }
    {
        Technology_XP2 row;
        check(row.m_TechnologyType.empty(), "Technology_XP2 constructor");
        row.SetTechnologyType("abc");
        check(row.m_TechnologyType == "abc" && row.m_TechnologyTypeHash == 0xcadbbe3du, "0x2219ac0");
        row.SetTechnologyType(nullptr);
        check(row.m_TechnologyType.empty() && !row.m_TechnologyTypeHash, "0x2219ac0 clear");
        row.m_RandomPrereqs = true;
        row.SetIsHiddenUntilPrereqComplete(true);
        check(row.m_HiddenUntilPrereqComplete && row.m_RandomPrereqs, "0x2271ec0");
        row.SetIsHiddenUntilPrereqComplete(false);
        check(!row.m_HiddenUntilPrereqComplete && row.m_RandomPrereqs, "0x2271ec0");
        row.m_HiddenUntilPrereqComplete = true;
        row.SetIsRandomPrereqs(true);
        check(row.m_RandomPrereqs && row.m_HiddenUntilPrereqComplete, "0x2271ed0");
        row.SetIsRandomPrereqs(false);
        check(!row.m_RandomPrereqs && row.m_HiddenUntilPrereqComplete, "0x2271ed0");
    }
    {
        Unit row;
        check(!row.GetPopulationCost(), "0x281db00 default");
        row.m_PopulationCost = 123;
        check(row.GetPopulationCost() == 123, "0x281db00");
        check(!row.IsAllowBarbarians(), "0x2bab600 default");
        row.m_AllowBarbarians = false;
        check(row.IsAllowBarbarians() == false, "0x2bab600");
        row.m_AllowBarbarians = true;
        check(row.IsAllowBarbarians() == true, "0x2bab600 true");
    }
}
}

int main() {
    check_rows();
    using namespace GameCore::Definition;
    check_get(&Adjacency_YieldChange::m_TilesRequired, &Adjacency_YieldChange::GetTilesRequired, "0x2a41410");
    check_get(&Adjacency_YieldChange::m_YieldChange, &Adjacency_YieldChange::GetYieldChange, "0x2a41310");
    check_get(&Adjacent_AppealYieldChange::m_BuildingTypeHash, &Adjacent_AppealYieldChange::GetBuildingTypeHash, "0x2bf6b30");
    check_get(&Adjacent_AppealYieldChange::m_MaximumValue, &Adjacent_AppealYieldChange::GetMaximumValue, "0x2bf6b50");
    check_get(&Adjacent_AppealYieldChange::m_MinimumValue, &Adjacent_AppealYieldChange::GetMinimumValue, "0x2bf6b40");
    check_get(&Adjacent_AppealYieldChange::m_YieldChange, &Adjacent_AppealYieldChange::GetYieldChange, "0x2bf6b60");
    check_get(&Agenda::m_CollectionIndex, &Agenda::GetCollectionIndex, "0x21040b0");
    check_get(&Agenda::m_AgendaTypeHash, &Agenda::GetTypeHash, "0x2115210");
    check_get(&AgendaPreferredLeader::m_PercentageChance, &AgendaPreferredLeader::GetPercentageChance, "0x29fbcb0");
    check_get(&AiOperationType::m_CollectionIndex, &AiOperationType::GetCollectionIndex, "0x21143a0");
    check_get(&AiOperationType::m_OperationTypeHash, &AiOperationType::GetTypeHash, "0x20801f0");
    check_get(&AiScoutUse::m_CollectionIndex, &AiScoutUse::GetCollectionIndex, "0x210f9b0");
    check_get(&AiScoutUse::m_ScoutUseTypeHash, &AiScoutUse::GetTypeHash, "0x2151410");
    check_get(&Alliance::m_CollectionIndex, &Alliance::GetCollectionIndex, "0x208ed30");
    check_get(&Alliance::m_AllianceTypeHash, &Alliance::GetTypeHash, "0x2082e90");
    check_get(&AppealHousingChange::m_AppealChange, &AppealHousingChange::GetAppealChange, "0x288c710");
    check_get(&AppealHousingChange::m_MinimumValue, &AppealHousingChange::GetMinimumValue, "0x288c700");
    check_get(&BarbarianTribe::m_CityAttackBoldness, &BarbarianTribe::GetCityAttackBoldness, "0x2829580");
    check_get(&BarbarianTribe::m_CollectionIndex, &BarbarianTribe::GetCollectionIndex, "0x263cf60");
    check_get(&BarbarianTribe::m_PercentRangedUnits, &BarbarianTribe::GetPercentRangedUnits, "0x2829450");
    check_get(&BarbarianTribe::m_RaidingBoldness, &BarbarianTribe::GetRaidingBoldness, "0x2829600");
    check_get(&BarbarianTribe::m_ResourceRange, &BarbarianTribe::GetResourceRange, "0x2832cd0");
    check_get(&BarbarianTribe::m_TribeTypeHash, &BarbarianTribe::GetTribeTypeHash, "0x28298c0");
    check_get(&BarbarianTribe::m_TurnsToWarriorSpawn, &BarbarianTribe::GetTurnsToWarriorSpawn, "0x28299c0");
    check_get(&BarbarianTribeName::m_CollectionIndex, &BarbarianTribeName::GetCollectionIndex, "0x282a3b0");
    check_get(&BarbarianTribe_ExtraUnit::m_Number, &BarbarianTribe_ExtraUnit::GetNumber, "0x28298e0");
    check_get(&BarbarianTribe_ExtraUnit::m_TribeTypeHash, &BarbarianTribe_ExtraUnit::GetTribeTypeHash, "0x28298b0");
    check_get(&Belief::m_BeliefClassTypeHash, &Belief::GetBeliefClassTypeHash, "0x29d4180");
    check_get(&Belief::m_CollectionIndex, &Belief::GetCollectionIndex, "0x20e9e70");
    check_get(&Belief::m_BeliefTypeHash, &Belief::GetTypeHash, "0x20e90f0");
    check_get(&BonusMinorStartingUnit::m_DistrictHash, &BonusMinorStartingUnit::GetDistrictHash, "0x2b2c440");
    check_get(&BonusMinorStartingUnit::m_Quantity, &BonusMinorStartingUnit::GetQuantity, "0x2b2c400");
    check_get(&BoostName::m_BoostValue, &BoostName::GetBoostValue, "0x1fccba0");
    check_get(&Building::m_BuildingTypeHash, &Building::GetBuildingTypeHash, "0x20a1260");
    check_get(&Building::m_CollectionIndex, &Building::GetCollectionIndex, "0x1fccc60");
    check_get(&Building::m_Cost, &Building::GetCost, "0x2003800");
    check_get(&Building::m_DefenseModifier, &Building::GetDefenseModifier, "0x1fe4c50");
    check_get(&Building::m_Entertainment, &Building::GetEntertainment, "0x21d5370");
    check_get(&Building::m_GrantFortification, &Building::GetGrantFortification, "0x2c439f0");
    check_get(&Building::m_Housing, &Building::GetHousing, "0x21d5460");
    check_get(&Building::m_Maintenance, &Building::GetMaintenance, "0x21d5360");
    check_get(&Building::m_MaxPlayerInstances, &Building::GetMaxPlayerInstances, "0x1fe2ad0");
    check_get(&Building::m_MaxWorldInstances, &Building::GetMaxWorldInstances, "0x1fe2ac0");
    check_get(&Building::m_OuterDefenseStrength, &Building::GetOuterDefenseStrength, "0x1fe51b0");
    check_get(&Building::m_RegionalRange, &Building::GetRegionalRange, "0x21d5380");
    check_get(&Building::m_BuildingTypeHash, &Building::GetTypeHash, "0x1fe5b70");
    check_get(&BuildingCondition::m_BuildingTypeHash, &BuildingCondition::GetBuildingTypeHash, "0x2a5d240");
    check_get(&BuildingReplace::m_CivUniqueBuildingTypeHash, &BuildingReplace::GetCivUniqueBuildingTypeHash, "0x2939400");
    check_get(&BuildingReplace::m_CollectionIndex, &BuildingReplace::GetCollectionIndex, "0x2a5be20");
    check_get(&Building_BuildChargeProduction::m_PercentProductionPerCharge, &Building_BuildChargeProduction::GetPercentProductionPerCharge, "0x2d7ef40");
    check_get(&Building_CitizenYieldChange::m_YieldChange, &Building_CitizenYieldChange::GetYieldChange, "0x2bf69a0");
    check_get(&Building_CitizenYieldChange::m_YieldTypeHash, &Building_CitizenYieldChange::GetYieldTypeHash, "0x2bf6990");
    check_get(&Building_GreatPersonPoint::m_PointsPerTurn, &Building_GreatPersonPoint::GetPointsPerTurn, "0x21d52b0");
    check_get(&Building_GreatWork::m_GreatWorkSlotTypeHash, &Building_GreatWork::GetGreatWorkSlotTypeHash, "0x2058ff0");
    check_get(&Building_GreatWork::m_NonUniquePersonTourism, &Building_GreatWork::GetNonUniquePersonTourism, "0x2059030");
    check_get(&Building_GreatWork::m_NonUniquePersonYield, &Building_GreatWork::GetNonUniquePersonYield, "0x2059020");
    check_get(&Building_GreatWork::m_NumSlots, &Building_GreatWork::GetNumSlots, "0x2058fe0");
    check_get(&Building_GreatWork::m_ThemingTourismMultiplier, &Building_GreatWork::GetThemingTourismMultiplier, "0x2059050");
    check_get(&Building_GreatWork::m_ThemingYieldMultiplier, &Building_GreatWork::GetThemingYieldMultiplier, "0x2059040");
    check_get(&Building_ResourceCost::m_PerTurnMaintenanceCost, &Building_ResourceCost::GetPerTurnMaintenanceCost, "0x2b74b40");
    check_get(&Building_ResourceCost::m_StartProductionCost, &Building_ResourceCost::GetStartProductionCost, "0x2705cf0");
    check_get(&Building_TourismBomb_XP2::m_TourismBombValue, &Building_TourismBomb_XP2::GetTourismBombValue, "0x2bf3c50");
    check_get(&Building_TourismBomb_XP2::m_BuildingTypeHash, &Building_TourismBomb_XP2::GetTypeHash, "0x22b2620");
    check_get(&Building_YieldChange::m_YieldChange, &Building_YieldChange::GetYieldChange, "0x20dd9c0");
    check_get(&Building_YieldChangeBonusWithPower::m_BuildingTypeHash, &Building_YieldChangeBonusWithPower::GetBuildingTypeHash, "0x289c310");
    check_get(&Building_YieldChangeBonusWithPower::m_YieldChange, &Building_YieldChangeBonusWithPower::GetYieldChange, "0x289c330");
    check_get(&Building_YieldPerEra::m_BuildingTypeHash, &Building_YieldPerEra::GetBuildingTypeHash, "0x289c3a0");
    check_get(&Building_YieldPerEra::m_YieldChange, &Building_YieldPerEra::GetYieldChange, "0x289c3c0");
    check_get(&Building_YieldPerEra::m_YieldTypeHash, &Building_YieldPerEra::GetYieldTypeHash, "0x289c3b0");
    check_set(&CivicPrereq::m_DatabaseRowId, &CivicPrereq::SetDatabaseRowId, "0x2229570");
    check_get(&CivicRandomCost::m_Cost, &CivicRandomCost::GetCost, "0x297ace0");
    check_set(&CivicRandomCost::m_Cost, &CivicRandomCost::SetCost, "0x22297d0");
    check_set(&CivicRandomCost::m_DatabaseRowId, &CivicRandomCost::SetDatabaseRowId, "0x22297c0");
    check_get(&Civic_XP2::m_CivicTypeHash, &Civic_XP2::GetTypeHash, "0x22b6c00");
    check_set(&Civic_XP2::m_DatabaseRowId, &Civic_XP2::SetDatabaseRowId, "0x2229920");
    check_get(&Civilization::m_CivilizationTypeHash, &Civilization::GetCivilizationTypeHash, "0x263d690");
    check_get(&Civilization::m_CollectionIndex, &Civilization::GetCollectionIndex, "0x25e6f70");
    check_get(&Civilization::m_RandomCityNameDepth, &Civilization::GetRandomCityNameDepth, "0x2a02110");
    check_get(&Civilization::m_CivilizationTypeHash, &Civilization::GetTypeHash, "0x1fce710");
    check_get(&CivilizationLevel::m_StartingTilesForCity, &CivilizationLevel::GetStartingTilesForCity, "0x2882d10");
    check_get(&CivilizationLevel::m_CivilizationLevelTypeHash, &CivilizationLevel::GetTypeHash, "0x1fe8360");
    check_get(&CoastalLowland::m_CollectionIndex, &CoastalLowland::GetCollectionIndex, "0x295e880");
    check_get(&CoastalLowland::m_FloodedEventHash, &CoastalLowland::GetFloodedEventHash, "0x2974470");
    check_get(&CoastalLowland::m_SubmergedEventHash, &CoastalLowland::GetSubmergedEventHash, "0x2974480");
    check_get(&CoastalLowland::m_CoastalLowlandTypeHash, &CoastalLowland::GetTypeHash, "0x22b9370");
    check_get(&CommemorationType::m_CollectionIndex, &CommemorationType::GetCollectionIndex, "0x2112850");
    check_get(&CommemorationType::m_CommemorationTypeHash, &CommemorationType::GetTypeHash, "0x22b9e90");
    check_get(&Continent::m_CollectionIndex, &Continent::GetCollectionIndex, "0x295bd10");
    check_get(&Continent::m_ContinentTypeHash, &Continent::GetTypeHash, "0x22bacc0");
    check_get(&DealItem::m_DealItemTypeHash, &DealItem::GetTypeHash, "0x22bb7f0");
    check_get(&Defeat::m_CollectionIndex, &Defeat::GetCollectionIndex, "0x295c750");
    check_get(&Defeat::m_DefeatTypeHash, &Defeat::GetTypeHash, "0x22bc020");
    check_get(&DeforestationEffect::m_CO2PercentModifier, &DeforestationEffect::GetCO2PercentModifier, "0x29743e0");
    check_get(&DeforestationLevel::m_CollectionIndex, &DeforestationLevel::GetCollectionIndex, "0x295e420");
    check_get(&DeforestationLevel::m_DeforestationPointsPerTurn, &DeforestationLevel::GetDeforestationPointsPerTurn, "0x2974510");
    check_get(&DeforestationLevel::m_MaxDeforestationPercent, &DeforestationLevel::GetMaxDeforestationPercent, "0x2974500");
    check_get(&Difficulty::m_CollectionIndex, &Difficulty::GetCollectionIndex, "0x20e9eb0");
    check_get(&Difficulty::m_DifficultyTypeHash, &Difficulty::GetTypeHash, "0x20e9360");
    check_get(&DiplomaticAction::m_CaptureWarmongerPercent, &DiplomaticAction::GetCaptureWarmongerPercent, "0x2ab7460");
    check_get(&DiplomaticAction::m_CollectionIndex, &DiplomaticAction::GetCollectionIndex, "0x2017fb0");
    check_get(&DiplomaticAction::m_Cost, &DiplomaticAction::GetCost, "0x206f950");
    check_get(&DiplomaticAction::m_DenouncementTurnsRequired, &DiplomaticAction::GetDenouncementTurnsRequired, "0x2ab6d60");
    check_get(&DiplomaticAction::m_DiplomaticActionTypeHash, &DiplomaticAction::GetDiplomaticActionTypeHash, "0x208c4f0");
    check_get(&DiplomaticAction::m_Duration, &DiplomaticAction::GetDuration, "0x2ab6dd0");
    check_get(&DiplomaticAction::m_RazeWarmongerPercent, &DiplomaticAction::GetRazeWarmongerPercent, "0x2ab7450");
    check_get(&DiplomaticAction::m_RequiresLeadXEras, &DiplomaticAction::GetRequiresLeadXEras, "0x2ab6d90");
    check_get(&DiplomaticAction::m_DiplomaticActionTypeHash, &DiplomaticAction::GetTypeHash, "0x2018070");
    check_get(&DiplomaticAction::m_WarmongerPercent, &DiplomaticAction::GetWarmongerPercent, "0x2ab7410");
    check_get(&DiplomaticAction_XP1::m_DiplomaticActionTypeHash, &DiplomaticAction_XP1::GetTypeHash, "0x208edf0");
    check_get(&DiplomaticAction_XP2::m_FavorCost, &DiplomaticAction_XP2::GetFavorCost, "0x291cb00");
    check_get(&DiplomaticAction_XP2::m_GrievancesForRefusal, &DiplomaticAction_XP2::GetGrievancesForRefusal, "0x2ab7f00");
    check_get(&DiplomaticAction_XP2::m_GrievancesPerIncursion, &DiplomaticAction_XP2::GetGrievancesPerIncursion, "0x2ab88d0");
    check_get(&DiplomaticAction_XP2::m_PromiseTypeHash, &DiplomaticAction_XP2::GetPromiseTypeHash, "0x291caf0");
    check_get(&DiplomaticAction_XP2::m_RequiredPromiseHash, &DiplomaticAction_XP2::GetRequiredPromiseHash, "0x2ab70d0");
    check_get(&DiplomaticAction_XP2::m_DiplomaticActionTypeHash, &DiplomaticAction_XP2::GetTypeHash, "0x22bf0f0");
    check_get(&DiplomaticVisibilitySource::m_CollectionIndex, &DiplomaticVisibilitySource::GetCollectionIndex, "0x21b6fa0");
    check_get(&DiplomaticVisibilitySource::m_LevelRequired, &DiplomaticVisibilitySource::GetLevelRequired, "0x2ab76b0");
    check_get(&DiplomaticVisibilitySource::m_VisibilitySourceTypeHash, &DiplomaticVisibilitySource::GetTypeHash, "0x21b6f80");
    check_get(&DiplomaticVisibilitySource_XP1::m_VisibilitySourceTypeHash, &DiplomaticVisibilitySource_XP1::GetTypeHash, "0x21b7320");
    check_get(&Discussion::m_CollectionIndex, &Discussion::GetCollectionIndex, "0x2038e00");
    check_get(&Discussion::m_DiscussionTypeHash, &Discussion::GetDiscussionTypeHash, "0x2c4f9d0");
    check_get(&Discussion::m_EmergencyTypeHash, &Discussion::GetEmergencyTypeHash, "0x27ba8c0");
    check_get(&Discussion::m_DiscussionTypeHash, &Discussion::GetTypeHash, "0x20511f0");
    check_get(&District::m_AirSlots, &District::GetAirSlots, "0x2849be0");
    check_get(&District::m_CityStrengthModifier, &District::GetCityStrengthModifier, "0x2921a80");
    check_get(&District::m_CollectionIndex, &District::GetCollectionIndex, "0x1fcccf0");
    check_get(&District::m_Cost, &District::GetCost, "0x2003810");
    check_get(&District::m_CostProgressionModelHash, &District::GetCostProgressionModelHash, "0x2ae42f0");
    check_get(&District::m_CostProgressionParam1, &District::GetCostProgressionParam1, "0x2ae4300");
    check_get(&District::m_DistrictTypeHash, &District::GetDistrictTypeHash, "0x21d56f0");
    check_get(&District::m_Entertainment, &District::GetEntertainment, "0x284bfa0");
    check_get(&District::m_Housing, &District::GetHousing, "0x21d5970");
    check_get(&District::m_Maintenance, &District::GetMaintenance, "0x21d5910");
    check_get(&District::m_MilitaryDomainHash, &District::GetMilitaryDomainHash, "0x200dd20");
    check_get(&District::m_PlunderAmount, &District::GetPlunderAmount, "0x20e08d0");
    check_get(&District::m_PlunderTypeHash, &District::GetPlunderTypeHash, "0x28e0b40");
    check_get(&District::m_DistrictTypeHash, &District::GetTypeHash, "0x1fe5b80");
    check_get(&DistrictReplace::m_CivUniqueDistrictTypeHash, &DistrictReplace::GetCivUniqueDistrictTypeHash, "0x2939440");
    check_get(&DistrictReplace::m_CivUniqueDistrictTypeHash, &DistrictReplace::GetTypeHash, "0x22c52c0");
    check_get(&District_BuildChargeProduction::m_PercentProductionPerCharge, &District_BuildChargeProduction::GetPercentProductionPerCharge, "0x2d93740");
    check_get(&District_CitizenGreatPersonPoint::m_PointsPerTurn, &District_CitizenGreatPersonPoint::GetPointsPerTurn, "0x2b14670");
    check_get(&District_CitizenYieldChange::m_YieldChange, &District_CitizenYieldChange::GetYieldChange, "0x2bf6950");
    check_get(&District_CitizenYieldChange::m_YieldTypeHash, &District_CitizenYieldChange::GetYieldTypeHash, "0x2bf6940");
    check_get(&District_GreatPersonPoint::m_PointsPerTurn, &District_GreatPersonPoint::GetPointsPerTurn, "0x21d5960");
    check_get(&District_XP2::m_AttackRange, &District_XP2::GetAttackRange, "0x2921af0");
    check_get(&District_XP2::m_DistrictTypeHash, &District_XP2::GetDistrictTypeHash, "0x288c610");
    check_get(&District_XP2::m_DistrictTypeHash, &District_XP2::GetTypeHash, "0x21d6dd0");
    check_get(&EmergencyAlliance::m_CollectionIndex, &EmergencyAlliance::GetCollectionIndex, "0x2038de0");
    check_get(&EmergencyAlliance::m_Duration, &EmergencyAlliance::GetDuration, "0x272ebc0");
    check_get(&EmergencyAlliance::m_EmergencyTypeHash, &EmergencyAlliance::GetEmergencyTypeHash, "0x203bb60");
    check_get(&EmergencyAlliance::m_GoalTriggerHash, &EmergencyAlliance::GetGoalTriggerHash, "0x21d6950");
    check_get(&EmergencyAlliance::m_LockoutTime, &EmergencyAlliance::GetLockoutTime, "0x2938c00");
    check_get(&EmergencyAlliance::m_TriggerHash, &EmergencyAlliance::GetTriggerHash, "0x21d6960");
    check_get(&EmergencyAlliance::m_EmergencyTypeHash, &EmergencyAlliance::GetTypeHash, "0x2159930");
    check_get(&EmergencyAlliance_XP2::m_EmergencyTypeHash, &EmergencyAlliance_XP2::GetTypeHash, "0x2053d00");
    check_get(&EmergencyBuff::m_ModifierIDHash, &EmergencyBuff::GetModifierIDHash, "0x2939130");
    check_get(&EmergencyScoreSource::m_EmergencyTypeHash, &EmergencyScoreSource::GetEmergencyTypeHash, "0x21d6100");
    check_get(&EmergencyScoreSource::m_FromBuildingHash, &EmergencyScoreSource::GetFromBuildingHash, "0x29393d0");
    check_get(&EmergencyScoreSource::m_FromDistrictHash, &EmergencyScoreSource::GetFromDistrictHash, "0x2939410");
    check_get(&EmergencyScoreSource::m_FromGreatPersonHash, &EmergencyScoreSource::GetFromGreatPersonHash, "0x29393c0");
    check_get(&EmergencyScoreSource::m_FromProjectHash, &EmergencyScoreSource::GetFromProjectHash, "0x2939310");
    check_get(&EmergencyScoreSource::m_ScoreAmount, &EmergencyScoreSource::GetScoreAmount, "0x2939320");
    check_get(&Era::m_ChronologyIndex, &Era::GetChronologyIndex, "0x20368d0");
    check_get(&Era::m_CollectionIndex, &Era::GetCollectionIndex, "0x2059240");
    check_get(&Era::m_EmbarkedUnitStrength, &Era::GetEmbarkedUnitStrength, "0x2c2c4c0");
    check_get(&Era::m_EraTypeHash, &Era::GetEraTypeHash, "0x24226e0");
    check_get(&Era::m_GreatPersonBaseCost, &Era::GetGreatPersonBaseCost, "0x29d4280");
    check_get(&Era::m_EraTypeHash, &Era::GetTypeHash, "0x21df1a0");
    check_get(&Era::m_WarmongerPoints, &Era::GetWarmongerPoints, "0x28e1270");
    check_get(&Era_XP1::m_LiberatedEnvoys, &Era_XP1::GetLiberatedEnvoys, "0x2b25ae0");
    check_get(&Era_XP1::m_EraTypeHash, &Era_XP1::GetTypeHash, "0x22c91d0");
    check_get(&Era_XP2::m_GrievanceDecayRate, &Era_XP2::GetGrievanceDecayRate, "0x29889e0");
    check_get(&Era_XP2::m_EraTypeHash, &Era_XP2::GetTypeHash, "0x22c9a00");
    check_get(&Feature_AdjacentYield::m_YieldChange, &Feature_AdjacentYield::GetYieldChange, "0x2bf6ad0");
    check_get(&Feature_Floodplain::m_FeatureTypeHash, &Feature_Floodplain::GetTypeHash, "0x22cbc40");
    check_get(&Feature_Remove::m_Yield, &Feature_Remove::GetYield, "0x21d67c0");
    check_get(&Feature_XP2::m_FeatureTypeHash, &Feature_XP2::GetTypeHash, "0x21d6c60");
    check_get(&Feature_YieldChange::m_FeatureTypeHash, &Feature_YieldChange::GetFeatureTypeHash, "0x2bf6a40");
    check_get(&Feature_YieldChange::m_YieldChange, &Feature_YieldChange::GetYieldChange, "0x21d6750");
    check_get(&Feature_YieldChange::m_YieldTypeHash, &Feature_YieldChange::GetYieldTypeHash, "0x2bf6a50");
    check_get(&GameSpeed_Duration::m_NumberOfTurnsOnStandard, &GameSpeed_Duration::GetNumberOfTurnsOnStandard, "0x2be5a00");
    check_get(&GameSpeed_Duration::m_NumberOfTurnsScaled, &GameSpeed_Duration::GetNumberOfTurnsScaled, "0x2be5a10");
    check_get(&GameSpeed_Scaling::m_DefaultCostMultiplier, &GameSpeed_Scaling::GetDefaultCostMultiplier, "0x2be5a20");
    check_get(&GameSpeed_Scaling::m_ScalingTypeHash, &GameSpeed_Scaling::GetScalingTypeHash, "0x2be59c0");
    check_get(&GameSpeed_Turn::m_MonthIncrement, &GameSpeed_Turn::GetMonthIncrement, "0x2965230");
    check_get(&GameSpeed_Turn::m_TurnsPerIncrement, &GameSpeed_Turn::GetTurnsPerIncrement, "0x26679a0");
    check_get(&GoodyHut::m_CollectionIndex, &GoodyHut::GetCollectionIndex, "0x2b07e30");
    check_get(&GoodyHut::m_GoodyHutTypeHash, &GoodyHut::GetTypeHash, "0x22cf940");
    check_get(&GoodyHut::m_Weight, &GoodyHut::GetWeight, "0x2b07a20");
    check_get(&GoodyHutSubType::m_CollectionIndex, &GoodyHutSubType::GetCollectionIndex, "0x2b07c90");
    check_get(&GoodyHutSubType::m_Heal, &GoodyHutSubType::GetHeal, "0x2b07bb0");
    check_get(&GoodyHutSubType::m_SubTypeGoodyHutHash, &GoodyHutSubType::GetSubTypeGoodyHutHash, "0x2b07c50");
    check_get(&GoodyHutSubType::m_Turn, &GoodyHutSubType::GetTurn, "0x2b07b70");
    check_get(&GoodyHutSubType::m_SubTypeGoodyHutHash, &GoodyHutSubType::GetTypeHash, "0x22d0170");
    check_get(&GoodyHutSubType::m_Weight, &GoodyHutSubType::GetWeight, "0x2b07a70");
    check_get(&GoodyHutSubType_XP2::m_SubTypeGoodyHutHash, &GoodyHutSubType_XP2::GetTypeHash, "0x22d09a0");
    check_get(&GovernmentBonusName::m_CollectionIndex, &GovernmentBonusName::GetCollectionIndex, "0x295c9c0");
    check_get(&GovernmentBonusName::m_GovernmentBonusTypeHash, &GovernmentBonusName::GetTypeHash, "0x22d2d30");
    check_get(&GovernmentSlot::m_CollectionIndex, &GovernmentSlot::GetCollectionIndex, "0x2036810");
    check_get(&GovernmentSlot::m_GovernmentSlotTypeHash, &GovernmentSlot::GetTypeHash, "0x203c3e0");
    check_get(&GovernmentTier::m_CollectionIndex, &GovernmentTier::GetCollectionIndex, "0x2a80930");
    check_get(&GovernmentTier::m_Sorting, &GovernmentTier::GetSorting, "0x285fc50");
    check_get(&GovernmentTier::m_TierTypeHash, &GovernmentTier::GetTierTypeHash, "0x2849d00");
    check_get(&GovernmentTier::m_TierTypeHash, &GovernmentTier::GetTypeHash, "0x22d3d70");
    check_get(&Government_SlotCount::m_NumSlots, &Government_SlotCount::GetNumSlots, "0x21d5ba0");
    check_get(&Government_XP2::m_Favor, &Government_XP2::GetFavor, "0x21d5bf0");
    check_get(&Government_XP2::m_GovernmentTypeHash, &Government_XP2::GetTypeHash, "0x21d6fc0");
    check_get(&GovernorPromotion::m_CollectionIndex, &GovernorPromotion::GetCollectionIndex, "0x2119360");
    check_get(&GovernorPromotion::m_GovernorPromotionTypeHash, &GovernorPromotion::GetTypeHash, "0x21195c0");
    check_get(&GovernorPromotionCondition::m_GovernorPromotionTypeHash, &GovernorPromotionCondition::GetGovernorPromotionTypeHash, "0x2b0d940");
    check_get(&GovernorReplace::m_CollectionIndex, &GovernorReplace::GetCollectionIndex, "0x2b0d5c0");
    check_get(&Governor_XP2::m_GovernorTypeHash, &Governor_XP2::GetTypeHash, "0x22d4db0");
    check_get(&GreatPersonClass::m_CollectionIndex, &GreatPersonClass::GetCollectionIndex, "0x20a1080");
    check_get(&GreatPersonClass::m_GreatPersonClassTypeHash, &GreatPersonClass::GetGreatPersonClassTypeHash, "0x29393b0");
    check_get(&GreatPersonClass::m_GreatPersonClassTypeHash, &GreatPersonClass::GetTypeHash, "0x20e2d20");
    check_get(&GreatPersonClass::m_UnitTypeHash, &GreatPersonClass::GetUnitTypeHash, "0x2429d60");
    check_get(&GreatPersonIndividual::m_ActionCharges, &GreatPersonIndividual::GetActionCharges, "0x29d3d80");
    check_get(&GreatPersonIndividual::m_ActionRequiresMilitaryUnitDomainHash, &GreatPersonIndividual::GetActionRequiresMilitaryUnitDomainHash, "0x242fa50");
    check_get(&GreatPersonIndividual::m_ActionRequiresUnitMilitaryFormationHash, &GreatPersonIndividual::GetActionRequiresUnitMilitaryFormationHash, "0x29d3f60");
    check_get(&GreatPersonIndividual::m_CollectionIndex, &GreatPersonIndividual::GetCollectionIndex, "0x20591d0");
    check_get(&GreatPersonIndividual::m_GreatPersonIndividualTypeHash, &GreatPersonIndividual::GetGreatPersonIndividualTypeHash, "0x297abc0");
    check_get(&GreatPersonIndividual::m_GreatPersonIndividualTypeHash, &GreatPersonIndividual::GetTypeHash, "0x22d8540");
    check_get(&GreatWork::m_CollectionIndex, &GreatWork::GetCollectionIndex, "0x264cd10");
    check_get(&GreatWork::m_GreatWorkObjectTypeHash, &GreatWork::GetGreatWorkObjectTypeHash, "0x264cd00");
    check_get(&GreatWork::m_GreatWorkTypeHash, &GreatWork::GetGreatWorkTypeHash, "0x297aa30");
    check_get(&GreatWork::m_Tourism, &GreatWork::GetTourism, "0x2059310");
    check_get(&GreatWork::m_GreatWorkTypeHash, &GreatWork::GetTypeHash, "0x22d8d70");
    check_get(&GreatWorkObjectType::m_CollectionIndex, &GreatWorkObjectType::GetCollectionIndex, "0x203b950");
    check_get(&GreatWorkObjectType::m_GreatWorkObjectTypeHash, &GreatWorkObjectType::GetGreatWorkObjectTypeHash, "0x2c60410");
    check_get(&GreatWorkObjectType::m_GreatWorkObjectTypeHash, &GreatWorkObjectType::GetTypeHash, "0x203be90");
    check_get(&GreatWorkSlotType::m_CollectionIndex, &GreatWorkSlotType::GetCollectionIndex, "0x205ae00");
    check_get(&GreatWorkSlotType::m_GreatWorkSlotTypeHash, &GreatWorkSlotType::GetTypeHash, "0x22db710");
    check_get(&GreatWork_MODE::m_RequiredGovernorHash, &GreatWork_MODE::GetRequiredGovernorHash, "0x297aa40");
    check_get(&GreatWork_MODE::m_GreatWorkTypeHash, &GreatWork_MODE::GetTypeHash, "0x22d9dd0");
    check_get(&GreatWork_ValidSubType::m_GreatWorkObjectTypeHash, &GreatWork_ValidSubType::GetGreatWorkObjectTypeHash, "0x297abe0");
    check_get(&GreatWork_ValidSubType::m_GreatWorkSlotTypeHash, &GreatWork_ValidSubType::GetGreatWorkSlotTypeHash, "0x297abd0");
    check_get(&GreatWork_YieldChange::m_YieldChange, &GreatWork_YieldChange::GetYieldChange, "0x20592f0");
    check_get(&Happiness::m_CollectionIndex, &Happiness::GetCollectionIndex, "0x2473d90");
    check_get(&Happiness::m_HappinessTypeHash, &Happiness::GetTypeHash, "0x22dbf40");
    check_get(&Happiness_XP1::m_IdentityPerTurnChange, &Happiness_XP1::GetIdentityPerTurnChange, "0x2be5940");
    check_get(&Happiness_XP1::m_HappinessTypeHash, &Happiness_XP1::GetTypeHash, "0x22dc770");
    check_get(&Improvement::m_CollectionIndex, &Improvement::GetCollectionIndex, "0x1fccd10");
    check_get(&Improvement::m_DefenseModifier, &Improvement::GetDefenseModifier, "0x21d5e80");
    check_get(&Improvement::m_DomainHash, &Improvement::GetDomainHash, "0x2a3e060");
    check_get(&Improvement::m_GrantFortification, &Improvement::GetGrantFortification, "0x21d5e90");
    check_get(&Improvement::m_ImprovementTypeHash, &Improvement::GetImprovementTypeHash, "0x1fe5b50");
    check_get(&Improvement::m_MovementChange, &Improvement::GetMovementChange, "0x2bcad80");
    check_get(&Improvement::m_PlunderAmount, &Improvement::GetPlunderAmount, "0x20e09a0");
    check_get(&Improvement::m_PlunderTypeHash, &Improvement::GetPlunderTypeHash, "0x28e0b50");
    check_get(&Improvement::m_ReligiousUnitHealRate, &Improvement::GetReligiousUnitHealRate, "0x2bf5620");
    check_get(&Improvement::m_RequiresRiver, &Improvement::GetRequiresRiver, "0x2a3e010");
    check_get(&Improvement::m_ImprovementTypeHash, &Improvement::GetTypeHash, "0x1ffbfc0");
    check_get(&Improvement::m_ValidAdjacentTerrainAmount, &Improvement::GetValidAdjacentTerrainAmount, "0x2a3e470");
    check_get(&Improvement::m_YieldFromAppealHash, &Improvement::GetYieldFromAppealHash, "0x2bf6a60");
    check_get(&Improvement::m_YieldFromAppealPercent, &Improvement::GetYieldFromAppealPercent, "0x21d5e20");
    check_get(&Improvement_BonusYieldChange::m_BonusYieldChange, &Improvement_BonusYieldChange::GetBonusYieldChange, "0x2a41510");
    check_get(&Improvement_MODE::m_ImprovementTypeHash, &Improvement_MODE::GetTypeHash, "0x22deee0");
    check_get(&Improvement_Tourism::m_TourismSourceHash, &Improvement_Tourism::GetTourismSourceHash, "0x21d5e60");
    check_get(&Improvement_Tourism::m_ImprovementTypeHash, &Improvement_Tourism::GetTypeHash, "0x22df710");
    check_get(&Improvement_ValidAdjacentResource::m_CollectionIndex, &Improvement_ValidAdjacentResource::GetCollectionIndex, "0x2a3e430");
    check_get(&Improvement_ValidFeature::m_CollectionIndex, &Improvement_ValidFeature::GetCollectionIndex, "0x2a3e4f0");
    check_get(&Improvement_ValidTerrain::m_CollectionIndex, &Improvement_ValidTerrain::GetCollectionIndex, "0x2a3e170");
    check_get(&Improvement_YieldChange::m_YieldChange, &Improvement_YieldChange::GetYieldChange, "0x21d5da0");
    check_get(&Improvement_YieldsOutsideTerritory::m_ImprovementTypeHash, &Improvement_YieldsOutsideTerritory::GetImprovementTypeHash, "0x289c440");
    check_get(&Leader::m_CollectionIndex, &Leader::GetCollectionIndex, "0x2104030");
    check_get(&Leader::m_LeaderTypeHash, &Leader::GetLeaderTypeHash, "0x2426500");
    check_get(&Leader::m_LeaderTypeHash, &Leader::GetTypeHash, "0x22e2790");
    check_get(&Leader_XP2::m_LeaderTypeHash, &Leader_XP2::GetTypeHash, "0x22e2fc0");
    check_get(&LoyaltyLevel::m_CollectionIndex, &LoyaltyLevel::GetCollectionIndex, "0x2878f60");
    check_get(&LoyaltyLevel::m_LoyaltyMax, &LoyaltyLevel::GetLoyaltyMax, "0x2878f40");
    check_get(&LoyaltyLevel::m_LoyaltyMin, &LoyaltyLevel::GetLoyaltyMin, "0x2878f50");
    check_get(&MajorStartingUnit::m_DistrictHash, &MajorStartingUnit::GetDistrictHash, "0x2b2c370");
    check_get(&MajorStartingUnit::m_Quantity, &MajorStartingUnit::GetQuantity, "0x2b2c330");
    check_get(&Map::m_CollectionIndex, &Map::GetCollectionIndex, "0x295bcd0");
    check_get(&Map::m_Continents, &Map::GetContinents, "0x2d199c0");
    check_get(&Map::m_GridHeight, &Map::GetGridHeight, "0x2974ba0");
    check_get(&Map::m_GridWidth, &Map::GetGridWidth, "0x2974b90");
    check_get(&Map::m_MapSizeTypeHash, &Map::GetMapSizeTypeHash, "0x2973e20");
    check_get(&Map::m_MapSizeTypeHash, &Map::GetTypeHash, "0x22e4620");
    check_get(&Map_XP2::m_CO2For1DegreeTempRise, &Map_XP2::GetCO2For1DegreeTempRise, "0x2973e30");
    check_get(&Map_XP2::m_DesertPlotCountToLabel, &Map_XP2::GetDesertPlotCountToLabel, "0x2df27e0");
    check_get(&Map_XP2::m_LakePlotCountToLabel, &Map_XP2::GetLakePlotCountToLabel, "0x2df2840");
    check_get(&Map_XP2::m_MountainPlotCountToLabel, &Map_XP2::GetMountainPlotCountToLabel, "0x2df2780");
    check_get(&Map_XP2::m_OceanPlotCountToLabel, &Map_XP2::GetOceanPlotCountToLabel, "0x2df29b0");
    check_get(&Map_XP2::m_SeaPlotCountToLabel, &Map_XP2::GetSeaPlotCountToLabel, "0x2df2920");
    check_get(&Map_XP2::m_MapSizeTypeHash, &Map_XP2::GetTypeHash, "0x22e5150");
    check_get(&MinorCivBonus::m_CollectionIndex, &MinorCivBonus::GetCollectionIndex, "0x20e9ef0");
    check_get(&MinorCivBonus::m_MinorCivBonusTypeHash, &MinorCivBonus::GetMinorCivBonusTypeHash, "0x2c607a0");
    check_get(&MinorCivBonus::m_MinorCivBonusTypeHash, &MinorCivBonus::GetTypeHash, "0x20e95c0");
    check_get(&Moment::m_MomentTypeHash, &Moment::GetTypeHash, "0x22e69c0");
    check_get(&NamedDesert::m_CollectionIndex, &NamedDesert::GetCollectionIndex, "0x295d8f0");
    check_get(&NamedDesert::m_NamedDesertTypeHash, &NamedDesert::GetTypeHash, "0x22e9380");
    check_get(&NamedLake::m_CollectionIndex, &NamedLake::GetCollectionIndex, "0x2df2cf0");
    check_get(&NamedLake::m_NamedLakeTypeHash, &NamedLake::GetTypeHash, "0x22e9eb0");
    check_get(&NamedMountain::m_CollectionIndex, &NamedMountain::GetCollectionIndex, "0x295db10");
    check_get(&NamedMountain::m_NamedMountainTypeHash, &NamedMountain::GetTypeHash, "0x22ea9e0");
    check_get(&NamedOcean::m_CollectionIndex, &NamedOcean::GetCollectionIndex, "0x2df2e30");
    check_get(&NamedOcean::m_NamedOceanTypeHash, &NamedOcean::GetTypeHash, "0x22eb510");
    check_get(&NamedRiver::m_CollectionIndex, &NamedRiver::GetCollectionIndex, "0x295dd30");
    check_get(&NamedRiver::m_NamedRiverTypeHash, &NamedRiver::GetTypeHash, "0x22ec040");
    check_get(&NamedSea::m_CollectionIndex, &NamedSea::GetCollectionIndex, "0x2df2f70");
    check_get(&NamedSea::m_NamedSeaTypeHash, &NamedSea::GetTypeHash, "0x22ecb70");
    check_get(&NamedVolcano::m_CollectionIndex, &NamedVolcano::GetCollectionIndex, "0x2907600");
    check_get(&NamedVolcano::m_NamedVolcanoTypeHash, &NamedVolcano::GetTypeHash, "0x22ed6a0");
    check_get(&Notification::m_GroupTypeHash, &Notification::GetGroupTypeHash, "0x2d2e7d0");
    check_get(&Notification::m_SeverityTypeHash, &Notification::GetSeverityTypeHash, "0x2d2e790");
    check_get(&Notification::m_NotificationTypeHash, &Notification::GetTypeHash, "0x22eea00");
    check_get(&Policy::m_CollectionIndex, &Policy::GetCollectionIndex, "0x20364d0");
    check_get(&Policy::m_PolicyTypeHash, &Policy::GetPolicyTypeHash, "0x21d5fb0");
    check_get(&Policy::m_PolicyTypeHash, &Policy::GetTypeHash, "0x2036890");
    check_get(&Policy_XP1::m_PolicyTypeHash, &Policy_XP1::GetTypeHash, "0x203ec10");
    check_get(&PrevailingWind::m_MaximumLatitude, &PrevailingWind::GetMaximumLatitude, "0x2974820");
    check_get(&PrevailingWind::m_MinimumLatitude, &PrevailingWind::GetMinimumLatitude, "0x2974810");
    check_get(&PrevailingWind::m_Weight, &PrevailingWind::GetWeight, "0x2974830");
    check_get(&ProjectPrereq::m_MinimumPlayerInstances, &ProjectPrereq::GetMinimumPlayerInstances, "0x285fd60");
    check_get(&Project_BuildingCost::m_ProjectTypeHash, &Project_BuildingCost::GetProjectTypeHash, "0x285fd90");
    check_get(&Project_GreatPersonPoint::m_PointProgressionModelHash, &Project_GreatPersonPoint::GetPointProgressionModelHash, "0x2b148a0");
    check_get(&Project_GreatPersonPoint::m_PointProgressionParam1, &Project_GreatPersonPoint::GetPointProgressionParam1, "0x21d60d0");
    check_get(&Project_GreatPersonPoint::m_Points, &Project_GreatPersonPoint::GetPoints, "0x21d60c0");
    check_get(&Project_MODE::m_ResourceTypeHash, &Project_MODE::GetResourceTypeHash, "0x285fe30");
    check_get(&Project_MODE::m_ProjectTypeHash, &Project_MODE::GetTypeHash, "0x22f2490");
    check_get(&Project_ResourceCost::m_StartProductionCost, &Project_ResourceCost::GetStartProductionCost, "0x285f6b0");
    check_get(&Project_XP1::m_ProjectTypeHash, &Project_XP1::GetTypeHash, "0x21d72d0");
    check_get(&Project_XP2::m_ReligiousPressureModifier, &Project_XP2::GetReligiousPressureModifier, "0x28c5370");
    check_get(&Project_XP2::m_RequiredPowerWhileActive, &Project_XP2::GetRequiredPowerWhileActive, "0x28c0370");
    check_get(&Project_XP2::m_ProjectTypeHash, &Project_XP2::GetTypeHash, "0x1fe84f0");
    check_get(&Project_YieldConversion::m_PercentOfProductionRate, &Project_YieldConversion::GetPercentOfProductionRate, "0x285f790");
    check_get(&PseudoYield::m_CollectionIndex, &PseudoYield::GetCollectionIndex, "0x1fe4ca0");
    check_get(&PseudoYield::m_PseudoYieldTypeHash, &PseudoYield::GetTypeHash, "0x1ff8340");
    check_get(&Quest::m_CollectionIndex, &Quest::GetCollectionIndex, "0x295ce10");
    check_get(&Quest::m_QuestTypeHash, &Quest::GetTypeHash, "0x22f5e70");
    check_get(&RandomAgenda::m_AgendaTypeHash, &RandomAgenda::GetAgendaTypeHash, "0x29fbbe0");
    check_get(&RandomAgenda::m_CollectionIndex, &RandomAgenda::GetCollectionIndex, "0x29fbce0");
    check_get(&RandomAgenda::m_GameLimit, &RandomAgenda::GetGameLimit, "0x29fbb60");
    check_get(&RandomAgendaForCivic::m_NumAgendas, &RandomAgendaForCivic::GetNumAgendas, "0x2b02770");
    check_get(&RandomAgendaInEra::m_NumAgendas, &RandomAgendaInEra::GetNumAgendas, "0x29fba20");
    check_get(&RandomAgenda_XP2::m_AgendaTypeHash, &RandomAgenda_XP2::GetTypeHash, "0x22f6ed0");
    check_get(&RandomEvent::m_ChanceIncreasePerDegree, &RandomEvent::GetChanceIncreasePerDegree, "0x29746e0");
    check_get(&RandomEvent::m_ClimateChangePoints, &RandomEvent::GetClimateChangePoints, "0x2974410");
    check_get(&RandomEvent::m_CollectionIndex, &RandomEvent::GetCollectionIndex, "0x2602650");
    check_get(&RandomEvent::m_Duration, &RandomEvent::GetDuration, "0x2973d40");
    check_get(&RandomEvent::m_EffectOperatorTypeHash, &RandomEvent::GetEffectOperatorTypeHash, "0x2752700");
    check_get(&RandomEvent::m_FertilityRemovalChance, &RandomEvent::GetFertilityRemovalChance, "0x29745c0");
    check_get(&RandomEvent::m_Hexes, &RandomEvent::GetHexes, "0x2973fd0");
    check_get(&RandomEvent::m_IceLoss, &RandomEvent::GetIceLoss, "0x2974440");
    check_get(&RandomEvent::m_MinTurnAtRisk, &RandomEvent::GetMinTurnAtRisk, "0x2752710");
    check_get(&RandomEvent::m_MitigatedYieldReduction, &RandomEvent::GetMitigatedYieldReduction, "0x2dea200");
    check_get(&RandomEvent::m_Movement, &RandomEvent::GetMovement, "0x2974790");
    check_get(&RandomEvent::m_RandomEventTypeHash, &RandomEvent::GetRandomEventTypeHash, "0x2974660");
    check_get(&RandomEvent::m_Severity, &RandomEvent::GetSeverity, "0x2752720");
    check_get(&RandomEvent::m_Spacing, &RandomEvent::GetSpacing, "0x2974940");
    check_get(&RandomEvent::m_RandomEventTypeHash, &RandomEvent::GetTypeHash, "0x22f8d60");
    check_get(&RandomEvent_Damage::m_CollectionIndex, &RandomEvent_Damage::GetCollectionIndex, "0x2974aa0");
    check_get(&RandomEvent_Damage::m_DamageTypeHash, &RandomEvent_Damage::GetDamageTypeHash, "0x2a133e0");
    check_get(&RandomEvent_Damage::m_ExtraRangePercentage, &RandomEvent_Damage::GetExtraRangePercentage, "0x2dd94d0");
    check_get(&RandomEvent_Damage::m_FalloutDuration, &RandomEvent_Damage::GetFalloutDuration, "0x2a134a0");
    check_get(&RandomEvent_Damage::m_MaxHP, &RandomEvent_Damage::GetMaxHP, "0x2a13430");
    check_get(&RandomEvent_Damage::m_MinHP, &RandomEvent_Damage::GetMinHP, "0x2a13420");
    check_get(&RandomEvent_Damage::m_Percentage, &RandomEvent_Damage::GetPercentage, "0x2974a70");
    check_get(&RandomEvent_Damage::m_RandomEventTypeHash, &RandomEvent_Damage::GetRandomEventTypeHash, "0x2a13410");
    check_get(&RandomEvent_DamagedUnit::m_RandomEventTypeHash, &RandomEvent_DamagedUnit::GetRandomEventTypeHash, "0x2a13960");
    check_get(&RandomEvent_DamagedUnit::m_UnitTypeHash, &RandomEvent_DamagedUnit::GetUnitTypeHash, "0x2a13950");
    check_get(&RandomEvent_Feature::m_FeatureTypeHash, &RandomEvent_Feature::GetFeatureTypeHash, "0x29749e0");
    check_get(&RandomEvent_Feature::m_RandomEventTypeHash, &RandomEvent_Feature::GetRandomEventTypeHash, "0x29749d0");
    check_get(&RandomEvent_Frequency::m_RealismSettingTypeHash, &RandomEvent_Frequency::GetRealismSettingTypeHash, "0x29aaba0");
    check_get(&RandomEvent_ImprovementPlacement::m_ImprovementTypeHash, &RandomEvent_ImprovementPlacement::GetImprovementTypeHash, "0x2974e50");
    check_get(&RandomEvent_ImprovementPlacement::m_RandomEventTypeHash, &RandomEvent_ImprovementPlacement::GetRandomEventTypeHash, "0x2974e40");
    check_get(&RandomEvent_Notification::m_CollectionIndex, &RandomEvent_Notification::GetCollectionIndex, "0x2974d00");
    check_get(&RandomEvent_Notification::m_NotificationTypeHash, &RandomEvent_Notification::GetNotificationTypeHash, "0x2974fb0");
    check_get(&RandomEvent_Notification::m_RandomEventTypeHash, &RandomEvent_Notification::GetRandomEventTypeHash, "0x2974c80");
    check_get(&RandomEvent_PillagedBuilding::m_BuildingTypeHash, &RandomEvent_PillagedBuilding::GetBuildingTypeHash, "0x2a13910");
    check_get(&RandomEvent_PillagedBuilding::m_RandomEventTypeHash, &RandomEvent_PillagedBuilding::GetRandomEventTypeHash, "0x2a13920");
    check_get(&RandomEvent_PillagedDistrict::m_DistrictTypeHash, &RandomEvent_PillagedDistrict::GetDistrictTypeHash, "0x2a138e0");
    check_get(&RandomEvent_PillagedDistrict::m_RandomEventTypeHash, &RandomEvent_PillagedDistrict::GetRandomEventTypeHash, "0x2a138d0");
    check_get(&RandomEvent_Terrain::m_TerrainTypeHash, &RandomEvent_Terrain::GetTerrainTypeHash, "0x2974990");
    check_get(&RandomEvent_Yield::m_Amount, &RandomEvent_Yield::GetAmount, "0x2974b20");
    check_get(&RandomEvent_Yield::m_FeatureTypeHash, &RandomEvent_Yield::GetFeatureTypeHash, "0x2974e00");
    check_get(&RandomEvent_Yield::m_Percentage, &RandomEvent_Yield::GetPercentage, "0x2974b00");
    check_get(&RandomEvent_Yield::m_YieldTypeHash, &RandomEvent_Yield::GetYieldTypeHash, "0x2974b10");
    check_get(&RealismSetting::m_ClimateChangePoints, &RealismSetting::GetClimateChangePoints, "0x2973da0");
    check_get(&RealismSetting::m_CollectionIndex, &RealismSetting::GetCollectionIndex, "0x295df90");
    check_get(&RealismSetting::m_PercentVolcanoesActive, &RealismSetting::GetPercentVolcanoesActive, "0x2a13740");
    check_get(&RealismSetting::m_RealismSettingTypeHash, &RealismSetting::GetTypeHash, "0x22fb690");
    check_get(&Religion::m_CollectionIndex, &Religion::GetCollectionIndex, "0x217a490");
    check_get(&Religion::m_ReligionTypeHash, &Religion::GetReligionTypeHash, "0x2907750");
    check_get(&Religion::m_ReligionTypeHash, &Religion::GetTypeHash, "0x217a740");
    check_get(&ResolutionEffect::m_WhichEffect, &ResolutionEffect::GetWhichEffect, "0x242c490");
    check_get(&ResourceIndustry::m_ResourceTypeHash, &ResourceIndustry::GetTypeHash, "0x2300770");
    check_get(&Resource_Condition::m_ResourceTypeHash, &Resource_Condition::GetResourceTypeHash, "0x2b74840");
    check_get(&Resource_Harvest::m_Amount, &Resource_Harvest::GetAmount, "0x21d6800");
    check_get(&Resource_Harvest::m_YieldTypeHash, &Resource_Harvest::GetYieldTypeHash, "0x2bcd370");
    check_get(&Resource_YieldChange::m_YieldChange, &Resource_YieldChange::GetYieldChange, "0x21d6850");
    check_get(&ScoringCategory::m_CollectionIndex, &ScoringCategory::GetCollectionIndex, "0x2b7c570");
    check_get(&StartEra_XP2::m_DiploVP, &StartEra_XP2::GetDiploVP, "0x2b2c3b0");
    check_get(&StartEra_XP2::m_EraTypeHash, &StartEra_XP2::GetTypeHash, "0x2307350");
    check_get(&TargetType::m_CollectionIndex, &TargetType::GetCollectionIndex, "0x2169a20");
    check_get(&TargetType::m_TargetTypeHash, &TargetType::GetTypeHash, "0x2169c40");
    check_set(&TechnologyPrereq::m_DatabaseRowId, &TechnologyPrereq::SetDatabaseRowId, "0x2271b00");
    check_get(&TechnologyRandomCost::m_Cost, &TechnologyRandomCost::GetCost, "0x2a2e570");
    check_set(&TechnologyRandomCost::m_Cost, &TechnologyRandomCost::SetCost, "0x2271d60");
    check_set(&TechnologyRandomCost::m_DatabaseRowId, &TechnologyRandomCost::SetDatabaseRowId, "0x2271d50");
    check_get(&Technology_XP2::m_TechnologyTypeHash, &Technology_XP2::GetTypeHash, "0x230abb0");
    check_set(&Technology_XP2::m_DatabaseRowId, &Technology_XP2::SetDatabaseRowId, "0x2271eb0");
    check_get(&TerrainClass::m_CollectionIndex, &TerrainClass::GetCollectionIndex, "0x295bb20");
    check_get(&TerrainClass::m_TerrainClassTypeHash, &TerrainClass::GetTerrainClassTypeHash, "0x24272a0");
    check_get(&TerrainClass::m_TerrainClassTypeHash, &TerrainClass::GetTypeHash, "0x230c4f0");
    check_get(&Terrain_YieldChange::m_TerrainTypeHash, &Terrain_YieldChange::GetTerrainTypeHash, "0x2bf69e0");
    check_get(&Terrain_YieldChange::m_YieldChange, &Terrain_YieldChange::GetYieldChange, "0x2bf6a10");
    check_get(&Terrain_YieldChange::m_YieldTypeHash, &Terrain_YieldChange::GetYieldTypeHash, "0x2bf69f0");
    check_get(&Trait::m_TraitTypeHash, &Trait::GetTraitTypeHash, "0x263d670");
    check_get(&Trait::m_TraitTypeHash, &Trait::GetTypeHash, "0x230cd20");
    check_get(&Unit::m_AirSlots, &Unit::GetAirSlots, "0x2c2c580");
    check_get(&Unit::m_AntiAirCombat, &Unit::GetAntiAirCombat, "0x21c1010");
    check_get(&Unit::m_BaseSightRange, &Unit::GetBaseSightRange, "0x2c2c110");
    check_get(&Unit::m_Bombard, &Unit::GetBombard, "0x1fe4c30");
    check_get(&Unit::m_CollectionIndex, &Unit::GetCollectionIndex, "0x1fcccb0");
    check_get(&Unit::m_Combat, &Unit::GetCombat, "0x1fe4c20");
    check_get(&Unit::m_Cost, &Unit::GetCost, "0x20037d0");
    check_get(&Unit::m_CostProgressionModelHash, &Unit::GetCostProgressionModelHash, "0x2baaa30");
    check_get(&Unit::m_CostProgressionParam1, &Unit::GetCostProgressionParam1, "0x2baaa40");
    check_get(&Unit::m_DisasterCharges, &Unit::GetDisasterCharges, "0x2c2c120");
    check_get(&Unit::m_DomainHash, &Unit::GetDomainHash, "0x1fe5870");
    check_get(&Unit::m_FormationClassHash, &Unit::GetFormationClassHash, "0x2429d80");
    check_get(&Unit::m_Maintenance, &Unit::GetMaintenance, "0x20a8e30");
    check_get(&Unit::m_NumRandomChoices, &Unit::GetNumRandomChoices, "0x2baa480");
    check_get(&Unit::m_ParkCharges, &Unit::GetParkCharges, "0x203b6f0");
    check_get(&Unit::m_PromotionClassHash, &Unit::GetPromotionClassHash, "0x242d1e0");
    check_get(&Unit::m_Range, &Unit::GetRange, "0x21c1000");
    check_get(&Unit::m_RangedCombat, &Unit::GetRangedCombat, "0x1fe56b0");
    check_get(&Unit::m_ReligionEvictPercent, &Unit::GetReligionEvictPercent, "0x21d6420");
    check_get(&Unit::m_ReligiousHealCharges, &Unit::GetReligiousHealCharges, "0x21d63f0");
    check_get(&Unit::m_ReligiousStrength, &Unit::GetReligiousStrength, "0x2179f40");
    check_get(&Unit::m_SpreadCharges, &Unit::GetSpreadCharges, "0x21d63e0");
    check_get(&Unit::m_UnitTypeHash, &Unit::GetTypeHash, "0x1fe52c0");
    check_get(&Unit::m_UnitTypeHash, &Unit::GetUnitTypeHash, "0x1fe5a70");
    check_get(&UnitAbility::m_CollectionIndex, &UnitAbility::GetCollectionIndex, "0x20e3340");
    check_get(&UnitAbility::m_UnitAbilityTypeHash, &UnitAbility::GetTypeHash, "0x2312290");
    check_get(&UnitCommand::m_MaxEra, &UnitCommand::GetMaxEra, "0x2d92740");
    check_get(&UnitCommand::m_CommandTypeHash, &UnitCommand::GetTypeHash, "0x2313bd0");
    check_get(&UnitOperation_XP2::m_OperationTypeHash, &UnitOperation_XP2::GetOperationTypeHash, "0x2c2c240");
    check_get(&UnitPromotion::m_CollectionIndex, &UnitPromotion::GetCollectionIndex, "0x20b44c0");
    check_get(&UnitPromotion::m_PromotionClassHash, &UnitPromotion::GetPromotionClassHash, "0x2bab250");
    check_get(&UnitPromotion::m_UnitPromotionTypeHash, &UnitPromotion::GetTypeHash, "0x2315440");
    check_get(&UnitPromotionClass::m_CollectionIndex, &UnitPromotionClass::GetCollectionIndex, "0x20a1160");
    check_get(&UnitPromotionClass::m_PromotionClassTypeHash, &UnitPromotionClass::GetPromotionClassTypeHash, "0x2c5fcb0");
    check_get(&UnitPromotionClass::m_PromotionClassTypeHash, &UnitPromotionClass::GetTypeHash, "0x20e9c50");
    check_get(&UnitRetreat_XP1::m_BuildingTypeHash, &UnitRetreat_XP1::GetBuildingTypeHash, "0x28e13b0");
    check_get(&UnitRetreat_XP1::m_ImprovementTypeHash, &UnitRetreat_XP1::GetImprovementTypeHash, "0x28e1410");
    check_get(&UnitRetreat_XP1::m_UnitTypeHash, &UnitRetreat_XP1::GetUnitTypeHash, "0x28e05a0");
    check_get(&Unit_BuildingPrereq::m_NumSupported, &Unit_BuildingPrereq::GetNumSupported, "0x2869270");
    check_get(&Unit_MODE::m_ActionCharges, &Unit_MODE::GetActionCharges, "0x21d64a0");
    check_get(&Unit_MODE::m_UnitTypeHash, &Unit_MODE::GetTypeHash, "0x21d7440");
    check_get(&Unit_RebellionTag::m_NumCreated, &Unit_RebellionTag::GetNumCreated, "0x2879360");
    check_get(&Unit_RebellionTag::m_RebellionLevel, &Unit_RebellionTag::GetRebellionLevel, "0x2879350");
    check_get(&Unit_RockbandResult_XP2::m_AlbumSales, &Unit_RockbandResult_XP2::GetAlbumSales, "0x2bf3c70");
    check_get(&Unit_RockbandResult_XP2::m_BaseProbability, &Unit_RockbandResult_XP2::GetBaseProbability, "0x2bf3d70");
    check_get(&Unit_RockbandResult_XP2::m_CollectionIndex, &Unit_RockbandResult_XP2::GetCollectionIndex, "0x295e1e0");
    check_get(&Unit_RockbandResult_XP2::m_TourismBomb, &Unit_RockbandResult_XP2::GetTourismBomb, "0x2dca8e0");
    check_get(&Unit_RockbandResult_XP2::m_ResultTypeHash, &Unit_RockbandResult_XP2::GetTypeHash, "0x2311240");
    check_get(&Unit_XP2::m_ResourceCost, &Unit_XP2::GetResourceCost, "0x21d6890");
    check_get(&Unit_XP2::m_ResourceMaintenanceAmount, &Unit_XP2::GetResourceMaintenanceAmount, "0x21c11c0");
    check_get(&Unit_XP2::m_ResourceMaintenanceTypeHash, &Unit_XP2::GetResourceMaintenanceTypeHash, "0x2bab2d0");
    check_get(&Unit_XP2::m_TourismBomb, &Unit_XP2::GetTourismBomb, "0x21d64b0");
    check_get(&Unit_XP2::m_UnitTypeHash, &Unit_XP2::GetTypeHash, "0x21c15e0");
    check_get(&Victory::m_CollectionIndex, &Victory::GetCollectionIndex, "0x206df20");
    check_get(&Victory::m_VictoryTypeHash, &Victory::GetTypeHash, "0x23175b0");
    check_get(&Visibility::m_CollectionIndex, &Visibility::GetCollectionIndex, "0x29fba50");
    check_get(&War::m_WarTypeHash, &War::GetTypeHash, "0x2319660");
    check_get(&War::m_WarTypeHash, &War::GetWarTypeHash, "0x2c6db10");
    check_get(&Yield::m_CollectionIndex, &Yield::GetCollectionIndex, "0x1fe51e0");
    check_get(&Yield::m_YieldTypeHash, &Yield::GetTypeHash, "0x1ff73b0");
    check_get(&Yield::m_YieldTypeHash, &Yield::GetYieldTypeHash, "0x24295a0");
}
