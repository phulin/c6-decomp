#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaSecondExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaTagCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaTrait.hpp"
#include "GameCore/Definition/AgendaTraitCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiBuildSpecializationCollectionBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecializationPriorityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiEventCollectionBuilder.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/AiListCollectionBuilder.hpp"
#include "GameCore/Definition/AiListMaxDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiListMinDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiOperationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/AiScoutUseCollectionBuilder.hpp"
#include "GameCore/Definition/AllianceActionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AllianceCollectionBuilder.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "GameCore/Definition/AllianceEffectCollectionBuilder.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/AllowedMoveCollectionBuilder.hpp"
#include "GameCore/Definition/AppealHousingChangeCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianAttackForceCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForceMinDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "GameCore/Definition/BarbarianTribeForceCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSetCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BeliefClassCollectionBuilder.hpp"
#include "GameCore/Definition/BeliefCollectionBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBoostReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBoostingCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBoostingTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostCollectionBuilder.hpp"
#include "GameCore/Definition/BoostDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostGovernmentTierReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostHandlerBoostTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostHandlerCollectionBuilder.hpp"
#include "GameCore/Definition/BoostImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostNameCollectionBuilder.hpp"
#include "GameCore/Definition/BoostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostUnit1ReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostUnit2ReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingAdjacentDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingAdjacentImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingAdjacentResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingConditionBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingDependentBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/BuildingPrereqBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPurchaseYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingReplaceBaseBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingReplaceReplacementBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingRequiredFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingUnitsPermittedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingValidFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingYieldDistrictCopyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingYieldsPerEraPropertyBuilder.hpp"
#include "GameCore/Definition/Building_BuildChargeProductionCollectionBuilder.hpp"
#include "GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Building_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_GreatPersonPointBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"
#include "GameCore/Definition/Building_ResourceCostBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Building_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2BuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Building_XP2BuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldPerEraCollectionBuilder.hpp"
#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Definition/CalendarCollectionBuilder.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityEventCollectionBuilder.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CityNameCollectionBuilder.hpp"
#include "GameCore/Definition/CivicBoostCollectionRefPropertyBuilder.hpp"
#include "GameCore/Definition/CivicBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicCollectionBuilder.hpp"
#include "GameCore/Definition/CivicDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicMandatoryObsoleteCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicObsoleteCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicPolicyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicRandomCostCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/CivicStartingCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationCitizenNameCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationCitizenNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationCityNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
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
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Functions.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

void Repository::BuildAdjacencyToCivilizations(DefinitionCollectionBuilder& builder) {
    builder.BuildCollection<Adjacency_YieldChangeCollectionBuilder>(m_Adjacency_YieldChangeDefinitions);
    builder.BuildCollection<Adjacent_AppealYieldChangeCollectionBuilder>(m_Adjacent_AppealYieldChangeDefinitions);
    builder.BuildCollection<AgendaCollectionBuilder>(m_AgendaDefinitions);
    builder.BuildCollection<AgendaPreferredLeaderCollectionBuilder>(m_AgendaPreferredLeaderDefinitions);
    builder.BuildCollection<AgendaTagCollectionBuilder>(m_AgendaTagDefinitions);
    builder.BuildCollection<AgendaTraitCollectionBuilder>(m_AgendaTraitDefinitions);
    builder.BuildCollection<AiBuildSpecializationCollectionBuilder>(m_AiBuildSpecializationDefinitions);
    builder.BuildCollection<AiEventCollectionBuilder>(m_AiEventDefinitions);
    builder.BuildCollection<AiListCollectionBuilder>(m_AiListDefinitions);
    builder.BuildCollection<AiOperationTypeCollectionBuilder>(m_AiOperationTypeDefinitions);
    builder.BuildCollection<AiScoutUseCollectionBuilder>(m_AiScoutUseDefinitions);
    builder.BuildCollection<AllianceCollectionBuilder>(m_AllianceDefinitions);
    builder.BuildCollection<AllianceEffectCollectionBuilder>(m_AllianceEffectDefinitions);
    builder.BuildCollection<AllowedMoveCollectionBuilder>(m_AllowedMoveDefinitions);
    builder.BuildCollection<AppealHousingChangeCollectionBuilder>(m_AppealHousingChangeDefinitions);
    builder.BuildCollection<BarbarianAttackForceCollectionBuilder>(m_BarbarianAttackForceDefinitions);
    builder.BuildCollection<BarbarianTribeCollectionBuilder>(m_BarbarianTribeDefinitions);
    builder.BuildCollection<BarbarianTribe_ExtraUnitCollectionBuilder>(m_BarbarianTribe_ExtraUnitDefinitions);
    builder.BuildCollection<BarbarianTribe_MapConditionCollectionBuilder>(m_BarbarianTribe_MapConditionDefinitions);
    builder.BuildCollection<BarbarianTribe_MapConditionSetCollectionBuilder>(m_BarbarianTribe_MapConditionSetDefinitions);
    builder.BuildCollection<BarbarianTribe_UnitConditionCollectionBuilder>(m_BarbarianTribe_UnitConditionDefinitions);
    builder.BuildCollection<BarbarianTribeForceCollectionBuilder>(m_BarbarianTribeForceDefinitions);
    builder.BuildCollection<BarbarianTribeNameCollectionBuilder>(m_BarbarianTribeNameDefinitions);
    builder.BuildCollection<BehaviorTreeCollectionBuilder>(m_BehaviorTreeDefinitions);
    builder.BuildCollection<BeliefCollectionBuilder>(m_BeliefDefinitions);
    builder.BuildCollection<BeliefClassCollectionBuilder>(m_BeliefClassDefinitions);
    builder.BuildCollection<BonusMinorStartingUnitCollectionBuilder>(m_BonusMinorStartingUnitDefinitions);
    builder.BuildCollection<BoostCollectionBuilder>(m_BoostDefinitions);
    builder.BuildCollection<BoostHandlerCollectionBuilder>(m_BoostHandlerDefinitions);
    builder.BuildCollection<BoostNameCollectionBuilder>(m_BoostNameDefinitions);
    builder.BuildCollection<BuildingCollectionBuilder>(m_BuildingDefinitions);
    builder.BuildCollection<Building_BuildChargeProductionCollectionBuilder>(m_Building_BuildChargeProductionDefinitions);
    builder.BuildCollection<Building_CitizenYieldChangeCollectionBuilder>(m_Building_CitizenYieldChangeDefinitions);
    builder.BuildCollection<Building_GreatPersonPointCollectionBuilder>(m_Building_GreatPersonPointDefinitions);
    builder.BuildCollection<Building_GreatWorkCollectionBuilder>(m_Building_GreatWorkDefinitions);
    builder.BuildCollection<Building_ResourceCostCollectionBuilder>(m_Building_ResourceCostDefinitions);
    builder.BuildCollection<Building_TourismBomb_XP2CollectionBuilder>(m_Building_TourismBomb_XP2Definitions);
    builder.BuildCollection<Building_XP2CollectionBuilder>(m_Building_XP2Definitions);
    builder.BuildCollection<Building_YieldChangeCollectionBuilder>(m_Building_YieldChangeDefinitions);
    builder.BuildCollection<Building_YieldChangeBonusWithPowerCollectionBuilder>(m_Building_YieldChangeBonusWithPowerDefinitions);
    builder.BuildCollection<Building_YieldDistrictCopyCollectionBuilder>(m_Building_YieldDistrictCopyDefinitions);
    builder.BuildCollection<Building_YieldPerEraCollectionBuilder>(m_Building_YieldPerEraDefinitions);
    builder.BuildCollection<BuildingConditionCollectionBuilder>(m_BuildingConditionDefinitions);
    builder.BuildCollection<BuildingPrereqCollectionBuilder>(m_BuildingPrereqDefinitions);
    builder.BuildCollection<BuildingReplaceCollectionBuilder>(m_BuildingReplaceDefinitions);
    builder.BuildCollection<CalendarCollectionBuilder>(m_CalendarDefinitions);
    builder.BuildCollection<CityEventCollectionBuilder>(m_CityEventDefinitions);
    builder.BuildCollection<CityNameCollectionBuilder>(m_CityNameDefinitions);
    builder.BuildCollection<CivicCollectionBuilder>(m_CivicDefinitions);
    builder.BuildCollection<Civic_XP2CollectionBuilder>(m_Civic_XP2Definitions);
    builder.BuildCollection<CivicPrereqCollectionBuilder>(m_CivicPrereqDefinitions);
    builder.BuildCollection<CivicRandomCostCollectionBuilder>(m_CivicRandomCostDefinitions);
    builder.BuildCollection<CivilizationCollectionBuilder>(m_CivilizationDefinitions);
    builder.BuildCollection<CivilizationCitizenNameCollectionBuilder>(m_CivilizationCitizenNameDefinitions);
}

void Repository::ResolveAdjacencyToCivilizations(DefinitionCollectionBuilder& builder) {
    builder.ResolveProperties<Adjacency_YieldChangeCollectionBuilder>(m_Adjacency_YieldChangeDefinitions);
    builder.ResolveProperties<Adjacent_AppealYieldChangeCollectionBuilder>(m_Adjacent_AppealYieldChangeDefinitions);
    builder.ResolveProperties<AgendaCollectionBuilder>(m_AgendaDefinitions);
    builder.ResolveProperties<AgendaPreferredLeaderCollectionBuilder>(m_AgendaPreferredLeaderDefinitions);
    builder.ResolveProperties<AgendaTagCollectionBuilder>(m_AgendaTagDefinitions);
    builder.ResolveProperties<AgendaTraitCollectionBuilder>(m_AgendaTraitDefinitions);
    builder.ResolveProperties<AiBuildSpecializationCollectionBuilder>(m_AiBuildSpecializationDefinitions);
    builder.ResolveProperties<AiEventCollectionBuilder>(m_AiEventDefinitions);
    builder.ResolveProperties<AiListCollectionBuilder>(m_AiListDefinitions);
    builder.ResolveProperties<AiOperationTypeCollectionBuilder>(m_AiOperationTypeDefinitions);
    builder.ResolveProperties<AiScoutUseCollectionBuilder>(m_AiScoutUseDefinitions);
    builder.ResolveProperties<AllianceCollectionBuilder>(m_AllianceDefinitions);
    builder.ResolveProperties<AllianceEffectCollectionBuilder>(m_AllianceEffectDefinitions);
    builder.ResolveProperties<AllowedMoveCollectionBuilder>(m_AllowedMoveDefinitions);
    builder.ResolveProperties<AppealHousingChangeCollectionBuilder>(m_AppealHousingChangeDefinitions);
    builder.ResolveProperties<BarbarianAttackForceCollectionBuilder>(m_BarbarianAttackForceDefinitions);
    builder.ResolveProperties<BarbarianTribeCollectionBuilder>(m_BarbarianTribeDefinitions);
    builder.ResolveProperties<BarbarianTribe_ExtraUnitCollectionBuilder>(m_BarbarianTribe_ExtraUnitDefinitions);
    builder.ResolveProperties<BarbarianTribe_MapConditionCollectionBuilder>(m_BarbarianTribe_MapConditionDefinitions);
    builder.ResolveProperties<BarbarianTribe_MapConditionSetCollectionBuilder>(m_BarbarianTribe_MapConditionSetDefinitions);
    builder.ResolveProperties<BarbarianTribe_UnitConditionCollectionBuilder>(m_BarbarianTribe_UnitConditionDefinitions);
    builder.ResolveProperties<BarbarianTribeForceCollectionBuilder>(m_BarbarianTribeForceDefinitions);
    builder.ResolveProperties<BarbarianTribeNameCollectionBuilder>(m_BarbarianTribeNameDefinitions);
    builder.ResolveProperties<BehaviorTreeCollectionBuilder>(m_BehaviorTreeDefinitions);
    builder.ResolveProperties<BeliefCollectionBuilder>(m_BeliefDefinitions);
    builder.ResolveProperties<BeliefClassCollectionBuilder>(m_BeliefClassDefinitions);
    builder.ResolveProperties<BonusMinorStartingUnitCollectionBuilder>(m_BonusMinorStartingUnitDefinitions);
    builder.ResolveProperties<BoostCollectionBuilder>(m_BoostDefinitions);
    builder.ResolveProperties<BoostHandlerCollectionBuilder>(m_BoostHandlerDefinitions);
    builder.ResolveProperties<BoostNameCollectionBuilder>(m_BoostNameDefinitions);
    builder.ResolveProperties<BuildingCollectionBuilder>(m_BuildingDefinitions);
    builder.ResolveProperties<Building_BuildChargeProductionCollectionBuilder>(m_Building_BuildChargeProductionDefinitions);
    builder.ResolveProperties<Building_CitizenYieldChangeCollectionBuilder>(m_Building_CitizenYieldChangeDefinitions);
    builder.ResolveProperties<Building_GreatPersonPointCollectionBuilder>(m_Building_GreatPersonPointDefinitions);
    builder.ResolveProperties<Building_GreatWorkCollectionBuilder>(m_Building_GreatWorkDefinitions);
    builder.ResolveProperties<Building_ResourceCostCollectionBuilder>(m_Building_ResourceCostDefinitions);
    builder.ResolveProperties<Building_TourismBomb_XP2CollectionBuilder>(m_Building_TourismBomb_XP2Definitions);
    builder.ResolveProperties<Building_XP2CollectionBuilder>(m_Building_XP2Definitions);
    builder.ResolveProperties<Building_YieldChangeCollectionBuilder>(m_Building_YieldChangeDefinitions);
    builder.ResolveProperties<Building_YieldChangeBonusWithPowerCollectionBuilder>(m_Building_YieldChangeBonusWithPowerDefinitions);
    builder.ResolveProperties<Building_YieldDistrictCopyCollectionBuilder>(m_Building_YieldDistrictCopyDefinitions);
    builder.ResolveProperties<Building_YieldPerEraCollectionBuilder>(m_Building_YieldPerEraDefinitions);
    builder.ResolveProperties<BuildingConditionCollectionBuilder>(m_BuildingConditionDefinitions);
    builder.ResolveProperties<BuildingPrereqCollectionBuilder>(m_BuildingPrereqDefinitions);
    builder.ResolveProperties<BuildingReplaceCollectionBuilder>(m_BuildingReplaceDefinitions);
    builder.ResolveProperties<CalendarCollectionBuilder>(m_CalendarDefinitions);
    builder.ResolveProperties<CityEventCollectionBuilder>(m_CityEventDefinitions);
    builder.ResolveProperties<CityNameCollectionBuilder>(m_CityNameDefinitions);
    builder.ResolveProperties<CivicCollectionBuilder>(m_CivicDefinitions);
    builder.ResolveProperties<Civic_XP2CollectionBuilder>(m_Civic_XP2Definitions);
    builder.ResolveProperties<CivicPrereqCollectionBuilder>(m_CivicPrereqDefinitions);
    builder.ResolveProperties<CivicRandomCostCollectionBuilder>(m_CivicRandomCostDefinitions);
    builder.ResolveProperties<CivilizationCollectionBuilder>(m_CivilizationDefinitions);
    builder.ResolveProperties<CivilizationCitizenNameCollectionBuilder>(m_CivilizationCitizenNameDefinitions);
}

// Linux XP2 RVA 0x21e7cc0
void ResolveReferences_Adjacency_YieldChangeDistrictReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const DistrictCollection& targets) {
    Adjacency_YieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7cd0
void ResolveReferences_Adjacency_YieldChangeFeatureReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const FeatureCollection& targets) {
    Adjacency_YieldChangeFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7ce0
void ResolveReferences_Adjacency_YieldChangeImprovementReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const ImprovementCollection& targets) {
    Adjacency_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7cf0
void ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const CivicCollection& targets) {
    Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d00
void ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const TechnologyCollection& targets) {
    Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d10
void ResolveReferences_Adjacency_YieldChangePrereqCivicReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const CivicCollection& targets) {
    Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d20
void ResolveReferences_Adjacency_YieldChangePrereqTechReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const TechnologyCollection& targets) {
    Adjacency_YieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d30
void ResolveReferences_Adjacency_YieldChangeTerrainReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const TerrainCollection& targets) {
    Adjacency_YieldChangeTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d40
void ResolveReferences_Adjacency_YieldChangeYieldTypeReference(Database::IDatabaseConnection1* db,
        Adjacency_YieldChangeCollection& rows, const YieldCollection& targets) {
    Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7f70
void ResolveReferences_Adjacent_AppealYieldChangeYieldReference(Database::IDatabaseConnection1* db,
        Adjacent_AppealYieldChangeCollection& rows, const YieldCollection& targets) {
    Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81a0
void ResolveReferences_AgendaFirstExclusions(Database::IDatabaseConnection1* db,
        AgendaCollection& rows, const AgendaCollection& targets) {
    AgendaFirstExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81b0
void ResolveReferences_AgendaRandomAgendaCollection(Database::IDatabaseConnection1* db,
        AgendaCollection& rows, const RandomAgendaCollection& targets) {
    AgendaRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81c0
void ResolveReferences_AgendaSecondExclusions(Database::IDatabaseConnection1* db,
        AgendaCollection& rows, const AgendaCollection& targets) {
    AgendaSecondExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81d0
void ResolveReferences_AgendaTraitCollection(Database::IDatabaseConnection1* db,
        AgendaCollection& rows, const TraitCollection& targets) {
    AgendaTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8300
void ResolveReferences_AgendaPreferredLeaderLeaderReference(Database::IDatabaseConnection1* db,
        AgendaPreferredLeaderCollection& rows, const LeaderCollection& targets) {
    AgendaPreferredLeaderLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8310
void ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(Database::IDatabaseConnection1* db,
        AgendaPreferredLeaderCollection& rows, const RandomAgendaCollection& targets) {
    AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8400
void ResolveReferences_AgendaTagRandomAgendaCollection(Database::IDatabaseConnection1* db,
        AgendaTagCollection& rows, const AgendaCollection& targets) {
    AgendaTagRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8750
void ResolveReferences_AiBuildSpecializationPriorityReference(Database::IDatabaseConnection1* db,
        AiBuildSpecializationCollection& rows, const YieldCollection& targets) {
    AiBuildSpecializationPriorityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8760
void ResolveReferences_AiBuildSpecializationYieldReference(Database::IDatabaseConnection1* db,
        AiBuildSpecializationCollection& rows, const YieldCollection& targets) {
    AiBuildSpecializationYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8bd0
void ResolveReferences_AiListMaxDifficultyReference(Database::IDatabaseConnection1* db,
        AiListCollection& rows, const DifficultyCollection& targets) {
    AiListMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8be0
void ResolveReferences_AiListMinDifficultyReference(Database::IDatabaseConnection1* db,
        AiListCollection& rows, const DifficultyCollection& targets) {
    AiListMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8fa0
void ResolveReferences_AllianceActionCollection(Database::IDatabaseConnection1* db,
        AllianceCollection& rows, const DiplomaticActionCollection& targets) {
    AllianceActionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9970
void ResolveReferences_BarbarianAttackForceMaxDifficultyReference(Database::IDatabaseConnection1* db,
        BarbarianAttackForceCollection& rows, const DifficultyCollection& targets) {
    BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9980
void ResolveReferences_BarbarianAttackForceMinDifficultyReference(Database::IDatabaseConnection1* db,
        BarbarianAttackForceCollection& rows, const DifficultyCollection& targets) {
    BarbarianAttackForceMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f40
void ResolveReferences_BarbarianTribeAttackCollection(Database::IDatabaseConnection1* db,
        BarbarianTribeCollection& rows, const BarbarianAttackForceCollection& targets) {
    BarbarianTribeAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f50
void ResolveReferences_BarbarianTribeRequiredResourceReference(Database::IDatabaseConnection1* db,
        BarbarianTribeCollection& rows, const ResourceCollection& targets) {
    BarbarianTribeRequiredResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f60
void ResolveReferences_BarbarianTribeTribeNames(Database::IDatabaseConnection1* db,
        BarbarianTribeCollection& rows, const BarbarianTribeNameCollection& targets) {
    BarbarianTribeTribeNamesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eaaf0
void ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(Database::IDatabaseConnection1* db,
        BarbarianTribe_MapConditionCollection& rows, const BarbarianTribe_MapConditionSetCollection& targets) {
    BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eacc0
void ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(Database::IDatabaseConnection1* db,
        BarbarianTribe_MapConditionSetCollection& rows, const BarbarianTribeCollection& targets) {
    BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ea610
void ResolveReferences_BarbarianTribeNameAttackCollection(Database::IDatabaseConnection1* db,
        BarbarianTribeNameCollection& rows, const BarbarianAttackForceCollection& targets) {
    BarbarianTribeNameAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ea620
void ResolveReferences_BarbarianTribeNameTribeTypeReference(Database::IDatabaseConnection1* db,
        BarbarianTribeNameCollection& rows, const BarbarianTribeCollection& targets) {
    BarbarianTribeNameTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eafd0
void ResolveReferences_BehaviorTreeTriggerCollection(Database::IDatabaseConnection1* db,
        BehaviorTreeCollection& rows, const TriggeredBehaviorTreeCollection& targets) {
    BehaviorTreeTriggerCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb1a0
void ResolveReferences_BeliefBeliefClassTypeReference(Database::IDatabaseConnection1* db,
        BeliefCollection& rows, const BeliefClassCollection& targets) {
    BeliefBeliefClassTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb570
void ResolveReferences_BonusMinorStartingUnitDifficultyReference(Database::IDatabaseConnection1* db,
        BonusMinorStartingUnitCollection& rows, const DifficultyCollection& targets) {
    BonusMinorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb580
void ResolveReferences_BonusMinorStartingUnitEraReference(Database::IDatabaseConnection1* db,
        BonusMinorStartingUnitCollection& rows, const EraCollection& targets) {
    BonusMinorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb590
void ResolveReferences_BonusMinorStartingUnitUnitReference(Database::IDatabaseConnection1* db,
        BonusMinorStartingUnitCollection& rows, const UnitCollection& targets) {
    BonusMinorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfb0
void ResolveReferences_BoostBoostingCivicReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const CivicCollection& targets) {
    BoostBoostingCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfc0
void ResolveReferences_BoostBoostingTechReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const TechnologyCollection& targets) {
    BoostBoostingTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfd0
void ResolveReferences_BoostBoostReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const BoostNameCollection& targets) {
    BoostBoostReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfe0
void ResolveReferences_BoostBuildingReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const BuildingCollection& targets) {
    BoostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebff0
void ResolveReferences_BoostCivicReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const CivicCollection& targets) {
    BoostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec000
void ResolveReferences_BoostDistrictReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const DistrictCollection& targets) {
    BoostDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec010
void ResolveReferences_BoostGovernmentTierReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const GovernmentTierCollection& targets) {
    BoostGovernmentTierReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec020
void ResolveReferences_BoostImprovementReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const ImprovementCollection& targets) {
    BoostImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec030
void ResolveReferences_BoostResourceReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const ResourceCollection& targets) {
    BoostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec040
void ResolveReferences_BoostTechnologyReference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const TechnologyCollection& targets) {
    BoostTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec050
void ResolveReferences_BoostUnit1Reference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const UnitCollection& targets) {
    BoostUnit1ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec060
void ResolveReferences_BoostUnit2Reference(Database::IDatabaseConnection1* db,
        BoostCollection& rows, const UnitCollection& targets) {
    BoostUnit2ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec560
void ResolveReferences_BoostHandlerBoostTypeReference(Database::IDatabaseConnection1* db,
        BoostHandlerCollection& rows, const BoostNameCollection& targets) {
    BoostHandlerBoostTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed560
void ResolveReferences_BuildingAdjacentDistrictReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const DistrictCollection& targets) {
    BuildingAdjacentDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed570
void ResolveReferences_BuildingAdjacentImprovementReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const ImprovementCollection& targets) {
    BuildingAdjacentImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed580
void ResolveReferences_BuildingAdjacentResourceReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const ResourceCollection& targets) {
    BuildingAdjacentResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed590
void ResolveReferences_BuildingCitizenYieldChangesReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const Building_CitizenYieldChangeCollection& targets) {
    BuildingCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5a0
void ResolveReferences_BuildingCityAdjacentTerrainReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const TerrainCollection& targets) {
    BuildingCityAdjacentTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5b0
void ResolveReferences_BuildingDependentBuildingCollection(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const BuildingCollection& targets) {
    BuildingDependentBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5c0
void ResolveReferences_BuildingGreatPersonPointsReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const Building_GreatPersonPointCollection& targets) {
    BuildingGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5d0
void ResolveReferences_BuildingGreatWorkCollection(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const Building_GreatWorkCollection& targets) {
    BuildingGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5e0
void ResolveReferences_BuildingMutuallyExclusiveBuildingReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const MutuallyExclusiveBuildingCollection& targets) {
    BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5f0
void ResolveReferences_BuildingPrereqBuildingCollection(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const BuildingCollection& targets) {
    BuildingPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed600
void ResolveReferences_BuildingPrereqCivicReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const CivicCollection& targets) {
    BuildingPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed610
void ResolveReferences_BuildingPrereqDistrictReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const DistrictCollection& targets) {
    BuildingPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed620
void ResolveReferences_BuildingPrereqTechReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const TechnologyCollection& targets) {
    BuildingPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed630
void ResolveReferences_BuildingPurchaseYieldReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const YieldCollection& targets) {
    BuildingPurchaseYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed640
void ResolveReferences_BuildingReplacedByCollection(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const BuildingReplaceCollection& targets) {
    BuildingReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed650
void ResolveReferences_BuildingReplacesCollection(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const BuildingReplaceCollection& targets) {
    BuildingReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed660
void ResolveReferences_BuildingRequiredFeatures(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const FeatureCollection& targets) {
    BuildingRequiredFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed670
void ResolveReferences_BuildingStartingBuildingCollection(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const StartingBuildingCollection& targets) {
    BuildingStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed680
void ResolveReferences_BuildingTraitReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const TraitCollection& targets) {
    BuildingTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed690
void ResolveReferences_BuildingUnitsPermittedCollection(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const UnitCollection& targets) {
    BuildingUnitsPermittedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6a0
void ResolveReferences_BuildingValidFeatures(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const FeatureCollection& targets) {
    BuildingValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6b0
void ResolveReferences_BuildingValidTerrains(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const TerrainCollection& targets) {
    BuildingValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6c0
void ResolveReferences_BuildingYieldChanges(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const Building_YieldChangeCollection& targets) {
    BuildingYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6d0
void ResolveReferences_BuildingYieldDistrictCopyReference(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const Building_YieldDistrictCopyCollection& targets) {
    BuildingYieldDistrictCopyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6e0
void ResolveReferences_BuildingYieldsPerEra(Database::IDatabaseConnection1* db,
        BuildingCollection& rows, const Building_YieldPerEraCollection& targets) {
    BuildingYieldsPerEraPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21edce0
void ResolveReferences_Building_CitizenYieldChangeYieldReference(Database::IDatabaseConnection1* db,
        Building_CitizenYieldChangeCollection& rows, const YieldCollection& targets) {
    Building_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ede10
void ResolveReferences_Building_GreatPersonPointBuildingReference(Database::IDatabaseConnection1* db,
        Building_GreatPersonPointCollection& rows, const BuildingCollection& targets) {
    Building_GreatPersonPointBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ede20
void ResolveReferences_Building_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1* db,
        Building_GreatPersonPointCollection& rows, const GreatPersonClassCollection& targets) {
    Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee0f0
void ResolveReferences_Building_GreatWorkValidObjectTypes(Database::IDatabaseConnection1* db,
        Building_GreatWorkCollection& rows, const GreatWorkObjectTypeCollection& targets) {
    Building_GreatWorkValidObjectTypesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee240
void ResolveReferences_Building_ResourceCostBuildingReference(Database::IDatabaseConnection1* db,
        Building_ResourceCostCollection& rows, const BuildingCollection& targets) {
    Building_ResourceCostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee250
void ResolveReferences_Building_ResourceCostResourceReference(Database::IDatabaseConnection1* db,
        Building_ResourceCostCollection& rows, const ResourceCollection& targets) {
    Building_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee360
void ResolveReferences_Building_TourismBomb_XP2BuildingReference(Database::IDatabaseConnection1* db,
        Building_TourismBomb_XP2Collection& rows, const BuildingCollection& targets) {
    Building_TourismBomb_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee630
void ResolveReferences_Building_XP2BuildingReference(Database::IDatabaseConnection1* db,
        Building_XP2Collection& rows, const BuildingCollection& targets) {
    Building_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee640
void ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(Database::IDatabaseConnection1* db,
        Building_XP2Collection& rows, const ResourceCollection& targets) {
    Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee790
void ResolveReferences_Building_YieldChangeYieldReference(Database::IDatabaseConnection1* db,
        Building_YieldChangeCollection& rows, const YieldCollection& targets) {
    Building_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee8e0
void ResolveReferences_Building_YieldChangeBonusWithPowerYieldReference(Database::IDatabaseConnection1* db,
        Building_YieldChangeBonusWithPowerCollection& rows, const YieldCollection& targets) {
    Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea30
void ResolveReferences_Building_YieldDistrictCopyBuildingReference(Database::IDatabaseConnection1* db,
        Building_YieldDistrictCopyCollection& rows, const BuildingCollection& targets) {
    Building_YieldDistrictCopyBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea40
void ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(Database::IDatabaseConnection1* db,
        Building_YieldDistrictCopyCollection& rows, const YieldCollection& targets) {
    Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea50
void ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(Database::IDatabaseConnection1* db,
        Building_YieldDistrictCopyCollection& rows, const YieldCollection& targets) {
    Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed7f0
void ResolveReferences_BuildingConditionBuildingReference(Database::IDatabaseConnection1* db,
        BuildingConditionCollection& rows, const BuildingCollection& targets) {
    BuildingConditionBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed900
void ResolveReferences_BuildingPrereqBuildingReference(Database::IDatabaseConnection1* db,
        BuildingPrereqCollection& rows, const BuildingCollection& targets) {
    BuildingPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed910
void ResolveReferences_BuildingPrereqPrereqBuildingReference(Database::IDatabaseConnection1* db,
        BuildingPrereqCollection& rows, const BuildingCollection& targets) {
    BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eda40
void ResolveReferences_BuildingReplaceBaseBuildingReference(Database::IDatabaseConnection1* db,
        BuildingReplaceCollection& rows, const BuildingCollection& targets) {
    BuildingReplaceBaseBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eda50
void ResolveReferences_BuildingReplaceReplacementBuildingReference(Database::IDatabaseConnection1* db,
        BuildingReplaceCollection& rows, const BuildingCollection& targets) {
    BuildingReplaceReplacementBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef540
void ResolveReferences_CivicBoostCollectionRef(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const BoostCollection& targets) {
    CivicBoostCollectionRefPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef550
void ResolveReferences_CivicBuildingCollectionReference(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const BuildingCollection& targets) {
    CivicBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef560
void ResolveReferences_CivicDistrictCollectionReference(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const DistrictCollection& targets) {
    CivicDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef570
void ResolveReferences_CivicEraReference(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const EraCollection& targets) {
    CivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef580
void ResolveReferences_CivicGovernmentCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const GovernmentCollection& targets) {
    CivicGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef590
void ResolveReferences_CivicImprovementTourismCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const Improvement_TourismCollection& targets) {
    CivicImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5a0
void ResolveReferences_CivicMandatoryObsoleteCivicCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const UnitCollection& targets) {
    CivicMandatoryObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5b0
void ResolveReferences_CivicObsoleteCivicCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const UnitCollection& targets) {
    CivicObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5c0
void ResolveReferences_CivicPolicyCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const PolicyCollection& targets) {
    CivicPolicyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5d0
void ResolveReferences_CivicPrereqCivicCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const CivicPrereqCollection& targets) {
    CivicPrereqCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5e0
void ResolveReferences_CivicStartingCivicCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const StartingCivicCollection& targets) {
    CivicStartingCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5f0
void ResolveReferences_CivicUnitCollection(Database::IDatabaseConnection1* db,
        CivicCollection& rows, const UnitCollection& targets) {
    CivicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef700
void ResolveReferences_CivicPrereqCivicReference(Database::IDatabaseConnection1* db,
        CivicPrereqCollection& rows, const CivicCollection& targets) {
    CivicPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef710
void ResolveReferences_CivicPrereqPrereqCivicReference(Database::IDatabaseConnection1* db,
        CivicPrereqCollection& rows, const CivicCollection& targets) {
    CivicPrereqPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef800
void ResolveReferences_CivicRandomCostCivicReference(Database::IDatabaseConnection1* db,
        CivicRandomCostCollection& rows, const CivicCollection& targets) {
    CivicRandomCostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc10
void ResolveReferences_CivilizationCitizenNameCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const CivilizationCitizenNameCollection& targets) {
    CivilizationCitizenNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc20
void ResolveReferences_CivilizationCityNameCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const CityNameCollection& targets) {
    CivilizationCityNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc30
void ResolveReferences_CivilizationReligionCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const ReligionCollection& targets) {
    CivilizationReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc40
void ResolveReferences_CivilizationStartBiasFeatureCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const StartBiasFeatureCollection& targets) {
    CivilizationStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc50
void ResolveReferences_CivilizationStartBiasResourceCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const StartBiasResourceCollection& targets) {
    CivilizationStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc60
void ResolveReferences_CivilizationStartBiasRiverCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const StartBiasRiverCollection& targets) {
    CivilizationStartBiasRiverCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc70
void ResolveReferences_CivilizationStartBiasTerrainCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const StartBiasTerrainCollection& targets) {
    CivilizationStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc80
void ResolveReferences_CivilizationTraitCollection(Database::IDatabaseConnection1* db,
        CivilizationCollection& rows, const TraitCollection& targets) {
    CivilizationTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
