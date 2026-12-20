#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/AgendaTrait.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/Type.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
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
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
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
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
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
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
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
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Month.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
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
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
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
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Game/TeamVictory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a250
Repository::Repository() = default;

// Linux XP2 RVA 0x220b180
Repository::~Repository() = default;

// Linux XP2 RVA 0x2212110
const Adjacency_YieldChangeCollection& Repository::GetAdjacency_YieldChangeDefinitions() const {
    return m_Adjacency_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212120
const Adjacent_AppealYieldChangeCollection& Repository::GetAdjacent_AppealYieldChangeDefinitions() const {
    return m_Adjacent_AppealYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212130
const AgendaCollection& Repository::GetAgendaDefinitions() const {
    return m_AgendaDefinitions;
}

// Linux XP2 RVA 0x2212140
const AgendaPreferredLeaderCollection& Repository::GetAgendaPreferredLeaderDefinitions() const {
    return m_AgendaPreferredLeaderDefinitions;
}

// Linux XP2 RVA 0x2212150
const AgendaTagCollection& Repository::GetAgendaTagDefinitions() const {
    return m_AgendaTagDefinitions;
}

// Linux XP2 RVA 0x2212160
const AgendaTraitCollection& Repository::GetAgendaTraitDefinitions() const {
    return m_AgendaTraitDefinitions;
}

// Linux XP2 RVA 0x2212170
const AiBuildSpecializationCollection& Repository::GetAiBuildSpecializationDefinitions() const {
    return m_AiBuildSpecializationDefinitions;
}

// Linux XP2 RVA 0x2212180
const AiEventCollection& Repository::GetAiEventDefinitions() const {
    return m_AiEventDefinitions;
}

// Linux XP2 RVA 0x2212190
const AiListCollection& Repository::GetAiListDefinitions() const {
    return m_AiListDefinitions;
}

// Linux XP2 RVA 0x22121a0
const AiOperationTypeCollection& Repository::GetAiOperationTypeDefinitions() const {
    return m_AiOperationTypeDefinitions;
}

// Linux XP2 RVA 0x22121b0
const AiScoutUseCollection& Repository::GetAiScoutUseDefinitions() const {
    return m_AiScoutUseDefinitions;
}

// Linux XP2 RVA 0x22121c0
const AllianceCollection& Repository::GetAllianceDefinitions() const {
    return m_AllianceDefinitions;
}

// Linux XP2 RVA 0x22121d0
const AllianceEffectCollection& Repository::GetAllianceEffectDefinitions() const {
    return m_AllianceEffectDefinitions;
}

// Linux XP2 RVA 0x22121e0
const AllowedMoveCollection& Repository::GetAllowedMoveDefinitions() const {
    return m_AllowedMoveDefinitions;
}

// Linux XP2 RVA 0x22121f0
const AppealHousingChangeCollection& Repository::GetAppealHousingChangeDefinitions() const {
    return m_AppealHousingChangeDefinitions;
}

// Linux XP2 RVA 0x2212200
const BarbarianAttackForceCollection& Repository::GetBarbarianAttackForceDefinitions() const {
    return m_BarbarianAttackForceDefinitions;
}

// Linux XP2 RVA 0x2212210
const BarbarianTribeCollection& Repository::GetBarbarianTribeDefinitions() const {
    return m_BarbarianTribeDefinitions;
}

// Linux XP2 RVA 0x2212220
const BarbarianTribe_ExtraUnitCollection& Repository::GetBarbarianTribe_ExtraUnitDefinitions() const {
    return m_BarbarianTribe_ExtraUnitDefinitions;
}

// Linux XP2 RVA 0x2212230
const BarbarianTribe_MapConditionCollection& Repository::GetBarbarianTribe_MapConditionDefinitions() const {
    return m_BarbarianTribe_MapConditionDefinitions;
}

// Linux XP2 RVA 0x2212240
const BarbarianTribe_MapConditionSetCollection& Repository::GetBarbarianTribe_MapConditionSetDefinitions() const {
    return m_BarbarianTribe_MapConditionSetDefinitions;
}

// Linux XP2 RVA 0x2212250
const BarbarianTribe_UnitConditionCollection& Repository::GetBarbarianTribe_UnitConditionDefinitions() const {
    return m_BarbarianTribe_UnitConditionDefinitions;
}

// Linux XP2 RVA 0x2212260
const BarbarianTribeForceCollection& Repository::GetBarbarianTribeForceDefinitions() const {
    return m_BarbarianTribeForceDefinitions;
}

// Linux XP2 RVA 0x2212270
const BarbarianTribeNameCollection& Repository::GetBarbarianTribeNameDefinitions() const {
    return m_BarbarianTribeNameDefinitions;
}

// Linux XP2 RVA 0x2212280
const BehaviorTreeCollection& Repository::GetBehaviorTreeDefinitions() const {
    return m_BehaviorTreeDefinitions;
}

// Linux XP2 RVA 0x2212290
const BeliefCollection& Repository::GetBeliefDefinitions() const {
    return m_BeliefDefinitions;
}

// Linux XP2 RVA 0x22122a0
const BeliefClassCollection& Repository::GetBeliefClassDefinitions() const {
    return m_BeliefClassDefinitions;
}

// Linux XP2 RVA 0x22122b0
const BonusMinorStartingUnitCollection& Repository::GetBonusMinorStartingUnitDefinitions() const {
    return m_BonusMinorStartingUnitDefinitions;
}

// Linux XP2 RVA 0x22122c0
const BoostCollection& Repository::GetBoostDefinitions() const {
    return m_BoostDefinitions;
}

// Linux XP2 RVA 0x22122d0
const BoostHandlerCollection& Repository::GetBoostHandlerDefinitions() const {
    return m_BoostHandlerDefinitions;
}

// Linux XP2 RVA 0x22122e0
const BoostNameCollection& Repository::GetBoostNameDefinitions() const {
    return m_BoostNameDefinitions;
}

// Linux XP2 RVA 0x22122f0
const BuildingCollection& Repository::GetBuildingDefinitions() const {
    return m_BuildingDefinitions;
}

// Linux XP2 RVA 0x2212300
const Building_BuildChargeProductionCollection& Repository::GetBuilding_BuildChargeProductionDefinitions() const {
    return m_Building_BuildChargeProductionDefinitions;
}

// Linux XP2 RVA 0x2212310
const Building_CitizenYieldChangeCollection& Repository::GetBuilding_CitizenYieldChangeDefinitions() const {
    return m_Building_CitizenYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212320
const Building_GreatPersonPointCollection& Repository::GetBuilding_GreatPersonPointDefinitions() const {
    return m_Building_GreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212330
const Building_GreatWorkCollection& Repository::GetBuilding_GreatWorkDefinitions() const {
    return m_Building_GreatWorkDefinitions;
}

// Linux XP2 RVA 0x2212340
const Building_ResourceCostCollection& Repository::GetBuilding_ResourceCostDefinitions() const {
    return m_Building_ResourceCostDefinitions;
}

// Linux XP2 RVA 0x2212350
const Building_TourismBomb_XP2Collection& Repository::GetBuilding_TourismBomb_XP2Definitions() const {
    return m_Building_TourismBomb_XP2Definitions;
}

// Linux XP2 RVA 0x2212360
const Building_XP2Collection& Repository::GetBuilding_XP2Definitions() const {
    return m_Building_XP2Definitions;
}

// Linux XP2 RVA 0x2212370
const Building_YieldChangeCollection& Repository::GetBuilding_YieldChangeDefinitions() const {
    return m_Building_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212380
const Building_YieldChangeBonusWithPowerCollection& Repository::GetBuilding_YieldChangeBonusWithPowerDefinitions() const {
    return m_Building_YieldChangeBonusWithPowerDefinitions;
}

// Linux XP2 RVA 0x2212390
const Building_YieldDistrictCopyCollection& Repository::GetBuilding_YieldDistrictCopyDefinitions() const {
    return m_Building_YieldDistrictCopyDefinitions;
}

// Linux XP2 RVA 0x22123a0
const Building_YieldPerEraCollection& Repository::GetBuilding_YieldPerEraDefinitions() const {
    return m_Building_YieldPerEraDefinitions;
}

// Linux XP2 RVA 0x22123b0
const BuildingConditionCollection& Repository::GetBuildingConditionDefinitions() const {
    return m_BuildingConditionDefinitions;
}

// Linux XP2 RVA 0x22123c0
const BuildingPrereqCollection& Repository::GetBuildingPrereqDefinitions() const {
    return m_BuildingPrereqDefinitions;
}

// Linux XP2 RVA 0x22123d0
const BuildingReplaceCollection& Repository::GetBuildingReplaceDefinitions() const {
    return m_BuildingReplaceDefinitions;
}

// Linux XP2 RVA 0x22123e0
const CalendarCollection& Repository::GetCalendarDefinitions() const {
    return m_CalendarDefinitions;
}

// Linux XP2 RVA 0x22123f0
const CityEventCollection& Repository::GetCityEventDefinitions() const {
    return m_CityEventDefinitions;
}

// Linux XP2 RVA 0x2212400
const CityNameCollection& Repository::GetCityNameDefinitions() const {
    return m_CityNameDefinitions;
}

// Linux XP2 RVA 0x2212410
const CivicCollection& Repository::GetCivicDefinitions() const {
    return m_CivicDefinitions;
}

// Linux XP2 RVA 0x2212420
const Civic_XP2Collection& Repository::GetCivic_XP2Definitions() const {
    return m_Civic_XP2Definitions;
}

// Linux XP2 RVA 0x2212430
const CivicPrereqCollection& Repository::GetCivicPrereqDefinitions() const {
    return m_CivicPrereqDefinitions;
}

// Linux XP2 RVA 0x2212440
const CivicRandomCostCollection& Repository::GetCivicRandomCostDefinitions() const {
    return m_CivicRandomCostDefinitions;
}

// Linux XP2 RVA 0x2212450
const CivilizationCollection& Repository::GetCivilizationDefinitions() const {
    return m_CivilizationDefinitions;
}

// Linux XP2 RVA 0x2212460
const CivilizationCitizenNameCollection& Repository::GetCivilizationCitizenNameDefinitions() const {
    return m_CivilizationCitizenNameDefinitions;
}

// Linux XP2 RVA 0x2212470
const CivilizationLeaderCollection& Repository::GetCivilizationLeaderDefinitions() const {
    return m_CivilizationLeaderDefinitions;
}

// Linux XP2 RVA 0x2212480
const CivilizationLevelCollection& Repository::GetCivilizationLevelDefinitions() const {
    return m_CivilizationLevelDefinitions;
}

// Linux XP2 RVA 0x2212490
const CivilizationTraitCollection& Repository::GetCivilizationTraitDefinitions() const {
    return m_CivilizationTraitDefinitions;
}

// Linux XP2 RVA 0x22124a0
const CoastalLowlandCollection& Repository::GetCoastalLowlandDefinitions() const {
    return m_CoastalLowlandDefinitions;
}

// Linux XP2 RVA 0x22124b0
const CommemorationModifiersCollection& Repository::GetCommemorationModifiersDefinitions() const {
    return m_CommemorationModifiersDefinitions;
}

// Linux XP2 RVA 0x22124c0
const CommemorationTypeCollection& Repository::GetCommemorationTypeDefinitions() const {
    return m_CommemorationTypeDefinitions;
}

// Linux XP2 RVA 0x22124d0
const ComplimentModifiersCollection& Repository::GetComplimentModifiersDefinitions() const {
    return m_ComplimentModifiersDefinitions;
}

// Linux XP2 RVA 0x22124e0
const CongressAiChangeCollection& Repository::GetCongressAiChangeDefinitions() const {
    return m_CongressAiChangeDefinitions;
}

// Linux XP2 RVA 0x22124f0
const ContinentCollection& Repository::GetContinentDefinitions() const {
    return m_ContinentDefinitions;
}

// Linux XP2 RVA 0x2212500
const CorporationNameCollection& Repository::GetCorporationNameDefinitions() const {
    return m_CorporationNameDefinitions;
}

// Linux XP2 RVA 0x2212510
const DealItemCollection& Repository::GetDealItemDefinitions() const {
    return m_DealItemDefinitions;
}

// Linux XP2 RVA 0x2212520
const DefeatCollection& Repository::GetDefeatDefinitions() const {
    return m_DefeatDefinitions;
}

// Linux XP2 RVA 0x2212530
const DeforestationEffectCollection& Repository::GetDeforestationEffectDefinitions() const {
    return m_DeforestationEffectDefinitions;
}

// Linux XP2 RVA 0x2212540
const DeforestationLevelCollection& Repository::GetDeforestationLevelDefinitions() const {
    return m_DeforestationLevelDefinitions;
}

// Linux XP2 RVA 0x2212550
const DifficultyCollection& Repository::GetDifficultyDefinitions() const {
    return m_DifficultyDefinitions;
}

// Linux XP2 RVA 0x2212560
const DiplomaticActionCollection& Repository::GetDiplomaticActionDefinitions() const {
    return m_DiplomaticActionDefinitions;
}

// Linux XP2 RVA 0x2212570
const DiplomaticAction_XP1Collection& Repository::GetDiplomaticAction_XP1Definitions() const {
    return m_DiplomaticAction_XP1Definitions;
}

// Linux XP2 RVA 0x2212580
const DiplomaticAction_XP2Collection& Repository::GetDiplomaticAction_XP2Definitions() const {
    return m_DiplomaticAction_XP2Definitions;
}

// Linux XP2 RVA 0x2212590
const DiplomaticStartStateCollection& Repository::GetDiplomaticStartStateDefinitions() const {
    return m_DiplomaticStartStateDefinitions;
}

// Linux XP2 RVA 0x22125a0
const DiplomaticStateCollection& Repository::GetDiplomaticStateDefinitions() const {
    return m_DiplomaticStateDefinitions;
}

// Linux XP2 RVA 0x22125b0
const DiplomaticStateActionCollection& Repository::GetDiplomaticStateActionDefinitions() const {
    return m_DiplomaticStateActionDefinitions;
}

// Linux XP2 RVA 0x22125c0
const DiplomaticStateTransitionCollection& Repository::GetDiplomaticStateTransitionDefinitions() const {
    return m_DiplomaticStateTransitionDefinitions;
}

// Linux XP2 RVA 0x22125d0
const DiplomaticTriggerCollection& Repository::GetDiplomaticTriggerDefinitions() const {
    return m_DiplomaticTriggerDefinitions;
}

// Linux XP2 RVA 0x22125e0
const DiplomaticTriggeredTransitionCollection& Repository::GetDiplomaticTriggeredTransitionDefinitions() const {
    return m_DiplomaticTriggeredTransitionDefinitions;
}

// Linux XP2 RVA 0x22125f0
const DiplomaticTriggers_RequiredStateCollection& Repository::GetDiplomaticTriggers_RequiredStateDefinitions() const {
    return m_DiplomaticTriggers_RequiredStateDefinitions;
}

// Linux XP2 RVA 0x2212600
const DiplomaticVisibilitySourceCollection& Repository::GetDiplomaticVisibilitySourceDefinitions() const {
    return m_DiplomaticVisibilitySourceDefinitions;
}

// Linux XP2 RVA 0x2212610
const DiplomaticVisibilitySource_XP1Collection& Repository::GetDiplomaticVisibilitySource_XP1Definitions() const {
    return m_DiplomaticVisibilitySource_XP1Definitions;
}

// Linux XP2 RVA 0x2212620
const DiscussionCollection& Repository::GetDiscussionDefinitions() const {
    return m_DiscussionDefinitions;
}

// Linux XP2 RVA 0x2212630
const DistrictCollection& Repository::GetDistrictDefinitions() const {
    return m_DistrictDefinitions;
}

// Linux XP2 RVA 0x2212640
const District_AdjacencyCollection& Repository::GetDistrict_AdjacencyDefinitions() const {
    return m_District_AdjacencyDefinitions;
}

// Linux XP2 RVA 0x2212650
const District_BuildChargeProductionCollection& Repository::GetDistrict_BuildChargeProductionDefinitions() const {
    return m_District_BuildChargeProductionDefinitions;
}

// Linux XP2 RVA 0x2212660
const District_CitizenGreatPersonPointCollection& Repository::GetDistrict_CitizenGreatPersonPointDefinitions() const {
    return m_District_CitizenGreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212670
const District_CitizenYieldChangeCollection& Repository::GetDistrict_CitizenYieldChangeDefinitions() const {
    return m_District_CitizenYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212680
const District_GreatPersonPointCollection& Repository::GetDistrict_GreatPersonPointDefinitions() const {
    return m_District_GreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212690
const District_TradeRouteYieldCollection& Repository::GetDistrict_TradeRouteYieldDefinitions() const {
    return m_District_TradeRouteYieldDefinitions;
}

// Linux XP2 RVA 0x22126a0
const District_XP2Collection& Repository::GetDistrict_XP2Definitions() const {
    return m_District_XP2Definitions;
}

// Linux XP2 RVA 0x22126b0
const DistrictReplaceCollection& Repository::GetDistrictReplaceDefinitions() const {
    return m_DistrictReplaceDefinitions;
}

// Linux XP2 RVA 0x22126c0
const EmergencyAllianceCollection& Repository::GetEmergencyAllianceDefinitions() const {
    return m_EmergencyAllianceDefinitions;
}

// Linux XP2 RVA 0x22126d0
const EmergencyAlliance_XP2Collection& Repository::GetEmergencyAlliance_XP2Definitions() const {
    return m_EmergencyAlliance_XP2Definitions;
}

// Linux XP2 RVA 0x22126e0
const EmergencyBuffCollection& Repository::GetEmergencyBuffDefinitions() const {
    return m_EmergencyBuffDefinitions;
}

// Linux XP2 RVA 0x22126f0
const EmergencyGoalTextCollection& Repository::GetEmergencyGoalTextDefinitions() const {
    return m_EmergencyGoalTextDefinitions;
}

// Linux XP2 RVA 0x2212700
const EmergencyRewardCollection& Repository::GetEmergencyRewardDefinitions() const {
    return m_EmergencyRewardDefinitions;
}

// Linux XP2 RVA 0x2212710
const EmergencyScoreSourceCollection& Repository::GetEmergencyScoreSourceDefinitions() const {
    return m_EmergencyScoreSourceDefinitions;
}

// Linux XP2 RVA 0x2212720
const EmergencyTextCollection& Repository::GetEmergencyTextDefinitions() const {
    return m_EmergencyTextDefinitions;
}

// Linux XP2 RVA 0x2212730
const EraCollection& Repository::GetEraDefinitions() const {
    return m_EraDefinitions;
}

// Linux XP2 RVA 0x2212740
const Era_XP1Collection& Repository::GetEra_XP1Definitions() const {
    return m_Era_XP1Definitions;
}

// Linux XP2 RVA 0x2212750
const Era_XP2Collection& Repository::GetEra_XP2Definitions() const {
    return m_Era_XP2Definitions;
}

// Linux XP2 RVA 0x2212760
const ExcludedAdjacencyCollection& Repository::GetExcludedAdjacencyDefinitions() const {
    return m_ExcludedAdjacencyDefinitions;
}

// Linux XP2 RVA 0x2212770
const ExcludedDistrictCollection& Repository::GetExcludedDistrictDefinitions() const {
    return m_ExcludedDistrictDefinitions;
}

// Linux XP2 RVA 0x2212780
const ExcludedGreatPersonClassCollection& Repository::GetExcludedGreatPersonClassDefinitions() const {
    return m_ExcludedGreatPersonClassDefinitions;
}

// Linux XP2 RVA 0x2212790
const ExclusiveAgendaCollection& Repository::GetExclusiveAgendaDefinitions() const {
    return m_ExclusiveAgendaDefinitions;
}

// Linux XP2 RVA 0x22127a0
const FavoredReligionCollection& Repository::GetFavoredReligionDefinitions() const {
    return m_FavoredReligionDefinitions;
}

// Linux XP2 RVA 0x22127b0
const FeatureCollection& Repository::GetFeatureDefinitions() const {
    return m_FeatureDefinitions;
}

// Linux XP2 RVA 0x22127c0
const Feature_AdjacentYieldCollection& Repository::GetFeature_AdjacentYieldDefinitions() const {
    return m_Feature_AdjacentYieldDefinitions;
}

// Linux XP2 RVA 0x22127d0
const Feature_FloodplainCollection& Repository::GetFeature_FloodplainDefinitions() const {
    return m_Feature_FloodplainDefinitions;
}

// Linux XP2 RVA 0x22127e0
const Feature_RemoveCollection& Repository::GetFeature_RemoveDefinitions() const {
    return m_Feature_RemoveDefinitions;
}

// Linux XP2 RVA 0x22127f0
const Feature_UnitMovementCollection& Repository::GetFeature_UnitMovementDefinitions() const {
    return m_Feature_UnitMovementDefinitions;
}

// Linux XP2 RVA 0x2212800
const Feature_XP2Collection& Repository::GetFeature_XP2Definitions() const {
    return m_Feature_XP2Definitions;
}

// Linux XP2 RVA 0x2212810
const Feature_YieldChangeCollection& Repository::GetFeature_YieldChangeDefinitions() const {
    return m_Feature_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212820
const FlavorCollection& Repository::GetFlavorDefinitions() const {
    return m_FlavorDefinitions;
}

// Linux XP2 RVA 0x2212830
const GameSpeedCollection& Repository::GetGameSpeedDefinitions() const {
    return m_GameSpeedDefinitions;
}

// Linux XP2 RVA 0x2212840
const GameSpeed_DurationCollection& Repository::GetGameSpeed_DurationDefinitions() const {
    return m_GameSpeed_DurationDefinitions;
}

// Linux XP2 RVA 0x2212850
const GameSpeed_ScalingCollection& Repository::GetGameSpeed_ScalingDefinitions() const {
    return m_GameSpeed_ScalingDefinitions;
}

// Linux XP2 RVA 0x2212860
const GameSpeed_TurnCollection& Repository::GetGameSpeed_TurnDefinitions() const {
    return m_GameSpeed_TurnDefinitions;
}

// Linux XP2 RVA 0x2212870
const GoodyHutCollection& Repository::GetGoodyHutDefinitions() const {
    return m_GoodyHutDefinitions;
}

// Linux XP2 RVA 0x2212880
const GoodyHutSubTypeCollection& Repository::GetGoodyHutSubTypeDefinitions() const {
    return m_GoodyHutSubTypeDefinitions;
}

// Linux XP2 RVA 0x2212890
const GoodyHutSubType_XP2Collection& Repository::GetGoodyHutSubType_XP2Definitions() const {
    return m_GoodyHutSubType_XP2Definitions;
}

// Linux XP2 RVA 0x22128a0
const GossipCollection& Repository::GetGossipDefinitions() const {
    return m_GossipDefinitions;
}

// Linux XP2 RVA 0x22128b0
const GovernmentCollection& Repository::GetGovernmentDefinitions() const {
    return m_GovernmentDefinitions;
}

// Linux XP2 RVA 0x22128c0
const Government_SlotCountCollection& Repository::GetGovernment_SlotCountDefinitions() const {
    return m_Government_SlotCountDefinitions;
}

// Linux XP2 RVA 0x22128d0
const Government_XP2Collection& Repository::GetGovernment_XP2Definitions() const {
    return m_Government_XP2Definitions;
}

// Linux XP2 RVA 0x22128e0
const GovernmentBonusNameCollection& Repository::GetGovernmentBonusNameDefinitions() const {
    return m_GovernmentBonusNameDefinitions;
}

// Linux XP2 RVA 0x22128f0
const GovernmentSlotCollection& Repository::GetGovernmentSlotDefinitions() const {
    return m_GovernmentSlotDefinitions;
}

// Linux XP2 RVA 0x2212900
const GovernmentTierCollection& Repository::GetGovernmentTierDefinitions() const {
    return m_GovernmentTierDefinitions;
}

// Linux XP2 RVA 0x2212910
const GovernorCollection& Repository::GetGovernorDefinitions() const {
    return m_GovernorDefinitions;
}

// Linux XP2 RVA 0x2212920
const Governor_XP2Collection& Repository::GetGovernor_XP2Definitions() const {
    return m_Governor_XP2Definitions;
}

// Linux XP2 RVA 0x2212930
const GovernorCannotAssignCollection& Repository::GetGovernorCannotAssignDefinitions() const {
    return m_GovernorCannotAssignDefinitions;
}

// Linux XP2 RVA 0x2212940
const GovernorModifiersCollection& Repository::GetGovernorModifiersDefinitions() const {
    return m_GovernorModifiersDefinitions;
}

// Linux XP2 RVA 0x2212950
const GovernorPromotionCollection& Repository::GetGovernorPromotionDefinitions() const {
    return m_GovernorPromotionDefinitions;
}

// Linux XP2 RVA 0x2212960
const GovernorPromotionConditionCollection& Repository::GetGovernorPromotionConditionDefinitions() const {
    return m_GovernorPromotionConditionDefinitions;
}

// Linux XP2 RVA 0x2212970
const GovernorPromotionModifierCollection& Repository::GetGovernorPromotionModifierDefinitions() const {
    return m_GovernorPromotionModifierDefinitions;
}

// Linux XP2 RVA 0x2212980
const GovernorPromotionPrereqCollection& Repository::GetGovernorPromotionPrereqDefinitions() const {
    return m_GovernorPromotionPrereqDefinitions;
}

// Linux XP2 RVA 0x2212990
const GovernorPromotionSetCollection& Repository::GetGovernorPromotionSetDefinitions() const {
    return m_GovernorPromotionSetDefinitions;
}

// Linux XP2 RVA 0x22129a0
const GovernorReplaceCollection& Repository::GetGovernorReplaceDefinitions() const {
    return m_GovernorReplaceDefinitions;
}

// Linux XP2 RVA 0x22129b0
const GreatPersonClassCollection& Repository::GetGreatPersonClassDefinitions() const {
    return m_GreatPersonClassDefinitions;
}

// Linux XP2 RVA 0x22129c0
const GreatPersonIndividualCollection& Repository::GetGreatPersonIndividualDefinitions() const {
    return m_GreatPersonIndividualDefinitions;
}

// Linux XP2 RVA 0x22129d0
const GreatWorkCollection& Repository::GetGreatWorkDefinitions() const {
    return m_GreatWorkDefinitions;
}

// Linux XP2 RVA 0x22129e0
const GreatWork_ImprovementTypeCollection& Repository::GetGreatWork_ImprovementTypeDefinitions() const {
    return m_GreatWork_ImprovementTypeDefinitions;
}

// Linux XP2 RVA 0x22129f0
const GreatWork_MODECollection& Repository::GetGreatWork_MODEDefinitions() const {
    return m_GreatWork_MODEDefinitions;
}

// Linux XP2 RVA 0x2212a00
const GreatWork_ValidSubTypeCollection& Repository::GetGreatWork_ValidSubTypeDefinitions() const {
    return m_GreatWork_ValidSubTypeDefinitions;
}

// Linux XP2 RVA 0x2212a10
const GreatWork_YieldChangeCollection& Repository::GetGreatWork_YieldChangeDefinitions() const {
    return m_GreatWork_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212a20
const GreatWorkModifierCollection& Repository::GetGreatWorkModifierDefinitions() const {
    return m_GreatWorkModifierDefinitions;
}

// Linux XP2 RVA 0x2212a30
const GreatWorkObjectTypeCollection& Repository::GetGreatWorkObjectTypeDefinitions() const {
    return m_GreatWorkObjectTypeDefinitions;
}

// Linux XP2 RVA 0x2212a40
const GreatWorkSlotTypeCollection& Repository::GetGreatWorkSlotTypeDefinitions() const {
    return m_GreatWorkSlotTypeDefinitions;
}

// Linux XP2 RVA 0x2212a50
const HappinessCollection& Repository::GetHappinessDefinitions() const {
    return m_HappinessDefinitions;
}

// Linux XP2 RVA 0x2212a60
const Happiness_XP1Collection& Repository::GetHappiness_XP1Definitions() const {
    return m_Happiness_XP1Definitions;
}

// Linux XP2 RVA 0x2212a70
const HeroClassCollection& Repository::GetHeroClassDefinitions() const {
    return m_HeroClassDefinitions;
}

// Linux XP2 RVA 0x2212a80
const HeroClassProgressionCollection& Repository::GetHeroClassProgressionDefinitions() const {
    return m_HeroClassProgressionDefinitions;
}

// Linux XP2 RVA 0x2212a90
const HeroClassUnitCommandCollection& Repository::GetHeroClassUnitCommandDefinitions() const {
    return m_HeroClassUnitCommandDefinitions;
}

// Linux XP2 RVA 0x2212aa0
const ImprovementCollection& Repository::GetImprovementDefinitions() const {
    return m_ImprovementDefinitions;
}

// Linux XP2 RVA 0x2212ab0
const Improvement_AdjacencyCollection& Repository::GetImprovement_AdjacencyDefinitions() const {
    return m_Improvement_AdjacencyDefinitions;
}

// Linux XP2 RVA 0x2212ac0
const Improvement_BonusYieldChangeCollection& Repository::GetImprovement_BonusYieldChangeDefinitions() const {
    return m_Improvement_BonusYieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212ad0
const Improvement_InvalidAdjacentFeatureCollection& Repository::GetImprovement_InvalidAdjacentFeatureDefinitions() const {
    return m_Improvement_InvalidAdjacentFeatureDefinitions;
}

// Linux XP2 RVA 0x2212ae0
const Improvement_MODECollection& Repository::GetImprovement_MODEDefinitions() const {
    return m_Improvement_MODEDefinitions;
}

// Linux XP2 RVA 0x2212af0
const Improvement_TourismCollection& Repository::GetImprovement_TourismDefinitions() const {
    return m_Improvement_TourismDefinitions;
}

// Linux XP2 RVA 0x2212b00
const Improvement_ValidAdjacentResourceCollection& Repository::GetImprovement_ValidAdjacentResourceDefinitions() const {
    return m_Improvement_ValidAdjacentResourceDefinitions;
}

// Linux XP2 RVA 0x2212b10
const Improvement_ValidAdjacentTerrainCollection& Repository::GetImprovement_ValidAdjacentTerrainDefinitions() const {
    return m_Improvement_ValidAdjacentTerrainDefinitions;
}

// Linux XP2 RVA 0x2212b20
const Improvement_ValidBuildUnitCollection& Repository::GetImprovement_ValidBuildUnitDefinitions() const {
    return m_Improvement_ValidBuildUnitDefinitions;
}

// Linux XP2 RVA 0x2212b30
const Improvement_ValidFeatureCollection& Repository::GetImprovement_ValidFeatureDefinitions() const {
    return m_Improvement_ValidFeatureDefinitions;
}

// Linux XP2 RVA 0x2212b40
const Improvement_ValidResourceCollection& Repository::GetImprovement_ValidResourceDefinitions() const {
    return m_Improvement_ValidResourceDefinitions;
}

// Linux XP2 RVA 0x2212b50
const Improvement_ValidTerrainCollection& Repository::GetImprovement_ValidTerrainDefinitions() const {
    return m_Improvement_ValidTerrainDefinitions;
}

// Linux XP2 RVA 0x2212b60
const Improvement_XP2Collection& Repository::GetImprovement_XP2Definitions() const {
    return m_Improvement_XP2Definitions;
}

// Linux XP2 RVA 0x2212b70
const Improvement_YieldChangeCollection& Repository::GetImprovement_YieldChangeDefinitions() const {
    return m_Improvement_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2212b80
const Improvement_YieldsOutsideTerritoryCollection& Repository::GetImprovement_YieldsOutsideTerritoryDefinitions() const {
    return m_Improvement_YieldsOutsideTerritoryDefinitions;
}

// Linux XP2 RVA 0x2212b90
const KindCollection& Repository::GetKindDefinitions() const {
    return m_KindDefinitions;
}

// Linux XP2 RVA 0x2212ba0
const LeaderCollection& Repository::GetLeaderDefinitions() const {
    return m_LeaderDefinitions;
}

// Linux XP2 RVA 0x2212bb0
const Leader_XP2Collection& Repository::GetLeader_XP2Definitions() const {
    return m_Leader_XP2Definitions;
}

// Linux XP2 RVA 0x2212bc0
const LeaderTraitCollection& Repository::GetLeaderTraitDefinitions() const {
    return m_LeaderTraitDefinitions;
}

// Linux XP2 RVA 0x2212bd0
const LoyaltyLevelCollection& Repository::GetLoyaltyLevelDefinitions() const {
    return m_LoyaltyLevelDefinitions;
}

// Linux XP2 RVA 0x2212be0
const MajorStartingUnitCollection& Repository::GetMajorStartingUnitDefinitions() const {
    return m_MajorStartingUnitDefinitions;
}

// Linux XP2 RVA 0x2212bf0
const MapCollection& Repository::GetMapDefinitions() const {
    return m_MapDefinitions;
}

// Linux XP2 RVA 0x2212c00
const Map_GreatPersonClassCollection& Repository::GetMap_GreatPersonClassDefinitions() const {
    return m_Map_GreatPersonClassDefinitions;
}

// Linux XP2 RVA 0x2212c10
const Map_XP2Collection& Repository::GetMap_XP2Definitions() const {
    return m_Map_XP2Definitions;
}

// Linux XP2 RVA 0x2212c20
const MapTemperatureCollection& Repository::GetMapTemperatureDefinitions() const {
    return m_MapTemperatureDefinitions;
}

// Linux XP2 RVA 0x2212c30
const MinorCivBonusCollection& Repository::GetMinorCivBonusDefinitions() const {
    return m_MinorCivBonusDefinitions;
}

// Linux XP2 RVA 0x2212c40
const MomentCollection& Repository::GetMomentDefinitions() const {
    return m_MomentDefinitions;
}

// Linux XP2 RVA 0x2212c50
const MomentDataTypeCollection& Repository::GetMomentDataTypeDefinitions() const {
    return m_MomentDataTypeDefinitions;
}

// Linux XP2 RVA 0x2212c60
const MomentIllustrationCollection& Repository::GetMomentIllustrationDefinitions() const {
    return m_MomentIllustrationDefinitions;
}

// Linux XP2 RVA 0x2212c70
const MomentIllustrationTypeCollection& Repository::GetMomentIllustrationTypeDefinitions() const {
    return m_MomentIllustrationTypeDefinitions;
}

// Linux XP2 RVA 0x2212c80
const MonthCollection& Repository::GetMonthDefinitions() const {
    return m_MonthDefinitions;
}

// Linux XP2 RVA 0x2212c90
const MutuallyExclusiveBuildingCollection& Repository::GetMutuallyExclusiveBuildingDefinitions() const {
    return m_MutuallyExclusiveBuildingDefinitions;
}

// Linux XP2 RVA 0x2212ca0
const MutuallyExclusiveDistrictCollection& Repository::GetMutuallyExclusiveDistrictDefinitions() const {
    return m_MutuallyExclusiveDistrictDefinitions;
}

// Linux XP2 RVA 0x2212cb0
const NamedDesertCollection& Repository::GetNamedDesertDefinitions() const {
    return m_NamedDesertDefinitions;
}

// Linux XP2 RVA 0x2212cc0
const NamedDesertCivilizationCollection& Repository::GetNamedDesertCivilizationDefinitions() const {
    return m_NamedDesertCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212cd0
const NamedLakeCollection& Repository::GetNamedLakeDefinitions() const {
    return m_NamedLakeDefinitions;
}

// Linux XP2 RVA 0x2212ce0
const NamedLakeCivilizationCollection& Repository::GetNamedLakeCivilizationDefinitions() const {
    return m_NamedLakeCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212cf0
const NamedMountainCollection& Repository::GetNamedMountainDefinitions() const {
    return m_NamedMountainDefinitions;
}

// Linux XP2 RVA 0x2212d00
const NamedMountainCivilizationCollection& Repository::GetNamedMountainCivilizationDefinitions() const {
    return m_NamedMountainCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d10
const NamedOceanCollection& Repository::GetNamedOceanDefinitions() const {
    return m_NamedOceanDefinitions;
}

// Linux XP2 RVA 0x2212d20
const NamedOceanCivilizationCollection& Repository::GetNamedOceanCivilizationDefinitions() const {
    return m_NamedOceanCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d30
const NamedRiverCollection& Repository::GetNamedRiverDefinitions() const {
    return m_NamedRiverDefinitions;
}

// Linux XP2 RVA 0x2212d40
const NamedRiverCivilizationCollection& Repository::GetNamedRiverCivilizationDefinitions() const {
    return m_NamedRiverCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d50
const NamedSeaCollection& Repository::GetNamedSeaDefinitions() const {
    return m_NamedSeaDefinitions;
}

// Linux XP2 RVA 0x2212d60
const NamedSeaCivilizationCollection& Repository::GetNamedSeaCivilizationDefinitions() const {
    return m_NamedSeaCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d70
const NamedVolcanoCollection& Repository::GetNamedVolcanoDefinitions() const {
    return m_NamedVolcanoDefinitions;
}

// Linux XP2 RVA 0x2212d80
const NamedVolcanoCivilizationCollection& Repository::GetNamedVolcanoCivilizationDefinitions() const {
    return m_NamedVolcanoCivilizationDefinitions;
}

// Linux XP2 RVA 0x2212d90
const NodeDefinitionCollection& Repository::GetNodeDefinitionDefinitions() const {
    return m_NodeDefinitionDefinitions;
}

// Linux XP2 RVA 0x2212da0
const NotificationCollection& Repository::GetNotificationDefinitions() const {
    return m_NotificationDefinitions;
}

// Linux XP2 RVA 0x2212db0
const ObsoletePolicyCollection& Repository::GetObsoletePolicyDefinitions() const {
    return m_ObsoletePolicyDefinitions;
}

// Linux XP2 RVA 0x2212dc0
const PlotEvalConditionCollection& Repository::GetPlotEvalConditionDefinitions() const {
    return m_PlotEvalConditionDefinitions;
}

// Linux XP2 RVA 0x2212dd0
const PolicyCollection& Repository::GetPolicyDefinitions() const {
    return m_PolicyDefinitions;
}

// Linux XP2 RVA 0x2212de0
const Policy_GovernmentExclusive_XP2Collection& Repository::GetPolicy_GovernmentExclusive_XP2Definitions() const {
    return m_Policy_GovernmentExclusive_XP2Definitions;
}

// Linux XP2 RVA 0x2212df0
const Policy_XP1Collection& Repository::GetPolicy_XP1Definitions() const {
    return m_Policy_XP1Definitions;
}

// Linux XP2 RVA 0x2212e00
const PolicyModifierCollection& Repository::GetPolicyModifierDefinitions() const {
    return m_PolicyModifierDefinitions;
}

// Linux XP2 RVA 0x2212e10
const PrevailingWindCollection& Repository::GetPrevailingWindDefinitions() const {
    return m_PrevailingWindDefinitions;
}

// Linux XP2 RVA 0x2212e20
const ProjectCollection& Repository::GetProjectDefinitions() const {
    return m_ProjectDefinitions;
}

// Linux XP2 RVA 0x2212e30
const Project_BuildingCostCollection& Repository::GetProject_BuildingCostDefinitions() const {
    return m_Project_BuildingCostDefinitions;
}

// Linux XP2 RVA 0x2212e40
const Project_GreatPersonPointCollection& Repository::GetProject_GreatPersonPointDefinitions() const {
    return m_Project_GreatPersonPointDefinitions;
}

// Linux XP2 RVA 0x2212e50
const Project_MODECollection& Repository::GetProject_MODEDefinitions() const {
    return m_Project_MODEDefinitions;
}

// Linux XP2 RVA 0x2212e60
const Project_ResourceCostCollection& Repository::GetProject_ResourceCostDefinitions() const {
    return m_Project_ResourceCostDefinitions;
}

// Linux XP2 RVA 0x2212e70
const Project_XP1Collection& Repository::GetProject_XP1Definitions() const {
    return m_Project_XP1Definitions;
}

// Linux XP2 RVA 0x2212e80
const Project_XP2Collection& Repository::GetProject_XP2Definitions() const {
    return m_Project_XP2Definitions;
}

// Linux XP2 RVA 0x2212e90
const Project_YieldConversionCollection& Repository::GetProject_YieldConversionDefinitions() const {
    return m_Project_YieldConversionDefinitions;
}

// Linux XP2 RVA 0x2212ea0
const ProjectPrereqCollection& Repository::GetProjectPrereqDefinitions() const {
    return m_ProjectPrereqDefinitions;
}

// Linux XP2 RVA 0x2212eb0
const ProposalBlockerCollection& Repository::GetProposalBlockerDefinitions() const {
    return m_ProposalBlockerDefinitions;
}

// Linux XP2 RVA 0x2212ec0
const ProposalTypeCollection& Repository::GetProposalTypeDefinitions() const {
    return m_ProposalTypeDefinitions;
}

// Linux XP2 RVA 0x2212ed0
const PseudoYieldCollection& Repository::GetPseudoYieldDefinitions() const {
    return m_PseudoYieldDefinitions;
}

// Linux XP2 RVA 0x2212ee0
const QuestCollection& Repository::GetQuestDefinitions() const {
    return m_QuestDefinitions;
}

// Linux XP2 RVA 0x2212ef0
const RandomAgendaCollection& Repository::GetRandomAgendaDefinitions() const {
    return m_RandomAgendaDefinitions;
}

// Linux XP2 RVA 0x2212f00
const RandomAgenda_XP2Collection& Repository::GetRandomAgenda_XP2Definitions() const {
    return m_RandomAgenda_XP2Definitions;
}

// Linux XP2 RVA 0x2212f10
const RandomAgendaCivicTagCollection& Repository::GetRandomAgendaCivicTagDefinitions() const {
    return m_RandomAgendaCivicTagDefinitions;
}

// Linux XP2 RVA 0x2212f20
const RandomAgendaEraTagCollection& Repository::GetRandomAgendaEraTagDefinitions() const {
    return m_RandomAgendaEraTagDefinitions;
}

// Linux XP2 RVA 0x2212f30
const RandomAgendaForCivicCollection& Repository::GetRandomAgendaForCivicDefinitions() const {
    return m_RandomAgendaForCivicDefinitions;
}

// Linux XP2 RVA 0x2212f40
const RandomAgendaInEraCollection& Repository::GetRandomAgendaInEraDefinitions() const {
    return m_RandomAgendaInEraDefinitions;
}

// Linux XP2 RVA 0x2212f50
const RandomEventCollection& Repository::GetRandomEventDefinitions() const {
    return m_RandomEventDefinitions;
}

// Linux XP2 RVA 0x2212f60
const RandomEvent_DamageCollection& Repository::GetRandomEvent_DamageDefinitions() const {
    return m_RandomEvent_DamageDefinitions;
}

// Linux XP2 RVA 0x2212f70
const RandomEvent_DamagedUnitCollection& Repository::GetRandomEvent_DamagedUnitDefinitions() const {
    return m_RandomEvent_DamagedUnitDefinitions;
}

// Linux XP2 RVA 0x2212f80
const RandomEvent_FeatureCollection& Repository::GetRandomEvent_FeatureDefinitions() const {
    return m_RandomEvent_FeatureDefinitions;
}

// Linux XP2 RVA 0x2212f90
const RandomEvent_FrequencyCollection& Repository::GetRandomEvent_FrequencyDefinitions() const {
    return m_RandomEvent_FrequencyDefinitions;
}

// Linux XP2 RVA 0x2212fa0
const RandomEvent_ImprovementPlacementCollection& Repository::GetRandomEvent_ImprovementPlacementDefinitions() const {
    return m_RandomEvent_ImprovementPlacementDefinitions;
}

// Linux XP2 RVA 0x2212fb0
const RandomEvent_NotificationCollection& Repository::GetRandomEvent_NotificationDefinitions() const {
    return m_RandomEvent_NotificationDefinitions;
}

// Linux XP2 RVA 0x2212fc0
const RandomEvent_PillagedBuildingCollection& Repository::GetRandomEvent_PillagedBuildingDefinitions() const {
    return m_RandomEvent_PillagedBuildingDefinitions;
}

// Linux XP2 RVA 0x2212fd0
const RandomEvent_PillagedDistrictCollection& Repository::GetRandomEvent_PillagedDistrictDefinitions() const {
    return m_RandomEvent_PillagedDistrictDefinitions;
}

// Linux XP2 RVA 0x2212fe0
const RandomEvent_PillagedImprovementCollection& Repository::GetRandomEvent_PillagedImprovementDefinitions() const {
    return m_RandomEvent_PillagedImprovementDefinitions;
}

// Linux XP2 RVA 0x2212ff0
const RandomEvent_TerrainCollection& Repository::GetRandomEvent_TerrainDefinitions() const {
    return m_RandomEvent_TerrainDefinitions;
}

// Linux XP2 RVA 0x2213000
const RandomEvent_YieldCollection& Repository::GetRandomEvent_YieldDefinitions() const {
    return m_RandomEvent_YieldDefinitions;
}

// Linux XP2 RVA 0x2213010
const RealismSettingCollection& Repository::GetRealismSettingDefinitions() const {
    return m_RealismSettingDefinitions;
}

// Linux XP2 RVA 0x2213020
const ReligionCollection& Repository::GetReligionDefinitions() const {
    return m_ReligionDefinitions;
}

// Linux XP2 RVA 0x2213030
const ResolutionCollection& Repository::GetResolutionDefinitions() const {
    return m_ResolutionDefinitions;
}

// Linux XP2 RVA 0x2213040
const ResolutionEffectCollection& Repository::GetResolutionEffectDefinitions() const {
    return m_ResolutionEffectDefinitions;
}

// Linux XP2 RVA 0x2213050
const ResourceCollection& Repository::GetResourceDefinitions() const {
    return m_ResourceDefinitions;
}

// Linux XP2 RVA 0x2213060
const Resource_ConditionCollection& Repository::GetResource_ConditionDefinitions() const {
    return m_Resource_ConditionDefinitions;
}

// Linux XP2 RVA 0x2213070
const Resource_ConsumptionCollection& Repository::GetResource_ConsumptionDefinitions() const {
    return m_Resource_ConsumptionDefinitions;
}

// Linux XP2 RVA 0x2213080
const Resource_DistributionCollection& Repository::GetResource_DistributionDefinitions() const {
    return m_Resource_DistributionDefinitions;
}

// Linux XP2 RVA 0x2213090
const Resource_HarvestCollection& Repository::GetResource_HarvestDefinitions() const {
    return m_Resource_HarvestDefinitions;
}

// Linux XP2 RVA 0x22130a0
const Resource_SeaLuxuryCollection& Repository::GetResource_SeaLuxuryDefinitions() const {
    return m_Resource_SeaLuxuryDefinitions;
}

// Linux XP2 RVA 0x22130b0
const Resource_SeaStrategicCollection& Repository::GetResource_SeaStrategicDefinitions() const {
    return m_Resource_SeaStrategicDefinitions;
}

// Linux XP2 RVA 0x22130c0
const Resource_TradeRouteYieldCollection& Repository::GetResource_TradeRouteYieldDefinitions() const {
    return m_Resource_TradeRouteYieldDefinitions;
}

// Linux XP2 RVA 0x22130d0
const Resource_ValidFeatureCollection& Repository::GetResource_ValidFeatureDefinitions() const {
    return m_Resource_ValidFeatureDefinitions;
}

// Linux XP2 RVA 0x22130e0
const Resource_YieldChangeCollection& Repository::GetResource_YieldChangeDefinitions() const {
    return m_Resource_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x22130f0
const ResourceCorporationCollection& Repository::GetResourceCorporationDefinitions() const {
    return m_ResourceCorporationDefinitions;
}

// Linux XP2 RVA 0x2213100
const ResourceIndustryCollection& Repository::GetResourceIndustryDefinitions() const {
    return m_ResourceIndustryDefinitions;
}

// Linux XP2 RVA 0x2213110
const RouteCollection& Repository::GetRouteDefinitions() const {
    return m_RouteDefinitions;
}

// Linux XP2 RVA 0x2213120
const Route_ResourceCostCollection& Repository::GetRoute_ResourceCostDefinitions() const {
    return m_Route_ResourceCostDefinitions;
}

// Linux XP2 RVA 0x2213130
const Route_ValidBuildUnitCollection& Repository::GetRoute_ValidBuildUnitDefinitions() const {
    return m_Route_ValidBuildUnitDefinitions;
}

// Linux XP2 RVA 0x2213140
const Route_XP2Collection& Repository::GetRoute_XP2Definitions() const {
    return m_Route_XP2Definitions;
}

// Linux XP2 RVA 0x2213150
const SavingTypeCollection& Repository::GetSavingTypeDefinitions() const {
    return m_SavingTypeDefinitions;
}

// Linux XP2 RVA 0x2213160
const ScenarioSpecificCommandCollection& Repository::GetScenarioSpecificCommandDefinitions() const {
    return m_ScenarioSpecificCommandDefinitions;
}

// Linux XP2 RVA 0x2213170
const ScoringCategoryCollection& Repository::GetScoringCategoryDefinitions() const {
    return m_ScoringCategoryDefinitions;
}

// Linux XP2 RVA 0x2213180
const ScoringLineItemCollection& Repository::GetScoringLineItemDefinitions() const {
    return m_ScoringLineItemDefinitions;
}

// Linux XP2 RVA 0x2213190
const SeasonCollection& Repository::GetSeasonDefinitions() const {
    return m_SeasonDefinitions;
}

// Linux XP2 RVA 0x22131a0
const SecretSocietyCollection& Repository::GetSecretSocietyDefinitions() const {
    return m_SecretSocietyDefinitions;
}

// Linux XP2 RVA 0x22131b0
const SettlementPreferenceCollection& Repository::GetSettlementPreferenceDefinitions() const {
    return m_SettlementPreferenceDefinitions;
}

// Linux XP2 RVA 0x22131c0
const StartBiasFeatureCollection& Repository::GetStartBiasFeatureDefinitions() const {
    return m_StartBiasFeatureDefinitions;
}

// Linux XP2 RVA 0x22131d0
const StartBiasResourceCollection& Repository::GetStartBiasResourceDefinitions() const {
    return m_StartBiasResourceDefinitions;
}

// Linux XP2 RVA 0x22131e0
const StartBiasRiverCollection& Repository::GetStartBiasRiverDefinitions() const {
    return m_StartBiasRiverDefinitions;
}

// Linux XP2 RVA 0x22131f0
const StartBiasTerrainCollection& Repository::GetStartBiasTerrainDefinitions() const {
    return m_StartBiasTerrainDefinitions;
}

// Linux XP2 RVA 0x2213200
const StartEraCollection& Repository::GetStartEraDefinitions() const {
    return m_StartEraDefinitions;
}

// Linux XP2 RVA 0x2213210
const StartEra_XP2Collection& Repository::GetStartEra_XP2Definitions() const {
    return m_StartEra_XP2Definitions;
}

// Linux XP2 RVA 0x2213220
const StartingBoostedCivicCollection& Repository::GetStartingBoostedCivicDefinitions() const {
    return m_StartingBoostedCivicDefinitions;
}

// Linux XP2 RVA 0x2213230
const StartingBoostedTechnologyCollection& Repository::GetStartingBoostedTechnologyDefinitions() const {
    return m_StartingBoostedTechnologyDefinitions;
}

// Linux XP2 RVA 0x2213240
const StartingBuildingCollection& Repository::GetStartingBuildingDefinitions() const {
    return m_StartingBuildingDefinitions;
}

// Linux XP2 RVA 0x2213250
const StartingCivicCollection& Repository::GetStartingCivicDefinitions() const {
    return m_StartingCivicDefinitions;
}

// Linux XP2 RVA 0x2213260
const StartingGovernmentCollection& Repository::GetStartingGovernmentDefinitions() const {
    return m_StartingGovernmentDefinitions;
}

// Linux XP2 RVA 0x2213270
const StrategyCollection& Repository::GetStrategyDefinitions() const {
    return m_StrategyDefinitions;
}

// Linux XP2 RVA 0x2213280
const Strategy_PriorityCollection& Repository::GetStrategy_PriorityDefinitions() const {
    return m_Strategy_PriorityDefinitions;
}

// Linux XP2 RVA 0x2213290
const Strategy_YieldPriorityCollection& Repository::GetStrategy_YieldPriorityDefinitions() const {
    return m_Strategy_YieldPriorityDefinitions;
}

// Linux XP2 RVA 0x22132a0
const StrategyConditionCollection& Repository::GetStrategyConditionDefinitions() const {
    return m_StrategyConditionDefinitions;
}

// Linux XP2 RVA 0x22132b0
const TargetTypeCollection& Repository::GetTargetTypeDefinitions() const {
    return m_TargetTypeDefinitions;
}

// Linux XP2 RVA 0x22132c0
const TechnologyCollection& Repository::GetTechnologyDefinitions() const {
    return m_TechnologyDefinitions;
}

// Linux XP2 RVA 0x22132d0
const Technology_XP2Collection& Repository::GetTechnology_XP2Definitions() const {
    return m_Technology_XP2Definitions;
}

// Linux XP2 RVA 0x22132e0
const TechnologyPrereqCollection& Repository::GetTechnologyPrereqDefinitions() const {
    return m_TechnologyPrereqDefinitions;
}

// Linux XP2 RVA 0x22132f0
const TechnologyRandomCostCollection& Repository::GetTechnologyRandomCostDefinitions() const {
    return m_TechnologyRandomCostDefinitions;
}

// Linux XP2 RVA 0x2213300
const TerrainCollection& Repository::GetTerrainDefinitions() const {
    return m_TerrainDefinitions;
}

// Linux XP2 RVA 0x2213310
const Terrain_YieldChangeCollection& Repository::GetTerrain_YieldChangeDefinitions() const {
    return m_Terrain_YieldChangeDefinitions;
}

// Linux XP2 RVA 0x2213320
const TerrainClassCollection& Repository::GetTerrainClassDefinitions() const {
    return m_TerrainClassDefinitions;
}

// Linux XP2 RVA 0x2213330
const TraitCollection& Repository::GetTraitDefinitions() const {
    return m_TraitDefinitions;
}

// Linux XP2 RVA 0x2213340
const TraitModifierCollection& Repository::GetTraitModifierDefinitions() const {
    return m_TraitModifierDefinitions;
}

// Linux XP2 RVA 0x2213350
const TriggeredBehaviorTreeCollection& Repository::GetTriggeredBehaviorTreeDefinitions() const {
    return m_TriggeredBehaviorTreeDefinitions;
}

// Linux XP2 RVA 0x2213360
const TurnPhaseCollection& Repository::GetTurnPhaseDefinitions() const {
    return m_TurnPhaseDefinitions;
}

// Linux XP2 RVA 0x2213370
const TurnSegmentCollection& Repository::GetTurnSegmentDefinitions() const {
    return m_TurnSegmentDefinitions;
}

// Linux XP2 RVA 0x2213380
const TurnTimerCollection& Repository::GetTurnTimerDefinitions() const {
    return m_TurnTimerDefinitions;
}

// Linux XP2 RVA 0x2213390
const TypeCollection& Repository::GetTypeDefinitions() const {
    return m_TypeDefinitions;
}

// Linux XP2 RVA 0x22133a0
const UnitCollection& Repository::GetUnitDefinitions() const {
    return m_UnitDefinitions;
}

// Linux XP2 RVA 0x22133b0
const Unit_BuildingPrereqCollection& Repository::GetUnit_BuildingPrereqDefinitions() const {
    return m_Unit_BuildingPrereqDefinitions;
}

// Linux XP2 RVA 0x22133c0
const Unit_MODECollection& Repository::GetUnit_MODEDefinitions() const {
    return m_Unit_MODEDefinitions;
}

// Linux XP2 RVA 0x22133d0
const Unit_RebellionTagCollection& Repository::GetUnit_RebellionTagDefinitions() const {
    return m_Unit_RebellionTagDefinitions;
}

// Linux XP2 RVA 0x22133e0
const Unit_RockbandResult_XP2Collection& Repository::GetUnit_RockbandResult_XP2Definitions() const {
    return m_Unit_RockbandResult_XP2Definitions;
}

// Linux XP2 RVA 0x22133f0
const Unit_XP2Collection& Repository::GetUnit_XP2Definitions() const {
    return m_Unit_XP2Definitions;
}

// Linux XP2 RVA 0x2213400
const UnitAbilityCollection& Repository::GetUnitAbilityDefinitions() const {
    return m_UnitAbilityDefinitions;
}

// Linux XP2 RVA 0x2213410
const UnitAbilityModifierCollection& Repository::GetUnitAbilityModifierDefinitions() const {
    return m_UnitAbilityModifierDefinitions;
}

// Linux XP2 RVA 0x2213420
const UnitAiInfoCollection& Repository::GetUnitAiInfoDefinitions() const {
    return m_UnitAiInfoDefinitions;
}

// Linux XP2 RVA 0x2213430
const UnitAiTypeCollection& Repository::GetUnitAiTypeDefinitions() const {
    return m_UnitAiTypeDefinitions;
}

// Linux XP2 RVA 0x2213440
const UnitCaptureCollection& Repository::GetUnitCaptureDefinitions() const {
    return m_UnitCaptureDefinitions;
}

// Linux XP2 RVA 0x2213450
const UnitCommandCollection& Repository::GetUnitCommandDefinitions() const {
    return m_UnitCommandDefinitions;
}

// Linux XP2 RVA 0x2213460
const UnitOperationCollection& Repository::GetUnitOperationDefinitions() const {
    return m_UnitOperationDefinitions;
}

// Linux XP2 RVA 0x2213470
const UnitOperation_XP2Collection& Repository::GetUnitOperation_XP2Definitions() const {
    return m_UnitOperation_XP2Definitions;
}

// Linux XP2 RVA 0x2213480
const UnitPromotionCollection& Repository::GetUnitPromotionDefinitions() const {
    return m_UnitPromotionDefinitions;
}

// Linux XP2 RVA 0x2213490
const UnitPromotionClassCollection& Repository::GetUnitPromotionClassDefinitions() const {
    return m_UnitPromotionClassDefinitions;
}

// Linux XP2 RVA 0x22134a0
const UnitPromotionPrereqCollection& Repository::GetUnitPromotionPrereqDefinitions() const {
    return m_UnitPromotionPrereqDefinitions;
}

// Linux XP2 RVA 0x22134b0
const UnitReplaceCollection& Repository::GetUnitReplaceDefinitions() const {
    return m_UnitReplaceDefinitions;
}

// Linux XP2 RVA 0x22134c0
const UnitRetreat_XP1Collection& Repository::GetUnitRetreat_XP1Definitions() const {
    return m_UnitRetreat_XP1Definitions;
}

// Linux XP2 RVA 0x22134d0
const UnitUpgradeCollection& Repository::GetUnitUpgradeDefinitions() const {
    return m_UnitUpgradeDefinitions;
}

// Linux XP2 RVA 0x22134e0
const VictoryCollection& Repository::GetVictoryDefinitions() const {
    return m_VictoryDefinitions;
}

// Linux XP2 RVA 0x22134f0
const VisibilityCollection& Repository::GetVisibilityDefinitions() const {
    return m_VisibilityDefinitions;
}

// Linux XP2 RVA 0x2213500
const Visibility_XP2Collection& Repository::GetVisibility_XP2Definitions() const {
    return m_Visibility_XP2Definitions;
}

// Linux XP2 RVA 0x2213510
const VotingBlockerCollection& Repository::GetVotingBlockerDefinitions() const {
    return m_VotingBlockerDefinitions;
}

// Linux XP2 RVA 0x2213520
const WarCollection& Repository::GetWarDefinitions() const {
    return m_WarDefinitions;
}

// Linux XP2 RVA 0x2213530
const WMDCollection& Repository::GetWMDDefinitions() const {
    return m_WMDDefinitions;
}

// Linux XP2 RVA 0x2213540
const YieldCollection& Repository::GetYieldDefinitions() const {
    return m_YieldDefinitions;
}

} // namespace GameCore::Definition
