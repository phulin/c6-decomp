#include "GameCore/Definition/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/ProjectPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/QuestCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEventCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventNaturalWonderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/RealismSettingCollectionBuilder.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/ReligionCollectionBuilder.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/ResourceCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceHarvestsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/Resource_ConsumptionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_DistributionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_HarvestCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_HarvestPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_SeaStrategicCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "GameCore/Definition/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/Route_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2RouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/ScoringCategoryCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "GameCore/Definition/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ScoringLineItemCollectionBuilder.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/SeasonCollectionBuilder.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SecretSocietyCollectionBuilder.hpp"
#include "GameCore/Definition/SecretSocietyGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasResourceCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasResourceCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasRiverCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Moment.hpp"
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
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "au/GameCore/Definition/Repository/ProjectsToStartBias.cpp.h"

namespace GameCore::Definition {



















































































































} // namespace GameCore::Definition
