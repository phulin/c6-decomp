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

#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaSecondExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecializationPriorityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiListMaxDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiListMinDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AllianceActionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForceMinDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBoostReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBoostingCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBoostingTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostGovernmentTierReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostHandlerBoostTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostUnit1ReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostUnit2ReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingAdjacentDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingAdjacentImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingAdjacentResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingConditionBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingDependentBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingPurchaseYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BuildingReplaceBaseBuildingReferencePropertyBuilder.hpp"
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
#include "GameCore/Definition/Building_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_GreatPersonPointBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"
#include "GameCore/Definition/Building_ResourceCostBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2BuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_XP2BuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicBoostCollectionRefPropertyBuilder.hpp"
#include "GameCore/Definition/CivicBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicMandatoryObsoleteCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicObsoleteCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicPolicyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicRandomCostCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivicStartingCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationCitizenNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationCityNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationLevelDiplomaticStartCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeResolutionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionTargetPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionTargetPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionValidStatesPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1AllianceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartStateDiplomaticStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionBaseStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionsOutPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateValidActionsPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggerRequiredStateCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiscussionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiscussionEmergencyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictAdjacencyAppealYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictAdjacencyYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictAppealHousingChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictCitizenGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictExclusionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplaceReplacementDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictRequiredFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_GreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYieldDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceEmergencyTextBlockPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceGoalTextBlockPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceRewardsPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2EmergencyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2ScoreSourcesPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyBuffEmergencyRefPropertyBuilder.hpp"
#include "GameCore/Definition/EraBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraCivicCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EraMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingCivicBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingEraCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingTechnologyBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraTechCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedAdjacencyTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedDistrictTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClassTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExclusiveAgendaAgendaOneReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExclusiveAgendaAgendaTwoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/FeatureAddCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/FeatureAdjacentFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureAdjacentYieldsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureFeatureRemoveCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureNotAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureNotNearFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureRemoveTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/FeatureStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureUnitMovementsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeedGameSpeedScalingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeedGameSpeedTurnCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHutImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubTypeGoodyHutCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentGovernmentSlotsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentPolicyToUnlockReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentTierGovernmentsOfTierPropertyBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountGovernmentReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceBaseGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceReplacementGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorSecretSocietyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassExclusionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkGreatPersonReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkGreatWorkObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassDiscoveryMinEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassProgressionHeroClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommandHeroClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommandUnitCommandReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementAdjacencyYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementBonusYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementInvalidAdjacentFeaturePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidAdjacentResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementYieldFromAppealReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentCommemorationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentObsoleteEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicySlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectVisualBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2BuildingCostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventNaturalWonderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResolutionEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceHarvestsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_HarvestPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2RouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/SecretSocietyGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasResourceCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasRiverCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasTerrainCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartEraEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBoostedCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBoostedCivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuildingDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuildingDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuildingEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingCivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingGovernmentEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingGovernmentGovernmentReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StrategyConditionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/StrategyConditionStrategyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StrategyPriorityCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/StrategyVictoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StrategyYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyBoostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyEmbarkUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyMandatoryObsoleteTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyObsoleteTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPolicyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainClassTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainTerrainClassesPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainValidResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/Terrain_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TraitModifierCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TurnPhaseActiveSegmentPropertyBuilder.hpp"
#include "GameCore/Definition/TurnPhaseInactiveSegmentPropertyBuilder.hpp"
#include "GameCore/Definition/UnitAbilityUnitAbilityModifierCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitBaseUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitCaptureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitCommandPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitMandatoryObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitMandatoryObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitOperationPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitOperationPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPrereqBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplaceBaseUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplaceReplacementUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitStrategicResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitUpgradeUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitUpgradeUpgradeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit_XP2ResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/YieldImprovementChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/YieldResourceChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/YieldTerrainChange_RefsPropertyBuilder.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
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

    Adjacency_YieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_DistrictDefinitions);
    Adjacency_YieldChangeFeatureReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_FeatureDefinitions);
    Adjacency_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_ImprovementDefinitions);
    Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_CivicDefinitions);
    Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_TechnologyDefinitions);
    Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_CivicDefinitions);
    Adjacency_YieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_TechnologyDefinitions);
    Adjacency_YieldChangeTerrainReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_TerrainDefinitions);
    Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_YieldDefinitions);
    Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Adjacent_AppealYieldChangeDefinitions, m_YieldDefinitions);
    AgendaFirstExclusionsPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_AgendaDefinitions);
    AgendaRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_RandomAgendaDefinitions);
    AgendaSecondExclusionsPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_AgendaDefinitions);
    AgendaTraitCollectionPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_TraitDefinitions);
    AgendaPreferredLeaderLeaderReferencePropertyBuilder::ResolveReferences(db, m_AgendaPreferredLeaderDefinitions, m_LeaderDefinitions);
    AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::ResolveReferences(db, m_AgendaPreferredLeaderDefinitions, m_RandomAgendaDefinitions);
    AgendaTagRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, m_AgendaTagDefinitions, m_AgendaDefinitions);
    AiBuildSpecializationPriorityReferencePropertyBuilder::ResolveReferences(db, m_AiBuildSpecializationDefinitions, m_YieldDefinitions);
    AiBuildSpecializationYieldReferencePropertyBuilder::ResolveReferences(db, m_AiBuildSpecializationDefinitions, m_YieldDefinitions);
    AiListMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, m_AiListDefinitions, m_DifficultyDefinitions);
    AiListMinDifficultyReferencePropertyBuilder::ResolveReferences(db, m_AiListDefinitions, m_DifficultyDefinitions);
    AllianceActionCollectionPropertyBuilder::ResolveReferences(db, m_AllianceDefinitions, m_DiplomaticActionDefinitions);
    BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, m_BarbarianAttackForceDefinitions, m_DifficultyDefinitions);
    BarbarianAttackForceMinDifficultyReferencePropertyBuilder::ResolveReferences(db, m_BarbarianAttackForceDefinitions, m_DifficultyDefinitions);
    BarbarianTribeAttackCollectionPropertyBuilder::ResolveReferences(db, m_BarbarianTribeDefinitions, m_BarbarianAttackForceDefinitions);
    BarbarianTribeRequiredResourceReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribeDefinitions, m_ResourceDefinitions);
    BarbarianTribeTribeNamesPropertyBuilder::ResolveReferences(db, m_BarbarianTribeDefinitions, m_BarbarianTribeNameDefinitions);
    BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribe_MapConditionDefinitions, m_BarbarianTribe_MapConditionSetDefinitions);
    BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribe_MapConditionSetDefinitions, m_BarbarianTribeDefinitions);
    BarbarianTribeNameAttackCollectionPropertyBuilder::ResolveReferences(db, m_BarbarianTribeNameDefinitions, m_BarbarianAttackForceDefinitions);
    BarbarianTribeNameTribeTypeReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribeNameDefinitions, m_BarbarianTribeDefinitions);
    BehaviorTreeTriggerCollectionPropertyBuilder::ResolveReferences(db, m_BehaviorTreeDefinitions, m_TriggeredBehaviorTreeDefinitions);
    BeliefBeliefClassTypeReferencePropertyBuilder::ResolveReferences(db, m_BeliefDefinitions, m_BeliefClassDefinitions);
    BonusMinorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, m_BonusMinorStartingUnitDefinitions, m_DifficultyDefinitions);
    BonusMinorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, m_BonusMinorStartingUnitDefinitions, m_EraDefinitions);
    BonusMinorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_BonusMinorStartingUnitDefinitions, m_UnitDefinitions);
    BoostBoostingCivicReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_CivicDefinitions);
    BoostBoostingTechReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_TechnologyDefinitions);
    BoostBoostReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_BoostNameDefinitions);
    BoostBuildingReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_BuildingDefinitions);
    BoostCivicReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_CivicDefinitions);
    BoostDistrictReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_DistrictDefinitions);
    BoostGovernmentTierReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_GovernmentTierDefinitions);
    BoostImprovementReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_ImprovementDefinitions);
    BoostResourceReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_ResourceDefinitions);
    BoostTechnologyReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_TechnologyDefinitions);
    BoostUnit1ReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_UnitDefinitions);
    BoostUnit2ReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_UnitDefinitions);
    BoostHandlerBoostTypeReferencePropertyBuilder::ResolveReferences(db, m_BoostHandlerDefinitions, m_BoostNameDefinitions);
    BuildingAdjacentDistrictReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_DistrictDefinitions);
    BuildingAdjacentImprovementReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_ImprovementDefinitions);
    BuildingAdjacentResourceReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_ResourceDefinitions);
    BuildingCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_CitizenYieldChangeDefinitions);
    BuildingCityAdjacentTerrainReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TerrainDefinitions);
    BuildingDependentBuildingCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingDefinitions);
    BuildingGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_GreatPersonPointDefinitions);
    BuildingGreatWorkCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_GreatWorkDefinitions);
    BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_MutuallyExclusiveBuildingDefinitions);
    BuildingPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingDefinitions);
    BuildingPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_CivicDefinitions);
    BuildingPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_DistrictDefinitions);
    BuildingPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TechnologyDefinitions);
    BuildingPurchaseYieldReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_YieldDefinitions);
    BuildingReplacedByCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingReplaceDefinitions);
    BuildingReplacesCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingReplaceDefinitions);
    BuildingRequiredFeaturesPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_FeatureDefinitions);
    BuildingStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_StartingBuildingDefinitions);
    BuildingTraitReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TraitDefinitions);
    BuildingUnitsPermittedCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_UnitDefinitions);
    BuildingValidFeaturesPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_FeatureDefinitions);
    BuildingValidTerrainsPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TerrainDefinitions);
    BuildingYieldChangesPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_YieldChangeDefinitions);
    BuildingYieldDistrictCopyReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_YieldDistrictCopyDefinitions);
    BuildingYieldsPerEraPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_YieldPerEraDefinitions);
    Building_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Building_CitizenYieldChangeDefinitions, m_YieldDefinitions);
    Building_GreatPersonPointBuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_GreatPersonPointDefinitions, m_BuildingDefinitions);
    Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_Building_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    Building_GreatWorkValidObjectTypesPropertyBuilder::ResolveReferences(db, m_Building_GreatWorkDefinitions, m_GreatWorkObjectTypeDefinitions);
    Building_ResourceCostBuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_ResourceCostDefinitions, m_BuildingDefinitions);
    Building_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, m_Building_ResourceCostDefinitions, m_ResourceDefinitions);
    Building_TourismBomb_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_TourismBomb_XP2Definitions, m_BuildingDefinitions);
    Building_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_XP2Definitions, m_BuildingDefinitions);
    Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::ResolveReferences(db, m_Building_XP2Definitions, m_ResourceDefinitions);
    Building_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldChangeDefinitions, m_YieldDefinitions);
    Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldChangeBonusWithPowerDefinitions, m_YieldDefinitions);
    Building_YieldDistrictCopyBuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldDistrictCopyDefinitions, m_BuildingDefinitions);
    Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldDistrictCopyDefinitions, m_YieldDefinitions);
    Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldDistrictCopyDefinitions, m_YieldDefinitions);
    BuildingConditionBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingConditionDefinitions, m_BuildingDefinitions);
    BuildingPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingPrereqDefinitions, m_BuildingDefinitions);
    BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingPrereqDefinitions, m_BuildingDefinitions);
    BuildingReplaceBaseBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingReplaceDefinitions, m_BuildingDefinitions);
    BuildingReplaceReplacementBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingReplaceDefinitions, m_BuildingDefinitions);
    CivicBoostCollectionRefPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_BoostDefinitions);
    CivicBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_BuildingDefinitions);
    CivicDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_DistrictDefinitions);
    CivicEraReferencePropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_EraDefinitions);
    CivicGovernmentCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_GovernmentDefinitions);
    CivicImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_Improvement_TourismDefinitions);
    CivicMandatoryObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_UnitDefinitions);
    CivicObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_UnitDefinitions);
    CivicPolicyCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_PolicyDefinitions);
    CivicPrereqCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_CivicPrereqDefinitions);
    CivicStartingCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_StartingCivicDefinitions);
    CivicUnitCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_UnitDefinitions);
    CivicPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_CivicPrereqDefinitions, m_CivicDefinitions);
    CivicPrereqPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_CivicPrereqDefinitions, m_CivicDefinitions);
    CivicRandomCostCivicReferencePropertyBuilder::ResolveReferences(db, m_CivicRandomCostDefinitions, m_CivicDefinitions);
    CivilizationCitizenNameCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_CivilizationCitizenNameDefinitions);
    CivilizationCityNameCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_CityNameDefinitions);
    CivilizationReligionCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_ReligionDefinitions);
    CivilizationStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasFeatureDefinitions);
    CivilizationStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasResourceDefinitions);
    CivilizationStartBiasRiverCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasRiverDefinitions);
    CivilizationStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasTerrainDefinitions);
    CivilizationTraitCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_TraitDefinitions);
    CivilizationLevelDiplomaticStartCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationLevelDefinitions, m_DiplomaticStartStateDefinitions);
    CommemorationTypeCommemorationCollectionPropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_CommemorationModifiersDefinitions);
    CommemorationTypeComplimentCollectionPropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_ComplimentModifiersDefinitions);
    CommemorationTypeMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_EraDefinitions);
    CommemorationTypeMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_EraDefinitions);
    CongressAiChangeDiscussionReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_DiscussionDefinitions);
    CongressAiChangePseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_PseudoYieldDefinitions);
    CongressAiChangeResolutionReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_ResolutionDefinitions);
    CongressAiChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_YieldDefinitions);
    DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_TechnologyDefinitions);
    DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    DiplomaticActionTargetPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_TechnologyDefinitions);
    DiplomaticActionValidStatesPropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticAction_XP1AllianceReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticAction_XP1Definitions, m_AllianceDefinitions);
    DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticAction_XP1Definitions, m_CommemorationTypeDefinitions);
    DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStartStateDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStartStateDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStartStateDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticStateTransitionActionCollectionPropertyBuilder::ResolveReferences(db, m_DiplomaticStateDefinitions, m_DiplomaticStateActionDefinitions);
    DiplomaticStateTransitionsOutPropertyBuilder::ResolveReferences(db, m_DiplomaticStateDefinitions, m_DiplomaticStateTransitionDefinitions);
    DiplomaticStateValidActionsPropertyBuilder::ResolveReferences(db, m_DiplomaticStateDefinitions, m_DiplomaticStateActionDefinitions);
    DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateActionDefinitions, m_DiplomaticActionDefinitions);
    DiplomaticStateActionTransitionStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateActionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticStateTransitionBaseStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateTransitionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateTransitionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticTriggerRequiredStateCollectionPropertyBuilder::ResolveReferences(db, m_DiplomaticTriggerDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_DiplomaticTriggerDefinitions);
    DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggers_RequiredStateDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySourceDefinitions, m_GreatPersonIndividualDefinitions);
    DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySourceDefinitions, m_TechnologyDefinitions);
    DiplomaticVisibilitySourceTraitReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySourceDefinitions, m_TraitDefinitions);
    DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySource_XP1Definitions, m_TraitDefinitions);
    DiscussionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, m_DiscussionDefinitions, m_CongressAiChangeDefinitions);
    DiscussionEmergencyReferencePropertyBuilder::ResolveReferences(db, m_DiscussionDefinitions, m_EmergencyAllianceDefinitions);
    DistrictAdjacencyAppealYieldChangesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_Adjacent_AppealYieldChangeDefinitions);
    DistrictAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_AdjacencyDefinitions);
    DistrictAppealHousingChangeReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_AppealHousingChangeDefinitions);
    DistrictBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_BuildingDefinitions);
    DistrictCitizenGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_CitizenGreatPersonPointDefinitions);
    DistrictCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_CitizenYieldChangeDefinitions);
    DistrictExclusionReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_ExcludedDistrictDefinitions);
    DistrictGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_GreatPersonPointDefinitions);
    DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_MutuallyExclusiveDistrictDefinitions);
    DistrictPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_CivicDefinitions);
    DistrictPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_TechnologyDefinitions);
    DistrictProjectCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_ProjectDefinitions);
    DistrictReplacedByCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_DistrictReplaceDefinitions);
    DistrictReplacesCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_DistrictReplaceDefinitions);
    DistrictRequiredFeaturesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_FeatureDefinitions);
    DistrictStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_StartingBuildingDefinitions);
    DistrictTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_TradeRouteYieldDefinitions);
    DistrictTraitReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_TraitDefinitions);
    DistrictValidTerrainsPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_TerrainDefinitions);
    District_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, m_District_AdjacencyDefinitions, m_Adjacency_YieldChangeDefinitions);
    District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenGreatPersonPointDefinitions, m_DistrictDefinitions);
    District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenGreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    District_CitizenYieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenYieldChangeDefinitions, m_DistrictDefinitions);
    District_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenYieldChangeDefinitions, m_YieldDefinitions);
    District_GreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_GreatPersonPointDefinitions, m_DistrictDefinitions);
    District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_District_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    District_TradeRouteYieldDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_TradeRouteYieldDefinitions, m_DistrictDefinitions);
    District_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, m_District_TradeRouteYieldDefinitions, m_YieldDefinitions);
    DistrictReplaceBaseDistrictReferencePropertyBuilder::ResolveReferences(db, m_DistrictReplaceDefinitions, m_DistrictDefinitions);
    DistrictReplaceReplacementDistrictReferencePropertyBuilder::ResolveReferences(db, m_DistrictReplaceDefinitions, m_DistrictDefinitions);
    EmergencyAllianceEffectsPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyBuffDefinitions);
    EmergencyAllianceEmergencyTextBlockPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyTextDefinitions);
    EmergencyAllianceGoalTextBlockPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyGoalTextDefinitions);
    EmergencyAllianceRewardsPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyRewardDefinitions);
    EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::ResolveReferences(db, m_EmergencyAlliance_XP2Definitions, m_DiscussionDefinitions);
    EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::ResolveReferences(db, m_EmergencyAlliance_XP2Definitions, m_EmergencyAllianceDefinitions);
    EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::ResolveReferences(db, m_EmergencyAlliance_XP2Definitions, m_EmergencyScoreSourceDefinitions);
    EmergencyBuffEmergencyRefPropertyBuilder::ResolveReferences(db, m_EmergencyBuffDefinitions, m_EmergencyAllianceDefinitions);
    EraBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_BonusMinorStartingUnitDefinitions);
    EraCivicCollectionReferencePropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_CivicDefinitions);
    EraMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_MajorStartingUnitDefinitions);
    EraStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingBuildingDefinitions);
    EraStartingCivicBoostedCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingBoostedCivicDefinitions);
    EraStartingCivicCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingCivicDefinitions);
    EraStartingEraCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartEraDefinitions);
    EraStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingGovernmentDefinitions);
    EraStartingTechnologyBoostedCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingBoostedTechnologyDefinitions);
    EraTechCollectionReferencePropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_TechnologyDefinitions);
    ExcludedAdjacencyTraitReferencePropertyBuilder::ResolveReferences(db, m_ExcludedAdjacencyDefinitions, m_TraitDefinitions);
    ExcludedDistrictTraitReferencePropertyBuilder::ResolveReferences(db, m_ExcludedDistrictDefinitions, m_TraitDefinitions);
    ExcludedGreatPersonClassTraitReferencePropertyBuilder::ResolveReferences(db, m_ExcludedGreatPersonClassDefinitions, m_TraitDefinitions);
    ExclusiveAgendaAgendaOneReferencePropertyBuilder::ResolveReferences(db, m_ExclusiveAgendaDefinitions, m_AgendaDefinitions);
    ExclusiveAgendaAgendaTwoReferencePropertyBuilder::ResolveReferences(db, m_ExclusiveAgendaDefinitions, m_AgendaDefinitions);
    FeatureAddCivicReferencePropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_CivicDefinitions);
    FeatureAdjacentFeaturesPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_FeatureDefinitions);
    FeatureAdjacentTerrainsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TerrainDefinitions);
    FeatureAdjacentYieldsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_AdjacentYieldDefinitions);
    FeatureFeatureRemoveCollectionPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_RemoveDefinitions);
    FeatureNotAdjacentTerrainsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TerrainDefinitions);
    FeatureNotNearFeaturesPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_FeatureDefinitions);
    FeatureRemoveTechReferencePropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TechnologyDefinitions);
    FeatureStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_StartBiasFeatureDefinitions);
    FeatureUnitMovementsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_UnitMovementDefinitions);
    FeatureValidTerrainsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TerrainDefinitions);
    FeatureYieldChangesPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_YieldChangeDefinitions);
    Feature_AdjacentYieldYieldReferencePropertyBuilder::ResolveReferences(db, m_Feature_AdjacentYieldDefinitions, m_YieldDefinitions);
    Feature_RemoveFeatureReferencePropertyBuilder::ResolveReferences(db, m_Feature_RemoveDefinitions, m_FeatureDefinitions);
    Feature_RemoveYieldReferencePropertyBuilder::ResolveReferences(db, m_Feature_RemoveDefinitions, m_YieldDefinitions);
    Feature_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Feature_YieldChangeDefinitions, m_YieldDefinitions);
    GameSpeedGameSpeedScalingCollectionPropertyBuilder::ResolveReferences(db, m_GameSpeedDefinitions, m_GameSpeed_ScalingDefinitions);
    GameSpeedGameSpeedTurnCollectionPropertyBuilder::ResolveReferences(db, m_GameSpeedDefinitions, m_GameSpeed_TurnDefinitions);
    GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::ResolveReferences(db, m_GameSpeed_ScalingDefinitions, m_GameSpeed_DurationDefinitions);
    GameSpeed_TurnGameSpeedReferencePropertyBuilder::ResolveReferences(db, m_GameSpeed_TurnDefinitions, m_GameSpeedDefinitions);
    GoodyHutImprovementReferencePropertyBuilder::ResolveReferences(db, m_GoodyHutDefinitions, m_ImprovementDefinitions);
    GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::ResolveReferences(db, m_GoodyHutDefinitions, m_GoodyHutSubTypeDefinitions);
    GovernmentGovernmentSlotsReferencePropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_Government_SlotCountDefinitions);
    GovernmentPolicyToUnlockReferencePropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_PolicyDefinitions);
    GovernmentPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_CivicDefinitions);
    GovernmentStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_StartingGovernmentDefinitions);
    Government_SlotCountGovernmentReferencePropertyBuilder::ResolveReferences(db, m_Government_SlotCountDefinitions, m_GovernmentDefinitions);
    Government_SlotCountSlotReferencePropertyBuilder::ResolveReferences(db, m_Government_SlotCountDefinitions, m_GovernmentSlotDefinitions);
    GovernmentTierGovernmentsOfTierPropertyBuilder::ResolveReferences(db, m_GovernmentTierDefinitions, m_GovernmentDefinitions);
    GovernorPromotionCollectionPropertyBuilder::ResolveReferences(db, m_GovernorDefinitions, m_GovernorPromotionDefinitions);
    GovernorSecretSocietyCollectionPropertyBuilder::ResolveReferences(db, m_GovernorDefinitions, m_SecretSocietyDefinitions);
    GovernorPromotionGovernorCollectionPropertyBuilder::ResolveReferences(db, m_GovernorPromotionDefinitions, m_GovernorDefinitions);
    GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::ResolveReferences(db, m_GovernorPromotionDefinitions, m_GovernorPromotionDefinitions);
    GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::ResolveReferences(db, m_GovernorPromotionConditionDefinitions, m_EraDefinitions);
    GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::ResolveReferences(db, m_GovernorPromotionModifierDefinitions, m_GovernorPromotionDefinitions);
    GovernorReplaceBaseGovernorReferencePropertyBuilder::ResolveReferences(db, m_GovernorReplaceDefinitions, m_GovernorDefinitions);
    GovernorReplaceReplacementGovernorReferencePropertyBuilder::ResolveReferences(db, m_GovernorReplaceDefinitions, m_GovernorDefinitions);
    GreatPersonClassDistrictReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_DistrictDefinitions);
    GreatPersonClassExclusionReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_ExcludedGreatPersonClassDefinitions);
    GreatPersonClassPseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_PseudoYieldDefinitions);
    GreatPersonClassUnitReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_UnitDefinitions);
    GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_GreatWorkObjectTypeDefinitions);
    GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_DistrictDefinitions);
    GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_BuildingDefinitions);
    GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_FeatureDefinitions);
    GreatPersonIndividualEraReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_EraDefinitions);
    GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_GreatPersonClassDefinitions);
    GreatPersonIndividualGreatWorkCollectionPropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_GreatWorkDefinitions);
    GreatWorkBuildingCollectionPropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_BuildingDefinitions);
    GreatWorkEraReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_EraDefinitions);
    GreatWorkGreatPersonReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_GreatPersonIndividualDefinitions);
    GreatWorkGreatWorkObjectReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_GreatWorkObjectTypeDefinitions);
    GreatWorkYieldChangesPropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_GreatWork_YieldChangeDefinitions);
    GreatWork_ValidSubTypeObjectReferencePropertyBuilder::ResolveReferences(db, m_GreatWork_ValidSubTypeDefinitions, m_GreatWorkObjectTypeDefinitions);
    GreatWork_ValidSubTypeSlotReferencePropertyBuilder::ResolveReferences(db, m_GreatWork_ValidSubTypeDefinitions, m_GreatWorkSlotTypeDefinitions);
    GreatWork_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_GreatWork_YieldChangeDefinitions, m_YieldDefinitions);
    GreatWorkObjectTypeBuildingCollectionPropertyBuilder::ResolveReferences(db, m_GreatWorkObjectTypeDefinitions, m_BuildingDefinitions);
    GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkObjectTypeDefinitions, m_PseudoYieldDefinitions);
    HeroClassDiscoveryMinEraReferencePropertyBuilder::ResolveReferences(db, m_HeroClassDefinitions, m_EraDefinitions);
    HeroClassUnitReferencePropertyBuilder::ResolveReferences(db, m_HeroClassDefinitions, m_UnitDefinitions);
    HeroClassProgressionHeroClassReferencePropertyBuilder::ResolveReferences(db, m_HeroClassProgressionDefinitions, m_HeroClassDefinitions);
    HeroClassUnitCommandHeroClassReferencePropertyBuilder::ResolveReferences(db, m_HeroClassUnitCommandDefinitions, m_HeroClassDefinitions);
    HeroClassUnitCommandUnitCommandReferencePropertyBuilder::ResolveReferences(db, m_HeroClassUnitCommandDefinitions, m_UnitCommandDefinitions);
    ImprovementAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_AdjacencyDefinitions);
    ImprovementBonusYieldChangesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_BonusYieldChangeDefinitions);
    ImprovementInvalidAdjacentFeaturePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_InvalidAdjacentFeatureDefinitions);
    ImprovementPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_CivicDefinitions);
    ImprovementPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_TechnologyDefinitions);
    ImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_TourismDefinitions);
    ImprovementTraitReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_TraitDefinitions);
    ImprovementValidAdjacentResourcesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidAdjacentResourceDefinitions);
    ImprovementValidAdjacentTerrainsPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidAdjacentTerrainDefinitions);
    ImprovementValidBuildUnitsPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidBuildUnitDefinitions);
    ImprovementValidFeaturesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_FeatureDefinitions);
    ImprovementValidResourcesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidResourceDefinitions);
    ImprovementValidTerrainsPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_TerrainDefinitions);
    ImprovementYieldChangesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_YieldChangeDefinitions);
    ImprovementYieldFromAppealReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_YieldDefinitions);
    Improvement_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, m_Improvement_AdjacencyDefinitions, m_Adjacency_YieldChangeDefinitions);
    Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_ImprovementDefinitions);
    Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_CivicDefinitions);
    Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_TechnologyDefinitions);
    Improvement_BonusYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_YieldDefinitions);
    Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, m_Improvement_InvalidAdjacentFeatureDefinitions, m_FeatureDefinitions);
    Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_InvalidAdjacentFeatureDefinitions, m_ImprovementDefinitions);
    Improvement_TourismImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_TourismDefinitions, m_ImprovementDefinitions);
    Improvement_TourismPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_TourismDefinitions, m_CivicDefinitions);
    Improvement_TourismPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_TourismDefinitions, m_TechnologyDefinitions);
    Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentResourceDefinitions, m_ImprovementDefinitions);
    Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentResourceDefinitions, m_ResourceDefinitions);
    Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentTerrainDefinitions, m_ImprovementDefinitions);
    Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentTerrainDefinitions, m_TerrainDefinitions);
    Improvement_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidBuildUnitDefinitions, m_UnitDefinitions);
    Improvement_ValidFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidFeatureDefinitions, m_FeatureDefinitions);
    Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidFeatureDefinitions, m_CivicDefinitions);
    Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidFeatureDefinitions, m_TechnologyDefinitions);
    Improvement_ValidResourceImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidResourceDefinitions, m_ImprovementDefinitions);
    Improvement_ValidResourceResourceReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidResourceDefinitions, m_ResourceDefinitions);
    Improvement_ValidTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_ImprovementDefinitions);
    Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_CivicDefinitions);
    Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_TechnologyDefinitions);
    Improvement_ValidTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_TerrainDefinitions);
    Improvement_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_YieldChangeDefinitions, m_ImprovementDefinitions);
    Improvement_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Improvement_YieldChangeDefinitions, m_YieldDefinitions);
    LeaderCivilizationCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_CivilizationDefinitions);
    LeaderInheritLeaderReferencePropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_LeaderDefinitions);
    LeaderPreferredAgendaCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_AgendaPreferredLeaderDefinitions);
    LeaderReligionCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_ReligionDefinitions);
    LeaderTraitCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_TraitDefinitions);
    MajorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, m_MajorStartingUnitDefinitions, m_DifficultyDefinitions);
    MajorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, m_MajorStartingUnitDefinitions, m_EraDefinitions);
    MajorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_MajorStartingUnitDefinitions, m_UnitDefinitions);
    MapGreatPersonClassesReferencePropertyBuilder::ResolveReferences(db, m_MapDefinitions, m_Map_GreatPersonClassDefinitions);
    Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_Map_GreatPersonClassDefinitions, m_GreatPersonClassDefinitions);
    Map_GreatPersonClassMapSizeReferencePropertyBuilder::ResolveReferences(db, m_Map_GreatPersonClassDefinitions, m_MapDefinitions);
    MomentCommemorationReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_CommemorationTypeDefinitions);
    MomentMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_EraDefinitions);
    MomentMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_EraDefinitions);
    MomentObsoleteEraReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_EraDefinitions);
    MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveBuildingDefinitions, m_BuildingDefinitions);
    MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveBuildingDefinitions, m_BuildingDefinitions);
    MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveDistrictDefinitions, m_DistrictDefinitions);
    MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveDistrictDefinitions, m_DistrictDefinitions);
    NamedDesertDesertCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedDesertDefinitions, m_CivilizationDefinitions);
    NamedDesertCivilizationNamedDesertReferencePropertyBuilder::ResolveReferences(db, m_NamedDesertCivilizationDefinitions, m_NamedDesertDefinitions);
    NamedLakeLakeCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedLakeDefinitions, m_CivilizationDefinitions);
    NamedLakeCivilizationNamedLakeReferencePropertyBuilder::ResolveReferences(db, m_NamedLakeCivilizationDefinitions, m_NamedLakeDefinitions);
    NamedMountainMountainCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedMountainDefinitions, m_CivilizationDefinitions);
    NamedMountainCivilizationNamedMountainReferencePropertyBuilder::ResolveReferences(db, m_NamedMountainCivilizationDefinitions, m_NamedMountainDefinitions);
    NamedOceanOceanCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedOceanDefinitions, m_CivilizationDefinitions);
    NamedOceanCivilizationNamedOceanReferencePropertyBuilder::ResolveReferences(db, m_NamedOceanCivilizationDefinitions, m_NamedOceanDefinitions);
    NamedRiverRiverCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedRiverDefinitions, m_CivilizationDefinitions);
    NamedRiverCivilizationNamedRiverReferencePropertyBuilder::ResolveReferences(db, m_NamedRiverCivilizationDefinitions, m_NamedRiverDefinitions);
    NamedSeaSeaCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedSeaDefinitions, m_CivilizationDefinitions);
    NamedSeaCivilizationNamedSeaReferencePropertyBuilder::ResolveReferences(db, m_NamedSeaCivilizationDefinitions, m_NamedSeaDefinitions);
    NamedVolcanoVolcanoCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedVolcanoDefinitions, m_CivilizationDefinitions);
    NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::ResolveReferences(db, m_NamedVolcanoCivilizationDefinitions, m_NamedVolcanoDefinitions);
    ObsoletePolicyObsoletePolicyReferencePropertyBuilder::ResolveReferences(db, m_ObsoletePolicyDefinitions, m_PolicyDefinitions);
    ObsoletePolicyPolicyReferencePropertyBuilder::ResolveReferences(db, m_ObsoletePolicyDefinitions, m_PolicyDefinitions);
    ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_ObsoletePolicyDefinitions, m_GreatPersonClassDefinitions);
    PolicyPolicyModifiersPropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_PolicyModifierDefinitions);
    PolicyPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_CivicDefinitions);
    PolicyPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_TechnologyDefinitions);
    PolicySlotReferencePropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_GovernmentSlotDefinitions);
    Policy_XP1MaximumGameEraReferencePropertyBuilder::ResolveReferences(db, m_Policy_XP1Definitions, m_EraDefinitions);
    Policy_XP1MinimumGameEraReferencePropertyBuilder::ResolveReferences(db, m_Policy_XP1Definitions, m_EraDefinitions);
    ProjectAntecedantProjectCollectionReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_ProjectPrereqDefinitions);
    ProjectGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_Project_GreatPersonPointDefinitions);
    ProjectPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_CivicDefinitions);
    ProjectPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_DistrictDefinitions);
    ProjectPrereqProjectCollectionReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_ProjectPrereqDefinitions);
    ProjectPrereqResourceReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_ResourceDefinitions);
    ProjectPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_TechnologyDefinitions);
    ProjectRequiredBuildingReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_BuildingDefinitions);
    ProjectVisualBuildingReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_BuildingDefinitions);
    ProjectYieldConversionsCollectionReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_Project_YieldConversionDefinitions);
    Project_BuildingCostConsumedBuildingReferencePropertyBuilder::ResolveReferences(db, m_Project_BuildingCostDefinitions, m_BuildingDefinitions);
    Project_BuildingCostProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_BuildingCostDefinitions, m_ProjectDefinitions);
    Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_Project_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    Project_GreatPersonPointProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_GreatPersonPointDefinitions, m_ProjectDefinitions);
    Project_ResourceCostProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_ResourceCostDefinitions, m_ProjectDefinitions);
    Project_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, m_Project_ResourceCostDefinitions, m_ResourceDefinitions);
    Project_XP2BuildingCostCollectionReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_Project_BuildingCostDefinitions);
    Project_XP2CreateBuildingReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_BuildingDefinitions);
    Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_EmergencyScoreSourceDefinitions);
    Project_XP2RequiredBuildingReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_BuildingDefinitions);
    Project_YieldConversionProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_YieldConversionDefinitions, m_ProjectDefinitions);
    Project_YieldConversionYieldReferencePropertyBuilder::ResolveReferences(db, m_Project_YieldConversionDefinitions, m_YieldDefinitions);
    ProjectPrereqPrereqProjectReferencePropertyBuilder::ResolveReferences(db, m_ProjectPrereqDefinitions, m_ProjectDefinitions);
    ProjectPrereqProjectReferencePropertyBuilder::ResolveReferences(db, m_ProjectPrereqDefinitions, m_ProjectDefinitions);
    RandomAgendaAgendaReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaDefinitions, m_AgendaDefinitions);
    RandomAgendaLeaderCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgendaDefinitions, m_LeaderDefinitions);
    RandomAgenda_XP2AgendaReferencePropertyBuilder::ResolveReferences(db, m_RandomAgenda_XP2Definitions, m_AgendaDefinitions);
    RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgenda_XP2Definitions, m_RandomAgendaDefinitions);
    RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgendaForCivicDefinitions, m_AgendaTagDefinitions);
    RandomAgendaForCivicCivicReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaForCivicDefinitions, m_CivicDefinitions);
    RandomAgendaForCivicVisibilityReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaForCivicDefinitions, m_VisibilityDefinitions);
    RandomAgendaInEraAgendaTagCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgendaInEraDefinitions, m_AgendaTagDefinitions);
    RandomAgendaInEraEraReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaInEraDefinitions, m_EraDefinitions);
    RandomAgendaInEraVisibilityReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaInEraDefinitions, m_VisibilityDefinitions);
    RandomEventDamageCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_DamageDefinitions);
    RandomEventFrequencyCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_FrequencyDefinitions);
    RandomEventNaturalWonderReferencePropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_FeatureDefinitions);
    RandomEventPillagedImprovementCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_PillagedImprovementDefinitions);
    RandomEventTerrainCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_TerrainDefinitions);
    RandomEventYieldCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_YieldDefinitions);
    RandomEvent_DamageRandomEventReferencePropertyBuilder::ResolveReferences(db, m_RandomEvent_DamageDefinitions, m_RandomEventDefinitions);
    ResolutionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, m_ResolutionDefinitions, m_CongressAiChangeDefinitions);
    ResolutionEffectsPropertyBuilder::ResolveReferences(db, m_ResolutionDefinitions, m_ResolutionEffectDefinitions);
    ResourceHarvestsPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Resource_HarvestDefinitions);
    ResourceImprovementAdjacentResourceCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Improvement_ValidAdjacentResourceDefinitions);
    ResourceImprovementCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Improvement_ValidResourceDefinitions);
    ResourcePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_CivicDefinitions);
    ResourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_TechnologyDefinitions);
    ResourceResourceProjectCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_ProjectDefinitions);
    ResourceStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_StartBiasResourceDefinitions);
    ResourceStrategicUnitCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_UnitDefinitions);
    ResourceTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Resource_TradeRouteYieldDefinitions);
    ResourceValidTerrainsPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_TerrainDefinitions);
    ResourceYieldChangeCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Resource_YieldChangeDefinitions);
    Resource_ConditionResourceReferencePropertyBuilder::ResolveReferences(db, m_Resource_ConditionDefinitions, m_ResourceDefinitions);
    Resource_ConsumptionResourceReferencePropertyBuilder::ResolveReferences(db, m_Resource_ConsumptionDefinitions, m_ResourceDefinitions);
    Resource_ConsumptionTechnologyReferencePropertyBuilder::ResolveReferences(db, m_Resource_ConsumptionDefinitions, m_TechnologyDefinitions);
    Resource_HarvestPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Resource_HarvestDefinitions, m_TechnologyDefinitions);
    Resource_HarvestYieldReferencePropertyBuilder::ResolveReferences(db, m_Resource_HarvestDefinitions, m_YieldDefinitions);
    Resource_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, m_Resource_TradeRouteYieldDefinitions, m_YieldDefinitions);
    Resource_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Resource_YieldChangeDefinitions, m_YieldDefinitions);
    RoutePrereqEraReferencePropertyBuilder::ResolveReferences(db, m_RouteDefinitions, m_EraDefinitions);
    RouteValidBuildUnitsPropertyBuilder::ResolveReferences(db, m_RouteDefinitions, m_Route_ValidBuildUnitDefinitions);
    Route_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, m_Route_ResourceCostDefinitions, m_ResourceDefinitions);
    Route_ResourceCostRouteReferencePropertyBuilder::ResolveReferences(db, m_Route_ResourceCostDefinitions, m_RouteDefinitions);
    Route_ValidBuildUnitRouteReferencePropertyBuilder::ResolveReferences(db, m_Route_ValidBuildUnitDefinitions, m_RouteDefinitions);
    Route_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_Route_ValidBuildUnitDefinitions, m_UnitDefinitions);
    Route_XP2PrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Route_XP2Definitions, m_TechnologyDefinitions);
    Route_XP2RouteReferencePropertyBuilder::ResolveReferences(db, m_Route_XP2Definitions, m_RouteDefinitions);
    ScoringCategoryScoringLineItemCollectionPropertyBuilder::ResolveReferences(db, m_ScoringCategoryDefinitions, m_ScoringLineItemDefinitions);
    ScoringLineItemCategoryReferencePropertyBuilder::ResolveReferences(db, m_ScoringLineItemDefinitions, m_ScoringCategoryDefinitions);
    SecretSocietyGovernorReferencePropertyBuilder::ResolveReferences(db, m_SecretSocietyDefinitions, m_GovernorDefinitions);
    StartBiasFeatureCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasFeatureDefinitions, m_CivilizationDefinitions);
    StartBiasFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, m_StartBiasFeatureDefinitions, m_FeatureDefinitions);
    StartBiasResourceCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasResourceDefinitions, m_CivilizationDefinitions);
    StartBiasResourceResourceReferencePropertyBuilder::ResolveReferences(db, m_StartBiasResourceDefinitions, m_ResourceDefinitions);
    StartBiasRiverCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasRiverDefinitions, m_CivilizationDefinitions);
    StartBiasTerrainCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasTerrainDefinitions, m_CivilizationDefinitions);
    StartBiasTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, m_StartBiasTerrainDefinitions, m_TerrainDefinitions);
    StartEraEraReferencePropertyBuilder::ResolveReferences(db, m_StartEraDefinitions, m_EraDefinitions);
    StartingBoostedCivicCivicReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedCivicDefinitions, m_CivicDefinitions);
    StartingBoostedCivicEraReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedCivicDefinitions, m_EraDefinitions);
    StartingBoostedTechnologyEraReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedTechnologyDefinitions, m_EraDefinitions);
    StartingBoostedTechnologyTechnologyReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedTechnologyDefinitions, m_TechnologyDefinitions);
    StartingBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_BuildingDefinitions);
    StartingBuildingDifficultyReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_DifficultyDefinitions);
    StartingBuildingDistrictReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_DistrictDefinitions);
    StartingBuildingEraReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_EraDefinitions);
    StartingCivicCivicReferencePropertyBuilder::ResolveReferences(db, m_StartingCivicDefinitions, m_CivicDefinitions);
    StartingCivicEraReferencePropertyBuilder::ResolveReferences(db, m_StartingCivicDefinitions, m_EraDefinitions);
    StartingGovernmentEraReferencePropertyBuilder::ResolveReferences(db, m_StartingGovernmentDefinitions, m_EraDefinitions);
    StartingGovernmentGovernmentReferencePropertyBuilder::ResolveReferences(db, m_StartingGovernmentDefinitions, m_GovernmentDefinitions);
    StrategyConditionCollectionPropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_StrategyConditionDefinitions);
    StrategyPriorityCollectionPropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_Strategy_PriorityDefinitions);
    StrategyVictoryReferencePropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_VictoryDefinitions);
    StrategyYieldCollectionPropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_Strategy_YieldPriorityDefinitions);
    Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_Strategy_YieldPriorityDefinitions, m_PseudoYieldDefinitions);
    Strategy_YieldPriorityYieldReferencePropertyBuilder::ResolveReferences(db, m_Strategy_YieldPriorityDefinitions, m_YieldDefinitions);
    StrategyConditionStrategyReferencePropertyBuilder::ResolveReferences(db, m_StrategyConditionDefinitions, m_StrategyDefinitions);
    TechnologyBoostCollectionReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_BoostDefinitions);
    TechnologyBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_BuildingDefinitions);
    TechnologyDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_DistrictDefinitions);
    TechnologyEmbarkUnitReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyEraReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_EraDefinitions);
    TechnologyImprovementCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_ImprovementDefinitions);
    TechnologyImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_Improvement_TourismDefinitions);
    TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyPolicyCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_PolicyDefinitions);
    TechnologyPrereqTechCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_TechnologyPrereqDefinitions);
    TechnologyProjectCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_ProjectDefinitions);
    TechnologyUnitCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyPrereqPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_TechnologyPrereqDefinitions, m_TechnologyDefinitions);
    TechnologyPrereqTechnologyReferencePropertyBuilder::ResolveReferences(db, m_TechnologyPrereqDefinitions, m_TechnologyDefinitions);
    TechnologyRandomCostTechnologyReferencePropertyBuilder::ResolveReferences(db, m_TechnologyRandomCostDefinitions, m_TechnologyDefinitions);
    TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_Improvement_ValidAdjacentTerrainDefinitions);
    TerrainImprovementCollectionPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_Improvement_ValidTerrainDefinitions);
    TerrainStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_StartBiasTerrainDefinitions);
    TerrainTerrainClassesPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_TerrainClassDefinitions);
    TerrainValidResourcesPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_ResourceDefinitions);
    Terrain_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Terrain_YieldChangeDefinitions, m_YieldDefinitions);
    TerrainClassTerrainsPropertyBuilder::ResolveReferences(db, m_TerrainClassDefinitions, m_TerrainDefinitions);
    TraitModifierCollectionPropertyBuilder::ResolveReferences(db, m_TraitDefinitions, m_TraitModifierDefinitions);
    TriggeredBehaviorTreeEventReferencePropertyBuilder::ResolveReferences(db, m_TriggeredBehaviorTreeDefinitions, m_AiEventDefinitions);
    TriggeredBehaviorTreeTreeReferencePropertyBuilder::ResolveReferences(db, m_TriggeredBehaviorTreeDefinitions, m_BehaviorTreeDefinitions);
    TurnPhaseActiveSegmentPropertyBuilder::ResolveReferences(db, m_TurnPhaseDefinitions, m_TurnSegmentDefinitions);
    TurnPhaseInactiveSegmentPropertyBuilder::ResolveReferences(db, m_TurnPhaseDefinitions, m_TurnSegmentDefinitions);
    UnitAiInfoCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitAiInfoDefinitions);
    UnitBaseUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitUpgradeDefinitions);
    UnitBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_BonusMinorStartingUnitDefinitions);
    UnitCaptureCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitCaptureDefinitions);
    UnitMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_MajorStartingUnitDefinitions);
    UnitMandatoryObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_CivicDefinitions);
    UnitMandatoryObsoleteTechReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TechnologyDefinitions);
    UnitObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_CivicDefinitions);
    UnitObsoleteTechReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TechnologyDefinitions);
    UnitPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_BuildingDefinitions);
    UnitPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_CivicDefinitions);
    UnitPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_DistrictDefinitions);
    UnitPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TechnologyDefinitions);
    UnitPromotionClassReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitPromotionClassDefinitions);
    UnitPseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_PseudoYieldDefinitions);
    UnitReplacedByCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitReplaceDefinitions);
    UnitReplacesCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitReplaceDefinitions);
    UnitStrategicResourceReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_ResourceDefinitions);
    UnitTraitReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TraitDefinitions);
    UnitUpgradeUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitUpgradeDefinitions);
    UnitYieldReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_YieldDefinitions);
    Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, m_Unit_BuildingPrereqDefinitions, m_BuildingDefinitions);
    Unit_BuildingPrereqUnitReferencePropertyBuilder::ResolveReferences(db, m_Unit_BuildingPrereqDefinitions, m_UnitDefinitions);
    Unit_XP2ResourceReferencePropertyBuilder::ResolveReferences(db, m_Unit_XP2Definitions, m_ResourceDefinitions);
    UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::ResolveReferences(db, m_UnitAbilityDefinitions, m_UnitAbilityModifierDefinitions);
    UnitAiInfoUnitAiTypeReferencePropertyBuilder::ResolveReferences(db, m_UnitAiInfoDefinitions, m_UnitAiTypeDefinitions);
    UnitCaptureBecomeUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitCaptureDefinitions, m_UnitDefinitions);
    UnitCommandPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitCommandDefinitions, m_CivicDefinitions);
    UnitCommandPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_UnitCommandDefinitions, m_TechnologyDefinitions);
    UnitOperationPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitOperationDefinitions, m_CivicDefinitions);
    UnitOperationPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_UnitOperationDefinitions, m_TechnologyDefinitions);
    UnitOperationTargetDistrictReferencePropertyBuilder::ResolveReferences(db, m_UnitOperationDefinitions, m_DistrictDefinitions);
    UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::ResolveReferences(db, m_UnitPromotionDefinitions, m_UnitPromotionPrereqDefinitions);
    UnitPromotionPromotionClassReferencePropertyBuilder::ResolveReferences(db, m_UnitPromotionDefinitions, m_UnitPromotionClassDefinitions);
    UnitPromotionClassPromotionCollectionPropertyBuilder::ResolveReferences(db, m_UnitPromotionClassDefinitions, m_UnitPromotionDefinitions);
    UnitPromotionClassUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitPromotionClassDefinitions, m_UnitDefinitions);
    UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, m_UnitPromotionPrereqDefinitions, m_UnitPromotionDefinitions);
    UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, m_UnitPromotionPrereqDefinitions, m_UnitPromotionDefinitions);
    UnitReplaceBaseUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitReplaceDefinitions, m_UnitDefinitions);
    UnitReplaceReplacementUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitReplaceDefinitions, m_UnitDefinitions);
    UnitUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitUpgradeDefinitions, m_UnitDefinitions);
    UnitUpgradeUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitUpgradeDefinitions, m_UnitDefinitions);
    YieldFeatureChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Feature_YieldChangeDefinitions);
    YieldImprovementChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Improvement_BonusYieldChangeDefinitions);
    YieldResourceChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Resource_YieldChangeDefinitions);
    YieldTerrainChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Terrain_YieldChangeDefinitions);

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
