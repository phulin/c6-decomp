#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversionYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalBlocker.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaCivicTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaEraTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.parts/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.parts/RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventNaturalWonderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventYieldCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_DamagedUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_ImprovementPlacement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEffectsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceHarvestsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceIndustry.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourcePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourcePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.parts/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Distribution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_HarvestPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaLuxury.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.parts/Resource_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.parts/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.parts/Route_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.parts/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.parts/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.parts/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.parts/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.parts/Route_XP2RouteReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScenarioSpecificCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.parts/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.parts/SecretSocietyGovernorReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.parts/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.parts/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.parts/StartBiasResourceCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.parts/StartBiasResourceResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.parts/StartBiasRiverCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggers_RequiredState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "au/GameCore/Definition/Repository/ProjectsToStartBias.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206820
void ResolveReferences_ProjectPrereqPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206830
void ResolveReferences_ProjectPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207520
void ResolveReferences_Project_YieldConversionProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_YieldConversionProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207530
void ResolveReferences_Project_YieldConversionYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Project_YieldConversionYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207e90
void ResolveReferences_RandomAgendaAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgendaAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207ea0
void ResolveReferences_RandomAgendaLeaderCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    RandomAgendaLeaderCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208200
void ResolveReferences_RandomAgendaForCivicAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208210
void ResolveReferences_RandomAgendaForCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    RandomAgendaForCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208220
void ResolveReferences_RandomAgendaForCivicVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaForCivicVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208380
void ResolveReferences_RandomAgendaInEraAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaInEraAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208390
void ResolveReferences_RandomAgendaInEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RandomAgendaInEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22083a0
void ResolveReferences_RandomAgendaInEraVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaInEraVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208500
void ResolveReferences_RandomAgenda_XP2AgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgenda_XP2AgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208510
void ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c40
void ResolveReferences_RandomEventDamageCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_DamageCollection & targets) {
    RandomEventDamageCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c50
void ResolveReferences_RandomEventFrequencyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_FrequencyCollection & targets) {
    RandomEventFrequencyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c60
void ResolveReferences_RandomEventNaturalWonderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    RandomEventNaturalWonderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c70
void ResolveReferences_RandomEventPillagedImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_PillagedImprovementCollection & targets) {
    RandomEventPillagedImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c80
void ResolveReferences_RandomEventTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_TerrainCollection & targets) {
    RandomEventTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c90
void ResolveReferences_RandomEventYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_YieldCollection & targets) {
    RandomEventYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208fa0
void ResolveReferences_RandomEvent_DamageRandomEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEvent_DamageCollection & rows, const GameCore::Definition::RandomEventCollection & targets) {
    RandomEvent_DamageRandomEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118d0
void ResolveReferences_ResolutionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::CongressAiChangeCollection & targets) {
    ResolutionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118e0
void ResolveReferences_ResolutionEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::ResolutionEffectCollection & targets) {
    ResolutionEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118f0
void ResolveReferences_ResourceHarvests(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_HarvestCollection & targets) {
    ResourceHarvestsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211900
void ResolveReferences_ResourceImprovementAdjacentResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & targets) {
    ResourceImprovementAdjacentResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211910
void ResolveReferences_ResourceImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidResourceCollection & targets) {
    ResourceImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211920
void ResolveReferences_ResourcePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ResourcePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211930
void ResolveReferences_ResourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ResourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211940
void ResolveReferences_ResourceResourceProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ResourceResourceProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211950
void ResolveReferences_ResourceStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::StartBiasResourceCollection & targets) {
    ResourceStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211960
void ResolveReferences_ResourceStrategicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    ResourceStrategicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211970
void ResolveReferences_ResourceTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_TradeRouteYieldCollection & targets) {
    ResourceTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211980
void ResolveReferences_ResourceValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    ResourceValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211990
void ResolveReferences_ResourceYieldChangeCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_YieldChangeCollection & targets) {
    ResourceYieldChangeCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119a0
void ResolveReferences_Resource_ConditionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConditionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConditionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119b0
void ResolveReferences_Resource_ConsumptionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConsumptionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119c0
void ResolveReferences_Resource_ConsumptionTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_ConsumptionTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119d0
void ResolveReferences_Resource_HarvestPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_HarvestPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119e0
void ResolveReferences_Resource_HarvestYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_HarvestYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119f0
void ResolveReferences_Resource_TradeRouteYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_TradeRouteYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a00
void ResolveReferences_Resource_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a10
void ResolveReferences_RoutePrereqEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RoutePrereqEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a20
void ResolveReferences_RouteValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::Route_ValidBuildUnitCollection & targets) {
    RouteValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a30
void ResolveReferences_Route_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Route_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a40
void ResolveReferences_Route_ResourceCostRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ResourceCostRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a50
void ResolveReferences_Route_ValidBuildUnitRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ValidBuildUnitRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a60
void ResolveReferences_Route_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Route_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a70
void ResolveReferences_Route_XP2PrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Route_XP2PrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a80
void ResolveReferences_Route_XP2RouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_XP2RouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a90
void ResolveReferences_ScoringCategoryScoringLineItemCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringCategoryCollection & rows, const GameCore::Definition::ScoringLineItemCollection & targets) {
    ScoringCategoryScoringLineItemCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211aa0
void ResolveReferences_ScoringLineItemCategoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringLineItemCollection & rows, const GameCore::Definition::ScoringCategoryCollection & targets) {
    ScoringLineItemCategoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ab0
void ResolveReferences_SecretSocietyGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::SecretSocietyCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    SecretSocietyGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ac0
void ResolveReferences_StartBiasFeatureCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasFeatureCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasFeatureCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ad0
void ResolveReferences_StartBiasFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    StartBiasFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ae0
void ResolveReferences_StartBiasResourceCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasResourceCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211af0
void ResolveReferences_StartBiasResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    StartBiasResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b00
void ResolveReferences_StartBiasRiverCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasRiverCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
