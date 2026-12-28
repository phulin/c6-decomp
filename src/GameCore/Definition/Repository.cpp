#include "GameCore/Definition/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.inl"
#include "GameCore/Definition/Adjacency_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaTagCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaTraitCollectionBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecializationCollectionBuilder.hpp"
#include "GameCore/Definition/AiEventCollectionBuilder.hpp"
#include "GameCore/Definition/AiListCollectionBuilder.hpp"
#include "GameCore/Definition/AiOperationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/AiScoutUseCollectionBuilder.hpp"
#include "GameCore/Definition/AllianceCollectionBuilder.hpp"
#include "GameCore/Definition/AllianceEffectCollectionBuilder.hpp"
#include "GameCore/Definition/AllowedMoveCollectionBuilder.hpp"
#include "GameCore/Definition/AppealHousingChangeCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForceCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSetCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeForceCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/BeliefCollectionBuilder.hpp"
#include "GameCore/Definition/BeliefClassCollectionBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/BoostCollectionBuilder.hpp"
#include "GameCore/Definition/BoostHandlerCollectionBuilder.hpp"
#include "GameCore/Definition/BoostNameCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingCollectionBuilder.hpp"
#include "GameCore/Definition/Building_BuildChargeProductionCollectionBuilder.hpp"
#include "GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Building_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Building_GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/Building_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Building_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldPerEraCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/CalendarCollectionBuilder.hpp"
#include "GameCore/Definition/CityEventCollectionBuilder.hpp"
#include "GameCore/Definition/CityNameCollectionBuilder.hpp"
#include "GameCore/Definition/CivicCollectionBuilder.hpp"
#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationCitizenNameCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationLeaderCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationLevelCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationTraitCollectionBuilder.hpp"
#include "GameCore/Definition/CoastalLowlandCollectionBuilder.hpp"
#include "GameCore/Definition/CommemorationModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ComplimentModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeCollectionBuilder.hpp"
#include "GameCore/Definition/ContinentCollectionBuilder.hpp"
#include "GameCore/Definition/CorporationNameCollectionBuilder.hpp"
#include "GameCore/Definition/DealItemCollectionBuilder.hpp"
#include "GameCore/Definition/DefeatCollectionBuilder.hpp"
#include "GameCore/Definition/DeforestationEffectCollectionBuilder.hpp"
#include "GameCore/Definition/DeforestationLevelCollectionBuilder.hpp"
#include "GameCore/Definition/DifficultyCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateActionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggerCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/DiscussionCollectionBuilder.hpp"
#include "GameCore/Definition/DistrictCollectionBuilder.hpp"
#include "GameCore/Definition/District_AdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/District_BuildChargeProductionCollectionBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/District_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYieldCollectionBuilder.hpp"
#include "GameCore/Definition/District_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/DistrictReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyBuffCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyGoalTextCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyRewardCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyScoreSourceCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyTextCollectionBuilder.hpp"
#include "GameCore/Definition/EraCollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedAdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/ExclusiveAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/FavoredReligionCollectionBuilder.hpp"
#include "GameCore/Definition/FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/FlavorCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeedCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_DurationCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_TurnCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/GossipCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentCollectionBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
#include "GameCore/Definition/Government_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentSlotCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentTierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorCollectionBuilder.hpp"
#include "GameCore/Definition/Governor_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"
#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
#include "GameCore/Definition/Happiness_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassProgressionCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommandCollectionBuilder.hpp"
#include "GameCore/Definition/ImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_AdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"
#include "GameCore/Definition/KindCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderCollectionBuilder.hpp"
#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/LeaderTraitCollectionBuilder.hpp"
#include "GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/MapCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
#include "GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"
#include "GameCore/Definition/MomentCollectionBuilder.hpp"
#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustrationCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MonthCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
#include "GameCore/Definition/PrevailingWindCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectCollectionBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "GameCore/Definition/QuestCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEventCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
#include "GameCore/Definition/RealismSettingCollectionBuilder.hpp"
#include "GameCore/Definition/ReligionCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_DistributionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_HarvestCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaStrategicCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Route_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategoryCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringLineItemCollectionBuilder.hpp"
#include "GameCore/Definition/SeasonCollectionBuilder.hpp"
#include "GameCore/Definition/SecretSocietyCollectionBuilder.hpp"
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasResourceCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/StartEraCollectionBuilder.hpp"
#include "GameCore/Definition/StartEra_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/StartingBoostedCivicCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/StartingCivicCollectionBuilder.hpp"
#include "GameCore/Definition/StartingGovernmentCollectionBuilder.hpp"
#include "GameCore/Definition/StrategyCollectionBuilder.hpp"
#include "GameCore/Definition/Strategy_PriorityCollectionBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityCollectionBuilder.hpp"
#include "GameCore/Definition/StrategyConditionCollectionBuilder.hpp"
#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/Technology_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Terrain_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/TerrainClassCollectionBuilder.hpp"
#include "GameCore/Definition/TraitCollectionBuilder.hpp"
#include "GameCore/Definition/TraitModifierCollectionBuilder.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/TurnPhaseCollectionBuilder.hpp"
#include "GameCore/Definition/TurnSegmentCollectionBuilder.hpp"
#include "GameCore/Definition/TurnTimerCollectionBuilder.hpp"
#include "GameCore/Definition/TypeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCollectionBuilder.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/Unit_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Unit_RebellionTagCollectionBuilder.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Unit_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/UnitAbilityCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAbilityModifierCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCaptureCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCommandCollectionBuilder.hpp"
#include "GameCore/Definition/UnitOperationCollectionBuilder.hpp"
#include "GameCore/Definition/UnitOperation_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClassCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/UnitReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/UnitRetreat_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/UnitUpgradeCollectionBuilder.hpp"
#include "GameCore/Definition/VictoryCollectionBuilder.hpp"
#include "GameCore/Definition/VisibilityCollectionBuilder.hpp"
#include "GameCore/Definition/Visibility_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/VotingBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/WarCollectionBuilder.hpp"
#include "GameCore/Definition/WMDCollectionBuilder.hpp"
#include "GameCore/Definition/YieldCollectionBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/AgendaTrait.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/Building_ResourceCost.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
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
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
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
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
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
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/Type.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Repository.hpp"
#include "au/GameCore/Definition/Repository.cpp.h"

namespace GameCore::Definition {



// Linux XP2 RVA 0x220c0b0
void Repository::Initialize(::Database::IDatabaseConnection1 * db) {
    DefinitionCollectionBuilder builder(db);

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
    builder.BuildCollection<CivilizationLeaderCollectionBuilder>(m_CivilizationLeaderDefinitions);
    builder.BuildCollection<CivilizationLevelCollectionBuilder>(m_CivilizationLevelDefinitions);
    builder.BuildCollection<CivilizationTraitCollectionBuilder>(m_CivilizationTraitDefinitions);
    builder.BuildCollection<CoastalLowlandCollectionBuilder>(m_CoastalLowlandDefinitions);
    builder.BuildCollection<CommemorationModifiersCollectionBuilder>(m_CommemorationModifiersDefinitions);
    builder.BuildCollection<CommemorationTypeCollectionBuilder>(m_CommemorationTypeDefinitions);
    builder.BuildCollection<ComplimentModifiersCollectionBuilder>(m_ComplimentModifiersDefinitions);
    builder.BuildCollection<CongressAiChangeCollectionBuilder>(m_CongressAiChangeDefinitions);
    builder.BuildCollection<ContinentCollectionBuilder>(m_ContinentDefinitions);
    builder.BuildCollection<CorporationNameCollectionBuilder>(m_CorporationNameDefinitions);
    builder.BuildCollection<DealItemCollectionBuilder>(m_DealItemDefinitions);
    builder.BuildCollection<DefeatCollectionBuilder>(m_DefeatDefinitions);
    builder.BuildCollection<DeforestationEffectCollectionBuilder>(m_DeforestationEffectDefinitions);
    builder.BuildCollection<DeforestationLevelCollectionBuilder>(m_DeforestationLevelDefinitions);
    builder.BuildCollection<DifficultyCollectionBuilder>(m_DifficultyDefinitions);
    builder.BuildCollection<DiplomaticActionCollectionBuilder>(m_DiplomaticActionDefinitions);
    builder.BuildCollection<DiplomaticAction_XP1CollectionBuilder>(m_DiplomaticAction_XP1Definitions);
    builder.BuildCollection<DiplomaticAction_XP2CollectionBuilder>(m_DiplomaticAction_XP2Definitions);
    builder.BuildCollection<DiplomaticStartStateCollectionBuilder>(m_DiplomaticStartStateDefinitions);
    builder.BuildCollection<DiplomaticStateCollectionBuilder>(m_DiplomaticStateDefinitions);
    builder.BuildCollection<DiplomaticStateActionCollectionBuilder>(m_DiplomaticStateActionDefinitions);
    builder.BuildCollection<DiplomaticStateTransitionCollectionBuilder>(m_DiplomaticStateTransitionDefinitions);
    builder.BuildCollection<DiplomaticTriggerCollectionBuilder>(m_DiplomaticTriggerDefinitions);
    builder.BuildCollection<DiplomaticTriggeredTransitionCollectionBuilder>(m_DiplomaticTriggeredTransitionDefinitions);
    builder.BuildCollection<DiplomaticTriggers_RequiredStateCollectionBuilder>(m_DiplomaticTriggers_RequiredStateDefinitions);
    builder.BuildCollection<DiplomaticVisibilitySourceCollectionBuilder>(m_DiplomaticVisibilitySourceDefinitions);
    builder.BuildCollection<DiplomaticVisibilitySource_XP1CollectionBuilder>(m_DiplomaticVisibilitySource_XP1Definitions);
    builder.BuildCollection<DiscussionCollectionBuilder>(m_DiscussionDefinitions);
    builder.BuildCollection<DistrictCollectionBuilder>(m_DistrictDefinitions);
    builder.BuildCollection<District_AdjacencyCollectionBuilder>(m_District_AdjacencyDefinitions);
    builder.BuildCollection<District_BuildChargeProductionCollectionBuilder>(m_District_BuildChargeProductionDefinitions);
    builder.BuildCollection<District_CitizenGreatPersonPointCollectionBuilder>(m_District_CitizenGreatPersonPointDefinitions);
    builder.BuildCollection<District_CitizenYieldChangeCollectionBuilder>(m_District_CitizenYieldChangeDefinitions);
    builder.BuildCollection<District_GreatPersonPointCollectionBuilder>(m_District_GreatPersonPointDefinitions);
    builder.BuildCollection<District_TradeRouteYieldCollectionBuilder>(m_District_TradeRouteYieldDefinitions);
    builder.BuildCollection<District_XP2CollectionBuilder>(m_District_XP2Definitions);
    builder.BuildCollection<DistrictReplaceCollectionBuilder>(m_DistrictReplaceDefinitions);
    builder.BuildCollection<EmergencyAllianceCollectionBuilder>(m_EmergencyAllianceDefinitions);
    builder.BuildCollection<EmergencyAlliance_XP2CollectionBuilder>(m_EmergencyAlliance_XP2Definitions);
    builder.BuildCollection<EmergencyBuffCollectionBuilder>(m_EmergencyBuffDefinitions);
    builder.BuildCollection<EmergencyGoalTextCollectionBuilder>(m_EmergencyGoalTextDefinitions);
    builder.BuildCollection<EmergencyRewardCollectionBuilder>(m_EmergencyRewardDefinitions);
    builder.BuildCollection<EmergencyScoreSourceCollectionBuilder>(m_EmergencyScoreSourceDefinitions);
    builder.BuildCollection<EmergencyTextCollectionBuilder>(m_EmergencyTextDefinitions);
    builder.BuildCollection<EraCollectionBuilder>(m_EraDefinitions);
    builder.BuildCollection<Era_XP1CollectionBuilder>(m_Era_XP1Definitions);
    builder.BuildCollection<Era_XP2CollectionBuilder>(m_Era_XP2Definitions);
    builder.BuildCollection<ExcludedAdjacencyCollectionBuilder>(m_ExcludedAdjacencyDefinitions);
    builder.BuildCollection<ExcludedDistrictCollectionBuilder>(m_ExcludedDistrictDefinitions);
    builder.BuildCollection<ExcludedGreatPersonClassCollectionBuilder>(m_ExcludedGreatPersonClassDefinitions);
    builder.BuildCollection<ExclusiveAgendaCollectionBuilder>(m_ExclusiveAgendaDefinitions);
    builder.BuildCollection<FavoredReligionCollectionBuilder>(m_FavoredReligionDefinitions);
    builder.BuildCollection<FeatureCollectionBuilder>(m_FeatureDefinitions);
    builder.BuildCollection<Feature_AdjacentYieldCollectionBuilder>(m_Feature_AdjacentYieldDefinitions);
    builder.BuildCollection<Feature_FloodplainCollectionBuilder>(m_Feature_FloodplainDefinitions);
    builder.BuildCollection<Feature_RemoveCollectionBuilder>(m_Feature_RemoveDefinitions);
    builder.BuildCollection<Feature_UnitMovementCollectionBuilder>(m_Feature_UnitMovementDefinitions);
    builder.BuildCollection<Feature_XP2CollectionBuilder>(m_Feature_XP2Definitions);
    builder.BuildCollection<Feature_YieldChangeCollectionBuilder>(m_Feature_YieldChangeDefinitions);
    builder.BuildCollection<FlavorCollectionBuilder>(m_FlavorDefinitions);
    builder.BuildCollection<GameSpeedCollectionBuilder>(m_GameSpeedDefinitions);
    builder.BuildCollection<GameSpeed_DurationCollectionBuilder>(m_GameSpeed_DurationDefinitions);
    builder.BuildCollection<GameSpeed_ScalingCollectionBuilder>(m_GameSpeed_ScalingDefinitions);
    builder.BuildCollection<GameSpeed_TurnCollectionBuilder>(m_GameSpeed_TurnDefinitions);
    builder.BuildCollection<GoodyHutCollectionBuilder>(m_GoodyHutDefinitions);
    builder.BuildCollection<GoodyHutSubTypeCollectionBuilder>(m_GoodyHutSubTypeDefinitions);
    builder.BuildCollection<GoodyHutSubType_XP2CollectionBuilder>(m_GoodyHutSubType_XP2Definitions);
    builder.BuildCollection<GossipCollectionBuilder>(m_GossipDefinitions);
    builder.BuildCollection<GovernmentCollectionBuilder>(m_GovernmentDefinitions);
    builder.BuildCollection<Government_SlotCountCollectionBuilder>(m_Government_SlotCountDefinitions);
    builder.BuildCollection<Government_XP2CollectionBuilder>(m_Government_XP2Definitions);
    builder.BuildCollection<GovernmentBonusNameCollectionBuilder>(m_GovernmentBonusNameDefinitions);
    builder.BuildCollection<GovernmentSlotCollectionBuilder>(m_GovernmentSlotDefinitions);
    builder.BuildCollection<GovernmentTierCollectionBuilder>(m_GovernmentTierDefinitions);
    builder.BuildCollection<GovernorCollectionBuilder>(m_GovernorDefinitions);
    builder.BuildCollection<Governor_XP2CollectionBuilder>(m_Governor_XP2Definitions);
    builder.BuildCollection<GovernorCannotAssignCollectionBuilder>(m_GovernorCannotAssignDefinitions);
    builder.BuildCollection<GovernorModifiersCollectionBuilder>(m_GovernorModifiersDefinitions);
    builder.BuildCollection<GovernorPromotionCollectionBuilder>(m_GovernorPromotionDefinitions);
    builder.BuildCollection<GovernorPromotionConditionCollectionBuilder>(m_GovernorPromotionConditionDefinitions);
    builder.BuildCollection<GovernorPromotionModifierCollectionBuilder>(m_GovernorPromotionModifierDefinitions);
    builder.BuildCollection<GovernorPromotionPrereqCollectionBuilder>(m_GovernorPromotionPrereqDefinitions);
    builder.BuildCollection<GovernorPromotionSetCollectionBuilder>(m_GovernorPromotionSetDefinitions);
    builder.BuildCollection<GovernorReplaceCollectionBuilder>(m_GovernorReplaceDefinitions);
    builder.BuildCollection<GreatPersonClassCollectionBuilder>(m_GreatPersonClassDefinitions);
    builder.BuildCollection<GreatPersonIndividualCollectionBuilder>(m_GreatPersonIndividualDefinitions);
    builder.BuildCollection<GreatWorkCollectionBuilder>(m_GreatWorkDefinitions);
    builder.BuildCollection<GreatWork_ImprovementTypeCollectionBuilder>(m_GreatWork_ImprovementTypeDefinitions);
    builder.BuildCollection<GreatWork_MODECollectionBuilder>(m_GreatWork_MODEDefinitions);
    builder.BuildCollection<GreatWork_ValidSubTypeCollectionBuilder>(m_GreatWork_ValidSubTypeDefinitions);
    builder.BuildCollection<GreatWork_YieldChangeCollectionBuilder>(m_GreatWork_YieldChangeDefinitions);
    builder.BuildCollection<GreatWorkModifierCollectionBuilder>(m_GreatWorkModifierDefinitions);
    builder.BuildCollection<GreatWorkObjectTypeCollectionBuilder>(m_GreatWorkObjectTypeDefinitions);
    builder.BuildCollection<GreatWorkSlotTypeCollectionBuilder>(m_GreatWorkSlotTypeDefinitions);
    builder.BuildCollection<HappinessCollectionBuilder>(m_HappinessDefinitions);
    builder.BuildCollection<Happiness_XP1CollectionBuilder>(m_Happiness_XP1Definitions);
    builder.BuildCollection<HeroClassCollectionBuilder>(m_HeroClassDefinitions);
    builder.BuildCollection<HeroClassProgressionCollectionBuilder>(m_HeroClassProgressionDefinitions);
    builder.BuildCollection<HeroClassUnitCommandCollectionBuilder>(m_HeroClassUnitCommandDefinitions);
    builder.BuildCollection<ImprovementCollectionBuilder>(m_ImprovementDefinitions);
    builder.BuildCollection<Improvement_AdjacencyCollectionBuilder>(m_Improvement_AdjacencyDefinitions);
    builder.BuildCollection<Improvement_BonusYieldChangeCollectionBuilder>(m_Improvement_BonusYieldChangeDefinitions);
    builder.BuildCollection<Improvement_InvalidAdjacentFeatureCollectionBuilder>(m_Improvement_InvalidAdjacentFeatureDefinitions);
    builder.BuildCollection<Improvement_MODECollectionBuilder>(m_Improvement_MODEDefinitions);
    builder.BuildCollection<Improvement_TourismCollectionBuilder>(m_Improvement_TourismDefinitions);
    builder.BuildCollection<Improvement_ValidAdjacentResourceCollectionBuilder>(m_Improvement_ValidAdjacentResourceDefinitions);
    builder.BuildCollection<Improvement_ValidAdjacentTerrainCollectionBuilder>(m_Improvement_ValidAdjacentTerrainDefinitions);
    builder.BuildCollection<Improvement_ValidBuildUnitCollectionBuilder>(m_Improvement_ValidBuildUnitDefinitions);
    builder.BuildCollection<Improvement_ValidFeatureCollectionBuilder>(m_Improvement_ValidFeatureDefinitions);
    builder.BuildCollection<Improvement_ValidResourceCollectionBuilder>(m_Improvement_ValidResourceDefinitions);
    builder.BuildCollection<Improvement_ValidTerrainCollectionBuilder>(m_Improvement_ValidTerrainDefinitions);
    builder.BuildCollection<Improvement_XP2CollectionBuilder>(m_Improvement_XP2Definitions);
    builder.BuildCollection<Improvement_YieldChangeCollectionBuilder>(m_Improvement_YieldChangeDefinitions);
    builder.BuildCollection<Improvement_YieldsOutsideTerritoryCollectionBuilder>(m_Improvement_YieldsOutsideTerritoryDefinitions);
    builder.BuildCollection<KindCollectionBuilder>(m_KindDefinitions);
    builder.BuildCollection<LeaderCollectionBuilder>(m_LeaderDefinitions);
    builder.BuildCollection<Leader_XP2CollectionBuilder>(m_Leader_XP2Definitions);
    builder.BuildCollection<LeaderTraitCollectionBuilder>(m_LeaderTraitDefinitions);
    builder.BuildCollection<LoyaltyLevelCollectionBuilder>(m_LoyaltyLevelDefinitions);
    builder.BuildCollection<MajorStartingUnitCollectionBuilder>(m_MajorStartingUnitDefinitions);
    builder.BuildCollection<MapCollectionBuilder>(m_MapDefinitions);
    builder.BuildCollection<Map_GreatPersonClassCollectionBuilder>(m_Map_GreatPersonClassDefinitions);
    builder.BuildCollection<Map_XP2CollectionBuilder>(m_Map_XP2Definitions);
    builder.BuildCollection<MapTemperatureCollectionBuilder>(m_MapTemperatureDefinitions);
    builder.BuildCollection<MinorCivBonusCollectionBuilder>(m_MinorCivBonusDefinitions);
    builder.BuildCollection<MomentCollectionBuilder>(m_MomentDefinitions);
    builder.BuildCollection<MomentDataTypeCollectionBuilder>(m_MomentDataTypeDefinitions);
    builder.BuildCollection<MomentIllustrationCollectionBuilder>(m_MomentIllustrationDefinitions);
    builder.BuildCollection<MomentIllustrationTypeCollectionBuilder>(m_MomentIllustrationTypeDefinitions);
    builder.BuildCollection<MonthCollectionBuilder>(m_MonthDefinitions);
    builder.BuildCollection<MutuallyExclusiveBuildingCollectionBuilder>(m_MutuallyExclusiveBuildingDefinitions);
    builder.BuildCollection<MutuallyExclusiveDistrictCollectionBuilder>(m_MutuallyExclusiveDistrictDefinitions);
    builder.BuildCollection<NamedDesertCollectionBuilder>(m_NamedDesertDefinitions);
    builder.BuildCollection<NamedDesertCivilizationCollectionBuilder>(m_NamedDesertCivilizationDefinitions);
    builder.BuildCollection<NamedLakeCollectionBuilder>(m_NamedLakeDefinitions);
    builder.BuildCollection<NamedLakeCivilizationCollectionBuilder>(m_NamedLakeCivilizationDefinitions);
    builder.BuildCollection<NamedMountainCollectionBuilder>(m_NamedMountainDefinitions);
    builder.BuildCollection<NamedMountainCivilizationCollectionBuilder>(m_NamedMountainCivilizationDefinitions);
    builder.BuildCollection<NamedOceanCollectionBuilder>(m_NamedOceanDefinitions);
    builder.BuildCollection<NamedOceanCivilizationCollectionBuilder>(m_NamedOceanCivilizationDefinitions);
    builder.BuildCollection<NamedRiverCollectionBuilder>(m_NamedRiverDefinitions);
    builder.BuildCollection<NamedRiverCivilizationCollectionBuilder>(m_NamedRiverCivilizationDefinitions);
    builder.BuildCollection<NamedSeaCollectionBuilder>(m_NamedSeaDefinitions);
    builder.BuildCollection<NamedSeaCivilizationCollectionBuilder>(m_NamedSeaCivilizationDefinitions);
    builder.BuildCollection<NamedVolcanoCollectionBuilder>(m_NamedVolcanoDefinitions);
    builder.BuildCollection<NamedVolcanoCivilizationCollectionBuilder>(m_NamedVolcanoCivilizationDefinitions);
    builder.BuildCollection<NodeDefinitionCollectionBuilder>(m_NodeDefinitionDefinitions);
    builder.BuildCollection<NotificationCollectionBuilder>(m_NotificationDefinitions);
    builder.BuildCollection<ObsoletePolicyCollectionBuilder>(m_ObsoletePolicyDefinitions);
    builder.BuildCollection<PlotEvalConditionCollectionBuilder>(m_PlotEvalConditionDefinitions);
    builder.BuildCollection<PolicyCollectionBuilder>(m_PolicyDefinitions);
    builder.BuildCollection<Policy_GovernmentExclusive_XP2CollectionBuilder>(m_Policy_GovernmentExclusive_XP2Definitions);
    builder.BuildCollection<Policy_XP1CollectionBuilder>(m_Policy_XP1Definitions);
    builder.BuildCollection<PolicyModifierCollectionBuilder>(m_PolicyModifierDefinitions);
    builder.BuildCollection<PrevailingWindCollectionBuilder>(m_PrevailingWindDefinitions);
    builder.BuildCollection<ProjectCollectionBuilder>(m_ProjectDefinitions);
    builder.BuildCollection<Project_BuildingCostCollectionBuilder>(m_Project_BuildingCostDefinitions);
    builder.BuildCollection<Project_GreatPersonPointCollectionBuilder>(m_Project_GreatPersonPointDefinitions);
    builder.BuildCollection<Project_MODECollectionBuilder>(m_Project_MODEDefinitions);
    builder.BuildCollection<Project_ResourceCostCollectionBuilder>(m_Project_ResourceCostDefinitions);
    builder.BuildCollection<Project_XP1CollectionBuilder>(m_Project_XP1Definitions);
    builder.BuildCollection<Project_XP2CollectionBuilder>(m_Project_XP2Definitions);
    builder.BuildCollection<Project_YieldConversionCollectionBuilder>(m_Project_YieldConversionDefinitions);
    builder.BuildCollection<ProjectPrereqCollectionBuilder>(m_ProjectPrereqDefinitions);
    builder.BuildCollection<ProposalBlockerCollectionBuilder>(m_ProposalBlockerDefinitions);
    builder.BuildCollection<ProposalTypeCollectionBuilder>(m_ProposalTypeDefinitions);
    builder.BuildCollection<PseudoYieldCollectionBuilder>(m_PseudoYieldDefinitions);
    builder.BuildCollection<QuestCollectionBuilder>(m_QuestDefinitions);
    builder.BuildCollection<RandomAgendaCollectionBuilder>(m_RandomAgendaDefinitions);
    builder.BuildCollection<RandomAgenda_XP2CollectionBuilder>(m_RandomAgenda_XP2Definitions);
    builder.BuildCollection<RandomAgendaCivicTagCollectionBuilder>(m_RandomAgendaCivicTagDefinitions);
    builder.BuildCollection<RandomAgendaEraTagCollectionBuilder>(m_RandomAgendaEraTagDefinitions);
    builder.BuildCollection<RandomAgendaForCivicCollectionBuilder>(m_RandomAgendaForCivicDefinitions);
    builder.BuildCollection<RandomAgendaInEraCollectionBuilder>(m_RandomAgendaInEraDefinitions);
    builder.BuildCollection<RandomEventCollectionBuilder>(m_RandomEventDefinitions);
    builder.BuildCollection<RandomEvent_DamageCollectionBuilder>(m_RandomEvent_DamageDefinitions);
    builder.BuildCollection<RandomEvent_DamagedUnitCollectionBuilder>(m_RandomEvent_DamagedUnitDefinitions);
    builder.BuildCollection<RandomEvent_FeatureCollectionBuilder>(m_RandomEvent_FeatureDefinitions);
    builder.BuildCollection<RandomEvent_FrequencyCollectionBuilder>(m_RandomEvent_FrequencyDefinitions);
    builder.BuildCollection<RandomEvent_ImprovementPlacementCollectionBuilder>(m_RandomEvent_ImprovementPlacementDefinitions);
    builder.BuildCollection<RandomEvent_NotificationCollectionBuilder>(m_RandomEvent_NotificationDefinitions);
    builder.BuildCollection<RandomEvent_PillagedBuildingCollectionBuilder>(m_RandomEvent_PillagedBuildingDefinitions);
    builder.BuildCollection<RandomEvent_PillagedDistrictCollectionBuilder>(m_RandomEvent_PillagedDistrictDefinitions);
    builder.BuildCollection<RandomEvent_PillagedImprovementCollectionBuilder>(m_RandomEvent_PillagedImprovementDefinitions);
    builder.BuildCollection<RandomEvent_TerrainCollectionBuilder>(m_RandomEvent_TerrainDefinitions);
    builder.BuildCollection<RandomEvent_YieldCollectionBuilder>(m_RandomEvent_YieldDefinitions);
    builder.BuildCollection<RealismSettingCollectionBuilder>(m_RealismSettingDefinitions);
    builder.BuildCollection<ReligionCollectionBuilder>(m_ReligionDefinitions);
    builder.BuildCollection<ResolutionCollectionBuilder>(m_ResolutionDefinitions);
    builder.BuildCollection<ResolutionEffectCollectionBuilder>(m_ResolutionEffectDefinitions);
    builder.BuildCollection<ResourceCollectionBuilder>(m_ResourceDefinitions);
    builder.BuildCollection<Resource_ConditionCollectionBuilder>(m_Resource_ConditionDefinitions);
    builder.BuildCollection<Resource_ConsumptionCollectionBuilder>(m_Resource_ConsumptionDefinitions);
    builder.BuildCollection<Resource_DistributionCollectionBuilder>(m_Resource_DistributionDefinitions);
    builder.BuildCollection<Resource_HarvestCollectionBuilder>(m_Resource_HarvestDefinitions);
    builder.BuildCollection<Resource_SeaLuxuryCollectionBuilder>(m_Resource_SeaLuxuryDefinitions);
    builder.BuildCollection<Resource_SeaStrategicCollectionBuilder>(m_Resource_SeaStrategicDefinitions);
    builder.BuildCollection<Resource_TradeRouteYieldCollectionBuilder>(m_Resource_TradeRouteYieldDefinitions);
    builder.BuildCollection<Resource_ValidFeatureCollectionBuilder>(m_Resource_ValidFeatureDefinitions);
    builder.BuildCollection<Resource_YieldChangeCollectionBuilder>(m_Resource_YieldChangeDefinitions);
    builder.BuildCollection<ResourceCorporationCollectionBuilder>(m_ResourceCorporationDefinitions);
    builder.BuildCollection<ResourceIndustryCollectionBuilder>(m_ResourceIndustryDefinitions);
    builder.BuildCollection<RouteCollectionBuilder>(m_RouteDefinitions);
    builder.BuildCollection<Route_ResourceCostCollectionBuilder>(m_Route_ResourceCostDefinitions);
    builder.BuildCollection<Route_ValidBuildUnitCollectionBuilder>(m_Route_ValidBuildUnitDefinitions);
    builder.BuildCollection<Route_XP2CollectionBuilder>(m_Route_XP2Definitions);
    builder.BuildCollection<SavingTypeCollectionBuilder>(m_SavingTypeDefinitions);
    builder.BuildCollection<ScenarioSpecificCommandCollectionBuilder>(m_ScenarioSpecificCommandDefinitions);
    builder.BuildCollection<ScoringCategoryCollectionBuilder>(m_ScoringCategoryDefinitions);
    builder.BuildCollection<ScoringLineItemCollectionBuilder>(m_ScoringLineItemDefinitions);
    builder.BuildCollection<SeasonCollectionBuilder>(m_SeasonDefinitions);
    builder.BuildCollection<SecretSocietyCollectionBuilder>(m_SecretSocietyDefinitions);
    builder.BuildCollection<SettlementPreferenceCollectionBuilder>(m_SettlementPreferenceDefinitions);
    builder.BuildCollection<StartBiasFeatureCollectionBuilder>(m_StartBiasFeatureDefinitions);
    builder.BuildCollection<StartBiasResourceCollectionBuilder>(m_StartBiasResourceDefinitions);
    builder.BuildCollection<StartBiasRiverCollectionBuilder>(m_StartBiasRiverDefinitions);
    builder.BuildCollection<StartBiasTerrainCollectionBuilder>(m_StartBiasTerrainDefinitions);
    builder.BuildCollection<StartEraCollectionBuilder>(m_StartEraDefinitions);
    builder.BuildCollection<StartEra_XP2CollectionBuilder>(m_StartEra_XP2Definitions);
    builder.BuildCollection<StartingBoostedCivicCollectionBuilder>(m_StartingBoostedCivicDefinitions);
    builder.BuildCollection<StartingBoostedTechnologyCollectionBuilder>(m_StartingBoostedTechnologyDefinitions);
    builder.BuildCollection<StartingBuildingCollectionBuilder>(m_StartingBuildingDefinitions);
    builder.BuildCollection<StartingCivicCollectionBuilder>(m_StartingCivicDefinitions);
    builder.BuildCollection<StartingGovernmentCollectionBuilder>(m_StartingGovernmentDefinitions);
    builder.BuildCollection<StrategyCollectionBuilder>(m_StrategyDefinitions);
    builder.BuildCollection<Strategy_PriorityCollectionBuilder>(m_Strategy_PriorityDefinitions);
    builder.BuildCollection<Strategy_YieldPriorityCollectionBuilder>(m_Strategy_YieldPriorityDefinitions);
    builder.BuildCollection<StrategyConditionCollectionBuilder>(m_StrategyConditionDefinitions);
    builder.BuildCollection<TargetTypeCollectionBuilder>(m_TargetTypeDefinitions);
    builder.BuildCollection<TechnologyCollectionBuilder>(m_TechnologyDefinitions);
    builder.BuildCollection<Technology_XP2CollectionBuilder>(m_Technology_XP2Definitions);
    builder.BuildCollection<TechnologyPrereqCollectionBuilder>(m_TechnologyPrereqDefinitions);
    builder.BuildCollection<TechnologyRandomCostCollectionBuilder>(m_TechnologyRandomCostDefinitions);
    builder.BuildCollection<TerrainCollectionBuilder>(m_TerrainDefinitions);
    builder.BuildCollection<Terrain_YieldChangeCollectionBuilder>(m_Terrain_YieldChangeDefinitions);
    builder.BuildCollection<TerrainClassCollectionBuilder>(m_TerrainClassDefinitions);
    builder.BuildCollection<TraitCollectionBuilder>(m_TraitDefinitions);
    builder.BuildCollection<TraitModifierCollectionBuilder>(m_TraitModifierDefinitions);
    builder.BuildCollection<TriggeredBehaviorTreeCollectionBuilder>(m_TriggeredBehaviorTreeDefinitions);
    builder.BuildCollection<TurnPhaseCollectionBuilder>(m_TurnPhaseDefinitions);
    builder.BuildCollection<TurnSegmentCollectionBuilder>(m_TurnSegmentDefinitions);
    builder.BuildCollection<TurnTimerCollectionBuilder>(m_TurnTimerDefinitions);
    builder.BuildCollection<TypeCollectionBuilder>(m_TypeDefinitions);
    builder.BuildCollection<UnitCollectionBuilder>(m_UnitDefinitions);
    builder.BuildCollection<Unit_BuildingPrereqCollectionBuilder>(m_Unit_BuildingPrereqDefinitions);
    builder.BuildCollection<Unit_MODECollectionBuilder>(m_Unit_MODEDefinitions);
    builder.BuildCollection<Unit_RebellionTagCollectionBuilder>(m_Unit_RebellionTagDefinitions);
    builder.BuildCollection<Unit_RockbandResult_XP2CollectionBuilder>(m_Unit_RockbandResult_XP2Definitions);
    builder.BuildCollection<Unit_XP2CollectionBuilder>(m_Unit_XP2Definitions);
    builder.BuildCollection<UnitAbilityCollectionBuilder>(m_UnitAbilityDefinitions);
    builder.BuildCollection<UnitAbilityModifierCollectionBuilder>(m_UnitAbilityModifierDefinitions);
    builder.BuildCollection<UnitAiInfoCollectionBuilder>(m_UnitAiInfoDefinitions);
    builder.BuildCollection<UnitAiTypeCollectionBuilder>(m_UnitAiTypeDefinitions);
    builder.BuildCollection<UnitCaptureCollectionBuilder>(m_UnitCaptureDefinitions);
    builder.BuildCollection<UnitCommandCollectionBuilder>(m_UnitCommandDefinitions);
    builder.BuildCollection<UnitOperationCollectionBuilder>(m_UnitOperationDefinitions);
    builder.BuildCollection<UnitOperation_XP2CollectionBuilder>(m_UnitOperation_XP2Definitions);
    builder.BuildCollection<UnitPromotionCollectionBuilder>(m_UnitPromotionDefinitions);
    builder.BuildCollection<UnitPromotionClassCollectionBuilder>(m_UnitPromotionClassDefinitions);
    builder.BuildCollection<UnitPromotionPrereqCollectionBuilder>(m_UnitPromotionPrereqDefinitions);
    builder.BuildCollection<UnitReplaceCollectionBuilder>(m_UnitReplaceDefinitions);
    builder.BuildCollection<UnitRetreat_XP1CollectionBuilder>(m_UnitRetreat_XP1Definitions);
    builder.BuildCollection<UnitUpgradeCollectionBuilder>(m_UnitUpgradeDefinitions);
    builder.BuildCollection<VictoryCollectionBuilder>(m_VictoryDefinitions);
    builder.BuildCollection<VisibilityCollectionBuilder>(m_VisibilityDefinitions);
    builder.BuildCollection<Visibility_XP2CollectionBuilder>(m_Visibility_XP2Definitions);
    builder.BuildCollection<VotingBlockerCollectionBuilder>(m_VotingBlockerDefinitions);
    builder.BuildCollection<WarCollectionBuilder>(m_WarDefinitions);
    builder.BuildCollection<WMDCollectionBuilder>(m_WMDDefinitions);
    builder.BuildCollection<YieldCollectionBuilder>(m_YieldDefinitions);

    ResolveReferences_Adjacency_YieldChangeDistrictReference(db, m_Adjacency_YieldChangeDefinitions, m_DistrictDefinitions);
    ResolveReferences_Adjacency_YieldChangeFeatureReference(db, m_Adjacency_YieldChangeDefinitions, m_FeatureDefinitions);
    ResolveReferences_Adjacency_YieldChangeImprovementReference(db, m_Adjacency_YieldChangeDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(db, m_Adjacency_YieldChangeDefinitions, m_CivicDefinitions);
    ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(db, m_Adjacency_YieldChangeDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Adjacency_YieldChangePrereqCivicReference(db, m_Adjacency_YieldChangeDefinitions, m_CivicDefinitions);
    ResolveReferences_Adjacency_YieldChangePrereqTechReference(db, m_Adjacency_YieldChangeDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Adjacency_YieldChangeTerrainReference(db, m_Adjacency_YieldChangeDefinitions, m_TerrainDefinitions);
    ResolveReferences_Adjacency_YieldChangeYieldTypeReference(db, m_Adjacency_YieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_Adjacent_AppealYieldChangeYieldReference(db, m_Adjacent_AppealYieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_AgendaFirstExclusions(db, m_AgendaDefinitions, m_AgendaDefinitions);
    ResolveReferences_AgendaRandomAgendaCollection(db, m_AgendaDefinitions, m_RandomAgendaDefinitions);
    ResolveReferences_AgendaSecondExclusions(db, m_AgendaDefinitions, m_AgendaDefinitions);
    ResolveReferences_AgendaTraitCollection(db, m_AgendaDefinitions, m_TraitDefinitions);
    ResolveReferences_AgendaPreferredLeaderLeaderReference(db, m_AgendaPreferredLeaderDefinitions, m_LeaderDefinitions);
    ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(db, m_AgendaPreferredLeaderDefinitions, m_RandomAgendaDefinitions);
    ResolveReferences_AgendaTagRandomAgendaCollection(db, m_AgendaTagDefinitions, m_AgendaDefinitions);
    ResolveReferences_AiBuildSpecializationPriorityReference(db, m_AiBuildSpecializationDefinitions, m_YieldDefinitions);
    ResolveReferences_AiBuildSpecializationYieldReference(db, m_AiBuildSpecializationDefinitions, m_YieldDefinitions);
    ResolveReferences_AiListMaxDifficultyReference(db, m_AiListDefinitions, m_DifficultyDefinitions);
    ResolveReferences_AiListMinDifficultyReference(db, m_AiListDefinitions, m_DifficultyDefinitions);
    ResolveReferences_AllianceActionCollection(db, m_AllianceDefinitions, m_DiplomaticActionDefinitions);
    ResolveReferences_BarbarianAttackForceMaxDifficultyReference(db, m_BarbarianAttackForceDefinitions, m_DifficultyDefinitions);
    ResolveReferences_BarbarianAttackForceMinDifficultyReference(db, m_BarbarianAttackForceDefinitions, m_DifficultyDefinitions);
    ResolveReferences_BarbarianTribeAttackCollection(db, m_BarbarianTribeDefinitions, m_BarbarianAttackForceDefinitions);
    ResolveReferences_BarbarianTribeRequiredResourceReference(db, m_BarbarianTribeDefinitions, m_ResourceDefinitions);
    ResolveReferences_BarbarianTribeTribeNames(db, m_BarbarianTribeDefinitions, m_BarbarianTribeNameDefinitions);
    ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(db, m_BarbarianTribe_MapConditionDefinitions, m_BarbarianTribe_MapConditionSetDefinitions);
    ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(db, m_BarbarianTribe_MapConditionSetDefinitions, m_BarbarianTribeDefinitions);
    ResolveReferences_BarbarianTribeNameAttackCollection(db, m_BarbarianTribeNameDefinitions, m_BarbarianAttackForceDefinitions);
    ResolveReferences_BarbarianTribeNameTribeTypeReference(db, m_BarbarianTribeNameDefinitions, m_BarbarianTribeDefinitions);
    ResolveReferences_BehaviorTreeTriggerCollection(db, m_BehaviorTreeDefinitions, m_TriggeredBehaviorTreeDefinitions);
    ResolveReferences_BeliefBeliefClassTypeReference(db, m_BeliefDefinitions, m_BeliefClassDefinitions);
    ResolveReferences_BonusMinorStartingUnitDifficultyReference(db, m_BonusMinorStartingUnitDefinitions, m_DifficultyDefinitions);
    ResolveReferences_BonusMinorStartingUnitEraReference(db, m_BonusMinorStartingUnitDefinitions, m_EraDefinitions);
    ResolveReferences_BonusMinorStartingUnitUnitReference(db, m_BonusMinorStartingUnitDefinitions, m_UnitDefinitions);
    ResolveReferences_BoostBoostingCivicReference(db, m_BoostDefinitions, m_CivicDefinitions);
    ResolveReferences_BoostBoostingTechReference(db, m_BoostDefinitions, m_TechnologyDefinitions);
    ResolveReferences_BoostBoostReference(db, m_BoostDefinitions, m_BoostNameDefinitions);
    ResolveReferences_BoostBuildingReference(db, m_BoostDefinitions, m_BuildingDefinitions);
    ResolveReferences_BoostCivicReference(db, m_BoostDefinitions, m_CivicDefinitions);
    ResolveReferences_BoostDistrictReference(db, m_BoostDefinitions, m_DistrictDefinitions);
    ResolveReferences_BoostGovernmentTierReference(db, m_BoostDefinitions, m_GovernmentTierDefinitions);
    ResolveReferences_BoostImprovementReference(db, m_BoostDefinitions, m_ImprovementDefinitions);
    ResolveReferences_BoostResourceReference(db, m_BoostDefinitions, m_ResourceDefinitions);
    ResolveReferences_BoostTechnologyReference(db, m_BoostDefinitions, m_TechnologyDefinitions);
    ResolveReferences_BoostUnit1Reference(db, m_BoostDefinitions, m_UnitDefinitions);
    ResolveReferences_BoostUnit2Reference(db, m_BoostDefinitions, m_UnitDefinitions);
    ResolveReferences_BoostHandlerBoostTypeReference(db, m_BoostHandlerDefinitions, m_BoostNameDefinitions);
    ResolveReferences_BuildingAdjacentDistrictReference(db, m_BuildingDefinitions, m_DistrictDefinitions);
    ResolveReferences_BuildingAdjacentImprovementReference(db, m_BuildingDefinitions, m_ImprovementDefinitions);
    ResolveReferences_BuildingAdjacentResourceReference(db, m_BuildingDefinitions, m_ResourceDefinitions);
    ResolveReferences_BuildingCitizenYieldChangesReference(db, m_BuildingDefinitions, m_Building_CitizenYieldChangeDefinitions);
    ResolveReferences_BuildingCityAdjacentTerrainReference(db, m_BuildingDefinitions, m_TerrainDefinitions);
    ResolveReferences_BuildingDependentBuildingCollection(db, m_BuildingDefinitions, m_BuildingDefinitions);
    ResolveReferences_BuildingGreatPersonPointsReference(db, m_BuildingDefinitions, m_Building_GreatPersonPointDefinitions);
    ResolveReferences_BuildingGreatWorkCollection(db, m_BuildingDefinitions, m_Building_GreatWorkDefinitions);
    ResolveReferences_BuildingMutuallyExclusiveBuildingReference(db, m_BuildingDefinitions, m_MutuallyExclusiveBuildingDefinitions);
    ResolveReferences_BuildingPrereqBuildingCollection(db, m_BuildingDefinitions, m_BuildingDefinitions);
    ResolveReferences_BuildingPrereqCivicReference(db, m_BuildingDefinitions, m_CivicDefinitions);
    ResolveReferences_BuildingPrereqDistrictReference(db, m_BuildingDefinitions, m_DistrictDefinitions);
    ResolveReferences_BuildingPrereqTechReference(db, m_BuildingDefinitions, m_TechnologyDefinitions);
    ResolveReferences_BuildingPurchaseYieldReference(db, m_BuildingDefinitions, m_YieldDefinitions);
    ResolveReferences_BuildingReplacedByCollection(db, m_BuildingDefinitions, m_BuildingReplaceDefinitions);
    ResolveReferences_BuildingReplacesCollection(db, m_BuildingDefinitions, m_BuildingReplaceDefinitions);
    ResolveReferences_BuildingRequiredFeatures(db, m_BuildingDefinitions, m_FeatureDefinitions);
    ResolveReferences_BuildingStartingBuildingCollection(db, m_BuildingDefinitions, m_StartingBuildingDefinitions);
    ResolveReferences_BuildingTraitReference(db, m_BuildingDefinitions, m_TraitDefinitions);
    ResolveReferences_BuildingUnitsPermittedCollection(db, m_BuildingDefinitions, m_UnitDefinitions);
    ResolveReferences_BuildingValidFeatures(db, m_BuildingDefinitions, m_FeatureDefinitions);
    ResolveReferences_BuildingValidTerrains(db, m_BuildingDefinitions, m_TerrainDefinitions);
    ResolveReferences_BuildingYieldChanges(db, m_BuildingDefinitions, m_Building_YieldChangeDefinitions);
    ResolveReferences_BuildingYieldDistrictCopyReference(db, m_BuildingDefinitions, m_Building_YieldDistrictCopyDefinitions);
    ResolveReferences_BuildingYieldsPerEra(db, m_BuildingDefinitions, m_Building_YieldPerEraDefinitions);
    ResolveReferences_Building_CitizenYieldChangeYieldReference(db, m_Building_CitizenYieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_Building_GreatPersonPointBuildingReference(db, m_Building_GreatPersonPointDefinitions, m_BuildingDefinitions);
    ResolveReferences_Building_GreatPersonPointGreatPersonClassReference(db, m_Building_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    ResolveReferences_Building_GreatWorkValidObjectTypes(db, m_Building_GreatWorkDefinitions, m_GreatWorkObjectTypeDefinitions);
    ResolveReferences_Building_ResourceCostBuildingReference(db, m_Building_ResourceCostDefinitions, m_BuildingDefinitions);
    ResolveReferences_Building_ResourceCostResourceReference(db, m_Building_ResourceCostDefinitions, m_ResourceDefinitions);
    ResolveReferences_Building_TourismBomb_XP2BuildingReference(db, m_Building_TourismBomb_XP2Definitions, m_BuildingDefinitions);
    ResolveReferences_Building_XP2BuildingReference(db, m_Building_XP2Definitions, m_BuildingDefinitions);
    ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(db, m_Building_XP2Definitions, m_ResourceDefinitions);
    ResolveReferences_Building_YieldChangeYieldReference(db, m_Building_YieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_Building_YieldChangeBonusWithPowerYieldReference(db, m_Building_YieldChangeBonusWithPowerDefinitions, m_YieldDefinitions);
    ResolveReferences_Building_YieldDistrictCopyBuildingReference(db, m_Building_YieldDistrictCopyDefinitions, m_BuildingDefinitions);
    ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(db, m_Building_YieldDistrictCopyDefinitions, m_YieldDefinitions);
    ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(db, m_Building_YieldDistrictCopyDefinitions, m_YieldDefinitions);
    ResolveReferences_BuildingConditionBuildingReference(db, m_BuildingConditionDefinitions, m_BuildingDefinitions);
    ResolveReferences_BuildingPrereqBuildingReference(db, m_BuildingPrereqDefinitions, m_BuildingDefinitions);
    ResolveReferences_BuildingPrereqPrereqBuildingReference(db, m_BuildingPrereqDefinitions, m_BuildingDefinitions);
    ResolveReferences_BuildingReplaceBaseBuildingReference(db, m_BuildingReplaceDefinitions, m_BuildingDefinitions);
    ResolveReferences_BuildingReplaceReplacementBuildingReference(db, m_BuildingReplaceDefinitions, m_BuildingDefinitions);
    ResolveReferences_CivicBoostCollectionRef(db, m_CivicDefinitions, m_BoostDefinitions);
    ResolveReferences_CivicBuildingCollectionReference(db, m_CivicDefinitions, m_BuildingDefinitions);
    ResolveReferences_CivicDistrictCollectionReference(db, m_CivicDefinitions, m_DistrictDefinitions);
    ResolveReferences_CivicEraReference(db, m_CivicDefinitions, m_EraDefinitions);
    ResolveReferences_CivicGovernmentCollection(db, m_CivicDefinitions, m_GovernmentDefinitions);
    ResolveReferences_CivicImprovementTourismCollection(db, m_CivicDefinitions, m_Improvement_TourismDefinitions);
    ResolveReferences_CivicMandatoryObsoleteCivicCollection(db, m_CivicDefinitions, m_UnitDefinitions);
    ResolveReferences_CivicObsoleteCivicCollection(db, m_CivicDefinitions, m_UnitDefinitions);
    ResolveReferences_CivicPolicyCollection(db, m_CivicDefinitions, m_PolicyDefinitions);
    ResolveReferences_CivicPrereqCivicCollection(db, m_CivicDefinitions, m_CivicPrereqDefinitions);
    ResolveReferences_CivicStartingCivicCollection(db, m_CivicDefinitions, m_StartingCivicDefinitions);
    ResolveReferences_CivicUnitCollection(db, m_CivicDefinitions, m_UnitDefinitions);
    ResolveReferences_CivicPrereqCivicReference(db, m_CivicPrereqDefinitions, m_CivicDefinitions);
    ResolveReferences_CivicPrereqPrereqCivicReference(db, m_CivicPrereqDefinitions, m_CivicDefinitions);
    ResolveReferences_CivicRandomCostCivicReference(db, m_CivicRandomCostDefinitions, m_CivicDefinitions);
    ResolveReferences_CivilizationCitizenNameCollection(db, m_CivilizationDefinitions, m_CivilizationCitizenNameDefinitions);
    ResolveReferences_CivilizationCityNameCollection(db, m_CivilizationDefinitions, m_CityNameDefinitions);
    ResolveReferences_CivilizationReligionCollection(db, m_CivilizationDefinitions, m_ReligionDefinitions);
    ResolveReferences_CivilizationStartBiasFeatureCollection(db, m_CivilizationDefinitions, m_StartBiasFeatureDefinitions);
    ResolveReferences_CivilizationStartBiasResourceCollection(db, m_CivilizationDefinitions, m_StartBiasResourceDefinitions);
    ResolveReferences_CivilizationStartBiasRiverCollection(db, m_CivilizationDefinitions, m_StartBiasRiverDefinitions);
    ResolveReferences_CivilizationStartBiasTerrainCollection(db, m_CivilizationDefinitions, m_StartBiasTerrainDefinitions);
    ResolveReferences_CivilizationTraitCollection(db, m_CivilizationDefinitions, m_TraitDefinitions);
    ResolveReferences_CivilizationLevelDiplomaticStartCollection(db, m_CivilizationLevelDefinitions, m_DiplomaticStartStateDefinitions);
    ResolveReferences_CommemorationTypeCommemorationCollection(db, m_CommemorationTypeDefinitions, m_CommemorationModifiersDefinitions);
    ResolveReferences_CommemorationTypeComplimentCollection(db, m_CommemorationTypeDefinitions, m_ComplimentModifiersDefinitions);
    ResolveReferences_CommemorationTypeMaximumGameEraReference(db, m_CommemorationTypeDefinitions, m_EraDefinitions);
    ResolveReferences_CommemorationTypeMinimumGameEraReference(db, m_CommemorationTypeDefinitions, m_EraDefinitions);
    ResolveReferences_CongressAiChangeDiscussionReference(db, m_CongressAiChangeDefinitions, m_DiscussionDefinitions);
    ResolveReferences_CongressAiChangePseudoYieldReference(db, m_CongressAiChangeDefinitions, m_PseudoYieldDefinitions);
    ResolveReferences_CongressAiChangeResolutionReference(db, m_CongressAiChangeDefinitions, m_ResolutionDefinitions);
    ResolveReferences_CongressAiChangeYieldReference(db, m_CongressAiChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_DiplomaticActionInitiatorObsoleteCivicReference(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    ResolveReferences_DiplomaticActionInitiatorPrereqCivicReference(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    ResolveReferences_DiplomaticActionInitiatorPrereqTechReference(db, m_DiplomaticActionDefinitions, m_TechnologyDefinitions);
    ResolveReferences_DiplomaticActionTargetPrereqCivicReference(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    ResolveReferences_DiplomaticActionTargetPrereqTechReference(db, m_DiplomaticActionDefinitions, m_TechnologyDefinitions);
    ResolveReferences_DiplomaticActionValidStates(db, m_DiplomaticActionDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticAction_XP1AllianceReference(db, m_DiplomaticAction_XP1Definitions, m_AllianceDefinitions);
    ResolveReferences_DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReference(db, m_DiplomaticAction_XP1Definitions, m_CommemorationTypeDefinitions);
    ResolveReferences_DiplomaticStartStateDiplomaticStateReference(db, m_DiplomaticStartStateDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticStartStateOpponentCivLevelReference(db, m_DiplomaticStartStateDefinitions, m_CivilizationLevelDefinitions);
    ResolveReferences_DiplomaticStartStatePlayerCivLevelReference(db, m_DiplomaticStartStateDefinitions, m_CivilizationLevelDefinitions);
    ResolveReferences_DiplomaticStateTransitionActionCollection(db, m_DiplomaticStateDefinitions, m_DiplomaticStateActionDefinitions);
    ResolveReferences_DiplomaticStateTransitionsOut(db, m_DiplomaticStateDefinitions, m_DiplomaticStateTransitionDefinitions);
    ResolveReferences_DiplomaticStateValidActions(db, m_DiplomaticStateDefinitions, m_DiplomaticStateActionDefinitions);
    ResolveReferences_DiplomaticStateActionDiplomaticActionReference(db, m_DiplomaticStateActionDefinitions, m_DiplomaticActionDefinitions);
    ResolveReferences_DiplomaticStateActionTransitionStateReference(db, m_DiplomaticStateActionDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticStateTransitionBaseStateReference(db, m_DiplomaticStateTransitionDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticStateTransitionTransitionStateReference(db, m_DiplomaticStateTransitionDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticTriggerRequiredStateCollection(db, m_DiplomaticTriggerDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticTriggeredTransitionCivLevelReference(db, m_DiplomaticTriggeredTransitionDefinitions, m_CivilizationLevelDefinitions);
    ResolveReferences_DiplomaticTriggeredTransitionOpponentCivLevelReference(db, m_DiplomaticTriggeredTransitionDefinitions, m_CivilizationLevelDefinitions);
    ResolveReferences_DiplomaticTriggeredTransitionTransitionStateReference(db, m_DiplomaticTriggeredTransitionDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticTriggeredTransitionTriggerReference(db, m_DiplomaticTriggeredTransitionDefinitions, m_DiplomaticTriggerDefinitions);
    ResolveReferences_DiplomaticTriggers_RequiredStateStateReference(db, m_DiplomaticTriggers_RequiredStateDefinitions, m_DiplomaticStateDefinitions);
    ResolveReferences_DiplomaticVisibilitySourceGreatPersonIndividualReference(db, m_DiplomaticVisibilitySourceDefinitions, m_GreatPersonIndividualDefinitions);
    ResolveReferences_DiplomaticVisibilitySourcePrereqTechReference(db, m_DiplomaticVisibilitySourceDefinitions, m_TechnologyDefinitions);
    ResolveReferences_DiplomaticVisibilitySourceTraitReference(db, m_DiplomaticVisibilitySourceDefinitions, m_TraitDefinitions);
    ResolveReferences_DiplomaticVisibilitySource_XP1TradePostTraitReference(db, m_DiplomaticVisibilitySource_XP1Definitions, m_TraitDefinitions);
    ResolveReferences_DiscussionAiChangeCollectionReference(db, m_DiscussionDefinitions, m_CongressAiChangeDefinitions);
    ResolveReferences_DiscussionEmergencyReference(db, m_DiscussionDefinitions, m_EmergencyAllianceDefinitions);
    ResolveReferences_DistrictAdjacencyAppealYieldChanges(db, m_DistrictDefinitions, m_Adjacent_AppealYieldChangeDefinitions);
    ResolveReferences_DistrictAdjacencyYieldChanges(db, m_DistrictDefinitions, m_District_AdjacencyDefinitions);
    ResolveReferences_DistrictAppealHousingChangeReference(db, m_DistrictDefinitions, m_AppealHousingChangeDefinitions);
    ResolveReferences_DistrictBuildingCollectionReference(db, m_DistrictDefinitions, m_BuildingDefinitions);
    ResolveReferences_DistrictCitizenGreatPersonPointsReference(db, m_DistrictDefinitions, m_District_CitizenGreatPersonPointDefinitions);
    ResolveReferences_DistrictCitizenYieldChangesReference(db, m_DistrictDefinitions, m_District_CitizenYieldChangeDefinitions);
    ResolveReferences_DistrictExclusionReference(db, m_DistrictDefinitions, m_ExcludedDistrictDefinitions);
    ResolveReferences_DistrictGreatPersonPointsReference(db, m_DistrictDefinitions, m_District_GreatPersonPointDefinitions);
    ResolveReferences_DistrictMutuallyExclusiveDistrictReference(db, m_DistrictDefinitions, m_MutuallyExclusiveDistrictDefinitions);
    ResolveReferences_DistrictPrereqCivicReference(db, m_DistrictDefinitions, m_CivicDefinitions);
    ResolveReferences_DistrictPrereqTechReference(db, m_DistrictDefinitions, m_TechnologyDefinitions);
    ResolveReferences_DistrictProjectCollection(db, m_DistrictDefinitions, m_ProjectDefinitions);
    ResolveReferences_DistrictReplacedByCollection(db, m_DistrictDefinitions, m_DistrictReplaceDefinitions);
    ResolveReferences_DistrictReplacesCollection(db, m_DistrictDefinitions, m_DistrictReplaceDefinitions);
    ResolveReferences_DistrictRequiredFeatures(db, m_DistrictDefinitions, m_FeatureDefinitions);
    ResolveReferences_DistrictStartingBuildingCollection(db, m_DistrictDefinitions, m_StartingBuildingDefinitions);
    ResolveReferences_DistrictTradeRouteYieldChanges(db, m_DistrictDefinitions, m_District_TradeRouteYieldDefinitions);
    ResolveReferences_DistrictTraitReference(db, m_DistrictDefinitions, m_TraitDefinitions);
    ResolveReferences_DistrictValidTerrains(db, m_DistrictDefinitions, m_TerrainDefinitions);
    ResolveReferences_District_AdjacencyYieldChangeReference(db, m_District_AdjacencyDefinitions, m_Adjacency_YieldChangeDefinitions);
    ResolveReferences_District_CitizenGreatPersonPointDistrictReference(db, m_District_CitizenGreatPersonPointDefinitions, m_DistrictDefinitions);
    ResolveReferences_District_CitizenGreatPersonPointGreatPersonClassReference(db, m_District_CitizenGreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    ResolveReferences_District_CitizenYieldChangeDistrictReference(db, m_District_CitizenYieldChangeDefinitions, m_DistrictDefinitions);
    ResolveReferences_District_CitizenYieldChangeYieldReference(db, m_District_CitizenYieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_District_GreatPersonPointDistrictReference(db, m_District_GreatPersonPointDefinitions, m_DistrictDefinitions);
    ResolveReferences_District_GreatPersonPointGreatPersonClassReference(db, m_District_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    ResolveReferences_District_TradeRouteYieldDistrictReference(db, m_District_TradeRouteYieldDefinitions, m_DistrictDefinitions);
    ResolveReferences_District_TradeRouteYieldYieldReference(db, m_District_TradeRouteYieldDefinitions, m_YieldDefinitions);
    ResolveReferences_DistrictReplaceBaseDistrictReference(db, m_DistrictReplaceDefinitions, m_DistrictDefinitions);
    ResolveReferences_DistrictReplaceReplacementDistrictReference(db, m_DistrictReplaceDefinitions, m_DistrictDefinitions);
    ResolveReferences_EmergencyAllianceEffects(db, m_EmergencyAllianceDefinitions, m_EmergencyBuffDefinitions);
    ResolveReferences_EmergencyAllianceEmergencyTextBlock(db, m_EmergencyAllianceDefinitions, m_EmergencyTextDefinitions);
    ResolveReferences_EmergencyAllianceGoalTextBlock(db, m_EmergencyAllianceDefinitions, m_EmergencyGoalTextDefinitions);
    ResolveReferences_EmergencyAllianceRewards(db, m_EmergencyAllianceDefinitions, m_EmergencyRewardDefinitions);
    ResolveReferences_EmergencyAlliance_XP2DiscussionCollectionReference(db, m_EmergencyAlliance_XP2Definitions, m_DiscussionDefinitions);
    ResolveReferences_EmergencyAlliance_XP2EmergencyReference(db, m_EmergencyAlliance_XP2Definitions, m_EmergencyAllianceDefinitions);
    ResolveReferences_EmergencyAlliance_XP2ScoreSources(db, m_EmergencyAlliance_XP2Definitions, m_EmergencyScoreSourceDefinitions);
    ResolveReferences_EmergencyBuffEmergencyRef(db, m_EmergencyBuffDefinitions, m_EmergencyAllianceDefinitions);
    ResolveReferences_EraBonusMinorStartingUnitCollection(db, m_EraDefinitions, m_BonusMinorStartingUnitDefinitions);
    ResolveReferences_EraCivicCollectionReference(db, m_EraDefinitions, m_CivicDefinitions);
    ResolveReferences_EraMajorStartingUnitCollection(db, m_EraDefinitions, m_MajorStartingUnitDefinitions);
    ResolveReferences_EraStartingBuildingCollection(db, m_EraDefinitions, m_StartingBuildingDefinitions);
    ResolveReferences_EraStartingCivicBoostedCollection(db, m_EraDefinitions, m_StartingBoostedCivicDefinitions);
    ResolveReferences_EraStartingCivicCollection(db, m_EraDefinitions, m_StartingCivicDefinitions);
    ResolveReferences_EraStartingEraCollection(db, m_EraDefinitions, m_StartEraDefinitions);
    ResolveReferences_EraStartingGovernmentCollection(db, m_EraDefinitions, m_StartingGovernmentDefinitions);
    ResolveReferences_EraStartingTechnologyBoostedCollection(db, m_EraDefinitions, m_StartingBoostedTechnologyDefinitions);
    ResolveReferences_EraTechCollectionReference(db, m_EraDefinitions, m_TechnologyDefinitions);
    ResolveReferences_ExcludedAdjacencyTraitReference(db, m_ExcludedAdjacencyDefinitions, m_TraitDefinitions);
    ResolveReferences_ExcludedDistrictTraitReference(db, m_ExcludedDistrictDefinitions, m_TraitDefinitions);
    ResolveReferences_ExcludedGreatPersonClassTraitReference(db, m_ExcludedGreatPersonClassDefinitions, m_TraitDefinitions);
    ResolveReferences_ExclusiveAgendaAgendaOneReference(db, m_ExclusiveAgendaDefinitions, m_AgendaDefinitions);
    ResolveReferences_ExclusiveAgendaAgendaTwoReference(db, m_ExclusiveAgendaDefinitions, m_AgendaDefinitions);
    ResolveReferences_FeatureAddCivicReference(db, m_FeatureDefinitions, m_CivicDefinitions);
    ResolveReferences_FeatureAdjacentFeatures(db, m_FeatureDefinitions, m_FeatureDefinitions);
    ResolveReferences_FeatureAdjacentTerrains(db, m_FeatureDefinitions, m_TerrainDefinitions);
    ResolveReferences_FeatureAdjacentYields(db, m_FeatureDefinitions, m_Feature_AdjacentYieldDefinitions);
    ResolveReferences_FeatureFeatureRemoveCollection(db, m_FeatureDefinitions, m_Feature_RemoveDefinitions);
    ResolveReferences_FeatureNotAdjacentTerrains(db, m_FeatureDefinitions, m_TerrainDefinitions);
    ResolveReferences_FeatureNotNearFeatures(db, m_FeatureDefinitions, m_FeatureDefinitions);
    ResolveReferences_FeatureRemoveTechReference(db, m_FeatureDefinitions, m_TechnologyDefinitions);
    ResolveReferences_FeatureStartBiasFeatureCollection(db, m_FeatureDefinitions, m_StartBiasFeatureDefinitions);
    ResolveReferences_FeatureUnitMovements(db, m_FeatureDefinitions, m_Feature_UnitMovementDefinitions);
    ResolveReferences_FeatureValidTerrains(db, m_FeatureDefinitions, m_TerrainDefinitions);
    ResolveReferences_FeatureYieldChanges(db, m_FeatureDefinitions, m_Feature_YieldChangeDefinitions);
    ResolveReferences_Feature_AdjacentYieldYieldReference(db, m_Feature_AdjacentYieldDefinitions, m_YieldDefinitions);
    ResolveReferences_Feature_RemoveFeatureReference(db, m_Feature_RemoveDefinitions, m_FeatureDefinitions);
    ResolveReferences_Feature_RemoveYieldReference(db, m_Feature_RemoveDefinitions, m_YieldDefinitions);
    ResolveReferences_Feature_YieldChangeYieldReference(db, m_Feature_YieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_GameSpeedGameSpeedScalingCollection(db, m_GameSpeedDefinitions, m_GameSpeed_ScalingDefinitions);
    ResolveReferences_GameSpeedGameSpeedTurnCollection(db, m_GameSpeedDefinitions, m_GameSpeed_TurnDefinitions);
    ResolveReferences_GameSpeed_ScalingGameSpeedDurationCollection(db, m_GameSpeed_ScalingDefinitions, m_GameSpeed_DurationDefinitions);
    ResolveReferences_GameSpeed_TurnGameSpeedReference(db, m_GameSpeed_TurnDefinitions, m_GameSpeedDefinitions);
    ResolveReferences_GoodyHutImprovementReference(db, m_GoodyHutDefinitions, m_ImprovementDefinitions);
    ResolveReferences_GoodyHutSubTypeGoodyHutCollection(db, m_GoodyHutDefinitions, m_GoodyHutSubTypeDefinitions);
    ResolveReferences_GovernmentGovernmentSlotsReference(db, m_GovernmentDefinitions, m_Government_SlotCountDefinitions);
    ResolveReferences_GovernmentPolicyToUnlockReference(db, m_GovernmentDefinitions, m_PolicyDefinitions);
    ResolveReferences_GovernmentPrereqCivicReference(db, m_GovernmentDefinitions, m_CivicDefinitions);
    ResolveReferences_GovernmentStartingGovernmentCollection(db, m_GovernmentDefinitions, m_StartingGovernmentDefinitions);
    ResolveReferences_Government_SlotCountGovernmentReference(db, m_Government_SlotCountDefinitions, m_GovernmentDefinitions);
    ResolveReferences_Government_SlotCountSlotReference(db, m_Government_SlotCountDefinitions, m_GovernmentSlotDefinitions);
    ResolveReferences_GovernmentTierGovernmentsOfTier(db, m_GovernmentTierDefinitions, m_GovernmentDefinitions);
    ResolveReferences_GovernorPromotionCollection(db, m_GovernorDefinitions, m_GovernorPromotionDefinitions);
    ResolveReferences_GovernorSecretSocietyCollection(db, m_GovernorDefinitions, m_SecretSocietyDefinitions);
    ResolveReferences_GovernorPromotionGovernorCollection(db, m_GovernorPromotionDefinitions, m_GovernorDefinitions);
    ResolveReferences_GovernorPromotionPrereqGovernorPromotions(db, m_GovernorPromotionDefinitions, m_GovernorPromotionDefinitions);
    ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(db, m_GovernorPromotionConditionDefinitions, m_EraDefinitions);
    ResolveReferences_GovernorPromotionModifierGovernorPromotionReference(db, m_GovernorPromotionModifierDefinitions, m_GovernorPromotionDefinitions);
    ResolveReferences_GovernorReplaceBaseGovernorReference(db, m_GovernorReplaceDefinitions, m_GovernorDefinitions);
    ResolveReferences_GovernorReplaceReplacementGovernorReference(db, m_GovernorReplaceDefinitions, m_GovernorDefinitions);
    ResolveReferences_GreatPersonClassDistrictReference(db, m_GreatPersonClassDefinitions, m_DistrictDefinitions);
    ResolveReferences_GreatPersonClassExclusionReference(db, m_GreatPersonClassDefinitions, m_ExcludedGreatPersonClassDefinitions);
    ResolveReferences_GreatPersonClassPseudoYieldReference(db, m_GreatPersonClassDefinitions, m_PseudoYieldDefinitions);
    ResolveReferences_GreatPersonClassUnitReference(db, m_GreatPersonClassDefinitions, m_UnitDefinitions);
    ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(db, m_GreatPersonIndividualDefinitions, m_GreatWorkObjectTypeDefinitions);
    ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(db, m_GreatPersonIndividualDefinitions, m_DistrictDefinitions);
    ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(db, m_GreatPersonIndividualDefinitions, m_BuildingDefinitions);
    ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(db, m_GreatPersonIndividualDefinitions, m_FeatureDefinitions);
    ResolveReferences_GreatPersonIndividualEraReference(db, m_GreatPersonIndividualDefinitions, m_EraDefinitions);
    ResolveReferences_GreatPersonIndividualGreatPersonClassReference(db, m_GreatPersonIndividualDefinitions, m_GreatPersonClassDefinitions);
    ResolveReferences_GreatPersonIndividualGreatWorkCollection(db, m_GreatPersonIndividualDefinitions, m_GreatWorkDefinitions);
    ResolveReferences_GreatWorkBuildingCollection(db, m_GreatWorkDefinitions, m_BuildingDefinitions);
    ResolveReferences_GreatWorkEraReference(db, m_GreatWorkDefinitions, m_EraDefinitions);
    ResolveReferences_GreatWorkGreatPersonReference(db, m_GreatWorkDefinitions, m_GreatPersonIndividualDefinitions);
    ResolveReferences_GreatWorkGreatWorkObjectReference(db, m_GreatWorkDefinitions, m_GreatWorkObjectTypeDefinitions);
    ResolveReferences_GreatWorkYieldChanges(db, m_GreatWorkDefinitions, m_GreatWork_YieldChangeDefinitions);
    ResolveReferences_GreatWork_ValidSubTypeObjectReference(db, m_GreatWork_ValidSubTypeDefinitions, m_GreatWorkObjectTypeDefinitions);
    ResolveReferences_GreatWork_ValidSubTypeSlotReference(db, m_GreatWork_ValidSubTypeDefinitions, m_GreatWorkSlotTypeDefinitions);
    ResolveReferences_GreatWork_YieldChangeYieldReference(db, m_GreatWork_YieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_GreatWorkObjectTypeBuildingCollection(db, m_GreatWorkObjectTypeDefinitions, m_BuildingDefinitions);
    ResolveReferences_GreatWorkObjectTypePseudoYieldReference(db, m_GreatWorkObjectTypeDefinitions, m_PseudoYieldDefinitions);
    ResolveReferences_HeroClassDiscoveryMinEraReference(db, m_HeroClassDefinitions, m_EraDefinitions);
    ResolveReferences_HeroClassUnitReference(db, m_HeroClassDefinitions, m_UnitDefinitions);
    ResolveReferences_HeroClassProgressionHeroClassReference(db, m_HeroClassProgressionDefinitions, m_HeroClassDefinitions);
    ResolveReferences_HeroClassUnitCommandHeroClassReference(db, m_HeroClassUnitCommandDefinitions, m_HeroClassDefinitions);
    ResolveReferences_HeroClassUnitCommandUnitCommandReference(db, m_HeroClassUnitCommandDefinitions, m_UnitCommandDefinitions);
    ResolveReferences_ImprovementAdjacencyYieldChanges(db, m_ImprovementDefinitions, m_Improvement_AdjacencyDefinitions);
    ResolveReferences_ImprovementBonusYieldChanges(db, m_ImprovementDefinitions, m_Improvement_BonusYieldChangeDefinitions);
    ResolveReferences_ImprovementInvalidAdjacentFeature(db, m_ImprovementDefinitions, m_Improvement_InvalidAdjacentFeatureDefinitions);
    ResolveReferences_ImprovementPrereqCivicReference(db, m_ImprovementDefinitions, m_CivicDefinitions);
    ResolveReferences_ImprovementPrereqTechReference(db, m_ImprovementDefinitions, m_TechnologyDefinitions);
    ResolveReferences_ImprovementTourismCollection(db, m_ImprovementDefinitions, m_Improvement_TourismDefinitions);
    ResolveReferences_ImprovementTraitReference(db, m_ImprovementDefinitions, m_TraitDefinitions);
    ResolveReferences_ImprovementValidAdjacentResources(db, m_ImprovementDefinitions, m_Improvement_ValidAdjacentResourceDefinitions);
    ResolveReferences_ImprovementValidAdjacentTerrains(db, m_ImprovementDefinitions, m_Improvement_ValidAdjacentTerrainDefinitions);
    ResolveReferences_ImprovementValidBuildUnits(db, m_ImprovementDefinitions, m_Improvement_ValidBuildUnitDefinitions);
    ResolveReferences_ImprovementValidFeatures(db, m_ImprovementDefinitions, m_FeatureDefinitions);
    ResolveReferences_ImprovementValidResources(db, m_ImprovementDefinitions, m_Improvement_ValidResourceDefinitions);
    ResolveReferences_ImprovementValidTerrains(db, m_ImprovementDefinitions, m_TerrainDefinitions);
    ResolveReferences_ImprovementYieldChanges(db, m_ImprovementDefinitions, m_Improvement_YieldChangeDefinitions);
    ResolveReferences_ImprovementYieldFromAppealReference(db, m_ImprovementDefinitions, m_YieldDefinitions);
    ResolveReferences_Improvement_AdjacencyYieldChangeReference(db, m_Improvement_AdjacencyDefinitions, m_Adjacency_YieldChangeDefinitions);
    ResolveReferences_Improvement_BonusYieldChangeImprovementReference(db, m_Improvement_BonusYieldChangeDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(db, m_Improvement_BonusYieldChangeDefinitions, m_CivicDefinitions);
    ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(db, m_Improvement_BonusYieldChangeDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Improvement_BonusYieldChangeYieldReference(db, m_Improvement_BonusYieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_Improvement_InvalidAdjacentFeatureFeatureReference(db, m_Improvement_InvalidAdjacentFeatureDefinitions, m_FeatureDefinitions);
    ResolveReferences_Improvement_InvalidAdjacentFeatureImprovementReference(db, m_Improvement_InvalidAdjacentFeatureDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_TourismImprovementReference(db, m_Improvement_TourismDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_TourismPrereqCivicReference(db, m_Improvement_TourismDefinitions, m_CivicDefinitions);
    ResolveReferences_Improvement_TourismPrereqTechReference(db, m_Improvement_TourismDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(db, m_Improvement_ValidAdjacentResourceDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(db, m_Improvement_ValidAdjacentResourceDefinitions, m_ResourceDefinitions);
    ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(db, m_Improvement_ValidAdjacentTerrainDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(db, m_Improvement_ValidAdjacentTerrainDefinitions, m_TerrainDefinitions);
    ResolveReferences_Improvement_ValidBuildUnitUnitReference(db, m_Improvement_ValidBuildUnitDefinitions, m_UnitDefinitions);
    ResolveReferences_Improvement_ValidFeatureFeatureReference(db, m_Improvement_ValidFeatureDefinitions, m_FeatureDefinitions);
    ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(db, m_Improvement_ValidFeatureDefinitions, m_CivicDefinitions);
    ResolveReferences_Improvement_ValidFeaturePrereqTechReference(db, m_Improvement_ValidFeatureDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Improvement_ValidResourceImprovementReference(db, m_Improvement_ValidResourceDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_ValidResourceResourceReference(db, m_Improvement_ValidResourceDefinitions, m_ResourceDefinitions);
    ResolveReferences_Improvement_ValidTerrainImprovementReference(db, m_Improvement_ValidTerrainDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(db, m_Improvement_ValidTerrainDefinitions, m_CivicDefinitions);
    ResolveReferences_Improvement_ValidTerrainPrereqTechReference(db, m_Improvement_ValidTerrainDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Improvement_ValidTerrainTerrainReference(db, m_Improvement_ValidTerrainDefinitions, m_TerrainDefinitions);
    ResolveReferences_Improvement_YieldChangeImprovementReference(db, m_Improvement_YieldChangeDefinitions, m_ImprovementDefinitions);
    ResolveReferences_Improvement_YieldChangeYieldReference(db, m_Improvement_YieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_LeaderCivilizationCollection(db, m_LeaderDefinitions, m_CivilizationDefinitions);
    ResolveReferences_LeaderInheritLeaderReference(db, m_LeaderDefinitions, m_LeaderDefinitions);
    ResolveReferences_LeaderPreferredAgendaCollection(db, m_LeaderDefinitions, m_AgendaPreferredLeaderDefinitions);
    ResolveReferences_LeaderReligionCollection(db, m_LeaderDefinitions, m_ReligionDefinitions);
    ResolveReferences_LeaderTraitCollection(db, m_LeaderDefinitions, m_TraitDefinitions);
    ResolveReferences_MajorStartingUnitDifficultyReference(db, m_MajorStartingUnitDefinitions, m_DifficultyDefinitions);
    ResolveReferences_MajorStartingUnitEraReference(db, m_MajorStartingUnitDefinitions, m_EraDefinitions);
    ResolveReferences_MajorStartingUnitUnitReference(db, m_MajorStartingUnitDefinitions, m_UnitDefinitions);
    ResolveReferences_MapGreatPersonClassesReference(db, m_MapDefinitions, m_Map_GreatPersonClassDefinitions);
    ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(db, m_Map_GreatPersonClassDefinitions, m_GreatPersonClassDefinitions);
    ResolveReferences_Map_GreatPersonClassMapSizeReference(db, m_Map_GreatPersonClassDefinitions, m_MapDefinitions);
    ResolveReferences_MomentCommemorationReference(db, m_MomentDefinitions, m_CommemorationTypeDefinitions);
    ResolveReferences_MomentMaximumGameEraReference(db, m_MomentDefinitions, m_EraDefinitions);
    ResolveReferences_MomentMinimumGameEraReference(db, m_MomentDefinitions, m_EraDefinitions);
    ResolveReferences_MomentObsoleteEraReference(db, m_MomentDefinitions, m_EraDefinitions);
    ResolveReferences_MutuallyExclusiveBuildingBuildingReference(db, m_MutuallyExclusiveBuildingDefinitions, m_BuildingDefinitions);
    ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(db, m_MutuallyExclusiveBuildingDefinitions, m_BuildingDefinitions);
    ResolveReferences_MutuallyExclusiveDistrictDistrictReference(db, m_MutuallyExclusiveDistrictDefinitions, m_DistrictDefinitions);
    ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(db, m_MutuallyExclusiveDistrictDefinitions, m_DistrictDefinitions);
    ResolveReferences_NamedDesertDesertCivilizations(db, m_NamedDesertDefinitions, m_CivilizationDefinitions);
    ResolveReferences_NamedDesertCivilizationNamedDesertReference(db, m_NamedDesertCivilizationDefinitions, m_NamedDesertDefinitions);
    ResolveReferences_NamedLakeLakeCivilizations(db, m_NamedLakeDefinitions, m_CivilizationDefinitions);
    ResolveReferences_NamedLakeCivilizationNamedLakeReference(db, m_NamedLakeCivilizationDefinitions, m_NamedLakeDefinitions);
    ResolveReferences_NamedMountainMountainCivilizations(db, m_NamedMountainDefinitions, m_CivilizationDefinitions);
    ResolveReferences_NamedMountainCivilizationNamedMountainReference(db, m_NamedMountainCivilizationDefinitions, m_NamedMountainDefinitions);
    ResolveReferences_NamedOceanOceanCivilizations(db, m_NamedOceanDefinitions, m_CivilizationDefinitions);
    ResolveReferences_NamedOceanCivilizationNamedOceanReference(db, m_NamedOceanCivilizationDefinitions, m_NamedOceanDefinitions);
    ResolveReferences_NamedRiverRiverCivilizations(db, m_NamedRiverDefinitions, m_CivilizationDefinitions);
    ResolveReferences_NamedRiverCivilizationNamedRiverReference(db, m_NamedRiverCivilizationDefinitions, m_NamedRiverDefinitions);
    ResolveReferences_NamedSeaSeaCivilizations(db, m_NamedSeaDefinitions, m_CivilizationDefinitions);
    ResolveReferences_NamedSeaCivilizationNamedSeaReference(db, m_NamedSeaCivilizationDefinitions, m_NamedSeaDefinitions);
    ResolveReferences_NamedVolcanoVolcanoCivilizations(db, m_NamedVolcanoDefinitions, m_CivilizationDefinitions);
    ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(db, m_NamedVolcanoCivilizationDefinitions, m_NamedVolcanoDefinitions);
    ResolveReferences_ObsoletePolicyObsoletePolicyReference(db, m_ObsoletePolicyDefinitions, m_PolicyDefinitions);
    ResolveReferences_ObsoletePolicyPolicyReference(db, m_ObsoletePolicyDefinitions, m_PolicyDefinitions);
    ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(db, m_ObsoletePolicyDefinitions, m_GreatPersonClassDefinitions);
    ResolveReferences_PolicyPolicyModifiers(db, m_PolicyDefinitions, m_PolicyModifierDefinitions);
    ResolveReferences_PolicyPrereqCivicReference(db, m_PolicyDefinitions, m_CivicDefinitions);
    ResolveReferences_PolicyPrereqTechReference(db, m_PolicyDefinitions, m_TechnologyDefinitions);
    ResolveReferences_PolicySlotReference(db, m_PolicyDefinitions, m_GovernmentSlotDefinitions);
    ResolveReferences_Policy_XP1MaximumGameEraReference(db, m_Policy_XP1Definitions, m_EraDefinitions);
    ResolveReferences_Policy_XP1MinimumGameEraReference(db, m_Policy_XP1Definitions, m_EraDefinitions);
    ResolveReferences_ProjectAntecedantProjectCollectionReference(db, m_ProjectDefinitions, m_ProjectPrereqDefinitions);
    ResolveReferences_ProjectGreatPersonPointsReference(db, m_ProjectDefinitions, m_Project_GreatPersonPointDefinitions);
    ResolveReferences_ProjectPrereqCivicReference(db, m_ProjectDefinitions, m_CivicDefinitions);
    ResolveReferences_ProjectPrereqDistrictReference(db, m_ProjectDefinitions, m_DistrictDefinitions);
    ResolveReferences_ProjectPrereqProjectCollectionReference(db, m_ProjectDefinitions, m_ProjectPrereqDefinitions);
    ResolveReferences_ProjectPrereqResourceReference(db, m_ProjectDefinitions, m_ResourceDefinitions);
    ResolveReferences_ProjectPrereqTechReference(db, m_ProjectDefinitions, m_TechnologyDefinitions);
    ResolveReferences_ProjectRequiredBuildingReference(db, m_ProjectDefinitions, m_BuildingDefinitions);
    ResolveReferences_ProjectVisualBuildingReference(db, m_ProjectDefinitions, m_BuildingDefinitions);
    ResolveReferences_ProjectYieldConversionsCollectionReference(db, m_ProjectDefinitions, m_Project_YieldConversionDefinitions);
    ResolveReferences_Project_BuildingCostConsumedBuildingReference(db, m_Project_BuildingCostDefinitions, m_BuildingDefinitions);
    ResolveReferences_Project_BuildingCostProjectReference(db, m_Project_BuildingCostDefinitions, m_ProjectDefinitions);
    ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(db, m_Project_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    ResolveReferences_Project_GreatPersonPointProjectReference(db, m_Project_GreatPersonPointDefinitions, m_ProjectDefinitions);
    ResolveReferences_Project_ResourceCostProjectReference(db, m_Project_ResourceCostDefinitions, m_ProjectDefinitions);
    ResolveReferences_Project_ResourceCostResourceReference(db, m_Project_ResourceCostDefinitions, m_ResourceDefinitions);
    ResolveReferences_Project_XP2BuildingCostCollectionReference(db, m_Project_XP2Definitions, m_Project_BuildingCostDefinitions);
    ResolveReferences_Project_XP2CreateBuildingReference(db, m_Project_XP2Definitions, m_BuildingDefinitions);
    ResolveReferences_Project_XP2EmergencyScoreCollectionReference(db, m_Project_XP2Definitions, m_EmergencyScoreSourceDefinitions);
    ResolveReferences_Project_XP2RequiredBuildingReference(db, m_Project_XP2Definitions, m_BuildingDefinitions);
    ResolveReferences_Project_YieldConversionProjectReference(db, m_Project_YieldConversionDefinitions, m_ProjectDefinitions);
    ResolveReferences_Project_YieldConversionYieldReference(db, m_Project_YieldConversionDefinitions, m_YieldDefinitions);
    ResolveReferences_ProjectPrereqPrereqProjectReference(db, m_ProjectPrereqDefinitions, m_ProjectDefinitions);
    ResolveReferences_ProjectPrereqProjectReference(db, m_ProjectPrereqDefinitions, m_ProjectDefinitions);
    ResolveReferences_RandomAgendaAgendaReference(db, m_RandomAgendaDefinitions, m_AgendaDefinitions);
    ResolveReferences_RandomAgendaLeaderCollection(db, m_RandomAgendaDefinitions, m_LeaderDefinitions);
    ResolveReferences_RandomAgenda_XP2AgendaReference(db, m_RandomAgenda_XP2Definitions, m_AgendaDefinitions);
    ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(db, m_RandomAgenda_XP2Definitions, m_RandomAgendaDefinitions);
    ResolveReferences_RandomAgendaForCivicAgendaTagCollection(db, m_RandomAgendaForCivicDefinitions, m_AgendaTagDefinitions);
    ResolveReferences_RandomAgendaForCivicCivicReference(db, m_RandomAgendaForCivicDefinitions, m_CivicDefinitions);
    ResolveReferences_RandomAgendaForCivicVisibilityReference(db, m_RandomAgendaForCivicDefinitions, m_VisibilityDefinitions);
    ResolveReferences_RandomAgendaInEraAgendaTagCollection(db, m_RandomAgendaInEraDefinitions, m_AgendaTagDefinitions);
    ResolveReferences_RandomAgendaInEraEraReference(db, m_RandomAgendaInEraDefinitions, m_EraDefinitions);
    ResolveReferences_RandomAgendaInEraVisibilityReference(db, m_RandomAgendaInEraDefinitions, m_VisibilityDefinitions);
    ResolveReferences_RandomEventDamageCollection(db, m_RandomEventDefinitions, m_RandomEvent_DamageDefinitions);
    ResolveReferences_RandomEventFrequencyCollection(db, m_RandomEventDefinitions, m_RandomEvent_FrequencyDefinitions);
    ResolveReferences_RandomEventNaturalWonderReference(db, m_RandomEventDefinitions, m_FeatureDefinitions);
    ResolveReferences_RandomEventPillagedImprovementCollection(db, m_RandomEventDefinitions, m_RandomEvent_PillagedImprovementDefinitions);
    ResolveReferences_RandomEventTerrainCollection(db, m_RandomEventDefinitions, m_RandomEvent_TerrainDefinitions);
    ResolveReferences_RandomEventYieldCollection(db, m_RandomEventDefinitions, m_RandomEvent_YieldDefinitions);
    ResolveReferences_RandomEvent_DamageRandomEventReference(db, m_RandomEvent_DamageDefinitions, m_RandomEventDefinitions);
    ResolveReferences_ResolutionAiChangeCollectionReference(db, m_ResolutionDefinitions, m_CongressAiChangeDefinitions);
    ResolveReferences_ResolutionEffects(db, m_ResolutionDefinitions, m_ResolutionEffectDefinitions);
    ResolveReferences_ResourceHarvests(db, m_ResourceDefinitions, m_Resource_HarvestDefinitions);
    ResolveReferences_ResourceImprovementAdjacentResourceCollection(db, m_ResourceDefinitions, m_Improvement_ValidAdjacentResourceDefinitions);
    ResolveReferences_ResourceImprovementCollection(db, m_ResourceDefinitions, m_Improvement_ValidResourceDefinitions);
    ResolveReferences_ResourcePrereqCivicReference(db, m_ResourceDefinitions, m_CivicDefinitions);
    ResolveReferences_ResourcePrereqTechReference(db, m_ResourceDefinitions, m_TechnologyDefinitions);
    ResolveReferences_ResourceResourceProjectCollection(db, m_ResourceDefinitions, m_ProjectDefinitions);
    ResolveReferences_ResourceStartBiasResourceCollection(db, m_ResourceDefinitions, m_StartBiasResourceDefinitions);
    ResolveReferences_ResourceStrategicUnitCollection(db, m_ResourceDefinitions, m_UnitDefinitions);
    ResolveReferences_ResourceTradeRouteYieldChanges(db, m_ResourceDefinitions, m_Resource_TradeRouteYieldDefinitions);
    ResolveReferences_ResourceValidTerrains(db, m_ResourceDefinitions, m_TerrainDefinitions);
    ResolveReferences_ResourceYieldChangeCollection(db, m_ResourceDefinitions, m_Resource_YieldChangeDefinitions);
    ResolveReferences_Resource_ConditionResourceReference(db, m_Resource_ConditionDefinitions, m_ResourceDefinitions);
    ResolveReferences_Resource_ConsumptionResourceReference(db, m_Resource_ConsumptionDefinitions, m_ResourceDefinitions);
    ResolveReferences_Resource_ConsumptionTechnologyReference(db, m_Resource_ConsumptionDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Resource_HarvestPrereqTechReference(db, m_Resource_HarvestDefinitions, m_TechnologyDefinitions);
    ResolveReferences_Resource_HarvestYieldReference(db, m_Resource_HarvestDefinitions, m_YieldDefinitions);
    ResolveReferences_Resource_TradeRouteYieldYieldReference(db, m_Resource_TradeRouteYieldDefinitions, m_YieldDefinitions);
    ResolveReferences_Resource_YieldChangeYieldReference(db, m_Resource_YieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_RoutePrereqEraReference(db, m_RouteDefinitions, m_EraDefinitions);
    ResolveReferences_RouteValidBuildUnits(db, m_RouteDefinitions, m_Route_ValidBuildUnitDefinitions);
    ResolveReferences_Route_ResourceCostResourceReference(db, m_Route_ResourceCostDefinitions, m_ResourceDefinitions);
    ResolveReferences_Route_ResourceCostRouteReference(db, m_Route_ResourceCostDefinitions, m_RouteDefinitions);
    ResolveReferences_Route_ValidBuildUnitRouteReference(db, m_Route_ValidBuildUnitDefinitions, m_RouteDefinitions);
    ResolveReferences_Route_ValidBuildUnitUnitReference(db, m_Route_ValidBuildUnitDefinitions, m_UnitDefinitions);
    ResolveReferences_Route_XP2PrereqTechReference(db, m_Route_XP2Definitions, m_TechnologyDefinitions);
    ResolveReferences_Route_XP2RouteReference(db, m_Route_XP2Definitions, m_RouteDefinitions);
    ResolveReferences_ScoringCategoryScoringLineItemCollection(db, m_ScoringCategoryDefinitions, m_ScoringLineItemDefinitions);
    ResolveReferences_ScoringLineItemCategoryReference(db, m_ScoringLineItemDefinitions, m_ScoringCategoryDefinitions);
    ResolveReferences_SecretSocietyGovernorReference(db, m_SecretSocietyDefinitions, m_GovernorDefinitions);
    ResolveReferences_StartBiasFeatureCivilizationReference(db, m_StartBiasFeatureDefinitions, m_CivilizationDefinitions);
    ResolveReferences_StartBiasFeatureFeatureReference(db, m_StartBiasFeatureDefinitions, m_FeatureDefinitions);
    ResolveReferences_StartBiasResourceCivilizationReference(db, m_StartBiasResourceDefinitions, m_CivilizationDefinitions);
    ResolveReferences_StartBiasResourceResourceReference(db, m_StartBiasResourceDefinitions, m_ResourceDefinitions);
    ResolveReferences_StartBiasRiverCivilizationReference(db, m_StartBiasRiverDefinitions, m_CivilizationDefinitions);
    ResolveReferences_StartBiasTerrainCivilizationReference(db, m_StartBiasTerrainDefinitions, m_CivilizationDefinitions);
    ResolveReferences_StartBiasTerrainTerrainReference(db, m_StartBiasTerrainDefinitions, m_TerrainDefinitions);
    ResolveReferences_StartEraEraReference(db, m_StartEraDefinitions, m_EraDefinitions);
    ResolveReferences_StartingBoostedCivicCivicReference(db, m_StartingBoostedCivicDefinitions, m_CivicDefinitions);
    ResolveReferences_StartingBoostedCivicEraReference(db, m_StartingBoostedCivicDefinitions, m_EraDefinitions);
    ResolveReferences_StartingBoostedTechnologyEraReference(db, m_StartingBoostedTechnologyDefinitions, m_EraDefinitions);
    ResolveReferences_StartingBoostedTechnologyTechnologyReference(db, m_StartingBoostedTechnologyDefinitions, m_TechnologyDefinitions);
    ResolveReferences_StartingBuildingBuildingReference(db, m_StartingBuildingDefinitions, m_BuildingDefinitions);
    ResolveReferences_StartingBuildingDifficultyReference(db, m_StartingBuildingDefinitions, m_DifficultyDefinitions);
    ResolveReferences_StartingBuildingDistrictReference(db, m_StartingBuildingDefinitions, m_DistrictDefinitions);
    ResolveReferences_StartingBuildingEraReference(db, m_StartingBuildingDefinitions, m_EraDefinitions);
    ResolveReferences_StartingCivicCivicReference(db, m_StartingCivicDefinitions, m_CivicDefinitions);
    ResolveReferences_StartingCivicEraReference(db, m_StartingCivicDefinitions, m_EraDefinitions);
    ResolveReferences_StartingGovernmentEraReference(db, m_StartingGovernmentDefinitions, m_EraDefinitions);
    ResolveReferences_StartingGovernmentGovernmentReference(db, m_StartingGovernmentDefinitions, m_GovernmentDefinitions);
    ResolveReferences_StrategyConditionCollection(db, m_StrategyDefinitions, m_StrategyConditionDefinitions);
    ResolveReferences_StrategyPriorityCollection(db, m_StrategyDefinitions, m_Strategy_PriorityDefinitions);
    ResolveReferences_StrategyVictoryReference(db, m_StrategyDefinitions, m_VictoryDefinitions);
    ResolveReferences_StrategyYieldCollection(db, m_StrategyDefinitions, m_Strategy_YieldPriorityDefinitions);
    ResolveReferences_Strategy_YieldPriorityPseudoYieldReference(db, m_Strategy_YieldPriorityDefinitions, m_PseudoYieldDefinitions);
    ResolveReferences_Strategy_YieldPriorityYieldReference(db, m_Strategy_YieldPriorityDefinitions, m_YieldDefinitions);
    ResolveReferences_StrategyConditionStrategyReference(db, m_StrategyConditionDefinitions, m_StrategyDefinitions);
    ResolveReferences_TechnologyBoostCollectionReference(db, m_TechnologyDefinitions, m_BoostDefinitions);
    ResolveReferences_TechnologyBuildingCollectionReference(db, m_TechnologyDefinitions, m_BuildingDefinitions);
    ResolveReferences_TechnologyDistrictCollectionReference(db, m_TechnologyDefinitions, m_DistrictDefinitions);
    ResolveReferences_TechnologyEmbarkUnitReference(db, m_TechnologyDefinitions, m_UnitDefinitions);
    ResolveReferences_TechnologyEraReference(db, m_TechnologyDefinitions, m_EraDefinitions);
    ResolveReferences_TechnologyImprovementCollection(db, m_TechnologyDefinitions, m_ImprovementDefinitions);
    ResolveReferences_TechnologyImprovementTourismCollection(db, m_TechnologyDefinitions, m_Improvement_TourismDefinitions);
    ResolveReferences_TechnologyMandatoryObsoleteTechCollection(db, m_TechnologyDefinitions, m_UnitDefinitions);
    ResolveReferences_TechnologyObsoleteTechCollection(db, m_TechnologyDefinitions, m_UnitDefinitions);
    ResolveReferences_TechnologyPolicyCollection(db, m_TechnologyDefinitions, m_PolicyDefinitions);
    ResolveReferences_TechnologyPrereqTechCollection(db, m_TechnologyDefinitions, m_TechnologyPrereqDefinitions);
    ResolveReferences_TechnologyProjectCollection(db, m_TechnologyDefinitions, m_ProjectDefinitions);
    ResolveReferences_TechnologyUnitCollection(db, m_TechnologyDefinitions, m_UnitDefinitions);
    ResolveReferences_TechnologyPrereqPrereqTechReference(db, m_TechnologyPrereqDefinitions, m_TechnologyDefinitions);
    ResolveReferences_TechnologyPrereqTechnologyReference(db, m_TechnologyPrereqDefinitions, m_TechnologyDefinitions);
    ResolveReferences_TechnologyRandomCostTechnologyReference(db, m_TechnologyRandomCostDefinitions, m_TechnologyDefinitions);
    ResolveReferences_TerrainImprovementAdjacentTerrainCollection(db, m_TerrainDefinitions, m_Improvement_ValidAdjacentTerrainDefinitions);
    ResolveReferences_TerrainImprovementCollection(db, m_TerrainDefinitions, m_Improvement_ValidTerrainDefinitions);
    ResolveReferences_TerrainStartBiasTerrainCollection(db, m_TerrainDefinitions, m_StartBiasTerrainDefinitions);
    ResolveReferences_TerrainTerrainClasses(db, m_TerrainDefinitions, m_TerrainClassDefinitions);
    ResolveReferences_TerrainValidResources(db, m_TerrainDefinitions, m_ResourceDefinitions);
    ResolveReferences_Terrain_YieldChangeYieldReference(db, m_Terrain_YieldChangeDefinitions, m_YieldDefinitions);
    ResolveReferences_TerrainClassTerrains(db, m_TerrainClassDefinitions, m_TerrainDefinitions);
    ResolveReferences_TraitModifierCollection(db, m_TraitDefinitions, m_TraitModifierDefinitions);
    ResolveReferences_TriggeredBehaviorTreeEventReference(db, m_TriggeredBehaviorTreeDefinitions, m_AiEventDefinitions);
    ResolveReferences_TriggeredBehaviorTreeTreeReference(db, m_TriggeredBehaviorTreeDefinitions, m_BehaviorTreeDefinitions);
    ResolveReferences_TurnPhaseActiveSegment(db, m_TurnPhaseDefinitions, m_TurnSegmentDefinitions);
    ResolveReferences_TurnPhaseInactiveSegment(db, m_TurnPhaseDefinitions, m_TurnSegmentDefinitions);
    ResolveReferences_UnitAiInfoCollection(db, m_UnitDefinitions, m_UnitAiInfoDefinitions);
    ResolveReferences_UnitBaseUnitCollection(db, m_UnitDefinitions, m_UnitUpgradeDefinitions);
    ResolveReferences_UnitBonusMinorStartingUnitCollection(db, m_UnitDefinitions, m_BonusMinorStartingUnitDefinitions);
    ResolveReferences_UnitCaptureCollection(db, m_UnitDefinitions, m_UnitCaptureDefinitions);
    ResolveReferences_UnitMajorStartingUnitCollection(db, m_UnitDefinitions, m_MajorStartingUnitDefinitions);
    ResolveReferences_UnitMandatoryObsoleteCivicReference(db, m_UnitDefinitions, m_CivicDefinitions);
    ResolveReferences_UnitMandatoryObsoleteTechReference(db, m_UnitDefinitions, m_TechnologyDefinitions);
    ResolveReferences_UnitObsoleteCivicReference(db, m_UnitDefinitions, m_CivicDefinitions);
    ResolveReferences_UnitObsoleteTechReference(db, m_UnitDefinitions, m_TechnologyDefinitions);
    ResolveReferences_UnitPrereqBuildingCollection(db, m_UnitDefinitions, m_BuildingDefinitions);
    ResolveReferences_UnitPrereqCivicReference(db, m_UnitDefinitions, m_CivicDefinitions);
    ResolveReferences_UnitPrereqDistrictReference(db, m_UnitDefinitions, m_DistrictDefinitions);
    ResolveReferences_UnitPrereqTechReference(db, m_UnitDefinitions, m_TechnologyDefinitions);
    ResolveReferences_UnitPromotionClassReference(db, m_UnitDefinitions, m_UnitPromotionClassDefinitions);
    ResolveReferences_UnitPseudoYieldReference(db, m_UnitDefinitions, m_PseudoYieldDefinitions);
    ResolveReferences_UnitReplacedByCollection(db, m_UnitDefinitions, m_UnitReplaceDefinitions);
    ResolveReferences_UnitReplacesCollection(db, m_UnitDefinitions, m_UnitReplaceDefinitions);
    ResolveReferences_UnitStrategicResourceReference(db, m_UnitDefinitions, m_ResourceDefinitions);
    ResolveReferences_UnitTraitReference(db, m_UnitDefinitions, m_TraitDefinitions);
    ResolveReferences_UnitUpgradeUnitCollection(db, m_UnitDefinitions, m_UnitUpgradeDefinitions);
    ResolveReferences_UnitYieldReference(db, m_UnitDefinitions, m_YieldDefinitions);
    ResolveReferences_Unit_BuildingPrereqPrereqBuildingReference(db, m_Unit_BuildingPrereqDefinitions, m_BuildingDefinitions);
    ResolveReferences_Unit_BuildingPrereqUnitReference(db, m_Unit_BuildingPrereqDefinitions, m_UnitDefinitions);
    ResolveReferences_Unit_XP2ResourceReference(db, m_Unit_XP2Definitions, m_ResourceDefinitions);
    ResolveReferences_UnitAbilityUnitAbilityModifierCollection(db, m_UnitAbilityDefinitions, m_UnitAbilityModifierDefinitions);
    ResolveReferences_UnitAiInfoUnitAiTypeReference(db, m_UnitAiInfoDefinitions, m_UnitAiTypeDefinitions);
    ResolveReferences_UnitCaptureBecomeUnitReference(db, m_UnitCaptureDefinitions, m_UnitDefinitions);
    ResolveReferences_UnitCommandPrereqCivicReference(db, m_UnitCommandDefinitions, m_CivicDefinitions);
    ResolveReferences_UnitCommandPrereqTechReference(db, m_UnitCommandDefinitions, m_TechnologyDefinitions);
    ResolveReferences_UnitOperationPrereqCivicReference(db, m_UnitOperationDefinitions, m_CivicDefinitions);
    ResolveReferences_UnitOperationPrereqTechReference(db, m_UnitOperationDefinitions, m_TechnologyDefinitions);
    ResolveReferences_UnitOperationTargetDistrictReference(db, m_UnitOperationDefinitions, m_DistrictDefinitions);
    ResolveReferences_UnitPromotionPrereqUnitPromotionCollection(db, m_UnitPromotionDefinitions, m_UnitPromotionPrereqDefinitions);
    ResolveReferences_UnitPromotionPromotionClassReference(db, m_UnitPromotionDefinitions, m_UnitPromotionClassDefinitions);
    ResolveReferences_UnitPromotionClassPromotionCollection(db, m_UnitPromotionClassDefinitions, m_UnitPromotionDefinitions);
    ResolveReferences_UnitPromotionClassUnitCollection(db, m_UnitPromotionClassDefinitions, m_UnitDefinitions);
    ResolveReferences_UnitPromotionPrereqPrereqUnitPromotionReference(db, m_UnitPromotionPrereqDefinitions, m_UnitPromotionDefinitions);
    ResolveReferences_UnitPromotionPrereqUnitPromotionReference(db, m_UnitPromotionPrereqDefinitions, m_UnitPromotionDefinitions);
    ResolveReferences_UnitReplaceBaseUnitReference(db, m_UnitReplaceDefinitions, m_UnitDefinitions);
    ResolveReferences_UnitReplaceReplacementUnitReference(db, m_UnitReplaceDefinitions, m_UnitDefinitions);
    ResolveReferences_UnitUpgradeUnitReference(db, m_UnitUpgradeDefinitions, m_UnitDefinitions);
    ResolveReferences_UnitUpgradeUpgradeUnitReference(db, m_UnitUpgradeDefinitions, m_UnitDefinitions);
    ResolveReferences_YieldFeatureChange_Refs(db, m_YieldDefinitions, m_Feature_YieldChangeDefinitions);
    ResolveReferences_YieldImprovementChange_Refs(db, m_YieldDefinitions, m_Improvement_BonusYieldChangeDefinitions);
    ResolveReferences_YieldResourceChange_Refs(db, m_YieldDefinitions, m_Resource_YieldChangeDefinitions);
    ResolveReferences_YieldTerrainChange_Refs(db, m_YieldDefinitions, m_Terrain_YieldChangeDefinitions);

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
    builder.ResolveProperties<CivilizationLeaderCollectionBuilder>(m_CivilizationLeaderDefinitions);
    builder.ResolveProperties<CivilizationLevelCollectionBuilder>(m_CivilizationLevelDefinitions);
    builder.ResolveProperties<CivilizationTraitCollectionBuilder>(m_CivilizationTraitDefinitions);
    builder.ResolveProperties<CoastalLowlandCollectionBuilder>(m_CoastalLowlandDefinitions);
    builder.ResolveProperties<CommemorationModifiersCollectionBuilder>(m_CommemorationModifiersDefinitions);
    builder.ResolveProperties<CommemorationTypeCollectionBuilder>(m_CommemorationTypeDefinitions);
    builder.ResolveProperties<ComplimentModifiersCollectionBuilder>(m_ComplimentModifiersDefinitions);
    builder.ResolveProperties<CongressAiChangeCollectionBuilder>(m_CongressAiChangeDefinitions);
    builder.ResolveProperties<ContinentCollectionBuilder>(m_ContinentDefinitions);
    builder.ResolveProperties<CorporationNameCollectionBuilder>(m_CorporationNameDefinitions);
    builder.ResolveProperties<DealItemCollectionBuilder>(m_DealItemDefinitions);
    builder.ResolveProperties<DefeatCollectionBuilder>(m_DefeatDefinitions);
    builder.ResolveProperties<DeforestationEffectCollectionBuilder>(m_DeforestationEffectDefinitions);
    builder.ResolveProperties<DeforestationLevelCollectionBuilder>(m_DeforestationLevelDefinitions);
    builder.ResolveProperties<DifficultyCollectionBuilder>(m_DifficultyDefinitions);
    builder.ResolveProperties<DiplomaticActionCollectionBuilder>(m_DiplomaticActionDefinitions);
    builder.ResolveProperties<DiplomaticAction_XP1CollectionBuilder>(m_DiplomaticAction_XP1Definitions);
    builder.ResolveProperties<DiplomaticAction_XP2CollectionBuilder>(m_DiplomaticAction_XP2Definitions);
    builder.ResolveProperties<DiplomaticStartStateCollectionBuilder>(m_DiplomaticStartStateDefinitions);
    builder.ResolveProperties<DiplomaticStateCollectionBuilder>(m_DiplomaticStateDefinitions);
    builder.ResolveProperties<DiplomaticStateActionCollectionBuilder>(m_DiplomaticStateActionDefinitions);
    builder.ResolveProperties<DiplomaticStateTransitionCollectionBuilder>(m_DiplomaticStateTransitionDefinitions);
    builder.ResolveProperties<DiplomaticTriggerCollectionBuilder>(m_DiplomaticTriggerDefinitions);
    builder.ResolveProperties<DiplomaticTriggeredTransitionCollectionBuilder>(m_DiplomaticTriggeredTransitionDefinitions);
    builder.ResolveProperties<DiplomaticTriggers_RequiredStateCollectionBuilder>(m_DiplomaticTriggers_RequiredStateDefinitions);
    builder.ResolveProperties<DiplomaticVisibilitySourceCollectionBuilder>(m_DiplomaticVisibilitySourceDefinitions);
    builder.ResolveProperties<DiplomaticVisibilitySource_XP1CollectionBuilder>(m_DiplomaticVisibilitySource_XP1Definitions);
    builder.ResolveProperties<DiscussionCollectionBuilder>(m_DiscussionDefinitions);
    builder.ResolveProperties<DistrictCollectionBuilder>(m_DistrictDefinitions);
    builder.ResolveProperties<District_AdjacencyCollectionBuilder>(m_District_AdjacencyDefinitions);
    builder.ResolveProperties<District_BuildChargeProductionCollectionBuilder>(m_District_BuildChargeProductionDefinitions);
    builder.ResolveProperties<District_CitizenGreatPersonPointCollectionBuilder>(m_District_CitizenGreatPersonPointDefinitions);
    builder.ResolveProperties<District_CitizenYieldChangeCollectionBuilder>(m_District_CitizenYieldChangeDefinitions);
    builder.ResolveProperties<District_GreatPersonPointCollectionBuilder>(m_District_GreatPersonPointDefinitions);
    builder.ResolveProperties<District_TradeRouteYieldCollectionBuilder>(m_District_TradeRouteYieldDefinitions);
    builder.ResolveProperties<District_XP2CollectionBuilder>(m_District_XP2Definitions);
    builder.ResolveProperties<DistrictReplaceCollectionBuilder>(m_DistrictReplaceDefinitions);
    builder.ResolveProperties<EmergencyAllianceCollectionBuilder>(m_EmergencyAllianceDefinitions);
    builder.ResolveProperties<EmergencyAlliance_XP2CollectionBuilder>(m_EmergencyAlliance_XP2Definitions);
    builder.ResolveProperties<EmergencyBuffCollectionBuilder>(m_EmergencyBuffDefinitions);
    builder.ResolveProperties<EmergencyGoalTextCollectionBuilder>(m_EmergencyGoalTextDefinitions);
    builder.ResolveProperties<EmergencyRewardCollectionBuilder>(m_EmergencyRewardDefinitions);
    builder.ResolveProperties<EmergencyScoreSourceCollectionBuilder>(m_EmergencyScoreSourceDefinitions);
    builder.ResolveProperties<EmergencyTextCollectionBuilder>(m_EmergencyTextDefinitions);
    builder.ResolveProperties<EraCollectionBuilder>(m_EraDefinitions);
    builder.ResolveProperties<Era_XP1CollectionBuilder>(m_Era_XP1Definitions);
    builder.ResolveProperties<Era_XP2CollectionBuilder>(m_Era_XP2Definitions);
    builder.ResolveProperties<ExcludedAdjacencyCollectionBuilder>(m_ExcludedAdjacencyDefinitions);
    builder.ResolveProperties<ExcludedDistrictCollectionBuilder>(m_ExcludedDistrictDefinitions);
    builder.ResolveProperties<ExcludedGreatPersonClassCollectionBuilder>(m_ExcludedGreatPersonClassDefinitions);
    builder.ResolveProperties<ExclusiveAgendaCollectionBuilder>(m_ExclusiveAgendaDefinitions);
    builder.ResolveProperties<FavoredReligionCollectionBuilder>(m_FavoredReligionDefinitions);
    builder.ResolveProperties<FeatureCollectionBuilder>(m_FeatureDefinitions);
    builder.ResolveProperties<Feature_AdjacentYieldCollectionBuilder>(m_Feature_AdjacentYieldDefinitions);
    builder.ResolveProperties<Feature_FloodplainCollectionBuilder>(m_Feature_FloodplainDefinitions);
    builder.ResolveProperties<Feature_RemoveCollectionBuilder>(m_Feature_RemoveDefinitions);
    builder.ResolveProperties<Feature_UnitMovementCollectionBuilder>(m_Feature_UnitMovementDefinitions);
    builder.ResolveProperties<Feature_XP2CollectionBuilder>(m_Feature_XP2Definitions);
    builder.ResolveProperties<Feature_YieldChangeCollectionBuilder>(m_Feature_YieldChangeDefinitions);
    builder.ResolveProperties<FlavorCollectionBuilder>(m_FlavorDefinitions);
    builder.ResolveProperties<GameSpeedCollectionBuilder>(m_GameSpeedDefinitions);
    builder.ResolveProperties<GameSpeed_DurationCollectionBuilder>(m_GameSpeed_DurationDefinitions);
    builder.ResolveProperties<GameSpeed_ScalingCollectionBuilder>(m_GameSpeed_ScalingDefinitions);
    builder.ResolveProperties<GameSpeed_TurnCollectionBuilder>(m_GameSpeed_TurnDefinitions);
    builder.ResolveProperties<GoodyHutCollectionBuilder>(m_GoodyHutDefinitions);
    builder.ResolveProperties<GoodyHutSubTypeCollectionBuilder>(m_GoodyHutSubTypeDefinitions);
    builder.ResolveProperties<GoodyHutSubType_XP2CollectionBuilder>(m_GoodyHutSubType_XP2Definitions);
    builder.ResolveProperties<GossipCollectionBuilder>(m_GossipDefinitions);
    builder.ResolveProperties<GovernmentCollectionBuilder>(m_GovernmentDefinitions);
    builder.ResolveProperties<Government_SlotCountCollectionBuilder>(m_Government_SlotCountDefinitions);
    builder.ResolveProperties<Government_XP2CollectionBuilder>(m_Government_XP2Definitions);
    builder.ResolveProperties<GovernmentBonusNameCollectionBuilder>(m_GovernmentBonusNameDefinitions);
    builder.ResolveProperties<GovernmentSlotCollectionBuilder>(m_GovernmentSlotDefinitions);
    builder.ResolveProperties<GovernmentTierCollectionBuilder>(m_GovernmentTierDefinitions);
    builder.ResolveProperties<GovernorCollectionBuilder>(m_GovernorDefinitions);
    builder.ResolveProperties<Governor_XP2CollectionBuilder>(m_Governor_XP2Definitions);
    builder.ResolveProperties<GovernorCannotAssignCollectionBuilder>(m_GovernorCannotAssignDefinitions);
    builder.ResolveProperties<GovernorModifiersCollectionBuilder>(m_GovernorModifiersDefinitions);
    builder.ResolveProperties<GovernorPromotionCollectionBuilder>(m_GovernorPromotionDefinitions);
    builder.ResolveProperties<GovernorPromotionConditionCollectionBuilder>(m_GovernorPromotionConditionDefinitions);
    builder.ResolveProperties<GovernorPromotionModifierCollectionBuilder>(m_GovernorPromotionModifierDefinitions);
    builder.ResolveProperties<GovernorPromotionPrereqCollectionBuilder>(m_GovernorPromotionPrereqDefinitions);
    builder.ResolveProperties<GovernorPromotionSetCollectionBuilder>(m_GovernorPromotionSetDefinitions);
    builder.ResolveProperties<GovernorReplaceCollectionBuilder>(m_GovernorReplaceDefinitions);
    builder.ResolveProperties<GreatPersonClassCollectionBuilder>(m_GreatPersonClassDefinitions);
    builder.ResolveProperties<GreatPersonIndividualCollectionBuilder>(m_GreatPersonIndividualDefinitions);
    builder.ResolveProperties<GreatWorkCollectionBuilder>(m_GreatWorkDefinitions);
    builder.ResolveProperties<GreatWork_ImprovementTypeCollectionBuilder>(m_GreatWork_ImprovementTypeDefinitions);
    builder.ResolveProperties<GreatWork_MODECollectionBuilder>(m_GreatWork_MODEDefinitions);
    builder.ResolveProperties<GreatWork_ValidSubTypeCollectionBuilder>(m_GreatWork_ValidSubTypeDefinitions);
    builder.ResolveProperties<GreatWork_YieldChangeCollectionBuilder>(m_GreatWork_YieldChangeDefinitions);
    builder.ResolveProperties<GreatWorkModifierCollectionBuilder>(m_GreatWorkModifierDefinitions);
    builder.ResolveProperties<GreatWorkObjectTypeCollectionBuilder>(m_GreatWorkObjectTypeDefinitions);
    builder.ResolveProperties<GreatWorkSlotTypeCollectionBuilder>(m_GreatWorkSlotTypeDefinitions);
    builder.ResolveProperties<HappinessCollectionBuilder>(m_HappinessDefinitions);
    builder.ResolveProperties<Happiness_XP1CollectionBuilder>(m_Happiness_XP1Definitions);
    builder.ResolveProperties<HeroClassCollectionBuilder>(m_HeroClassDefinitions);
    builder.ResolveProperties<HeroClassProgressionCollectionBuilder>(m_HeroClassProgressionDefinitions);
    builder.ResolveProperties<HeroClassUnitCommandCollectionBuilder>(m_HeroClassUnitCommandDefinitions);
    builder.ResolveProperties<ImprovementCollectionBuilder>(m_ImprovementDefinitions);
    builder.ResolveProperties<Improvement_AdjacencyCollectionBuilder>(m_Improvement_AdjacencyDefinitions);
    builder.ResolveProperties<Improvement_BonusYieldChangeCollectionBuilder>(m_Improvement_BonusYieldChangeDefinitions);
    builder.ResolveProperties<Improvement_InvalidAdjacentFeatureCollectionBuilder>(m_Improvement_InvalidAdjacentFeatureDefinitions);
    builder.ResolveProperties<Improvement_MODECollectionBuilder>(m_Improvement_MODEDefinitions);
    builder.ResolveProperties<Improvement_TourismCollectionBuilder>(m_Improvement_TourismDefinitions);
    builder.ResolveProperties<Improvement_ValidAdjacentResourceCollectionBuilder>(m_Improvement_ValidAdjacentResourceDefinitions);
    builder.ResolveProperties<Improvement_ValidAdjacentTerrainCollectionBuilder>(m_Improvement_ValidAdjacentTerrainDefinitions);
    builder.ResolveProperties<Improvement_ValidBuildUnitCollectionBuilder>(m_Improvement_ValidBuildUnitDefinitions);
    builder.ResolveProperties<Improvement_ValidFeatureCollectionBuilder>(m_Improvement_ValidFeatureDefinitions);
    builder.ResolveProperties<Improvement_ValidResourceCollectionBuilder>(m_Improvement_ValidResourceDefinitions);
    builder.ResolveProperties<Improvement_ValidTerrainCollectionBuilder>(m_Improvement_ValidTerrainDefinitions);
    builder.ResolveProperties<Improvement_XP2CollectionBuilder>(m_Improvement_XP2Definitions);
    builder.ResolveProperties<Improvement_YieldChangeCollectionBuilder>(m_Improvement_YieldChangeDefinitions);
    builder.ResolveProperties<Improvement_YieldsOutsideTerritoryCollectionBuilder>(m_Improvement_YieldsOutsideTerritoryDefinitions);
    builder.ResolveProperties<KindCollectionBuilder>(m_KindDefinitions);
    builder.ResolveProperties<LeaderCollectionBuilder>(m_LeaderDefinitions);
    builder.ResolveProperties<Leader_XP2CollectionBuilder>(m_Leader_XP2Definitions);
    builder.ResolveProperties<LeaderTraitCollectionBuilder>(m_LeaderTraitDefinitions);
    builder.ResolveProperties<LoyaltyLevelCollectionBuilder>(m_LoyaltyLevelDefinitions);
    builder.ResolveProperties<MajorStartingUnitCollectionBuilder>(m_MajorStartingUnitDefinitions);
    builder.ResolveProperties<MapCollectionBuilder>(m_MapDefinitions);
    builder.ResolveProperties<Map_GreatPersonClassCollectionBuilder>(m_Map_GreatPersonClassDefinitions);
    builder.ResolveProperties<Map_XP2CollectionBuilder>(m_Map_XP2Definitions);
    builder.ResolveProperties<MapTemperatureCollectionBuilder>(m_MapTemperatureDefinitions);
    builder.ResolveProperties<MinorCivBonusCollectionBuilder>(m_MinorCivBonusDefinitions);
    builder.ResolveProperties<MomentCollectionBuilder>(m_MomentDefinitions);
    builder.ResolveProperties<MomentDataTypeCollectionBuilder>(m_MomentDataTypeDefinitions);
    builder.ResolveProperties<MomentIllustrationCollectionBuilder>(m_MomentIllustrationDefinitions);
    builder.ResolveProperties<MomentIllustrationTypeCollectionBuilder>(m_MomentIllustrationTypeDefinitions);
    builder.ResolveProperties<MonthCollectionBuilder>(m_MonthDefinitions);
    builder.ResolveProperties<MutuallyExclusiveBuildingCollectionBuilder>(m_MutuallyExclusiveBuildingDefinitions);
    builder.ResolveProperties<MutuallyExclusiveDistrictCollectionBuilder>(m_MutuallyExclusiveDistrictDefinitions);
    builder.ResolveProperties<NamedDesertCollectionBuilder>(m_NamedDesertDefinitions);
    builder.ResolveProperties<NamedDesertCivilizationCollectionBuilder>(m_NamedDesertCivilizationDefinitions);
    builder.ResolveProperties<NamedLakeCollectionBuilder>(m_NamedLakeDefinitions);
    builder.ResolveProperties<NamedLakeCivilizationCollectionBuilder>(m_NamedLakeCivilizationDefinitions);
    builder.ResolveProperties<NamedMountainCollectionBuilder>(m_NamedMountainDefinitions);
    builder.ResolveProperties<NamedMountainCivilizationCollectionBuilder>(m_NamedMountainCivilizationDefinitions);
    builder.ResolveProperties<NamedOceanCollectionBuilder>(m_NamedOceanDefinitions);
    builder.ResolveProperties<NamedOceanCivilizationCollectionBuilder>(m_NamedOceanCivilizationDefinitions);
    builder.ResolveProperties<NamedRiverCollectionBuilder>(m_NamedRiverDefinitions);
    builder.ResolveProperties<NamedRiverCivilizationCollectionBuilder>(m_NamedRiverCivilizationDefinitions);
    builder.ResolveProperties<NamedSeaCollectionBuilder>(m_NamedSeaDefinitions);
    builder.ResolveProperties<NamedSeaCivilizationCollectionBuilder>(m_NamedSeaCivilizationDefinitions);
    builder.ResolveProperties<NamedVolcanoCollectionBuilder>(m_NamedVolcanoDefinitions);
    builder.ResolveProperties<NamedVolcanoCivilizationCollectionBuilder>(m_NamedVolcanoCivilizationDefinitions);
    builder.ResolveProperties<NodeDefinitionCollectionBuilder>(m_NodeDefinitionDefinitions);
    builder.ResolveProperties<NotificationCollectionBuilder>(m_NotificationDefinitions);
    builder.ResolveProperties<ObsoletePolicyCollectionBuilder>(m_ObsoletePolicyDefinitions);
    builder.ResolveProperties<PlotEvalConditionCollectionBuilder>(m_PlotEvalConditionDefinitions);
    builder.ResolveProperties<PolicyCollectionBuilder>(m_PolicyDefinitions);
    builder.ResolveProperties<Policy_GovernmentExclusive_XP2CollectionBuilder>(m_Policy_GovernmentExclusive_XP2Definitions);
    builder.ResolveProperties<Policy_XP1CollectionBuilder>(m_Policy_XP1Definitions);
    builder.ResolveProperties<PolicyModifierCollectionBuilder>(m_PolicyModifierDefinitions);
    builder.ResolveProperties<PrevailingWindCollectionBuilder>(m_PrevailingWindDefinitions);
    builder.ResolveProperties<ProjectCollectionBuilder>(m_ProjectDefinitions);
    builder.ResolveProperties<Project_BuildingCostCollectionBuilder>(m_Project_BuildingCostDefinitions);
    builder.ResolveProperties<Project_GreatPersonPointCollectionBuilder>(m_Project_GreatPersonPointDefinitions);
    builder.ResolveProperties<Project_MODECollectionBuilder>(m_Project_MODEDefinitions);
    builder.ResolveProperties<Project_ResourceCostCollectionBuilder>(m_Project_ResourceCostDefinitions);
    builder.ResolveProperties<Project_XP1CollectionBuilder>(m_Project_XP1Definitions);
    builder.ResolveProperties<Project_XP2CollectionBuilder>(m_Project_XP2Definitions);
    builder.ResolveProperties<Project_YieldConversionCollectionBuilder>(m_Project_YieldConversionDefinitions);
    builder.ResolveProperties<ProjectPrereqCollectionBuilder>(m_ProjectPrereqDefinitions);
    builder.ResolveProperties<ProposalBlockerCollectionBuilder>(m_ProposalBlockerDefinitions);
    builder.ResolveProperties<ProposalTypeCollectionBuilder>(m_ProposalTypeDefinitions);
    builder.ResolveProperties<PseudoYieldCollectionBuilder>(m_PseudoYieldDefinitions);
    builder.ResolveProperties<QuestCollectionBuilder>(m_QuestDefinitions);
    builder.ResolveProperties<RandomAgendaCollectionBuilder>(m_RandomAgendaDefinitions);
    builder.ResolveProperties<RandomAgenda_XP2CollectionBuilder>(m_RandomAgenda_XP2Definitions);
    builder.ResolveProperties<RandomAgendaCivicTagCollectionBuilder>(m_RandomAgendaCivicTagDefinitions);
    builder.ResolveProperties<RandomAgendaEraTagCollectionBuilder>(m_RandomAgendaEraTagDefinitions);
    builder.ResolveProperties<RandomAgendaForCivicCollectionBuilder>(m_RandomAgendaForCivicDefinitions);
    builder.ResolveProperties<RandomAgendaInEraCollectionBuilder>(m_RandomAgendaInEraDefinitions);
    builder.ResolveProperties<RandomEventCollectionBuilder>(m_RandomEventDefinitions);
    builder.ResolveProperties<RandomEvent_DamageCollectionBuilder>(m_RandomEvent_DamageDefinitions);
    builder.ResolveProperties<RandomEvent_DamagedUnitCollectionBuilder>(m_RandomEvent_DamagedUnitDefinitions);
    builder.ResolveProperties<RandomEvent_FeatureCollectionBuilder>(m_RandomEvent_FeatureDefinitions);
    builder.ResolveProperties<RandomEvent_FrequencyCollectionBuilder>(m_RandomEvent_FrequencyDefinitions);
    builder.ResolveProperties<RandomEvent_ImprovementPlacementCollectionBuilder>(m_RandomEvent_ImprovementPlacementDefinitions);
    builder.ResolveProperties<RandomEvent_NotificationCollectionBuilder>(m_RandomEvent_NotificationDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedBuildingCollectionBuilder>(m_RandomEvent_PillagedBuildingDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedDistrictCollectionBuilder>(m_RandomEvent_PillagedDistrictDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedImprovementCollectionBuilder>(m_RandomEvent_PillagedImprovementDefinitions);
    builder.ResolveProperties<RandomEvent_TerrainCollectionBuilder>(m_RandomEvent_TerrainDefinitions);
    builder.ResolveProperties<RandomEvent_YieldCollectionBuilder>(m_RandomEvent_YieldDefinitions);
    builder.ResolveProperties<RealismSettingCollectionBuilder>(m_RealismSettingDefinitions);
    builder.ResolveProperties<ReligionCollectionBuilder>(m_ReligionDefinitions);
    builder.ResolveProperties<ResolutionCollectionBuilder>(m_ResolutionDefinitions);
    builder.ResolveProperties<ResolutionEffectCollectionBuilder>(m_ResolutionEffectDefinitions);
    builder.ResolveProperties<ResourceCollectionBuilder>(m_ResourceDefinitions);
    builder.ResolveProperties<Resource_ConditionCollectionBuilder>(m_Resource_ConditionDefinitions);
    builder.ResolveProperties<Resource_ConsumptionCollectionBuilder>(m_Resource_ConsumptionDefinitions);
    builder.ResolveProperties<Resource_DistributionCollectionBuilder>(m_Resource_DistributionDefinitions);
    builder.ResolveProperties<Resource_HarvestCollectionBuilder>(m_Resource_HarvestDefinitions);
    builder.ResolveProperties<Resource_SeaLuxuryCollectionBuilder>(m_Resource_SeaLuxuryDefinitions);
    builder.ResolveProperties<Resource_SeaStrategicCollectionBuilder>(m_Resource_SeaStrategicDefinitions);
    builder.ResolveProperties<Resource_TradeRouteYieldCollectionBuilder>(m_Resource_TradeRouteYieldDefinitions);
    builder.ResolveProperties<Resource_ValidFeatureCollectionBuilder>(m_Resource_ValidFeatureDefinitions);
    builder.ResolveProperties<Resource_YieldChangeCollectionBuilder>(m_Resource_YieldChangeDefinitions);
    builder.ResolveProperties<ResourceCorporationCollectionBuilder>(m_ResourceCorporationDefinitions);
    builder.ResolveProperties<ResourceIndustryCollectionBuilder>(m_ResourceIndustryDefinitions);
    builder.ResolveProperties<RouteCollectionBuilder>(m_RouteDefinitions);
    builder.ResolveProperties<Route_ResourceCostCollectionBuilder>(m_Route_ResourceCostDefinitions);
    builder.ResolveProperties<Route_ValidBuildUnitCollectionBuilder>(m_Route_ValidBuildUnitDefinitions);
    builder.ResolveProperties<Route_XP2CollectionBuilder>(m_Route_XP2Definitions);
    builder.ResolveProperties<SavingTypeCollectionBuilder>(m_SavingTypeDefinitions);
    builder.ResolveProperties<ScenarioSpecificCommandCollectionBuilder>(m_ScenarioSpecificCommandDefinitions);
    builder.ResolveProperties<ScoringCategoryCollectionBuilder>(m_ScoringCategoryDefinitions);
    builder.ResolveProperties<ScoringLineItemCollectionBuilder>(m_ScoringLineItemDefinitions);
    builder.ResolveProperties<SeasonCollectionBuilder>(m_SeasonDefinitions);
    builder.ResolveProperties<SecretSocietyCollectionBuilder>(m_SecretSocietyDefinitions);
    builder.ResolveProperties<SettlementPreferenceCollectionBuilder>(m_SettlementPreferenceDefinitions);
    builder.ResolveProperties<StartBiasFeatureCollectionBuilder>(m_StartBiasFeatureDefinitions);
    builder.ResolveProperties<StartBiasResourceCollectionBuilder>(m_StartBiasResourceDefinitions);
    builder.ResolveProperties<StartBiasRiverCollectionBuilder>(m_StartBiasRiverDefinitions);
    builder.ResolveProperties<StartBiasTerrainCollectionBuilder>(m_StartBiasTerrainDefinitions);
    builder.ResolveProperties<StartEraCollectionBuilder>(m_StartEraDefinitions);
    builder.ResolveProperties<StartEra_XP2CollectionBuilder>(m_StartEra_XP2Definitions);
    builder.ResolveProperties<StartingBoostedCivicCollectionBuilder>(m_StartingBoostedCivicDefinitions);
    builder.ResolveProperties<StartingBoostedTechnologyCollectionBuilder>(m_StartingBoostedTechnologyDefinitions);
    builder.ResolveProperties<StartingBuildingCollectionBuilder>(m_StartingBuildingDefinitions);
    builder.ResolveProperties<StartingCivicCollectionBuilder>(m_StartingCivicDefinitions);
    builder.ResolveProperties<StartingGovernmentCollectionBuilder>(m_StartingGovernmentDefinitions);
    builder.ResolveProperties<StrategyCollectionBuilder>(m_StrategyDefinitions);
    builder.ResolveProperties<Strategy_PriorityCollectionBuilder>(m_Strategy_PriorityDefinitions);
    builder.ResolveProperties<Strategy_YieldPriorityCollectionBuilder>(m_Strategy_YieldPriorityDefinitions);
    builder.ResolveProperties<StrategyConditionCollectionBuilder>(m_StrategyConditionDefinitions);
    builder.ResolveProperties<TargetTypeCollectionBuilder>(m_TargetTypeDefinitions);
    builder.ResolveProperties<TechnologyCollectionBuilder>(m_TechnologyDefinitions);
    builder.ResolveProperties<Technology_XP2CollectionBuilder>(m_Technology_XP2Definitions);
    builder.ResolveProperties<TechnologyPrereqCollectionBuilder>(m_TechnologyPrereqDefinitions);
    builder.ResolveProperties<TechnologyRandomCostCollectionBuilder>(m_TechnologyRandomCostDefinitions);
    builder.ResolveProperties<TerrainCollectionBuilder>(m_TerrainDefinitions);
    builder.ResolveProperties<Terrain_YieldChangeCollectionBuilder>(m_Terrain_YieldChangeDefinitions);
    builder.ResolveProperties<TerrainClassCollectionBuilder>(m_TerrainClassDefinitions);
    builder.ResolveProperties<TraitCollectionBuilder>(m_TraitDefinitions);
    builder.ResolveProperties<TraitModifierCollectionBuilder>(m_TraitModifierDefinitions);
    builder.ResolveProperties<TriggeredBehaviorTreeCollectionBuilder>(m_TriggeredBehaviorTreeDefinitions);
    builder.ResolveProperties<TurnPhaseCollectionBuilder>(m_TurnPhaseDefinitions);
    builder.ResolveProperties<TurnSegmentCollectionBuilder>(m_TurnSegmentDefinitions);
    builder.ResolveProperties<TurnTimerCollectionBuilder>(m_TurnTimerDefinitions);
    builder.ResolveProperties<TypeCollectionBuilder>(m_TypeDefinitions);
    builder.ResolveProperties<UnitCollectionBuilder>(m_UnitDefinitions);
    builder.ResolveProperties<Unit_BuildingPrereqCollectionBuilder>(m_Unit_BuildingPrereqDefinitions);
    builder.ResolveProperties<Unit_MODECollectionBuilder>(m_Unit_MODEDefinitions);
    builder.ResolveProperties<Unit_RebellionTagCollectionBuilder>(m_Unit_RebellionTagDefinitions);
    builder.ResolveProperties<Unit_RockbandResult_XP2CollectionBuilder>(m_Unit_RockbandResult_XP2Definitions);
    builder.ResolveProperties<Unit_XP2CollectionBuilder>(m_Unit_XP2Definitions);
    builder.ResolveProperties<UnitAbilityCollectionBuilder>(m_UnitAbilityDefinitions);
    builder.ResolveProperties<UnitAbilityModifierCollectionBuilder>(m_UnitAbilityModifierDefinitions);
    builder.ResolveProperties<UnitAiInfoCollectionBuilder>(m_UnitAiInfoDefinitions);
    builder.ResolveProperties<UnitAiTypeCollectionBuilder>(m_UnitAiTypeDefinitions);
    builder.ResolveProperties<UnitCaptureCollectionBuilder>(m_UnitCaptureDefinitions);
    builder.ResolveProperties<UnitCommandCollectionBuilder>(m_UnitCommandDefinitions);
    builder.ResolveProperties<UnitOperationCollectionBuilder>(m_UnitOperationDefinitions);
    builder.ResolveProperties<UnitOperation_XP2CollectionBuilder>(m_UnitOperation_XP2Definitions);
    builder.ResolveProperties<UnitPromotionCollectionBuilder>(m_UnitPromotionDefinitions);
    builder.ResolveProperties<UnitPromotionClassCollectionBuilder>(m_UnitPromotionClassDefinitions);
    builder.ResolveProperties<UnitPromotionPrereqCollectionBuilder>(m_UnitPromotionPrereqDefinitions);
    builder.ResolveProperties<UnitReplaceCollectionBuilder>(m_UnitReplaceDefinitions);
    builder.ResolveProperties<UnitRetreat_XP1CollectionBuilder>(m_UnitRetreat_XP1Definitions);
    builder.ResolveProperties<UnitUpgradeCollectionBuilder>(m_UnitUpgradeDefinitions);
    builder.ResolveProperties<VictoryCollectionBuilder>(m_VictoryDefinitions);
    builder.ResolveProperties<VisibilityCollectionBuilder>(m_VisibilityDefinitions);
    builder.ResolveProperties<Visibility_XP2CollectionBuilder>(m_Visibility_XP2Definitions);
    builder.ResolveProperties<VotingBlockerCollectionBuilder>(m_VotingBlockerDefinitions);
    builder.ResolveProperties<WarCollectionBuilder>(m_WarDefinitions);
    builder.ResolveProperties<WMDCollectionBuilder>(m_WMDDefinitions);
    builder.ResolveProperties<YieldCollectionBuilder>(m_YieldDefinitions);
}









































































































































































































































































































































































































































































































































































































































































} // namespace GameCore::Definition

namespace GameCore::Definition {
Repository::Repository() = default;
}

namespace GameCore::Definition {
Repository::~Repository() = default;
}
