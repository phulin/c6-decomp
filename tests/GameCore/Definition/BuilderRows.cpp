#include "GameCore/Definition/Building_XP2.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/BoostCollectionBuilder.hpp"
#include "GameCore/Definition/Building_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeedCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/ProjectCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Route_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/ScoringLineItemCollectionBuilder.hpp"
#include "GameCore/Definition/StartEraCollectionBuilder.hpp"
#include "GameCore/Definition/TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/TurnPhaseCollectionBuilder.hpp"
#include "GameCore/Definition/TurnSegmentCollectionBuilder.hpp"
#include "GameCore/Definition/UnitOperationCollectionBuilder.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Game/Initialization.hpp"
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
#include "Database/Interfaces.hpp"
#include "GameCore/Utilities.hpp"
#include "GameCore/Definition/Adjacency_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/AgendaCollectionBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/AgendaTagCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/AgendaTraitCollectionBuilder.hpp"
#include "GameCore/Definition/AgendaTrait.hpp"
#include "GameCore/Definition/AiBuildSpecializationCollectionBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEventCollectionBuilder.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiListCollectionBuilder.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/AiOperationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUseCollectionBuilder.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/AllianceCollectionBuilder.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AllianceEffectCollectionBuilder.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "GameCore/Definition/AllowedMoveCollectionBuilder.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/AppealHousingChangeCollectionBuilder.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/BarbarianAttackForceCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeForceCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSetCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BeliefCollectionBuilder.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClassCollectionBuilder.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/BoostHandlerCollectionBuilder.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostNameCollectionBuilder.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/BuildingCollectionBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingConditionCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Definition/BuildingPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/BuildingReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/Building_BuildChargeProductionCollectionBuilder.hpp"
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"
#include "GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/Building_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/Building_GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/Building_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Building_ResourceCost.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/Building_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "GameCore/Definition/Building_YieldPerEraCollectionBuilder.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/CalendarCollectionBuilder.hpp"
#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Definition/CityEventCollectionBuilder.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityNameCollectionBuilder.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCitizenNameCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/CivilizationLeaderCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "GameCore/Definition/CivilizationLevelCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CivilizationTraitCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/CoastalLowlandCollectionBuilder.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/CommemorationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/ComplimentModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/CongressAiChangeCollectionBuilder.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/ContinentCollectionBuilder.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/CorporationNameCollectionBuilder.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "GameCore/Definition/DealItemCollectionBuilder.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/DefeatCollectionBuilder.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DeforestationEffectCollectionBuilder.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevelCollectionBuilder.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/DifficultyCollectionBuilder.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticActionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/DiplomaticStartStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateActionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggerCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/DiscussionCollectionBuilder.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/DistrictCollectionBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/District_BuildChargeProductionCollectionBuilder.hpp"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/District_TradeRouteYieldCollectionBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/District_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAllianceCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyBuffCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyGoalTextCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyRewardCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyScoreSourceCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/EmergencyTextCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/EraCollectionBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Era_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/ExcludedAdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/ExcludedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/ExclusiveAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/FavoredReligionCollectionBuilder.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature_RemoveCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Feature_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/FlavorCollectionBuilder.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/GameSpeed_DurationCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/GameSpeed_TurnCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GoodyHutCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/GossipCollectionBuilder.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentSlotCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GovernmentTierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Government_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GovernorModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorPromotionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GovernorReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/Governor_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividualCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Definition/HeroClassCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgressionCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommandCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/ImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_AdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_TourismCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/KindCollectionBuilder.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/LeaderCollectionBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LeaderTraitCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/MapCollectionBuilder.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/MomentCollectionBuilder.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentIllustrationCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "GameCore/Definition/MonthCollectionBuilder.hpp"
#include "GameCore/Definition/Month.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "GameCore/Definition/NamedOceanCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedOceanCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "GameCore/Definition/NamedSeaCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Policy_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/PrevailingWindCollectionBuilder.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/ProjectPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/QuestCollectionBuilder.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomEventCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RealismSettingCollectionBuilder.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/ReligionCollectionBuilder.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_DistributionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_HarvestCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaStrategicCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/ScoringCategoryCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/SeasonCollectionBuilder.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/SecretSocietyCollectionBuilder.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResourceCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/StartEra_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Definition/StartingBoostedCivicCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "GameCore/Definition/StartingBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingCivicCollectionBuilder.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/StartingGovernmentCollectionBuilder.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/StrategyCollectionBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyConditionCollectionBuilder.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_PriorityCollectionBuilder.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityCollectionBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TerrainClassCollectionBuilder.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Terrain_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/TraitCollectionBuilder.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/TraitModifierCollectionBuilder.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/TurnTimerCollectionBuilder.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/TypeCollectionBuilder.hpp"
#include "GameCore/Definition/Type.hpp"
#include "GameCore/Definition/UnitCollectionBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbilityCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifierCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/UnitCaptureCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitCommandCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitOperation_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definition/UnitPromotionCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClassCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitPromotionPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "GameCore/Definition/UnitReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/UnitRetreat_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/UnitUpgradeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/Unit_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit_RebellionTagCollectionBuilder.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Unit_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/VictoryCollectionBuilder.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/VisibilityCollectionBuilder.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/Visibility_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Definition/VotingBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/WMDCollectionBuilder.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/WarCollectionBuilder.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/YieldCollectionBuilder.hpp"
#include "GameCore/Definition/Yield.hpp"

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

extern "C" {
struct sqlite3;
struct sqlite3_stmt;
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_prepare_v2(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
int sqlite3_step(sqlite3_stmt*);
int sqlite3_column_type(sqlite3_stmt*, int);
int sqlite3_column_int(sqlite3_stmt*, int);
double sqlite3_column_double(sqlite3_stmt*, int);
const unsigned char* sqlite3_column_text(sqlite3_stmt*, int);
int sqlite3_finalize(sqlite3_stmt*);
}

namespace {
using namespace GameCore::Definition;

struct Statement final : Database::IDatabaseQuery1 {
    sqlite3_stmt* stmt{};
    std::string sql;
    std::string reads;
    int column{}, pass{};
    bool checkedType{};

    void check(bool ok) const {
        if (!ok) throw std::runtime_error(sql + " on pass " + std::to_string(pass));
    }

    // Uppercase slots have a ColumnType check before the value read.
    Statement(sqlite3* db, const char* query, std::string_view slots) : sql(query) {
        const auto from = sql.find(" FROM ");
        const auto table = sql.substr(from + 6, sql.find(" ORDER BY") - from - 6);
        const auto columns = sql.substr(14, from - 14); // after SELECT rowid,
        auto execute = [&](const std::string& command) {
            check(sqlite3_exec(db, command.c_str(), nullptr, nullptr, nullptr) == 0);
        };
        execute("CREATE TABLE " + table + "(" + columns + ")");
        // Keep non-null values distinct by position. Exercise a present zero
        // or empty string separately from SQL NULL for each optional.
        for (int p = 1; p <= 3; ++p) {
            std::string values;
            for (int i = 1; i < static_cast<int>(slots.size()); ++i) {
                values += ',';
                const auto kind = slots[i];
                if (p == 3) values += "NULL";
                else if (kind == 't' || kind == 'T') values += p == 1 ? "'text" + std::to_string(i) + "'" : "''";
                else if (p == 2) values += '0';
                else if (kind == 'f' || kind == 'F') values += std::to_string(i) + ".25";
                else values += std::to_string(-i);
            }
            execute("INSERT INTO " + table + "(rowid," + columns + ") VALUES (" +
                    std::to_string(p - 5) + values + ")");
        }
        check(sqlite3_prepare_v2(db, query, -1, &stmt, nullptr) == 0);
        reads = slots;
    }
    ~Statement() { sqlite3_finalize(stmt); }
    void Destroy() override { std::terminate(); }
    bool Reset() override { std::terminate(); }
    bool Bind(int, const char*, bool) override { std::terminate(); }
    bool Bind(int, int) override { std::terminate(); }
    bool Step() override {
        check(pass == 0 || column == static_cast<int>(reads.size()));
        column = 0;
        ++pass;
        check(sqlite3_step(stmt) == (pass <= 3 ? 100 : 101));
        return pass <= 3;
    }
    int ColumnType(int i) override {
        check(!checkedType && column == i && reads.at(i) >= 'A' && reads.at(i) <= 'Z');
        const int type = sqlite3_column_type(stmt, i);
        if (type == Database::Null) ++column;
        else checkedType = true;
        return type;
    }
    void read(int i, char slot) {
        check(column == i && reads.at(i) == (checkedType ? slot - 'a' + 'A' : slot));
        checkedType = false;
        ++column;
    }
    const char* GetText(int i) override {
        read(i, 't');
        return reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));
    }
    int GetInt(int i) override {
        read(i, 'i');
        return sqlite3_column_int(stmt, i);
    }
    bool GetBool(int i) override {
        read(i, 'b');
        return sqlite3_column_int(stmt, i) != 0;
    }
    float GetFloat(int i) override {
        read(i, 'f');
        return static_cast<float>(sqlite3_column_double(stmt, i));
    }

    void value(int i, const std::string& s) const {
        check(s == (pass == 1 ? "text" + std::to_string(i) : ""));
    }
    void value(int i, int v) const { check(v == (pass == 1 ? -i : 0)); }
    void value(int i, float v) const { check(v == (pass == 1 ? i + 0.25f : 0.f)); }
    void value(int, bool v) const { check(v == (pass == 1)); }
    template<class T> void value(int i, const std::optional<T>& v) const {
        check(v.has_value() == (pass != 3));
        if (v) value(i, *v);
    }
    void getter(int i, const char* s, bool optional) const {
        check((s == nullptr) == (optional && pass == 3));
        if (s) value(i, std::string(s));
    }
    void hash(int i, std::uint32_t actual) const {
        const std::string text = pass == 1 ? "text" + std::to_string(i) : "";
        check(actual == (pass == 3 ? 0u : GameCore::Utilities::GetLazyHasher().CalcString(text.c_str(), UINT32_MAX)));
    }
};

void test_Boost(sqlite3* db) {
    Statement q(db, BoostCollectionBuilder::GetBuilderSql(), "iitiTTTTTTTTiTbTTtitTT");
    while (q.Step()) {
        std::unique_ptr<Boost> row(BoostCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetTechnologyReference() == Simulation::Research::no_tech);
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->percent);
        q.value(2, row->boost_class);
        q.value(3, row->boost_id);
        q.value(4, row->boosting_civic_type);
        q.value(5, row->boosting_tech_type);
        q.value(6, row->building_type);
        q.value(7, row->civic_name);
        q.value(8, row->district_type);
        q.value(9, row->government_slot_type);
        q.value(10, row->government_tier_type);
        q.value(11, row->improvement_type);
        q.value(12, row->num_items);
        q.value(13, row->requirement_set_id);
        q.value(14, row->requires_resource);
        q.value(15, row->resource_type);
        q.value(16, row->technology_name);
        q.value(17, row->trigger_description);
        q.value(18, row->trigger_id);
        q.value(19, row->trigger_long_description);
        q.value(20, row->unit1_type);
        q.value(21, row->unit2_type);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(9, row->GetGovernmentSlotType(), true);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetBoost(0);
        q.check(row->percent == 0);
        row->SetBoostClass(nullptr);
        q.check(row->boost_class.empty());
        row->SetBoostID(0);
        q.check(row->boost_id == 0);
        row->SetBoostingCivicType(nullptr);
        q.check(!row->boosting_civic_type);
        row->SetBoostingTechType(nullptr);
        q.check(!row->boosting_tech_type);
        row->SetBuildingType(nullptr);
        q.check(!row->building_type);
        row->SetCivicType(nullptr);
        q.check(!row->civic_name);
        row->SetDistrictType(nullptr);
        q.check(!row->district_type);
        row->SetGovernmentSlotType(nullptr);
        q.check(!row->government_slot_type);
        row->SetGovernmentTierType(nullptr);
        q.check(!row->government_tier_type);
        row->SetImprovementType(nullptr);
        q.check(!row->improvement_type);
        row->SetNumItems(0);
        q.check(row->num_items == 0);
        row->SetRequirementSetId(nullptr);
        q.check(!row->requirement_set_id);
        row->SetIsRequiresResource(false);
        q.check(row->requires_resource == 0);
        row->SetResourceType(nullptr);
        q.check(!row->resource_type);
        row->SetTechnologyType(nullptr);
        q.check(!row->technology_name);
        row->SetTriggerDescription(nullptr);
        q.check(row->trigger_description.empty());
        row->SetTriggerId(0);
        q.check(row->trigger_id == 0);
        row->SetTriggerLongDescription(nullptr);
        q.check(row->trigger_long_description.empty());
        row->SetUnit1Type(nullptr);
        q.check(!row->unit1_type);
        row->SetUnit2Type(nullptr);
        q.check(!row->unit2_type);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollection<Boost> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<BoostCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Building_XP2(sqlite3* db) {
    Statement q(db, Building_XP2CollectionBuilder::GetBuilderSql(), "ibbtbiiibbbbiT");
    while (q.Step()) {
        std::unique_ptr<Building_XP2> row(Building_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->blocks_coastal_flooding);
        q.value(2, row->bridge);
        q.value(3, row->m_BuildingType);
        q.hash(3, row->building_type_hash);
        q.value(4, row->canal_wonder);
        q.value(5, row->cost_per_sea_level);
        q.value(6, row->cost_per_tile);
        q.value(7, row->power_bonus);
        q.value(8, row->nuclear_reactor);
        q.value(9, row->pillage);
        q.value(10, row->prevents_drought);
        q.value(11, row->prevents_floods);
        q.value(12, row->required_power);
        q.value(13, row->resource_type_converted_to_power);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsBlocksCoastalFlooding(false);
        q.check(row->blocks_coastal_flooding == 0);
        row->SetIsBridge(false);
        q.check(row->bridge == 0);
        row->SetIsCanalWonder(false);
        q.check(row->canal_wonder == 0);
        row->SetCostMultiplierPerSeaLevel(0);
        q.check(row->cost_per_sea_level == 0);
        row->SetCostMultiplierPerTile(0);
        q.check(row->cost_per_tile == 0);
        row->SetEntertainmentBonusWithPower(0);
        q.check(row->power_bonus == 0);
        row->SetIsNuclearReactor(false);
        q.check(row->nuclear_reactor == 0);
        row->SetIsPillage(false);
        q.check(row->pillage == 0);
        row->SetIsPreventsDrought(false);
        q.check(row->prevents_drought == 0);
        row->SetIsPreventsFloods(false);
        q.check(row->prevents_floods == 0);
        row->SetRequiredPower(0);
        q.check(row->required_power == 0);
        row->SetResourceTypeConvertedToPower(nullptr);
        q.check(!row->resource_type_converted_to_power);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Building_XP2> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<Building_XP2CollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Feature(sqlite3* db) {
    Statement q(db, FeatureCollectionBuilder::GetBuilderSql(), "iTbbiibTiiTbtbbbbiiiitbbbbbbbTTbTbbii");
    while (q.Step()) {
        std::unique_ptr<Feature> row(FeatureCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->add_civic);
        q.hash(1, row->add_civic_hash);
        q.value(2, row->adds_fresh_water);
        q.value(3, row->is_adjacent);
        q.value(4, row->antiquity_priority);
        q.value(5, row->appeal);
        q.value(6, row->coast);
        q.value(7, row->custom_placement);
        q.value(8, row->danger_value);
        q.value(9, row->defense_modifier);
        q.value(10, row->description);
        q.value(11, row->double_adjacent_terrain);
        q.value(12, row->name);
        q.hash(12, row->hash);
        q.value(13, row->follow_rules_in_wb);
        q.value(14, row->forest);
        q.value(15, row->impassable);
        q.value(16, row->lake);
        q.value(17, row->max_distance_land);
        q.value(18, row->min_distance_land);
        q.value(19, row->min_distance_wonder);
        q.value(20, row->movement_change);
        q.value(21, row->display_name);
        q.value(22, row->natural_wonder);
        q.value(23, row->no_adjacent_features);
        q.value(24, row->no_coast);
        q.value(25, row->no_resource);
        q.value(26, row->no_river);
        q.value(27, row->not_cliff);
        q.value(28, row->not_near_feature);
        q.value(29, row->quote);
        q.value(30, row->quote_audio);
        q.value(31, row->removable);
        q.value(32, row->remove_tech_name);
        q.hash(32, row->remove_tech_hash);
        q.value(33, row->requires_river);
        q.value(34, row->settlement);
        q.value(35, row->sight_through_modifier);
        q.value(36, row->tiles);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(21, row->GetName(), false);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetAddCivic(nullptr);
        q.check(!row->add_civic);
        q.check(row->add_civic_hash == 0);
        row->SetIsAddsFreshWater(false);
        q.check(row->adds_fresh_water == 0);
        row->SetIsAdjacent(false);
        q.check(row->is_adjacent == 0);
        row->SetAntiquityPriority(0);
        q.check(row->antiquity_priority == 0);
        row->SetAppeal(0);
        q.check(row->appeal == 0);
        row->SetIsCoast(false);
        q.check(row->coast == 0);
        row->SetCustomPlacement(nullptr);
        q.check(!row->custom_placement);
        row->SetDangerValue(0);
        q.check(row->danger_value == 0);
        row->SetDefenseModifier(0);
        q.check(row->defense_modifier == 0);
        row->SetDescription(nullptr);
        q.check(!row->description);
        row->SetIsFollowRulesInWB(false);
        q.check(row->follow_rules_in_wb == 0);
        row->SetIsForest(false);
        q.check(row->forest == 0);
        row->SetIsImpassable(false);
        q.check(row->impassable == 0);
        row->SetIsLake(false);
        q.check(row->lake == 0);
        row->SetMaxDistanceLand(0);
        q.check(row->max_distance_land == 0);
        row->SetMinDistanceLand(0);
        q.check(row->min_distance_land == 0);
        row->SetMinDistanceNW(0);
        q.check(row->min_distance_wonder == 0);
        row->SetMovementChange(0);
        q.check(row->movement_change == 0);
        row->SetName(nullptr);
        q.check(row->display_name.empty());
        row->SetIsNoAdjacentFeatures(false);
        q.check(row->no_adjacent_features == 0);
        row->SetIsNoCoast(false);
        q.check(row->no_coast == 0);
        row->SetIsNoResource(false);
        q.check(row->no_resource == 0);
        row->SetIsNoRiver(false);
        q.check(row->no_river == 0);
        row->SetIsNotCliff(false);
        q.check(row->not_cliff == 0);
        row->SetIsNotNearFeature(false);
        q.check(row->not_near_feature == 0);
        row->SetQuote(nullptr);
        q.check(!row->quote);
        row->SetQuoteAudio(nullptr);
        q.check(!row->quote_audio);
        row->SetIsRemovable(false);
        q.check(row->removable == 0);
        row->SetRemoveTech(nullptr);
        q.check(!row->remove_tech_name);
        q.check(row->remove_tech_hash == 0);
        row->SetIsRequiresRiver(false);
        q.check(row->requires_river == 0);
        row->SetIsSettlement(false);
        q.check(row->settlement == 0);
        row->SetSightThroughModifier(0);
        q.check(row->sight_through_modifier == 0);
        row->SetTiles(0);
        q.check(row->tiles == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Feature> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<FeatureCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_GameSpeed(sqlite3* db) {
    Statement q(db, GameSpeedCollectionBuilder::GetBuilderSql(), "iiiiiTtT");
    while (q.Step()) {
        std::unique_ptr<GameSpeed> row(GameSpeedCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->maximum);
        q.value(2, row->minimum);
        q.value(3, row->per_turn_drop);
        q.value(4, row->cost_multiplier);
        q.value(5, row->description);
        q.value(6, row->m_GameSpeedType);
        q.hash(6, row->hash);
        q.value(7, row->name);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(6, row->GetGameSpeedType(), false);
        q.getter(7, row->GetName(), true);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetCivicUnlockMaxCost(0);
        q.check(row->maximum == 0);
        row->SetCivicUnlockMinCost(0);
        q.check(row->minimum == 0);
        row->SetCivicUnlockPerTurnDrop(0);
        q.check(row->per_turn_drop == 0);
        row->SetCostMultiplier(0);
        q.check(row->cost_multiplier == 0);
        row->SetDescription(nullptr);
        q.check(!row->description);
        row->SetName(nullptr);
        q.check(!row->name);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<GameSpeed> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<GameSpeedCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Government(sqlite3* db) {
    Statement q(db, GovernmentCollectionBuilder::GetBuilderSql(), "ittttiiittiTTT");
    while (q.Step()) {
        std::unique_ptr<Government> row(GovernmentCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->accumulated_bonus_desc);
        q.value(2, row->accumulated_bonus_short_desc);
        q.value(3, row->bonus_type);
        q.value(4, row->type);
        q.hash(4, row->hash);
        q.value(5, row->points_per_turn);
        q.value(6, row->points_threshold);
        q.value(7, row->tokens_per_threshold);
        q.value(8, row->inherent_bonus_desc);
        q.value(9, row->name);
        q.value(10, row->other_government_intolerance);
        q.value(11, row->policy_to_unlock);
        q.value(12, row->prereq_civic);
        q.value(13, row->tier);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(9, row->GetName(), false);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetAccumulatedBonusDesc(nullptr);
        q.check(row->accumulated_bonus_desc.empty());
        row->SetAccumulatedBonusShortDesc(nullptr);
        q.check(row->accumulated_bonus_short_desc.empty());
        row->SetBonusType(nullptr);
        q.check(row->bonus_type.empty());
        row->SetGovernmentType(nullptr);
        q.check(row->type.empty());
        q.check(row->hash == 0);
        row->SetInfluencePointsPerTurn(0);
        q.check(row->points_per_turn == 0);
        row->SetInfluencePointsThreshold(0);
        q.check(row->points_threshold == 0);
        row->SetInfluenceTokensPerThreshold(0);
        q.check(row->tokens_per_threshold == 0);
        row->SetInherentBonusDesc(nullptr);
        q.check(row->inherent_bonus_desc.empty());
        row->SetName(nullptr);
        q.check(row->name.empty());
        row->SetOtherGovernmentIntolerance(0);
        q.check(row->other_government_intolerance == 0);
        row->SetPolicyToUnlock(nullptr);
        q.check(!row->policy_to_unlock);
        row->SetPrereqCivic(nullptr);
        q.check(!row->prereq_civic);
        row->SetTier(nullptr);
        q.check(!row->tier);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Government> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<GovernmentCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_GovernorCannotAssign(sqlite3* db) {
    Statement q(db, GovernorCannotAssignCollectionBuilder::GetBuilderSql(), "ibt");
    while (q.Step()) {
        std::unique_ptr<GovernorCannotAssign> row(GovernorCannotAssignCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->disabled);
        q.value(2, row->m_GovernorType);
        q.hash(2, row->hash);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetTypeHash() == row->hash);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsCannotAssign(false);
        q.check(row->disabled == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<GovernorCannotAssign> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<GovernorCannotAssignCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Governor(sqlite3* db) {
    Statement q(db, GovernorCollectionBuilder::GetBuilderSql(), "ibttittttTi");
    while (q.Step()) {
        std::unique_ptr<Governor> row(GovernorCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->city_state);
        q.value(2, row->description);
        q.value(3, row->governor_type);
        q.hash(3, row->hash);
        q.value(4, row->pressure);
        q.value(5, row->image);
        q.value(6, row->name);
        q.value(7, row->short_title);
        q.value(8, row->title);
        q.value(9, row->trait_type);
        q.hash(9, row->trait.value_or(0));
        q.value(10, row->transition_strength);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(6, row->GetName(), false);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsAssignCityState(false);
        q.check(row->city_state == 0);
        row->SetDescription(nullptr);
        q.check(row->description.empty());
        row->SetGovernorType(nullptr);
        q.check(row->governor_type.empty());
        q.check(row->hash == 0);
        row->SetIdentityPressure(0);
        q.check(row->pressure == 0);
        row->SetImage(nullptr);
        q.check(row->image.empty());
        row->SetName(nullptr);
        q.check(row->name.empty());
        row->SetShortTitle(nullptr);
        q.check(row->short_title.empty());
        row->SetTitle(nullptr);
        q.check(row->title.empty());
        row->SetTraitType(nullptr);
        q.check(!row->trait_type);
        q.check(row->trait.value_or(0) == 0);
        row->SetTransitionStrength(0);
        q.check(row->transition_strength == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Governor> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<GovernorCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Improvement_XP2(sqlite3* db) {
    Statement q(db, Improvement_XP2CollectionBuilder::GetBuilderSql(), "ibbbtb");
    while (q.Step()) {
        std::unique_ptr<Improvement_XP2> row(Improvement_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->allow_impassable_movement);
        q.value(2, row->adjacent_plot);
        q.value(3, row->disaster_resistant);
        q.value(4, row->m_ImprovementType);
        q.hash(4, row->improvement_type_hash);
        q.value(5, row->prevents_drought);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsAllowImpassableMovement(false);
        q.check(row->allow_impassable_movement == 0);
        row->SetIsBuildOnAdjacentPlot(false);
        q.check(row->adjacent_plot == 0);
        row->SetIsDisasterResistant(false);
        q.check(row->disaster_resistant == 0);
        row->SetIsPreventsDrought(false);
        q.check(row->prevents_drought == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Improvement_XP2> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<Improvement_XP2CollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Project(sqlite3* db) {
    Statement q(db, ProjectCollectionBuilder::GetBuilderSql(), "iTIitiTItbTTTTTtTtbbTb");
    while (q.Step()) {
        std::unique_ptr<Project> row(ProjectCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->advisor_type);
        q.value(2, row->while_active);
        q.value(3, row->cost);
        q.value(4, row->cost_progression_model);
        q.hash(4, row->cost_progression_model_hash);
        q.value(5, row->parameter);
        q.value(6, row->description);
        q.value(7, row->player_limit);
        q.value(8, row->name);
        q.value(9, row->outer_repair);
        q.value(10, row->popup_text);
        q.value(11, row->prereq_civic_name);
        q.value(12, row->prereq_district_name);
        q.value(13, row->prereq_resource_name);
        q.value(14, row->prereq_tech_name);
        q.value(15, row->type);
        q.hash(15, row->hash);
        q.value(16, row->required_building_name);
        q.value(17, row->short_name);
        q.value(18, row->space_race);
        q.value(19, row->unlocks_from_effect);
        q.value(20, row->visual_building_type);
        q.value(21, row->wmd);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(8, row->GetName(), false);
        q.check(row->IsWMD() == row->wmd);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetAdvisorType(nullptr);
        q.check(!row->advisor_type);
        row->SetAmenitiesWhileActive(std::nullopt);
        q.check(!row->while_active);
        row->SetCost(0);
        q.check(row->cost == 0);
        row->SetCostProgressionModel(nullptr);
        q.check(row->cost_progression_model.empty());
        q.check(row->cost_progression_model_hash == 0);
        row->SetCostProgressionParam1(0);
        q.check(row->parameter == 0);
        row->SetDescription(nullptr);
        q.check(!row->description);
        row->SetMaxPlayerInstances(std::nullopt);
        q.check(!row->player_limit);
        row->SetName(nullptr);
        q.check(row->name.empty());
        row->SetIsOuterDefenseRepair(false);
        q.check(row->outer_repair == 0);
        row->SetPopupText(nullptr);
        q.check(!row->popup_text);
        row->SetPrereqCivic(nullptr);
        q.check(!row->prereq_civic_name);
        row->SetPrereqDistrict(nullptr);
        q.check(!row->prereq_district_name);
        row->SetPrereqResource(nullptr);
        q.check(!row->prereq_resource_name);
        row->SetPrereqTech(nullptr);
        q.check(!row->prereq_tech_name);
        row->SetProjectType(nullptr);
        q.check(row->type.empty());
        q.check(row->hash == 0);
        row->SetRequiredBuilding(nullptr);
        q.check(!row->required_building_name);
        row->SetShortName(nullptr);
        q.check(row->short_name.empty());
        row->SetIsSpaceRace(false);
        q.check(row->space_race == 0);
        row->SetIsUnlocksFromEffect(false);
        q.check(row->unlocks_from_effect == 0);
        row->SetVisualBuildingType(nullptr);
        q.check(!row->visual_building_type);
        row->SetIsWMD(false);
        q.check(row->wmd == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Project> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<ProjectCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Resolution(sqlite3* db) {
    Statement q(db, ResolutionCollectionBuilder::GetBuilderSql(), "iTTTTTbTtttT");
    while (q.Step()) {
        std::unique_ptr<Resolution> row(ResolutionCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->ai_lua_target_chooser);
        q.value(2, row->ai_target_chooser);
        q.hash(2, row->ai_target_chooser_hash);
        q.value(3, row->earliest_name);
        q.hash(3, row->earliest_hash);
        q.value(4, row->effect1_description);
        q.value(5, row->effect2_description);
        q.value(6, row->injection);
        q.value(7, row->latest_name);
        q.hash(7, row->latest_hash);
        q.value(8, row->name);
        q.value(9, row->type);
        q.hash(9, row->hash);
        q.value(10, row->target_kind);
        q.hash(10, static_cast<std::uint32_t>(row->kind));
        q.value(11, row->validator);
        row->SetCollectionIndex(37);
        q.check(row->id == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.check(row->GetAITargetChooserHash() == row->ai_target_chooser_hash);
        q.getter(4, row->GetEffect1Description(), true);
        q.getter(5, row->GetEffect2Description(), true);
        q.getter(8, row->GetName(), false);
        q.check(row->GetResolutionTypeHash() == row->hash);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetAILuaTargetChooser(nullptr);
        q.check(!row->ai_lua_target_chooser);
        row->SetAITargetChooser(nullptr);
        q.check(!row->ai_target_chooser);
        q.check(row->ai_target_chooser_hash == 0);
        row->SetEarliestEra(nullptr);
        q.check(!row->earliest_name);
        q.check(row->earliest_hash == 0);
        row->SetEffect1Description(nullptr);
        q.check(!row->effect1_description);
        row->SetEffect2Description(nullptr);
        q.check(!row->effect2_description);
        row->SetIsInjectionOnly(false);
        q.check(row->injection == 0);
        row->SetLatestEra(nullptr);
        q.check(!row->latest_name);
        q.check(row->latest_hash == 0);
        row->SetName(nullptr);
        q.check(row->name.empty());
        row->SetResolutionType(nullptr);
        q.check(row->type.empty());
        q.check(row->hash == 0);
        row->SetTargetKind(nullptr);
        q.check(row->target_kind.empty());
        q.check(static_cast<std::uint32_t>(row->kind) == 0);
        row->SetValidationLua(nullptr);
        q.check(!row->validator);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Resolution> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<ResolutionCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->id == 2);
}

void test_Resource(sqlite3* db) {
    Statement q(db, ResourceCollectionBuilder::GetBuilderSql(), "ibbiibtbtTTbttii");
    while (q.Step()) {
        std::unique_ptr<Resource> row(ResourceCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->adjacent_land);
        q.value(2, row->clumped);
        q.value(3, row->frequency);
        q.value(4, row->happiness);
        q.value(5, row->lake_eligible);
        q.value(6, row->display_name);
        q.value(7, row->no_river);
        q.value(8, row->peak_era);
        q.value(9, row->prereq_civic);
        q.value(10, row->prereq_tech);
        q.value(11, row->requires_river);
        q.value(12, row->class_name);
        q.hash(12, row->class_hash);
        q.value(13, row->name);
        q.hash(13, row->hash);
        q.value(14, row->revealed_era);
        q.value(15, row->sea_frequency);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(6, row->GetName(), false);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsAdjacentToLand(false);
        q.check(row->adjacent_land == 0);
        row->SetIsClumped(false);
        q.check(row->clumped == 0);
        row->SetIsLakeEligible(false);
        q.check(row->lake_eligible == 0);
        row->SetName(nullptr);
        q.check(row->display_name.empty());
        row->SetIsNoRiver(false);
        q.check(row->no_river == 0);
        row->SetIsRequiresRiver(false);
        q.check(row->requires_river == 0);
        row->SetRevealedEra(0);
        q.check(row->revealed_era == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Resource> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<ResourceCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Resource_Consumption(sqlite3* db) {
    Statement q(db, Resource_ConsumptionCollectionBuilder::GetBuilderSql(), "ibiiiTiti");
    while (q.Step()) {
        std::unique_ptr<Resource_Consumption> row(Resource_ConsumptionCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->accumulate);
        q.value(2, row->base_rate);
        q.value(3, row->co2_per_kwh);
        q.value(4, row->improved_rate);
        q.value(5, row->obsolete_tech_name);
        q.value(6, row->power_provided);
        q.value(7, row->type_name);
        q.hash(7, row->type_hash);
        q.value(8, row->stockpile_cap);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Resource_Consumption> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<Resource_ConsumptionCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Resource_ValidFeature(sqlite3* db) {
    Statement q(db, Resource_ValidFeatureCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Resource_ValidFeature> row(Resource_ValidFeatureCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->feature);
        q.value(2, row->resource);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetFeatureType(nullptr);
        q.check(row->feature.empty());
        row->SetResourceType(nullptr);
        q.check(row->resource.empty());
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollection<Resource_ValidFeature> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<Resource_ValidFeatureCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Route(sqlite3* db) {
    Statement q(db, RouteCollectionBuilder::GetBuilderSql(), "itftbbiTtb");
    while (q.Step()) {
        std::unique_ptr<Route> row(RouteCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->description);
        q.value(2, row->movement_cost.value());
        q.value(3, row->name);
        q.value(4, row->owned);
        q.value(5, row->requires_route);
        q.value(6, row->placement);
        q.value(7, row->prereq_era);
        q.value(8, row->type);
        q.hash(8, row->hash);
        q.value(9, row->bridges);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(3, row->GetName(), false);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetDescription(nullptr);
        q.check(row->description.empty());
        row->SetMovementCost(0);
        q.check(row->movement_cost == 0);
        row->SetName(nullptr);
        q.check(row->name.empty());
        row->SetIsPlacementRequiresOwnedTile(false);
        q.check(row->owned == 0);
        row->SetIsPlacementRequiresRoutePresent(false);
        q.check(row->requires_route == 0);
        row->SetPlacementValue(0);
        q.check(row->placement == 0);
        row->SetPrereqEra(nullptr);
        q.check(!row->prereq_era);
        row->SetRouteType(nullptr);
        q.check(row->type.empty());
        q.check(row->hash == 0);
        row->SetIsSupportsBridges(false);
        q.check(row->bridges == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Route> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<RouteCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Route_ResourceCost(sqlite3* db) {
    Statement q(db, Route_ResourceCostCollectionBuilder::GetBuilderSql(), "iitt");
    while (q.Step()) {
        std::unique_ptr<Route_ResourceCost> row(Route_ResourceCostCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->cost);
        q.value(2, row->resource_type);
        q.value(3, row->route_type);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetBuildWithUnitCost(0);
        q.check(row->cost == 0);
        row->SetResourceType(nullptr);
        q.check(row->resource_type.empty());
        row->SetRouteType(nullptr);
        q.check(row->route_type.empty());
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollection<Route_ResourceCost> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<Route_ResourceCostCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Route_XP2(sqlite3* db) {
    Statement q(db, Route_XP2CollectionBuilder::GetBuilderSql(), "ibiTt");
    while (q.Step()) {
        std::unique_ptr<Route_XP2> row(Route_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->unit_only);
        q.value(2, row->charges);
        q.value(3, row->prereq_tech);
        q.value(4, row->m_RouteType);
        q.hash(4, row->hash);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.check(row->GetCollectionIndex() == row->collection_index);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsBuildOnlyWithUnit(false);
        q.check(row->unit_only == 0);
        row->SetBuildWithUnitChargeCost(0);
        q.check(row->charges == 0);
        row->SetPrereqTech(nullptr);
        q.check(!row->prereq_tech);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Route_XP2> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<Route_XP2CollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_ScoringLineItem(sqlite3* db) {
    Statement q(db, ScoringLineItemCollectionBuilder::GetBuilderSql(), "ibtbbbbbbbtftbbbbbbbbibb");
    while (q.Step()) {
        std::unique_ptr<ScoringLineItem> row(ScoringLineItemCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, (row->flags & Simulation::Score::buildings) != 0);
        q.value(2, row->category);
        q.value(3, (row->flags & Simulation::Score::cities) != 0);
        q.value(4, (row->flags & Simulation::Score::civics) != 0);
        q.value(5, (row->flags & Simulation::Score::converted) != 0);
        q.value(6, (row->flags & Simulation::Score::districts) != 0);
        q.value(7, (row->flags & Simulation::Score::era_score) != 0);
        q.value(8, (row->flags & Simulation::Score::gold_per_turn) != 0);
        q.value(9, (row->flags & Simulation::Score::great_people) != 0);
        q.value(10, row->m_LineItemType);
        q.hash(10, row->line_item_type_hash);
        q.value(11, row->multiplier);
        q.value(12, row->name);
        q.value(13, (row->flags & Simulation::Score::pillage) != 0);
        q.value(14, (row->flags & Simulation::Score::population) != 0);
        q.value(15, (row->flags & Simulation::Score::religion) != 0);
        q.value(16, (row->flags & Simulation::Score::scale_by_cost) != 0);
        q.value(17, (row->flags & Simulation::Score::scenario1) != 0);
        q.value(18, (row->flags & Simulation::Score::scenario2) != 0);
        q.value(19, (row->flags & Simulation::Score::scenario3) != 0);
        q.value(20, (row->flags & Simulation::Score::techs) != 0);
        q.value(21, row->priority);
        q.value(22, (row->flags & Simulation::Score::trade) != 0);
        q.value(23, (row->flags & Simulation::Score::wonders) != 0);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.check(row->GetTypeHash() == row->line_item_type_hash);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsBuildings(false);
        q.check((row->flags & Simulation::Score::buildings) == 0);
        row->SetCategory(nullptr);
        q.check(row->category.empty());
        row->SetIsCities(false);
        q.check((row->flags & Simulation::Score::cities) == 0);
        row->SetIsCivics(false);
        q.check((row->flags & Simulation::Score::civics) == 0);
        row->SetIsConverted(false);
        q.check((row->flags & Simulation::Score::converted) == 0);
        row->SetIsDistricts(false);
        q.check((row->flags & Simulation::Score::districts) == 0);
        row->SetIsEraScore(false);
        q.check((row->flags & Simulation::Score::era_score) == 0);
        row->SetIsGoldPerTurn(false);
        q.check((row->flags & Simulation::Score::gold_per_turn) == 0);
        row->SetIsGreatPeople(false);
        q.check((row->flags & Simulation::Score::great_people) == 0);
        row->SetMultiplier(0);
        q.check(row->multiplier == 0);
        row->SetName(nullptr);
        q.check(row->name.empty());
        row->SetIsPillage(false);
        q.check((row->flags & Simulation::Score::pillage) == 0);
        row->SetIsPopulation(false);
        q.check((row->flags & Simulation::Score::population) == 0);
        row->SetIsReligion(false);
        q.check((row->flags & Simulation::Score::religion) == 0);
        row->SetIsScaleByCost(false);
        q.check((row->flags & Simulation::Score::scale_by_cost) == 0);
        row->SetIsScoringScenario1(false);
        q.check((row->flags & Simulation::Score::scenario1) == 0);
        row->SetIsScoringScenario2(false);
        q.check((row->flags & Simulation::Score::scenario2) == 0);
        row->SetIsScoringScenario3(false);
        q.check((row->flags & Simulation::Score::scenario3) == 0);
        row->SetIsTechs(false);
        q.check((row->flags & Simulation::Score::techs) == 0);
        row->SetTieBreakerPriority(0);
        q.check(row->priority == 0);
        row->SetIsTrade(false);
        q.check((row->flags & Simulation::Score::trade) == 0);
        row->SetIsWonders(false);
        q.check((row->flags & Simulation::Score::wonders) == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<ScoringLineItem> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<ScoringLineItemCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_StartEra(sqlite3* db) {
    Statement q(db, StartEraCollectionBuilder::GetBuilderSql(), "iitibiibbiiiiiiiiiiiii");
    while (q.Step()) {
        std::unique_ptr<StartEra> row(StartEraCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->district_production_rate);
        q.value(2, row->era_type);
        q.hash(2, row->type);
        q.value(3, row->faith);
        q.value(4, row->first_turn_civic_change);
        q.value(5, row->gold);
        q.value(6, row->growth_rate);
        q.value(7, row->ignore_goody_hut_turn);
        q.value(8, row->obsolete_religion);
        q.value(9, row->production_rate);
        q.value(10, row->starting_amenities_capital);
        q.value(11, row->starting_amenities_other_cities);
        q.value(12, row->starting_housing_capital);
        q.value(13, row->starting_housing_other_cities);
        q.value(14, row->starting_melee_strength_major);
        q.value(15, row->starting_melee_strength_minor);
        q.value(16, row->starting_population_capital);
        q.value(17, row->starting_population_other_cities);
        q.value(18, row->starting_ranged_strength_major);
        q.value(19, row->starting_ranged_strength_minor);
        q.value(20, row->tiles);
        q.value(21, row->year);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetDistrictProductionRate(0);
        q.check(row->district_production_rate == 0);
        row->SetFaith(0);
        q.check(row->faith == 0);
        row->SetIsFirstTurnCivicChange(false);
        q.check(row->first_turn_civic_change == 0);
        row->SetGold(0);
        q.check(row->gold == 0);
        row->SetGrowthRate(0);
        q.check(row->growth_rate == 0);
        row->SetIsIgnoreGoodyHutTurn(false);
        q.check(row->ignore_goody_hut_turn == 0);
        row->SetIsObsoleteReligion(false);
        q.check(row->obsolete_religion == 0);
        row->SetProductionRate(0);
        q.check(row->production_rate == 0);
        row->SetStartingAmenitiesCapital(0);
        q.check(row->starting_amenities_capital == 0);
        row->SetStartingAmenitiesOtherCities(0);
        q.check(row->starting_amenities_other_cities == 0);
        row->SetStartingHousingCapital(0);
        q.check(row->starting_housing_capital == 0);
        row->SetStartingHousingOtherCities(0);
        q.check(row->starting_housing_other_cities == 0);
        row->SetStartingMeleeStrengthMajor(0);
        q.check(row->starting_melee_strength_major == 0);
        row->SetStartingMeleeStrengthMinor(0);
        q.check(row->starting_melee_strength_minor == 0);
        row->SetStartingPopulationCapital(0);
        q.check(row->starting_population_capital == 0);
        row->SetStartingPopulationOtherCities(0);
        q.check(row->starting_population_other_cities == 0);
        row->SetStartingRangedStrengthMajor(0);
        q.check(row->starting_ranged_strength_major == 0);
        row->SetStartingRangedStrengthMinor(0);
        q.check(row->starting_ranged_strength_minor == 0);
        row->SetTiles(0);
        q.check(row->tiles == 0);
        row->SetYear(0);
        q.check(row->year == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<StartEra> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<StartEraCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_Terrain(sqlite3* db) {
    Statement q(db, TerrainCollectionBuilder::GetBuilderSql(), "iiiibbibitbiitb");
    while (q.Step()) {
        std::unique_ptr<Terrain> row(TerrainCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->antiquity_priority);
        q.value(2, row->appeal);
        q.value(3, row->defense_modifier);
        q.value(4, row->hills);
        q.value(5, row->impassable);
        q.value(6, row->influence_cost);
        q.value(7, row->mountain);
        q.value(8, row->movement_cost);
        q.value(9, row->display_name);
        q.value(10, row->shallow_water);
        q.value(11, row->sight_modifier);
        q.value(12, row->sight_through_modifier);
        q.value(13, row->name);
        q.hash(13, row->hash);
        q.value(14, row->water);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(9, row->GetName(), false);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetAntiquityPriority(0);
        q.check(row->antiquity_priority == 0);
        row->SetAppeal(0);
        q.check(row->appeal == 0);
        row->SetDefenseModifier(0);
        q.check(row->defense_modifier == 0);
        row->SetIsHills(false);
        q.check(row->hills == 0);
        row->SetIsImpassable(false);
        q.check(row->impassable == 0);
        row->SetInfluenceCost(0);
        q.check(row->influence_cost == 0);
        row->SetMovementCost(0);
        q.check(row->movement_cost == 0);
        row->SetName(nullptr);
        q.check(row->display_name.empty());
        row->SetIsShallowWater(false);
        q.check(row->shallow_water == 0);
        row->SetSightModifier(0);
        q.check(row->sight_modifier == 0);
        row->SetSightThroughModifier(0);
        q.check(row->sight_through_modifier == 0);
        row->SetIsWater(false);
        q.check(row->water == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<Terrain> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<TerrainCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_TurnPhase(sqlite3* db) {
    Statement q(db, TurnPhaseCollectionBuilder::GetBuilderSql(), "itITitt");
    while (q.Step()) {
        std::unique_ptr<TurnPhase> row(TurnPhaseCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->active_segment_type);
        q.hash(1, row->segment_type);
        q.value(2, row->id);
        q.value(3, row->inactive_segment_type);
        q.hash(3, row->inactive_segment_type_hash);
        q.value(4, row->order);
        q.value(5, row->turn_mode);
        q.hash(5, row->mode);
        q.value(6, row->turn_phase_type);
        q.hash(6, row->type);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetActiveSegmentType(nullptr);
        q.check(row->active_segment_type.empty());
        q.check(row->segment_type == 0);
        row->SetID(std::nullopt);
        q.check(!row->id);
        row->SetInactiveSegmentType(nullptr);
        q.check(!row->inactive_segment_type);
        q.check(row->inactive_segment_type_hash == 0);
        row->SetPhaseOrder(0);
        q.check(row->order == 0);
        row->SetTurnMode(nullptr);
        q.check(row->turn_mode.empty());
        q.check(row->mode == 0);
        row->SetTurnPhaseType(nullptr);
        q.check(row->turn_phase_type.empty());
        q.check(row->type == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollection<TurnPhase> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<TurnPhaseCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_TurnSegment(sqlite3* db) {
    Statement q(db, TurnSegmentCollectionBuilder::GetBuilderSql(), "ibbbTTiiit");
    while (q.Step()) {
        std::unique_ptr<TurnSegment> row(TurnSegmentCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->strategic);
        q.value(2, row->tactical);
        q.value(3, row->unready);
        q.value(4, row->name);
        q.value(5, row->sound);
        q.value(6, row->base);
        q.value(7, row->per_city);
        q.value(8, row->per_unit);
        q.value(9, row->m_TurnSegmentType);
        q.hash(9, row->hash);
        row->SetCollectionIndex(37);
        q.check(row->collection_index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(5, row->GetSound(), true);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetIsAllowStrategicCommands(false);
        q.check(row->strategic == 0);
        row->SetIsAllowTacticalCommands(false);
        q.check(row->tactical == 0);
        row->SetIsAllowTurnUnready(false);
        q.check(row->unready == 0);
        row->SetName(nullptr);
        q.check(!row->name);
        row->SetSound(nullptr);
        q.check(!row->sound);
        row->SetTimeLimit_Base(0);
        q.check(row->base == 0);
        row->SetTimeLimit_PerCity(0);
        q.check(row->per_city == 0);
        row->SetTimeLimit_PerUnit(0);
        q.check(row->per_unit == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<TurnSegment> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<TurnSegmentCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->collection_index == 2);
}

void test_UnitOperation(sqlite3* db) {
    Statement q(db, UnitOperationCollectionBuilder::GetBuilderSql(), "iiTtTiiTbTtTibtTTTTib");
    while (q.Step()) {
        std::unique_ptr<UnitOperation> row(UnitOperationCollectionBuilder::BuildDefinition(&q));
        q.check(row->database_row_id == q.pass - 5);
        q.value(1, row->base_probability);
        q.value(2, row->category_in_ui);
        q.value(3, row->description);
        q.value(4, row->disabled_help);
        q.value(5, row->enemy_level_change);
        q.value(6, row->enemy_change);
        q.value(7, row->help);
        q.value(8, row->hold_cycling);
        q.value(9, row->hotkey_id);
        q.value(10, row->icon);
        q.value(11, row->interface_mode);
        q.value(12, row->level_change);
        q.value(13, row->offensive);
        q.value(14, row->operation_type);
        q.hash(14, row->hash);
        q.value(15, row->prereq_civic);
        q.value(16, row->prereq_tech);
        q.value(17, row->sound);
        q.value(18, row->target_district_name);
        q.value(19, row->turns);
        q.value(20, row->visible_in_ui);
        row->SetCollectionIndex(37);
        q.check(row->index == 37);
        q.check(row->GetDatabaseRowId() == row->database_row_id);
        q.getter(3, row->GetDescription(), false);
        row->SetDatabaseRowId(0);
        q.check(row->database_row_id == 0);
        row->SetBaseProbability(0);
        q.check(row->base_probability == 0);
        row->SetCategoryInUI(nullptr);
        q.check(!row->category_in_ui);
        row->SetDescription(nullptr);
        q.check(row->description.empty());
        row->SetDisabledHelp(nullptr);
        q.check(!row->disabled_help);
        row->SetEnemyLevelProbChange(0);
        q.check(row->enemy_level_change == 0);
        row->SetEnemyProbChange(0);
        q.check(row->enemy_change == 0);
        row->SetHelp(nullptr);
        q.check(!row->help);
        row->SetIsHoldCycling(false);
        q.check(row->hold_cycling == 0);
        row->SetHotkeyId(nullptr);
        q.check(!row->hotkey_id);
        row->SetIcon(nullptr);
        q.check(row->icon.empty());
        row->SetInterfaceMode(nullptr);
        q.check(!row->interface_mode);
        row->SetLevelProbChange(0);
        q.check(row->level_change == 0);
        row->SetIsOffensive(false);
        q.check(row->offensive == 0);
        row->SetOperationType(nullptr);
        q.check(row->operation_type.empty());
        q.check(row->hash == 0);
        row->SetPrereqCivic(nullptr);
        q.check(!row->prereq_civic);
        row->SetPrereqTech(nullptr);
        q.check(!row->prereq_tech);
        row->SetSound(nullptr);
        q.check(!row->sound);
        row->SetTargetDistrict(nullptr);
        q.check(!row->target_district_name);
        row->SetTurns(0);
        q.check(row->turns == 0);
        row->SetIsVisibleInUI(false);
        q.check(row->visible_in_ui == 0);
    }
    Database::SQLiteConnection connection(db);
    DefinitionCollectionWithTypeIndex<UnitOperation> rows;
    DefinitionCollectionBuilder(&connection).BuildCollection<UnitOperationCollectionBuilder>(rows);
    q.check(rows.size() == 3 && rows.m_Definitions[2]->index == 2);
}

void test_Adjacency_YieldChange(sqlite3* db) {
    Statement q(db, Adjacency_YieldChangeCollectionBuilder::GetBuilderSql(), "iTTTbbtbbTbttTTbTTbiit");
    while (q.Step()) {
        std::unique_ptr<Adjacency_YieldChange> row(Adjacency_YieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AdjacentDistrict);
        q.value(2, row->m_AdjacentFeature);
        q.value(3, row->m_AdjacentImprovement);
        q.value(4, row->IsAdjacentNaturalWonder());
        q.value(5, row->IsAdjacentResource());
        q.value(6, row->m_AdjacentResourceClass);
        q.value(7, row->IsAdjacentRiver());
        q.value(8, row->IsAdjacentSeaResource());
        q.value(9, row->m_AdjacentTerrain);
        q.value(10, row->IsAdjacentWonder());
        q.value(11, row->m_Description);
        q.getter(11, row->GetDescription(), false);
        q.value(12, row->m_ID);
        q.value(13, row->m_ObsoleteCivic);
        q.value(14, row->m_ObsoleteTech);
        q.value(15, row->IsOtherDistrictAdjacent());
        q.value(16, row->m_PrereqCivic);
        q.value(17, row->m_PrereqTech);
        q.value(18, row->IsSelf());
        q.value(19, row->GetTilesRequired());
        q.value(20, row->GetYieldChange());
        q.value(21, row->m_YieldType);
        row->SetAdjacentDistrict(nullptr);
        q.check(!row->m_AdjacentDistrict);
        row->SetAdjacentFeature(nullptr);
        q.check(!row->m_AdjacentFeature);
        row->SetAdjacentImprovement(nullptr);
        q.check(!row->m_AdjacentImprovement);
        row->SetAdjacentResourceClass(nullptr);
        q.check(row->m_AdjacentResourceClass.empty());
        row->SetAdjacentTerrain(nullptr);
        q.check(!row->m_AdjacentTerrain);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetID(nullptr);
        q.check(row->m_ID.empty());
        row->SetObsoleteCivic(nullptr);
        q.check(!row->m_ObsoleteCivic);
        row->SetObsoleteTech(nullptr);
        q.check(!row->m_ObsoleteTech);
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Adjacent_AppealYieldChange(sqlite3* db) {
    Statement q(db, Adjacent_AppealYieldChangeCollectionBuilder::GetBuilderSql(), "itttiibit");
    while (q.Step()) {
        std::unique_ptr<Adjacent_AppealYieldChange> row(Adjacent_AppealYieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->GetBuildingTypeHash());
        q.value(2, row->m_Description);
        q.value(3, row->m_DistrictType);
        q.value(4, row->GetMaximumValue());
        q.value(5, row->GetMinimumValue());
        q.value(6, row->IsUnimproved());
        q.value(7, row->GetYieldChange());
        q.value(8, row->m_YieldType);
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Agenda(sqlite3* db) {
    Statement q(db, AgendaCollectionBuilder::GetBuilderSql(), "itttT");
    while (q.Step()) {
        std::unique_ptr<Agenda> row(AgendaCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AgendaType);
        q.hash(1, row->m_AgendaTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_Description);
        q.value(3, row->m_Name);
        q.getter(3, row->GetName(), false);
        q.value(4, row->m_OperationList);
        q.getter(4, row->GetOperationList(), true);
        row->SetAgendaType(nullptr);
        q.check(row->m_AgendaType.empty() && !row->m_AgendaTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetOperationList(nullptr);
        q.check(!row->m_OperationList);
    }
}

void test_AgendaPreferredLeader(sqlite3* db) {
    Statement q(db, AgendaPreferredLeaderCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<AgendaPreferredLeader> row(AgendaPreferredLeaderCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AgendaType);
        q.value(2, row->m_LeaderType);
        q.value(3, row->GetPercentageChance());
        row->SetAgendaType(nullptr);
        q.check(row->m_AgendaType.empty());
        row->SetLeaderType(nullptr);
        q.check(row->m_LeaderType.empty());
    }
}

void test_AgendaTag(sqlite3* db) {
    Statement q(db, AgendaTagCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<AgendaTag> row(AgendaTagCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AgendaTagType);
        q.hash(1, row->m_AgendaTagTypeHash);
        q.getter(1, row->GetTypeName(), false);
        row->SetAgendaTagType(nullptr);
        q.check(row->m_AgendaTagType.empty() && !row->m_AgendaTagTypeHash);
    }
}

void test_AgendaTrait(sqlite3* db) {
    Statement q(db, AgendaTraitCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<AgendaTrait> row(AgendaTraitCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetAgendaType(nullptr);
        row->SetTraitType(nullptr);
    }
}

void test_AiBuildSpecialization(sqlite3* db) {
    Statement q(db, AiBuildSpecializationCollectionBuilder::GetBuilderSql(), "iTbbbbtit");
    while (q.Step()) {
        std::unique_ptr<AiBuildSpecialization> row(AiBuildSpecializationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetBuildingYield(nullptr);
        row->SetPrioritizationYield(nullptr);
        row->SetSpecializationType(nullptr);
    }
}

void test_AiEvent(sqlite3* db) {
    Statement q(db, AiEventCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<AiEvent> row(AiEventCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        q.getter(1, row->GetEventType(), false);
        row->SetEventType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_AiList(sqlite3* db) {
    Statement q(db, AiListCollectionBuilder::GetBuilderSql(), "iTTtTTt");
    while (q.Step()) {
        std::unique_ptr<AiList> row(AiListCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(3, row->GetListType(), false);
        q.getter(6, row->GetSystem(), false);
        row->SetAgendaType(nullptr);
        row->SetLeaderType(nullptr);
        row->SetListType(nullptr);
        q.check(row->GetListType()[0] == 0);
        row->SetMaxDifficulty(nullptr);
        row->SetMinDifficulty(nullptr);
        row->SetSystem(nullptr);
        q.check(row->GetSystem()[0] == 0);
    }
}

void test_AiOperationType(sqlite3* db) {
    Statement q(db, AiOperationTypeCollectionBuilder::GetBuilderSql(), "iti");
    while (q.Step()) {
        std::unique_ptr<AiOperationType> row(AiOperationTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_OperationType);
        q.hash(1, row->m_OperationTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetValue());
        row->SetOperationType(nullptr);
        q.check(row->m_OperationType.empty() && !row->m_OperationTypeHash);
    }
}

void test_AiScoutUse(sqlite3* db) {
    Statement q(db, AiScoutUseCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<AiScoutUse> row(AiScoutUseCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ScoutUseType);
        q.hash(1, row->m_ScoutUseTypeHash);
        q.getter(1, row->GetTypeName(), false);
        row->SetScoutUseType(nullptr);
        q.check(row->m_ScoutUseType.empty() && !row->m_ScoutUseTypeHash);
    }
}

void test_Alliance(sqlite3* db) {
    Statement q(db, AllianceCollectionBuilder::GetBuilderSql(), "iTtt");
    while (q.Step()) {
        std::unique_ptr<Alliance> row(AllianceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AllianceType);
        q.hash(1, row->GetAllianceTypeHash());
        q.value(2, row->m_Description);
        q.value(3, row->m_Name);
        q.getter(3, row->GetName(), false);
        row->SetAllianceType(nullptr);
        q.check(!row->m_AllianceType && !row->m_AllianceTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_AllianceEffect(sqlite3* db) {
    Statement q(db, AllianceEffectCollectionBuilder::GetBuilderSql(), "iTiT");
    while (q.Step()) {
        std::unique_ptr<AllianceEffect> row(AllianceEffectCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetAllianceType(nullptr);
        row->SetModifierID(nullptr);
    }
}

void test_AllowedMove(sqlite3* db) {
    Statement q(db, AllowedMoveCollectionBuilder::GetBuilderSql(), "itbbi");
    while (q.Step()) {
        std::unique_ptr<AllowedMove> row(AllowedMoveCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        row->SetAllowedMoveType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_AppealHousingChange(sqlite3* db) {
    Statement q(db, AppealHousingChangeCollectionBuilder::GetBuilderSql(), "iitti");
    while (q.Step()) {
        std::unique_ptr<AppealHousingChange> row(AppealHousingChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetAppealChange());
        q.value(2, row->m_Description);
        q.value(3, row->m_DistrictType);
        q.value(4, row->GetMinimumValue());
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
    }
}

void test_BarbarianAttackForce(sqlite3* db) {
    Statement q(db, BarbarianAttackForceCollectionBuilder::GetBuilderSql(), "itTTTiiiibTTiT");
    while (q.Step()) {
        std::unique_ptr<BarbarianAttackForce> row(BarbarianAttackForceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        q.getter(3, row->GetMeleeTag(), true);
        q.value(5, row->GetNumMeleeUnits());
        q.value(6, row->GetNumRangeUnits());
        q.value(7, row->GetNumSiegeUnits());
        q.value(8, row->GetNumSupportUnits());
        q.value(9, row->IsRaidingForce());
        q.getter(10, row->GetRangeTag(), true);
        q.getter(11, row->GetSiegeTag(), true);
        q.value(12, row->GetSpawnRate());
        q.getter(13, row->GetSupportTag(), true);
        row->SetAttackForceType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetMaxTargetDifficulty(nullptr);
        row->SetMeleeTag(nullptr);
        q.check(row->GetMeleeTag() == nullptr);
        row->SetMinTargetDifficulty(nullptr);
        row->SetRangeTag(nullptr);
        q.check(row->GetRangeTag() == nullptr);
        row->SetSiegeTag(nullptr);
        q.check(row->GetSiegeTag() == nullptr);
        row->SetSupportTag(nullptr);
        q.check(row->GetSupportTag() == nullptr);
    }
}

void test_BarbarianTribe(sqlite3* db) {
    Statement q(db, BarbarianTribeCollectionBuilder::GetBuilderSql(), "iittbtTititTitttTti");
    while (q.Step()) {
        std::unique_ptr<BarbarianTribe> row(BarbarianTribeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetCityAttackBoldness());
        q.value(2, row->m_CityAttackOperation);
        q.getter(2, row->GetCityAttackOperation(), false);
        q.value(3, row->m_DefenderTag);
        q.value(4, row->IsIsCoastal());
        q.value(5, row->m_MeleeTag);
        q.value(6, row->m_Name);
        q.value(7, row->GetPercentRangedUnits());
        q.value(8, row->m_RaidingBehaviorTree);
        q.getter(8, row->GetRaidingBehaviorTree(), false);
        q.value(9, row->GetRaidingBoldness());
        q.value(10, row->m_RangedTag);
        q.value(11, row->m_RequiredResource);
        q.value(12, row->GetResourceRange());
        q.value(13, row->m_ScoutingBehaviorTree);
        q.getter(13, row->GetScoutingBehaviorTree(), false);
        q.value(14, row->m_ScoutTag);
        q.value(15, row->m_SiegeTag);
        q.value(16, row->m_SupportTag);
        q.value(17, row->m_TribeType);
        q.hash(17, row->GetTribeTypeHash());
        q.getter(17, row->GetTypeName(), false);
        q.value(18, row->GetTurnsToWarriorSpawn());
        row->SetCityAttackOperation(nullptr);
        q.check(row->m_CityAttackOperation.empty());
        row->SetDefenderTag(nullptr);
        q.check(row->m_DefenderTag.empty());
        row->SetMeleeTag(nullptr);
        q.check(row->m_MeleeTag.empty());
        row->SetName(nullptr);
        q.check(!row->m_Name);
        row->SetRaidingBehaviorTree(nullptr);
        q.check(row->m_RaidingBehaviorTree.empty());
        row->SetRangedTag(nullptr);
        q.check(row->m_RangedTag.empty());
        row->SetRequiredResource(nullptr);
        q.check(!row->m_RequiredResource);
        row->SetScoutingBehaviorTree(nullptr);
        q.check(row->m_ScoutingBehaviorTree.empty());
        row->SetScoutTag(nullptr);
        q.check(row->m_ScoutTag.empty());
        row->SetSiegeTag(nullptr);
        q.check(row->m_SiegeTag.empty());
        row->SetSupportTag(nullptr);
        q.check(!row->m_SupportTag);
        row->SetTribeType(nullptr);
        q.check(row->m_TribeType.empty() && !row->m_TribeTypeHash);
    }
}

void test_BarbarianTribeForce(sqlite3* db) {
    Statement q(db, BarbarianTribeForceCollectionBuilder::GetBuilderSql(), "itTT");
    while (q.Step()) {
        std::unique_ptr<BarbarianTribeForce> row(BarbarianTribeForceCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetAttackForceType(nullptr);
        row->SetSpecificTribeType(nullptr);
        row->SetTribeType(nullptr);
    }
}

void test_BarbarianTribeName(sqlite3* db) {
    Statement q(db, BarbarianTribeNameCollectionBuilder::GetBuilderSql(), "iIIITITtttI");
    while (q.Step()) {
        std::unique_ptr<BarbarianTribeName> row(BarbarianTribeNameCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetNumMilitary());
        q.value(2, row->GetNumScouts());
        q.value(3, row->GetPercentRangedUnits());
        q.value(4, row->m_RaidingBehaviorTree);
        q.getter(4, row->GetRaidingBehaviorTree(), true);
        q.value(5, row->GetRaidingBoldness());
        q.value(6, row->m_ScoutingBehaviorTree);
        q.getter(6, row->GetScoutingBehaviorTree(), true);
        q.value(7, row->m_TribeDisplayName);
        q.value(8, row->m_TribeNameType);
        q.hash(8, row->m_TribeNameTypeHash);
        q.getter(8, row->GetTypeName(), false);
        q.getter(8, row->GetTribeNameType(), false);
        q.value(9, row->m_TribeType);
        q.value(10, row->GetTurnsToWarriorSpawn());
        row->SetRaidingBehaviorTree(nullptr);
        q.check(!row->m_RaidingBehaviorTree);
        row->SetScoutingBehaviorTree(nullptr);
        q.check(!row->m_ScoutingBehaviorTree);
        row->SetTribeDisplayName(nullptr);
        q.check(row->m_TribeDisplayName.empty());
        row->SetTribeNameType(nullptr);
        q.check(row->m_TribeNameType.empty() && !row->m_TribeNameTypeHash);
        row->SetTribeType(nullptr);
        q.check(row->m_TribeType.empty());
    }
}

void test_BarbarianTribe_ExtraUnit(sqlite3* db) {
    Statement q(db, BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderSql(), "iitt");
    while (q.Step()) {
        std::unique_ptr<BarbarianTribe_ExtraUnit> row(BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetNumber());
        q.value(2, row->m_TribeType);
        q.hash(2, row->GetTribeTypeHash());
        q.value(3, row->m_UnitType);
        q.hash(3, row->m_UnitTypeHash);
        row->SetTribeType(nullptr);
        q.check(row->m_TribeType.empty() && !row->m_TribeTypeHash);
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty() && !row->m_UnitTypeHash);
    }
}

void test_BarbarianTribe_MapCondition(sqlite3* db) {
    Statement q(db, BarbarianTribe_MapConditionCollectionBuilder::GetBuilderSql(), "iTbtiTT");
    while (q.Step()) {
        std::unique_ptr<BarbarianTribe_MapCondition> row(BarbarianTribe_MapConditionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetFeatureTypeHash());
        q.getter(1, row->GetFeatureType(), true);
        q.value(2, row->IsInvert());
        q.hash(3, row->GetMapConditionSetTypeHash());
        q.value(4, row->GetRange());
        q.hash(5, row->GetResourceTypeHash());
        q.getter(5, row->GetResourceType(), true);
        q.hash(6, row->GetTerrainTypeHash());
        q.getter(6, row->GetTerrainType(), true);
        row->SetFeatureType(nullptr);
        q.check(row->GetFeatureType() == nullptr);
        row->SetMapConditionSetType(nullptr);
        row->SetResourceType(nullptr);
        q.check(row->GetResourceType() == nullptr);
        row->SetTerrainType(nullptr);
        q.check(row->GetTerrainType() == nullptr);
    }
}

void test_BarbarianTribe_MapConditionSet(sqlite3* db) {
    Statement q(db, BarbarianTribe_MapConditionSetCollectionBuilder::GetBuilderSql(), "ititt");
    while (q.Step()) {
        std::unique_ptr<BarbarianTribe_MapConditionSet> row(BarbarianTribe_MapConditionSetCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetMapConditionSetTypeHash());
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetPriority());
        q.hash(4, row->GetTribeTypeHash());
        row->SetMapConditionSetType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetTest(nullptr);
        row->SetTribeType(nullptr);
    }
}

void test_BarbarianTribe_UnitCondition(sqlite3* db) {
    Statement q(db, BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderSql(), "iiTtt");
    while (q.Step()) {
        std::unique_ptr<BarbarianTribe_UnitCondition> row(BarbarianTribe_UnitConditionCollectionBuilder::BuildDefinition(&q));
        q.value(1, row->GetMaxPerTribe());
        q.hash(2, row->GetReplacesUnitTypeHash());
        q.getter(2, row->GetReplacesUnitType(), true);
        q.hash(3, row->GetTribeTypeHash());
        q.hash(4, row->GetUnitTypeHash());
        row->SetReplacesUnitType(nullptr);
        q.check(row->GetReplacesUnitType() == nullptr);
        row->SetTribeType(nullptr);
        row->SetUnitType(nullptr);
    }
}

void test_BehaviorTree(sqlite3* db) {
    Statement q(db, BehaviorTreeCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<BehaviorTree> row(BehaviorTreeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetTreeNameHash());
        q.getter(1, row->GetTreeName(), false);
        row->SetTreeName(nullptr);
        q.check(row->GetTreeName()[0] == 0);
    }
}

void test_Belief(sqlite3* db) {
    Statement q(db, BeliefCollectionBuilder::GetBuilderSql(), "itttt");
    while (q.Step()) {
        std::unique_ptr<Belief> row(BeliefCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BeliefClassType);
        q.hash(1, row->GetBeliefClassTypeHash());
        q.value(2, row->m_BeliefType);
        q.hash(2, row->m_BeliefTypeHash);
        q.value(3, row->m_Description);
        q.value(4, row->m_Name);
        row->SetBeliefClassType(nullptr);
        q.check(row->m_BeliefClassType.empty() && !row->m_BeliefClassTypeHash);
        row->SetBeliefType(nullptr);
        q.check(row->m_BeliefType.empty() && !row->m_BeliefTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_BeliefClass(sqlite3* db) {
    Statement q(db, BeliefClassCollectionBuilder::GetBuilderSql(), "iitit");
    while (q.Step()) {
        std::unique_ptr<BeliefClass> row(BeliefClassCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->GetMaxInReligion());
        row->SetBeliefClassType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetName(nullptr);
    }
}

void test_BonusMinorStartingUnit(sqlite3* db) {
    Statement q(db, BonusMinorStartingUnitCollectionBuilder::GetBuilderSql(), "ifttTbit");
    while (q.Step()) {
        std::unique_ptr<BonusMinorStartingUnit> row(BonusMinorStartingUnitCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetDifficultyDelta());
        q.value(2, row->m_District);
        q.hash(2, row->GetDistrictHash());
        q.value(3, row->m_Era);
        q.value(4, row->m_MinDifficulty);
        q.value(5, row->IsOnDistrictCreated());
        q.value(6, row->GetQuantity());
        q.value(7, row->m_Unit);
        row->SetDistrict(nullptr);
        q.check(row->m_District.empty() && !row->m_DistrictHash);
        row->SetEra(nullptr);
        q.check(row->m_Era.empty());
        row->SetMinDifficulty(nullptr);
        q.check(!row->m_MinDifficulty);
        row->SetUnit(nullptr);
        q.check(row->m_Unit.empty());
    }
}

void test_BoostHandler(sqlite3* db) {
    Statement q(db, BoostHandlerCollectionBuilder::GetBuilderSql(), "iTTTTtTT");
    while (q.Step()) {
        std::unique_ptr<BoostHandler> row(BoostHandlerCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetBehaviorTree(), true);
        q.hash(4, row->GetOperationNameHash());
        q.hash(6, row->GetUniquenessTagHash());
        q.hash(7, row->GetWinnowFunctionHash());
        row->SetBehaviorTree(nullptr);
        q.check(row->GetBehaviorTree() == nullptr);
        row->SetHandlerId(nullptr);
        row->SetLuaScript(nullptr);
        row->SetOperationName(nullptr);
        row->SetTechBoostType(nullptr);
        row->SetUniquenessTag(nullptr);
        row->SetWinnowFunction(nullptr);
    }
}

void test_BoostName(sqlite3* db) {
    Statement q(db, BoostNameCollectionBuilder::GetBuilderSql(), "iti");
    while (q.Step()) {
        std::unique_ptr<BoostName> row(BoostNameCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BoostType);
        q.hash(1, row->m_BoostTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetBoostValue());
        row->SetBoostType(nullptr);
        q.check(row->m_BoostType.empty() && !row->m_BoostTypeHash);
    }
}

void test_Building(sqlite3* db) {
    Statement q(db, BuildingCollectionBuilder::GetBuilderSql(), "ibTTTbTbtbITBiiTbiTiibbiiibbbbttIiTTTTTTibbbbTB");
    while (q.Step()) {
        std::unique_ptr<Building> row(BuildingCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAdjacentCapital());
        q.value(2, row->m_AdjacentDistrict);
        q.hash(2, row->m_AdjacentDistrictHash);
        q.value(3, row->m_AdjacentImprovement);
        q.value(4, row->m_AdjacentResource);
        q.value(5, row->IsAdjacentToMountain());
        q.value(6, row->m_AdvisorType);
        q.value(7, row->IsAllowsHolyCity());
        q.value(8, row->m_BuildingType);
        q.hash(8, row->GetBuildingTypeHash());
        q.value(9, row->IsCapital());
        q.value(10, row->GetCitizenSlots());
        q.value(11, row->m_CityAdjacentTerrain);
        q.value(12, row->IsCoast());
        q.value(13, row->GetCost());
        q.value(14, row->GetDefenseModifier());
        q.value(15, row->m_Description);
        q.value(16, row->IsEnabledByReligion());
        q.value(17, row->GetEntertainment());
        q.value(18, row->m_GovernmentTierRequirement);
        q.value(19, row->GetGrantFortification());
        q.value(20, row->GetHousing());
        q.value(21, row->IsInternalOnly());
        q.value(22, row->IsIsWonder());
        q.value(23, row->GetMaintenance());
        q.value(24, row->GetMaxPlayerInstances());
        q.value(25, row->GetMaxWorldInstances());
        q.value(26, row->IsMustBeAdjacentLand());
        q.value(27, row->IsMustBeLake());
        q.value(28, row->IsMustNotBeLake());
        q.value(29, row->IsMustPurchase());
        q.value(30, row->m_Name);
        q.value(31, row->m_ObsoleteEra);
        q.value(32, row->GetOuterDefenseHitPoints());
        q.value(33, row->GetOuterDefenseStrength());
        q.value(34, row->m_PrereqCivic);
        q.value(35, row->m_PrereqDistrict);
        q.value(36, row->m_PrereqTech);
        q.value(37, row->m_PurchaseYield);
        q.hash(37, row->GetPurchaseYieldHash());
        q.value(38, row->m_Quote);
        q.value(39, row->m_QuoteAudio);
        q.value(40, row->GetRegionalRange());
        q.value(41, row->IsRequiresAdjacentRiver());
        q.value(42, row->IsRequiresPlacement());
        q.value(43, row->IsRequiresReligion());
        q.value(44, row->IsRequiresRiver());
        q.value(45, row->m_TraitType);
        q.value(46, row->IsUnlocksGovernmentPolicy());
        row->SetAdjacentDistrict(nullptr);
        q.check(!row->m_AdjacentDistrict && !row->m_AdjacentDistrictHash);
        row->SetAdjacentImprovement(nullptr);
        q.check(!row->m_AdjacentImprovement);
        row->SetAdjacentResource(nullptr);
        q.check(!row->m_AdjacentResource);
        row->SetAdvisorType(nullptr);
        q.check(!row->m_AdvisorType);
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
        row->SetCityAdjacentTerrain(nullptr);
        q.check(!row->m_CityAdjacentTerrain);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetGovernmentTierRequirement(nullptr);
        q.check(!row->m_GovernmentTierRequirement);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetObsoleteEra(nullptr);
        q.check(row->m_ObsoleteEra.empty());
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqDistrict(nullptr);
        q.check(!row->m_PrereqDistrict);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetPurchaseYield(nullptr);
        q.check(!row->m_PurchaseYield && !row->m_PurchaseYieldHash);
        row->SetQuote(nullptr);
        q.check(!row->m_Quote);
        row->SetQuoteAudio(nullptr);
        q.check(!row->m_QuoteAudio);
        row->SetTraitType(nullptr);
        q.check(!row->m_TraitType);
    }
}

void test_BuildingCondition(sqlite3* db) {
    Statement q(db, BuildingConditionCollectionBuilder::GetBuilderSql(), "itb");
    while (q.Step()) {
        std::unique_ptr<BuildingCondition> row(BuildingConditionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->GetBuildingTypeHash());
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->IsUnlocksFromEffect());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
    }
}

void test_BuildingPrereq(sqlite3* db) {
    Statement q(db, BuildingPrereqCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<BuildingPrereq> row(BuildingPrereqCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetBuilding(nullptr);
        row->SetPrereqBuilding(nullptr);
    }
}

void test_BuildingReplace(sqlite3* db) {
    Statement q(db, BuildingReplaceCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<BuildingReplace> row(BuildingReplaceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivUniqueBuildingType);
        q.hash(1, row->GetCivUniqueBuildingTypeHash());
        q.value(2, row->m_ReplacesBuildingType);
        row->SetCivUniqueBuildingType(nullptr);
        q.check(row->m_CivUniqueBuildingType.empty() && !row->m_CivUniqueBuildingTypeHash);
        row->SetReplacesBuildingType(nullptr);
        q.check(row->m_ReplacesBuildingType.empty());
    }
}

void test_Building_BuildChargeProduction(sqlite3* db) {
    Statement q(db, Building_BuildChargeProductionCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Building_BuildChargeProduction> row(Building_BuildChargeProductionCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.value(2, row->GetPercentProductionPerCharge());
        q.value(3, row->m_UnitType);
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty());
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty());
    }
}

void test_Building_CitizenYieldChange(sqlite3* db) {
    Statement q(db, Building_CitizenYieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Building_CitizenYieldChange> row(Building_CitizenYieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->m_BuildingTypeHash);
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        q.hash(3, row->GetYieldTypeHash());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

void test_Building_GreatPersonPoint(sqlite3* db) {
    Statement q(db, Building_GreatPersonPointCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<Building_GreatPersonPoint> row(Building_GreatPersonPointCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.value(2, row->m_GreatPersonClassType);
        q.value(3, row->GetPointsPerTurn());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty());
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty());
    }
}

void test_Building_GreatWork(sqlite3* db) {
    Statement q(db, Building_GreatWorkCollectionBuilder::GetBuilderSql(), "ittiiiTbbibbi");
    while (q.Step()) {
        std::unique_ptr<Building_GreatWork> row(Building_GreatWorkCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.value(2, row->m_GreatWorkSlotType);
        q.hash(2, row->GetGreatWorkSlotTypeHash());
        q.value(3, row->GetNonUniquePersonTourism());
        q.value(4, row->GetNonUniquePersonYield());
        q.value(5, row->GetNumSlots());
        q.value(6, row->m_ThemingBonusDescription);
        q.value(7, row->IsThemingSameEras());
        q.value(8, row->IsThemingSameObjectType());
        q.value(9, row->GetThemingTourismMultiplier());
        q.value(10, row->IsThemingUniqueCivs());
        q.value(11, row->IsThemingUniquePerson());
        q.value(12, row->GetThemingYieldMultiplier());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty());
        row->SetGreatWorkSlotType(nullptr);
        q.check(row->m_GreatWorkSlotType.empty() && !row->m_GreatWorkSlotTypeHash);
        row->SetThemingBonusDescription(nullptr);
        q.check(!row->m_ThemingBonusDescription);
    }
}

void test_Building_ResourceCost(sqlite3* db) {
    Statement q(db, Building_ResourceCostCollectionBuilder::GetBuilderSql(), "ititi");
    while (q.Step()) {
        std::unique_ptr<Building_ResourceCost> row(Building_ResourceCostCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.value(2, row->GetPerTurnMaintenanceCost());
        q.value(3, row->m_ResourceType);
        q.value(4, row->GetStartProductionCost());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty());
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty());
    }
}

void test_Building_TourismBomb_XP2(sqlite3* db) {
    Statement q(db, Building_TourismBomb_XP2CollectionBuilder::GetBuilderSql(), "iti");
    while (q.Step()) {
        std::unique_ptr<Building_TourismBomb_XP2> row(Building_TourismBomb_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->m_BuildingTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetTourismBombValue());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
    }
}

void test_Building_YieldChange(sqlite3* db) {
    Statement q(db, Building_YieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Building_YieldChange> row(Building_YieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->m_BuildingTypeHash);
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Building_YieldChangeBonusWithPower(sqlite3* db) {
    Statement q(db, Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Building_YieldChangeBonusWithPower> row(Building_YieldChangeBonusWithPowerCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->GetBuildingTypeHash());
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Building_YieldDistrictCopy(sqlite3* db) {
    Statement q(db, Building_YieldDistrictCopyCollectionBuilder::GetBuilderSql(), "ittt");
    while (q.Step()) {
        std::unique_ptr<Building_YieldDistrictCopy> row(Building_YieldDistrictCopyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.value(2, row->m_NewYieldType);
        q.value(3, row->m_OldYieldType);
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty());
        row->SetNewYieldType(nullptr);
        q.check(row->m_NewYieldType.empty());
        row->SetOldYieldType(nullptr);
        q.check(row->m_OldYieldType.empty());
    }
}

void test_Building_YieldPerEra(sqlite3* db) {
    Statement q(db, Building_YieldPerEraCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Building_YieldPerEra> row(Building_YieldPerEraCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->GetBuildingTypeHash());
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        q.hash(3, row->GetYieldTypeHash());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

void test_Calendar(sqlite3* db) {
    Statement q(db, CalendarCollectionBuilder::GetBuilderSql(), "itT");
    while (q.Step()) {
        std::unique_ptr<Calendar> row(CalendarCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetTypeName(), false);
        row->SetCalendarType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetDescription(nullptr);
    }
}

void test_CityEvent(sqlite3* db) {
    Statement q(db, CityEventCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<CityEvent> row(CityEventCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        row->SetEventType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_CityName(sqlite3* db) {
    Statement q(db, CityNameCollectionBuilder::GetBuilderSql(), "itTTITi");
    while (q.Step()) {
        std::unique_ptr<CityName> row(CityNameCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetCityName(nullptr);
        row->SetCivilizationType(nullptr);
        row->SetContinentType(nullptr);
        row->SetLeaderType(nullptr);
    }
}

void test_Civilization(sqlite3* db) {
    Statement q(db, CivilizationCollectionBuilder::GetBuilderSql(), "ittTTtit");
    while (q.Step()) {
        std::unique_ptr<Civilization> row(CivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Adjective);
        q.value(2, row->m_CivilizationType);
        q.hash(2, row->GetCivilizationTypeHash());
        q.value(3, row->m_Description);
        q.value(4, row->m_Ethnicity);
        q.value(5, row->m_Name);
        q.value(6, row->GetRandomCityNameDepth());
        q.value(7, row->m_StartingCivilizationLevelType);
        row->SetAdjective(nullptr);
        q.check(row->m_Adjective.empty());
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty() && !row->m_CivilizationTypeHash);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetEthnicity(nullptr);
        q.check(!row->m_Ethnicity);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetStartingCivilizationLevelType(nullptr);
        q.check(row->m_StartingCivilizationLevelType.empty());
    }
}

void test_CivilizationCitizenName(sqlite3* db) {
    Statement q(db, CivilizationCitizenNameCollectionBuilder::GetBuilderSql(), "ittbb");
    while (q.Step()) {
        std::unique_ptr<CivilizationCitizenName> row(CivilizationCitizenNameCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CitizenName);
        q.value(2, row->m_CivilizationType);
        q.value(3, row->IsFemale());
        q.value(4, row->IsModern());
        row->SetCitizenName(nullptr);
        q.check(row->m_CitizenName.empty());
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
    }
}

void test_CivilizationLeader(sqlite3* db) {
    Statement q(db, CivilizationLeaderCollectionBuilder::GetBuilderSql(), "ittt");
    while (q.Step()) {
        std::unique_ptr<CivilizationLeader> row(CivilizationLeaderCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetCapitalName(nullptr);
        row->SetCivilizationType(nullptr);
        row->SetLeaderType(nullptr);
    }
}

void test_CivilizationLevel(sqlite3* db) {
    Statement q(db, CivilizationLevelCollectionBuilder::GetBuilderSql(), "ibbbbbbbbtbi");
    while (q.Step()) {
        std::unique_ptr<CivilizationLevel> row(CivilizationLevelCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsCanAnnexTilesWithCulture());
        q.value(2, row->IsCanAnnexTilesWithGold());
        q.value(3, row->IsCanAnnexTilesWithReceivedInfluence());
        q.value(4, row->IsCanBuildWonders());
        q.value(5, row->IsCanEarnGreatPeople());
        q.value(6, row->IsCanFoundCities());
        q.value(7, row->IsCanGiveInfluence());
        q.value(8, row->IsCanReceiveInfluence());
        q.value(9, row->m_CivilizationLevelType);
        q.hash(9, row->GetCivilizationLevelTypeHash());
        q.getter(9, row->GetTypeName(), false);
        q.value(10, row->IsIgnoresUnitStrategicResourceRequirements());
        q.value(11, row->GetStartingTilesForCity());
        row->SetCivilizationLevelType(nullptr);
        q.check(row->m_CivilizationLevelType.empty() && !row->m_CivilizationLevelTypeHash);
    }
}

void test_CivilizationTrait(sqlite3* db) {
    Statement q(db, CivilizationTraitCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<CivilizationTrait> row(CivilizationTraitCollectionBuilder::BuildDefinition(&q));
        q.hash(1, row->GetCivilizationTypeHash());
        q.getter(1, row->GetCivilizationType(), false);
        q.hash(2, row->GetTraitTypeHash());
        q.getter(2, row->GetTraitType(), false);
        row->SetCivilizationType(nullptr);
        q.check(row->GetCivilizationType()[0] == 0);
        row->SetTraitType(nullptr);
        q.check(row->GetTraitType()[0] == 0);
    }
}

void test_CoastalLowland(sqlite3* db) {
    Statement q(db, CoastalLowlandCollectionBuilder::GetBuilderSql(), "ittttt");
    while (q.Step()) {
        std::unique_ptr<CoastalLowland> row(CoastalLowlandCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_CoastalLowlandType);
        q.hash(1, row->m_CoastalLowlandTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_Description);
        q.value(3, row->m_FloodedEvent);
        q.hash(3, row->GetFloodedEventHash());
        q.value(4, row->m_Name);
        q.value(5, row->m_SubmergedEvent);
        q.hash(5, row->GetSubmergedEventHash());
        row->SetCoastalLowlandType(nullptr);
        q.check(row->m_CoastalLowlandType.empty() && !row->m_CoastalLowlandTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetFloodedEvent(nullptr);
        q.check(row->m_FloodedEvent.empty() && !row->m_FloodedEventHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetSubmergedEvent(nullptr);
        q.check(row->m_SubmergedEvent.empty() && !row->m_SubmergedEventHash);
    }
}

void test_CommemorationModifiers(sqlite3* db) {
    Statement q(db, CommemorationModifiersCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<CommemorationModifiers> row(CommemorationModifiersCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetCommemorationType(nullptr);
        row->SetModifierId(nullptr);
    }
}

void test_CommemorationType(sqlite3* db) {
    Statement q(db, CommemorationTypeCollectionBuilder::GetBuilderSql(), "iTtTTTTT");
    while (q.Step()) {
        std::unique_ptr<CommemorationType> row(CommemorationTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CategoryDescription);
        q.value(2, row->m_CommemorationType);
        q.hash(2, row->m_CommemorationTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->m_DarkAgeBonusDescription);
        q.value(4, row->m_GoldenAgeBonusDescription);
        q.value(5, row->m_MaximumGameEra);
        q.value(6, row->m_MinimumGameEra);
        q.value(7, row->m_NormalAgeBonusDescription);
        row->SetCategoryDescription(nullptr);
        q.check(!row->m_CategoryDescription);
        row->SetCommemorationType(nullptr);
        q.check(row->m_CommemorationType.empty() && !row->m_CommemorationTypeHash);
        row->SetDarkAgeBonusDescription(nullptr);
        q.check(!row->m_DarkAgeBonusDescription);
        row->SetGoldenAgeBonusDescription(nullptr);
        q.check(!row->m_GoldenAgeBonusDescription);
        row->SetMaximumGameEra(nullptr);
        q.check(!row->m_MaximumGameEra);
        row->SetMinimumGameEra(nullptr);
        q.check(!row->m_MinimumGameEra);
        row->SetNormalAgeBonusDescription(nullptr);
        q.check(!row->m_NormalAgeBonusDescription);
    }
}

void test_ComplimentModifiers(sqlite3* db) {
    Statement q(db, ComplimentModifiersCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<ComplimentModifiers> row(ComplimentModifiersCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetCommemorationType(nullptr);
        row->SetModifierId(nullptr);
    }
}

void test_CongressAiChange(sqlite3* db) {
    Statement q(db, CongressAiChangeCollectionBuilder::GetBuilderSql(), "iTTTiT");
    while (q.Step()) {
        std::unique_ptr<CongressAiChange> row(CongressAiChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(4, row->GetValue());
        row->SetDiscussionType(nullptr);
        row->SetPseudoYieldType(nullptr);
        row->SetResolutionType(nullptr);
        row->SetYieldType(nullptr);
    }
}

void test_Continent(sqlite3* db) {
    Statement q(db, ContinentCollectionBuilder::GetBuilderSql(), "itT");
    while (q.Step()) {
        std::unique_ptr<Continent> row(ContinentCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_ContinentType);
        q.hash(1, row->m_ContinentTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_Description);
        row->SetContinentType(nullptr);
        q.check(row->m_ContinentType.empty() && !row->m_ContinentTypeHash);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
    }
}

void test_CorporationName(sqlite3* db) {
    Statement q(db, CorporationNameCollectionBuilder::GetBuilderSql(), "iitt");
    while (q.Step()) {
        std::unique_ptr<CorporationName> row(CorporationNameCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetNameType(nullptr);
        row->SetTextKey(nullptr);
    }
}

void test_DealItem(sqlite3* db) {
    Statement q(db, DealItemCollectionBuilder::GetBuilderSql(), "ibttt");
    while (q.Step()) {
        std::unique_ptr<DealItem> row(DealItemCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->IsAllowDurationTrade());
        q.value(2, row->m_DealItemType);
        q.hash(2, row->m_DealItemTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->m_Description);
        q.value(4, row->m_Name);
        q.getter(4, row->GetName(), false);
        row->SetDealItemType(nullptr);
        q.check(row->m_DealItemType.empty() && !row->m_DealItemTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_Defeat(sqlite3* db) {
    Statement q(db, DefeatCollectionBuilder::GetBuilderSql(), "ittbbtBt");
    while (q.Step()) {
        std::unique_ptr<Defeat> row(DefeatCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_Blurb);
        q.value(2, row->m_DefeatType);
        q.hash(2, row->m_DefeatTypeHash);
        q.value(3, row->IsEnabledByDefault());
        q.value(4, row->IsGlobal());
        q.value(5, row->m_Name);
        q.getter(5, row->GetName(), false);
        q.value(6, row->m_OneMoreTurn);
        q.value(7, row->m_RequirementSetId);
        row->SetBlurb(nullptr);
        q.check(row->m_Blurb.empty());
        row->SetDefeatType(nullptr);
        q.check(row->m_DefeatType.empty() && !row->m_DefeatTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetRequirementSetId(nullptr);
        q.check(row->m_RequirementSetId.empty());
    }
}

void test_DeforestationEffect(sqlite3* db) {
    Statement q(db, DeforestationEffectCollectionBuilder::GetBuilderSql(), "iitfT");
    while (q.Step()) {
        std::unique_ptr<DeforestationEffect> row(DeforestationEffectCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetCO2PercentModifier());
        q.value(2, row->m_DeforestationEffectType);
        q.hash(2, row->m_DeforestationEffectTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->GetMaxAverageDeforestation());
        q.value(4, row->m_Name);
        q.getter(4, row->GetName(), true);
        row->SetDeforestationEffectType(nullptr);
        q.check(row->m_DeforestationEffectType.empty() && !row->m_DeforestationEffectTypeHash);
        row->SetName(nullptr);
        q.check(!row->m_Name);
    }
}

void test_DeforestationLevel(sqlite3* db) {
    Statement q(db, DeforestationLevelCollectionBuilder::GetBuilderSql(), "iittit");
    while (q.Step()) {
        std::unique_ptr<DeforestationLevel> row(DeforestationLevelCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetDeforestationPointsPerTurn());
        q.value(2, row->m_DeforestationType);
        q.hash(2, row->m_DeforestationTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->m_Description);
        q.value(4, row->GetMaxDeforestationPercent());
        q.value(5, row->m_Name);
        q.getter(5, row->GetName(), false);
        row->SetDeforestationType(nullptr);
        q.check(row->m_DeforestationType.empty() && !row->m_DeforestationTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_Difficulty(sqlite3* db) {
    Statement q(db, DifficultyCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Difficulty> row(DifficultyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_DifficultyType);
        q.hash(1, row->m_DifficultyTypeHash);
        q.getter(1, row->GetDifficultyType(), false);
        q.value(2, row->m_Name);
        q.getter(2, row->GetName(), false);
        row->SetDifficultyType(nullptr);
        q.check(row->m_DifficultyType.empty() && !row->m_DifficultyTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_DiplomaticAction(sqlite3* db) {
    Statement q(db, DiplomaticActionCollectionBuilder::GetBuilderSql(), "ibiTiiTtiTTTTbbbbbbbibbbbbbibbbbTTTi");
    while (q.Step()) {
        std::unique_ptr<DiplomaticAction> row(DiplomaticActionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAgreement());
        q.value(2, row->GetCaptureWarmongerPercent());
        q.value(3, row->m_CivilopediaKey);
        q.value(4, row->GetCost());
        q.value(5, row->GetDenouncementTurnsRequired());
        q.value(6, row->m_Description);
        q.value(7, row->m_DiplomaticActionType);
        q.hash(7, row->GetDiplomaticActionTypeHash());
        q.getter(7, row->GetDiplomaticActionType(), false);
        q.value(8, row->GetDuration());
        q.value(9, row->m_InitiatorObsoleteCivic);
        q.value(10, row->m_InitiatorPrereqCivic);
        q.value(11, row->m_InitiatorPrereqTech);
        q.value(12, row->m_Name);
        q.value(13, row->IsNoCurrentDefensivePact());
        q.value(14, row->IsNoCurrentDelegation());
        q.value(15, row->IsNoCurrentDenunciation());
        q.value(16, row->IsNoCurrentDOF());
        q.value(17, row->IsNoCurrentEmbassy());
        q.value(18, row->IsNoCurrentOpenBorders());
        q.value(19, row->IsNoCurrentResearchAgreement());
        q.value(20, row->GetRazeWarmongerPercent());
        q.value(21, row->IsRequiresAdjacentEmpires());
        q.value(22, row->IsRequiresAlliance());
        q.value(23, row->m_RequiresArchaeologyIntrusion);
        q.value(24, row->m_RequiresCapitalPath);
        q.value(25, row->IsRequiresConvertedCity());
        q.value(26, row->m_RequiresEspionageIntrusion);
        q.value(27, row->GetRequiresLeadXEras());
        q.value(28, row->IsRequiresOccupiedCity());
        q.value(29, row->IsRequiresOccupiedFriendlyCity());
        q.value(30, row->IsRequiresTeamMembership());
        q.value(31, row->IsRequiresWarOnAlliedCityState());
        q.value(32, row->m_TargetPrereqCivic);
        q.value(33, row->m_TargetPrereqTech);
        q.value(34, row->m_UIGroup);
        q.value(35, row->GetWarmongerPercent());
        row->SetCivilopediaKey(nullptr);
        q.check(!row->m_CivilopediaKey);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetDiplomaticActionType(nullptr);
        q.check(row->m_DiplomaticActionType.empty() && !row->m_DiplomaticActionTypeHash);
        row->SetInitiatorObsoleteCivic(nullptr);
        q.check(!row->m_InitiatorObsoleteCivic);
        row->SetInitiatorPrereqCivic(nullptr);
        q.check(!row->m_InitiatorPrereqCivic);
        row->SetInitiatorPrereqTech(nullptr);
        q.check(!row->m_InitiatorPrereqTech);
        row->SetName(nullptr);
        q.check(!row->m_Name);
        row->SetTargetPrereqCivic(nullptr);
        q.check(!row->m_TargetPrereqCivic);
        row->SetTargetPrereqTech(nullptr);
        q.check(!row->m_TargetPrereqTech);
        row->SetUIGroup(nullptr);
        q.check(!row->m_UIGroup);
    }
}

void test_DiplomaticAction_XP1(sqlite3* db) {
    Statement q(db, DiplomaticAction_XP1CollectionBuilder::GetBuilderSql(), "iTtbbbT");
    while (q.Step()) {
        std::unique_ptr<DiplomaticAction_XP1> row(DiplomaticAction_XP1CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AllianceType);
        q.value(2, row->m_DiplomaticActionType);
        q.hash(2, row->m_DiplomaticActionTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->IsRequiresAllianceSoonToEnd());
        q.value(4, row->m_RequiresBrokenPromise);
        q.value(5, row->m_RequiresDifferentLateGovernment);
        q.value(6, row->m_RequiresGoldenAgeCommemorationType);
        row->SetAllianceType(nullptr);
        q.check(!row->m_AllianceType);
        row->SetDiplomaticActionType(nullptr);
        q.check(row->m_DiplomaticActionType.empty() && !row->m_DiplomaticActionTypeHash);
        row->SetRequiresGoldenAgeCommemorationType(nullptr);
        q.check(!row->m_RequiresGoldenAgeCommemorationType);
    }
}

void test_DiplomaticAction_XP2(sqlite3* db) {
    Statement q(db, DiplomaticAction_XP2CollectionBuilder::GetBuilderSql(), "itiiiiTT");
    while (q.Step()) {
        std::unique_ptr<DiplomaticAction_XP2> row(DiplomaticAction_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_DiplomaticActionType);
        q.hash(1, row->m_DiplomaticActionTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetFavorCost());
        q.value(3, row->m_GrievanceCost);
        q.value(4, row->GetGrievancesForRefusal());
        q.value(5, row->GetGrievancesPerIncursion());
        q.value(6, row->m_PromiseType);
        q.hash(6, row->GetPromiseTypeHash());
        q.value(7, row->m_RequiredPromise);
        q.hash(7, row->GetRequiredPromiseHash());
        row->SetDiplomaticActionType(nullptr);
        q.check(row->m_DiplomaticActionType.empty() && !row->m_DiplomaticActionTypeHash);
        row->SetPromiseType(nullptr);
        q.check(!row->m_PromiseType && !row->m_PromiseTypeHash);
        row->SetRequiredPromise(nullptr);
        q.check(!row->m_RequiredPromise && !row->m_RequiredPromiseHash);
    }
}

void test_DiplomaticStartState(sqlite3* db) {
    Statement q(db, DiplomaticStartStateCollectionBuilder::GetBuilderSql(), "ittt");
    while (q.Step()) {
        std::unique_ptr<DiplomaticStartState> row(DiplomaticStartStateCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetDiplomaticStateType(nullptr);
        row->SetOpponentCivLevel(nullptr);
        row->SetPlayerCivLevel(nullptr);
    }
}

void test_DiplomaticState(sqlite3* db) {
    Statement q(db, DiplomaticStateCollectionBuilder::GetBuilderSql(), "iitit");
    while (q.Step()) {
        std::unique_ptr<DiplomaticState> row(DiplomaticStateCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetDiplomaticYieldBonus());
        q.value(2, row->m_Name);
        q.getter(2, row->GetName(), false);
        q.value(3, row->m_RelationshipLevel);
        q.value(4, row->m_StateType);
        q.hash(4, row->m_StateTypeHash);
        q.getter(4, row->GetTypeName(), false);
        q.getter(4, row->GetStateType(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetStateType(nullptr);
        q.check(row->m_StateType.empty() && !row->m_StateTypeHash);
    }
}

void test_DiplomaticStateAction(sqlite3* db) {
    Statement q(db, DiplomaticStateActionCollectionBuilder::GetBuilderSql(), "ibiiibTi");
    while (q.Step()) {
        std::unique_ptr<DiplomaticStateAction> row(DiplomaticStateActionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAiAllowed());
        q.value(2, row->GetCost());
        q.value(3, row->m_DiplomaticActionType);
        q.value(4, row->m_StateType);
        q.value(5, row->IsTeamOnly());
        q.value(6, row->m_TransitionToState);
        q.value(7, row->GetWorth());
        row->SetTransitionToState(nullptr);
        q.check(!row->m_TransitionToState);
    }
}

void test_DiplomaticStateTransition(sqlite3* db) {
    Statement q(db, DiplomaticStateTransitionCollectionBuilder::GetBuilderSql(), "iTIItTIIit");
    while (q.Step()) {
        std::unique_ptr<DiplomaticStateTransition> row(DiplomaticStateTransitionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetAllowTransitionCheckHash());
        q.getter(1, row->GetAllowTransitionCheck(), true);
        q.value(2, row->GetAllowTransitionMax());
        q.value(3, row->GetAllowTransitionMin());
        q.hash(5, row->GetOnTransitionActionHash());
        q.getter(5, row->GetOnTransitionAction(), true);
        q.value(6, row->GetRequireTransitionMax());
        q.value(7, row->GetRequireTransitionMin());
        q.value(8, row->GetThrottleTurns());
        q.getter(9, row->GetTransitionState(), false);
        row->SetAllowTransitionCheck(nullptr);
        q.check(row->GetAllowTransitionCheck() == nullptr);
        row->SetBaseState(nullptr);
        row->SetOnTransitionAction(nullptr);
        q.check(row->GetOnTransitionAction() == nullptr);
        row->SetTransitionState(nullptr);
        q.check(row->GetTransitionState()[0] == 0);
    }
}

void test_DiplomaticTrigger(sqlite3* db) {
    Statement q(db, DiplomaticTriggerCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<DiplomaticTrigger> row(DiplomaticTriggerCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        row->SetTriggerType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_DiplomaticTriggeredTransition(sqlite3* db) {
    Statement q(db, DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderSql(), "itttt");
    while (q.Step()) {
        std::unique_ptr<DiplomaticTriggeredTransition> row(DiplomaticTriggeredTransitionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(3, row->GetTransitionState(), false);
        row->SetCivilizationLevel(nullptr);
        row->SetOpponentCivilizationLevel(nullptr);
        row->SetTransitionState(nullptr);
        q.check(row->GetTransitionState()[0] == 0);
        row->SetTriggerType(nullptr);
    }
}

void test_DiplomaticTriggers_RequiredState(sqlite3* db) {
    Statement q(db, DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<DiplomaticTriggers_RequiredState> row(DiplomaticTriggers_RequiredStateCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetRequiredState(nullptr);
        row->SetTriggerType(nullptr);
    }
}

void test_DiplomaticVisibilitySource(sqlite3* db) {
    Statement q(db, DiplomaticVisibilitySourceCollectionBuilder::GetBuilderSql(), "itbbtbtTiTbbTt");
    while (q.Step()) {
        std::unique_ptr<DiplomaticVisibilitySource> row(DiplomaticVisibilitySourceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ActionDescription);
        q.value(2, row->IsAlly());
        q.value(3, row->IsDelegate());
        q.value(4, row->m_Description);
        q.value(5, row->IsFromCitizen());
        q.value(6, row->m_GossipString);
        q.getter(6, row->GetGossipString(), false);
        q.value(7, row->m_GreatPersonIndividualType);
        q.value(8, row->GetLevelRequired());
        q.value(9, row->m_PrereqTech);
        q.value(10, row->IsSpy());
        q.value(11, row->IsTrader());
        q.value(12, row->m_TraitType);
        q.value(13, row->m_VisibilitySourceType);
        q.hash(13, row->m_VisibilitySourceTypeHash);
        row->SetActionDescription(nullptr);
        q.check(row->m_ActionDescription.empty());
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetGossipString(nullptr);
        q.check(row->m_GossipString.empty());
        row->SetGreatPersonIndividualType(nullptr);
        q.check(!row->m_GreatPersonIndividualType);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetTraitType(nullptr);
        q.check(!row->m_TraitType);
        row->SetVisibilitySourceType(nullptr);
        q.check(row->m_VisibilitySourceType.empty() && !row->m_VisibilitySourceTypeHash);
    }
}

void test_DiplomaticVisibilitySource_XP1(sqlite3* db) {
    Statement q(db, DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderSql(), "iTt");
    while (q.Step()) {
        std::unique_ptr<DiplomaticVisibilitySource_XP1> row(DiplomaticVisibilitySource_XP1CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_TradePostTrait);
        q.value(2, row->m_VisibilitySourceType);
        q.hash(2, row->m_VisibilitySourceTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetTradePostTrait(nullptr);
        q.check(!row->m_TradePostTrait);
        row->SetVisibilitySourceType(nullptr);
        q.check(row->m_VisibilitySourceType.empty() && !row->m_VisibilitySourceTypeHash);
    }
}

void test_Discussion(sqlite3* db) {
    Statement q(db, DiscussionCollectionBuilder::GetBuilderSql(), "ittTtt");
    while (q.Step()) {
        std::unique_ptr<Discussion> row(DiscussionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Description);
        q.getter(1, row->GetDescription(), false);
        q.value(2, row->m_DiscussionType);
        q.hash(2, row->GetDiscussionTypeHash());
        q.getter(2, row->GetTypeName(), false);
        q.getter(2, row->GetDiscussionType(), false);
        q.value(3, row->m_EmergencyType);
        q.hash(3, row->GetEmergencyTypeHash());
        q.value(4, row->m_Name);
        q.getter(4, row->GetName(), false);
        q.value(5, row->m_ProposalType);
        q.hash(5, row->GetProposalTypeHash());
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetDiscussionType(nullptr);
        q.check(row->m_DiscussionType.empty() && !row->m_DiscussionTypeHash);
        row->SetEmergencyType(nullptr);
        q.check(!row->m_EmergencyType && !row->m_EmergencyTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetProposalType(nullptr);
        q.check(row->m_ProposalType.empty() && !row->m_ProposalTypeHash);
    }
}

void test_District(sqlite3* db) {
    Statement q(db, DistrictCollectionBuilder::GetBuilderSql(), "ibTibibbbbbIbibitiTtibIibifttbbitTTbbbTiB");
    while (q.Step()) {
        std::unique_ptr<District> row(DistrictCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAdjacentToLand());
        q.value(2, row->m_AdvisorType);
        q.value(3, row->GetAirSlots());
        q.value(4, row->IsAllowsHolyCity());
        q.value(5, row->m_Appeal);
        q.value(6, row->IsAqueduct());
        q.value(7, row->m_CanAttack);
        q.value(8, row->IsCaptureRemovesBuildings());
        q.value(9, row->IsCaptureRemovesCityDefenses());
        q.value(10, row->IsCaptureRemovesDistrict());
        q.value(11, row->GetCitizenSlots());
        q.value(12, row->IsCityCenter());
        q.value(13, row->GetCityStrengthModifier());
        q.value(14, row->IsCoast());
        q.value(15, row->GetCost());
        q.value(16, row->m_CostProgressionModel);
        q.hash(16, row->GetCostProgressionModelHash());
        q.value(17, row->GetCostProgressionParam1());
        q.value(18, row->m_Description);
        q.value(19, row->m_DistrictType);
        q.hash(19, row->GetDistrictTypeHash());
        q.value(20, row->GetEntertainment());
        q.value(21, row->IsFreeEmbark());
        q.value(22, row->GetHitPoints());
        q.value(23, row->GetHousing());
        q.value(24, row->IsInternalOnly());
        q.value(25, row->GetMaintenance());
        q.value(26, row->GetMaxPerPlayer());
        q.value(27, row->m_MilitaryDomain);
        q.hash(27, row->GetMilitaryDomainHash());
        q.value(28, row->m_Name);
        q.getter(28, row->GetName(), false);
        q.value(29, row->IsNoAdjacentCity());
        q.value(30, row->IsOnePerCity());
        q.value(31, row->GetPlunderAmount());
        q.value(32, row->m_PlunderType);
        q.hash(32, row->GetPlunderTypeHash());
        q.value(33, row->m_PrereqCivic);
        q.getter(33, row->GetPrereqCivic(), true);
        q.value(34, row->m_PrereqTech);
        q.value(35, row->IsRequiresPlacement());
        q.value(36, row->IsRequiresPopulation());
        q.value(37, row->IsTradeEmbark());
        q.value(38, row->m_TraitType);
        q.value(39, row->m_TravelTime);
        q.value(40, row->IsZOC());
        row->SetAdvisorType(nullptr);
        q.check(!row->m_AdvisorType);
        row->SetCostProgressionModel(nullptr);
        q.check(row->m_CostProgressionModel.empty() && !row->m_CostProgressionModelHash);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty() && !row->m_DistrictTypeHash);
        row->SetMilitaryDomain(nullptr);
        q.check(row->m_MilitaryDomain.empty() && !row->m_MilitaryDomainHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetPlunderType(nullptr);
        q.check(row->m_PlunderType.empty() && !row->m_PlunderTypeHash);
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetTraitType(nullptr);
        q.check(!row->m_TraitType);
    }
}

void test_DistrictReplace(sqlite3* db) {
    Statement q(db, DistrictReplaceCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<DistrictReplace> row(DistrictReplaceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivUniqueDistrictType);
        q.hash(1, row->GetCivUniqueDistrictTypeHash());
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_ReplacesDistrictType);
        row->SetCivUniqueDistrictType(nullptr);
        q.check(row->m_CivUniqueDistrictType.empty() && !row->m_CivUniqueDistrictTypeHash);
        row->SetReplacesDistrictType(nullptr);
        q.check(row->m_ReplacesDistrictType.empty());
    }
}

void test_District_BuildChargeProduction(sqlite3* db) {
    Statement q(db, District_BuildChargeProductionCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<District_BuildChargeProduction> row(District_BuildChargeProductionCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_DistrictType);
        q.value(2, row->GetPercentProductionPerCharge());
        q.value(3, row->m_UnitType);
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty());
    }
}

void test_District_CitizenGreatPersonPoint(sqlite3* db) {
    Statement q(db, District_CitizenGreatPersonPointCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<District_CitizenGreatPersonPoint> row(District_CitizenGreatPersonPointCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_DistrictType);
        q.value(2, row->m_GreatPersonClassType);
        q.value(3, row->GetPointsPerTurn());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty());
    }
}

void test_District_CitizenYieldChange(sqlite3* db) {
    Statement q(db, District_CitizenYieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<District_CitizenYieldChange> row(District_CitizenYieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_DistrictType);
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        q.hash(3, row->GetYieldTypeHash());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

void test_District_GreatPersonPoint(sqlite3* db) {
    Statement q(db, District_GreatPersonPointCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<District_GreatPersonPoint> row(District_GreatPersonPointCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_DistrictType);
        q.value(2, row->m_GreatPersonClassType);
        q.value(3, row->GetPointsPerTurn());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty());
    }
}

void test_District_TradeRouteYield(sqlite3* db) {
    Statement q(db, District_TradeRouteYieldCollectionBuilder::GetBuilderSql(), "itffft");
    while (q.Step()) {
        std::unique_ptr<District_TradeRouteYield> row(District_TradeRouteYieldCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_DistrictType);
        q.value(2, row->GetYieldChangeAsDomesticDestination());
        q.value(3, row->GetYieldChangeAsInternationalDestination());
        q.value(4, row->GetYieldChangeAsOrigin());
        q.value(5, row->m_YieldType);
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_District_XP2(sqlite3* db) {
    Statement q(db, District_XP2CollectionBuilder::GetBuilderSql(), "iibtbbb");
    while (q.Step()) {
        std::unique_ptr<District_XP2> row(District_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetAttackRange());
        q.value(2, row->IsCanal());
        q.value(3, row->m_DistrictType);
        q.hash(3, row->GetDistrictTypeHash());
        q.getter(3, row->GetTypeName(), false);
        q.value(4, row->IsOnePerRiver());
        q.value(5, row->IsPreventsDrought());
        q.value(6, row->IsPreventsFloods());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty() && !row->m_DistrictTypeHash);
    }
}

void test_EmergencyAlliance(sqlite3* db) {
    Statement q(db, EmergencyAllianceCollectionBuilder::GetBuilderSql(), "iittttbbiTtbbbTtb");
    while (q.Step()) {
        std::unique_ptr<EmergencyAlliance> row(EmergencyAllianceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetDuration());
        q.value(2, row->m_EmergencyText);
        q.hash(2, row->m_EmergencyTextHash);
        q.value(3, row->m_EmergencyType);
        q.hash(3, row->GetEmergencyTypeHash());
        q.value(4, row->m_GoalText);
        q.hash(4, row->m_GoalTextHash);
        q.value(5, row->m_GoalTrigger);
        q.hash(5, row->GetGoalTriggerHash());
        q.value(6, row->m_InformTarget);
        q.value(7, row->IsKillFriendship());
        q.value(8, row->GetLockoutTime());
        q.value(9, row->m_MemberRequirementSet);
        q.value(10, row->m_Name);
        q.value(11, row->IsOpenBorders());
        q.value(12, row->IsRemovesWarState());
        q.value(13, row->IsShareVis());
        q.value(14, row->m_TargetRequirementSet);
        q.value(15, row->m_Trigger);
        q.hash(15, row->GetTriggerHash());
        q.value(16, row->IsWarOnTarget());
        row->SetEmergencyText(nullptr);
        q.check(row->m_EmergencyText.empty() && !row->m_EmergencyTextHash);
        row->SetEmergencyType(nullptr);
        q.check(row->m_EmergencyType.empty() && !row->m_EmergencyTypeHash);
        row->SetGoalText(nullptr);
        q.check(row->m_GoalText.empty() && !row->m_GoalTextHash);
        row->SetGoalTrigger(nullptr);
        q.check(row->m_GoalTrigger.empty() && !row->m_GoalTriggerHash);
        row->SetMemberRequirementSet(nullptr);
        q.check(!row->m_MemberRequirementSet);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetTargetRequirementSet(nullptr);
        q.check(!row->m_TargetRequirementSet);
        row->SetTrigger(nullptr);
        q.check(row->m_Trigger.empty() && !row->m_TriggerHash);
    }
}

void test_EmergencyAlliance_XP2(sqlite3* db) {
    Statement q(db, EmergencyAlliance_XP2CollectionBuilder::GetBuilderSql(), "iTbbbTT");
    while (q.Step()) {
        std::unique_ptr<EmergencyAlliance_XP2> row(EmergencyAlliance_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_EmergencyType);
        q.hash(1, row->m_EmergencyTypeHash);
        q.getter(1, row->GetTypeName(), true);
        q.value(2, row->IsHostile());
        q.value(3, row->IsNoCongress());
        q.value(4, row->m_NoTarget);
        q.value(5, row->m_UIBackgroundPrefix);
        q.value(6, row->m_UIType);
        q.hash(6, row->m_UITypeHash);
        row->SetEmergencyType(nullptr);
        q.check(!row->m_EmergencyType && !row->m_EmergencyTypeHash);
        row->SetUIBackgroundPrefix(nullptr);
        q.check(!row->m_UIBackgroundPrefix);
        row->SetUIType(nullptr);
        q.check(!row->m_UIType && !row->m_UITypeHash);
    }
}

void test_EmergencyBuff(sqlite3* db) {
    Statement q(db, EmergencyBuffCollectionBuilder::GetBuilderSql(), "iTtt");
    while (q.Step()) {
        std::unique_ptr<EmergencyBuff> row(EmergencyBuffCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Description);
        q.getter(1, row->GetDescription(), true);
        q.value(2, row->m_EmergencyType);
        q.hash(2, row->m_EmergencyTypeHash);
        q.value(3, row->m_ModifierID);
        q.hash(3, row->GetModifierIDHash());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetEmergencyType(nullptr);
        q.check(row->m_EmergencyType.empty() && !row->m_EmergencyTypeHash);
        row->SetModifierID(nullptr);
        q.check(row->m_ModifierID.empty() && !row->m_ModifierIDHash);
    }
}

void test_EmergencyGoalText(sqlite3* db) {
    Statement q(db, EmergencyGoalTextCollectionBuilder::GetBuilderSql(), "iTtTTTTT");
    while (q.Step()) {
        std::unique_ptr<EmergencyGoalText> row(EmergencyGoalTextCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetGoalDescription(), true);
        q.getter(2, row->GetTypeName(), false);
        q.getter(3, row->GetListGoal(), true);
        q.getter(4, row->GetShortGoalDescription(), true);
        q.getter(5, row->GetShortTargetGoalDescription(), true);
        q.getter(6, row->GetTargetListGoal(), true);
        q.getter(7, row->GetTentativeGoalDescription(), true);
        row->SetGoalDescription(nullptr);
        q.check(row->GetGoalDescription() == nullptr);
        row->SetGoalType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetListGoal(nullptr);
        q.check(row->GetListGoal() == nullptr);
        row->SetShortGoalDescription(nullptr);
        q.check(row->GetShortGoalDescription() == nullptr);
        row->SetShortTargetGoalDescription(nullptr);
        q.check(row->GetShortTargetGoalDescription() == nullptr);
        row->SetTargetListGoal(nullptr);
        q.check(row->GetTargetListGoal() == nullptr);
        row->SetTentativeGoalDescription(nullptr);
        q.check(row->GetTentativeGoalDescription() == nullptr);
    }
}

void test_EmergencyReward(sqlite3* db) {
    Statement q(db, EmergencyRewardCollectionBuilder::GetBuilderSql(), "ibTtbtbb");
    while (q.Step()) {
        std::unique_ptr<EmergencyReward> row(EmergencyRewardCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsBottomTier());
        q.value(2, row->m_Description);
        q.getter(2, row->GetDescription(), true);
        q.value(3, row->m_EmergencyType);
        q.hash(3, row->m_EmergencyTypeHash);
        q.value(4, row->IsFirstPlace());
        q.value(5, row->m_ModifierID);
        q.hash(5, row->m_ModifierIDHash);
        q.value(6, row->IsOnSuccess());
        q.value(7, row->IsTopTier());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetEmergencyType(nullptr);
        q.check(row->m_EmergencyType.empty() && !row->m_EmergencyTypeHash);
        row->SetModifierID(nullptr);
        q.check(row->m_ModifierID.empty() && !row->m_ModifierIDHash);
    }
}

void test_EmergencyScoreSource(sqlite3* db) {
    Statement q(db, EmergencyScoreSourceCollectionBuilder::GetBuilderSql(), "ibTtbbTbTbbTTbbbbbbiTb");
    while (q.Step()) {
        std::unique_ptr<EmergencyScoreSource> row(EmergencyScoreSourceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAttackedEnemyCity());
        q.value(2, row->m_Description);
        q.getter(2, row->GetDescription(), true);
        q.value(3, row->m_EmergencyType);
        q.hash(3, row->GetEmergencyTypeHash());
        q.value(4, row->IsFromAtWar());
        q.value(5, row->IsFromBadCO2Footprint());
        q.value(6, row->m_FromBuilding);
        q.hash(6, row->GetFromBuildingHash());
        q.value(7, row->IsFromCO2Footprint());
        q.value(8, row->m_FromDistrict);
        q.hash(8, row->GetFromDistrictHash());
        q.value(9, row->IsFromFavor());
        q.value(10, row->IsFromGold());
        q.value(11, row->m_FromGreatPerson);
        q.hash(11, row->GetFromGreatPersonHash());
        q.value(12, row->m_FromProject);
        q.hash(12, row->GetFromProjectHash());
        q.value(13, row->IsFromSacrificedUnitStrength());
        q.value(14, row->IsKilledEnemyUnit());
        q.value(15, row->IsMilitaryInEnemyTerritory());
        q.value(16, row->IsReligionAttackedEnemy());
        q.value(17, row->IsReligiousInEnemyTerritory());
        q.value(18, row->IsReligiousUnitsInEnemyTerritory());
        q.value(19, row->GetScoreAmount());
        q.value(20, row->m_ScoreSourceType);
        q.hash(20, row->m_ScoreSourceTypeHash);
        q.getter(20, row->GetTypeName(), true);
        q.value(21, row->m_SpreadReligion);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetEmergencyType(nullptr);
        q.check(row->m_EmergencyType.empty() && !row->m_EmergencyTypeHash);
        row->SetFromBuilding(nullptr);
        q.check(!row->m_FromBuilding && !row->m_FromBuildingHash);
        row->SetFromDistrict(nullptr);
        q.check(!row->m_FromDistrict && !row->m_FromDistrictHash);
        row->SetFromGreatPerson(nullptr);
        q.check(!row->m_FromGreatPerson && !row->m_FromGreatPersonHash);
        row->SetFromProject(nullptr);
        q.check(!row->m_FromProject && !row->m_FromProjectHash);
        row->SetScoreSourceType(nullptr);
        q.check(!row->m_ScoreSourceType && !row->m_ScoreSourceTypeHash);
    }
}

void test_EmergencyText(sqlite3* db) {
    Statement q(db, EmergencyTextCollectionBuilder::GetBuilderSql(), "iTTTTTTt");
    while (q.Step()) {
        std::unique_ptr<EmergencyText> row(EmergencyTextCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetDescription(), true);
        q.getter(2, row->GetDescriptionShorter(), true);
        q.getter(3, row->GetExtraEffects(), true);
        q.getter(5, row->GetExtraRewards(), true);
        q.getter(6, row->GetFlavor(), true);
        q.hash(7, row->GetTypeHash());
        q.getter(7, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        q.check(row->GetDescription() == nullptr);
        row->SetDescriptionShorter(nullptr);
        q.check(row->GetDescriptionShorter() == nullptr);
        row->SetExtraEffects(nullptr);
        q.check(row->GetExtraEffects() == nullptr);
        row->SetExtraFailureRewards(nullptr);
        row->SetExtraRewards(nullptr);
        q.check(row->GetExtraRewards() == nullptr);
        row->SetFlavor(nullptr);
        q.check(row->GetFlavor() == nullptr);
        row->SetType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_Era(sqlite3* db) {
    Statement q(db, EraCollectionBuilder::GetBuilderSql(), "iiTiTiTititITi");
    while (q.Step()) {
        std::unique_ptr<Era> row(EraCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetChronologyIndex());
        q.value(2, row->m_Description);
        q.value(3, row->GetEmbarkedUnitStrength());
        q.value(4, row->m_EraCivicBackgroundTexture);
        q.value(5, row->m_EraCivicBackgroundTextureOffsetX);
        q.value(6, row->m_EraTechBackgroundTexture);
        q.value(7, row->m_EraTechBackgroundTextureOffsetX);
        q.value(8, row->m_EraType);
        q.hash(8, row->GetEraTypeHash());
        q.getter(8, row->GetEraType(), false);
        q.value(9, row->GetGreatPersonBaseCost());
        q.value(10, row->m_Name);
        q.value(11, row->m_TechTreeLayoutMethod);
        q.value(12, row->m_WarmongerLevelDescription);
        q.getter(12, row->GetWarmongerLevelDescription(), true);
        q.value(13, row->GetWarmongerPoints());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetEraCivicBackgroundTexture(nullptr);
        q.check(!row->m_EraCivicBackgroundTexture);
        row->SetEraTechBackgroundTexture(nullptr);
        q.check(!row->m_EraTechBackgroundTexture);
        row->SetEraType(nullptr);
        q.check(row->m_EraType.empty() && !row->m_EraTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetWarmongerLevelDescription(nullptr);
        q.check(!row->m_WarmongerLevelDescription);
    }
}

void test_Era_XP1(sqlite3* db) {
    Statement q(db, Era_XP1CollectionBuilder::GetBuilderSql(), "itIIi");
    while (q.Step()) {
        std::unique_ptr<Era_XP1> row(Era_XP1CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_EraType);
        q.hash(1, row->m_EraTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetGameEraMaximumTurns());
        q.value(3, row->GetGameEraMinimumTurns());
        q.value(4, row->GetLiberatedEnvoys());
        row->SetEraType(nullptr);
        q.check(row->m_EraType.empty() && !row->m_EraTypeHash);
    }
}

void test_Era_XP2(sqlite3* db) {
    Statement q(db, Era_XP2CollectionBuilder::GetBuilderSql(), "iItiiI");
    while (q.Step()) {
        std::unique_ptr<Era_XP2> row(Era_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetEraScoreThresholdShift());
        q.value(2, row->m_EraType);
        q.hash(2, row->m_EraTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->GetGrievanceDecayRate());
        q.value(4, row->m_TensionDecayRate);
        q.value(5, row->GetTradeRouteMinimumEndTurnChange());
        row->SetEraType(nullptr);
        q.check(row->m_EraType.empty() && !row->m_EraTypeHash);
    }
}

void test_ExcludedAdjacency(sqlite3* db) {
    Statement q(db, ExcludedAdjacencyCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<ExcludedAdjacency> row(ExcludedAdjacencyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_TraitType);
        q.value(2, row->m_YieldChangeId);
        row->SetTraitType(nullptr);
        q.check(row->m_TraitType.empty());
        row->SetYieldChangeId(nullptr);
        q.check(row->m_YieldChangeId.empty());
    }
}

void test_ExcludedDistrict(sqlite3* db) {
    Statement q(db, ExcludedDistrictCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<ExcludedDistrict> row(ExcludedDistrictCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_DistrictType);
        q.value(2, row->m_TraitType);
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetTraitType(nullptr);
        q.check(row->m_TraitType.empty());
    }
}

void test_ExcludedGreatPersonClass(sqlite3* db) {
    Statement q(db, ExcludedGreatPersonClassCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<ExcludedGreatPersonClass> row(ExcludedGreatPersonClassCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GreatPersonClassType);
        q.value(2, row->m_TraitType);
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty());
        row->SetTraitType(nullptr);
        q.check(row->m_TraitType.empty());
    }
}

void test_ExclusiveAgenda(sqlite3* db) {
    Statement q(db, ExclusiveAgendaCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<ExclusiveAgenda> row(ExclusiveAgendaCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetAgendaOne(nullptr);
        row->SetAgendaTwo(nullptr);
    }
}

void test_FavoredReligion(sqlite3* db) {
    Statement q(db, FavoredReligionCollectionBuilder::GetBuilderSql(), "iTTt");
    while (q.Step()) {
        std::unique_ptr<FavoredReligion> row(FavoredReligionCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetCivilizationType(nullptr);
        row->SetLeaderType(nullptr);
        row->SetReligionType(nullptr);
    }
}

void test_Feature_AdjacentYield(sqlite3* db) {
    Statement q(db, Feature_AdjacentYieldCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Feature_AdjacentYield> row(Feature_AdjacentYieldCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_FeatureType);
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Feature_Floodplain(sqlite3* db) {
    Statement q(db, Feature_FloodplainCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<Feature_Floodplain> row(Feature_FloodplainCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_FeatureType);
        q.hash(1, row->m_FeatureTypeHash);
        q.getter(1, row->GetTypeName(), false);
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty() && !row->m_FeatureTypeHash);
    }
}

void test_Feature_Remove(sqlite3* db) {
    Statement q(db, Feature_RemoveCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Feature_Remove> row(Feature_RemoveCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_FeatureType);
        q.value(2, row->GetYield());
        q.value(3, row->m_YieldType);
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Feature_UnitMovement(sqlite3* db) {
    Statement q(db, Feature_UnitMovementCollectionBuilder::GetBuilderSql(), "ibbt");
    while (q.Step()) {
        std::unique_ptr<Feature_UnitMovement> row(Feature_UnitMovementCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(3, row->GetTypeName(), false);
        row->SetFeatureType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_Feature_XP2(sqlite3* db) {
    Statement q(db, Feature_XP2CollectionBuilder::GetBuilderSql(), "ibtbbbb");
    while (q.Step()) {
        std::unique_ptr<Feature_XP2> row(Feature_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->IsEruptable());
        q.value(2, row->m_FeatureType);
        q.hash(2, row->m_FeatureTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->IsValidDistrictPlacement());
        q.value(4, row->IsValidForReplacement());
        q.value(5, row->IsValidWonderPlacement());
        q.value(6, row->IsVolcano());
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty() && !row->m_FeatureTypeHash);
    }
}

void test_Feature_YieldChange(sqlite3* db) {
    Statement q(db, Feature_YieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Feature_YieldChange> row(Feature_YieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_FeatureType);
        q.hash(1, row->GetFeatureTypeHash());
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        q.hash(3, row->GetYieldTypeHash());
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty() && !row->m_FeatureTypeHash);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

void test_Flavor(sqlite3* db) {
    Statement q(db, FlavorCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<Flavor> row(FlavorCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetTypeName(), false);
        row->SetFlavorType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_GameSpeed_Duration(sqlite3* db) {
    Statement q(db, GameSpeed_DurationCollectionBuilder::GetBuilderSql(), "itii");
    while (q.Step()) {
        std::unique_ptr<GameSpeed_Duration> row(GameSpeed_DurationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GameSpeedScalingType);
        q.value(2, row->GetNumberOfTurnsOnStandard());
        q.value(3, row->GetNumberOfTurnsScaled());
        row->SetGameSpeedScalingType(nullptr);
        q.check(row->m_GameSpeedScalingType.empty());
    }
}

void test_GameSpeed_Scaling(sqlite3* db) {
    Statement q(db, GameSpeed_ScalingCollectionBuilder::GetBuilderSql(), "iittt");
    while (q.Step()) {
        std::unique_ptr<GameSpeed_Scaling> row(GameSpeed_ScalingCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetDefaultCostMultiplier());
        q.value(2, row->m_GameSpeedScalingType);
        q.hash(2, row->m_GameSpeedScalingTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->m_GameSpeedType);
        q.value(4, row->m_ScalingType);
        q.hash(4, row->GetScalingTypeHash());
        row->SetGameSpeedScalingType(nullptr);
        q.check(row->m_GameSpeedScalingType.empty() && !row->m_GameSpeedScalingTypeHash);
        row->SetGameSpeedType(nullptr);
        q.check(row->m_GameSpeedType.empty());
        row->SetScalingType(nullptr);
        q.check(row->m_ScalingType.empty() && !row->m_ScalingTypeHash);
    }
}

void test_GameSpeed_Turn(sqlite3* db) {
    Statement q(db, GameSpeed_TurnCollectionBuilder::GetBuilderSql(), "itii");
    while (q.Step()) {
        std::unique_ptr<GameSpeed_Turn> row(GameSpeed_TurnCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GameSpeedType);
        q.value(2, row->GetMonthIncrement());
        q.value(3, row->GetTurnsPerIncrement());
        row->SetGameSpeedType(nullptr);
        q.check(row->m_GameSpeedType.empty());
    }
}

void test_GoodyHut(sqlite3* db) {
    Statement q(db, GoodyHutCollectionBuilder::GetBuilderSql(), "ittbi");
    while (q.Step()) {
        std::unique_ptr<GoodyHut> row(GoodyHutCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GoodyHutType);
        q.hash(1, row->m_GoodyHutTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_ImprovementType);
        q.value(3, row->IsShowMoment());
        q.value(4, row->GetWeight());
        row->SetGoodyHutType(nullptr);
        q.check(row->m_GoodyHutType.empty() && !row->m_GoodyHutTypeHash);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
    }
}

void test_GoodyHutSubType(sqlite3* db) {
    Statement q(db, GoodyHutSubTypeCollectionBuilder::GetBuilderSql(), "iTbtibtbbtbibi");
    while (q.Step()) {
        std::unique_ptr<GoodyHutSubType> row(GoodyHutSubTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Description);
        q.getter(1, row->GetDescription(), true);
        q.value(2, row->IsExperience());
        q.value(3, row->m_GoodyHut);
        q.value(4, row->GetHeal());
        q.value(5, row->IsMinOneCity());
        q.value(6, row->m_ModifierID);
        q.value(7, row->IsRelic());
        q.value(8, row->IsRequiresUnit());
        q.value(9, row->m_SubTypeGoodyHut);
        q.hash(9, row->GetSubTypeGoodyHutHash());
        q.getter(9, row->GetTypeName(), false);
        q.value(10, row->IsTrader());
        q.value(11, row->GetTurn());
        q.value(12, row->IsUpgradeUnit());
        q.value(13, row->GetWeight());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetGoodyHut(nullptr);
        q.check(row->m_GoodyHut.empty());
        row->SetModifierID(nullptr);
        q.check(row->m_ModifierID.empty());
        row->SetSubTypeGoodyHut(nullptr);
        q.check(row->m_SubTypeGoodyHut.empty() && !row->m_SubTypeGoodyHutHash);
    }
}

void test_GoodyHutSubType_XP2(sqlite3* db) {
    Statement q(db, GoodyHutSubType_XP2CollectionBuilder::GetBuilderSql(), "ibbt");
    while (q.Step()) {
        std::unique_ptr<GoodyHutSubType_XP2> row(GoodyHutSubType_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->IsCityState());
        q.value(2, row->IsStrategicResources());
        q.value(3, row->m_SubTypeGoodyHut);
        q.hash(3, row->m_SubTypeGoodyHutHash);
        q.getter(3, row->GetTypeName(), false);
        row->SetSubTypeGoodyHut(nullptr);
        q.check(row->m_SubTypeGoodyHut.empty() && !row->m_SubTypeGoodyHutHash);
    }
}

void test_Gossip(sqlite3* db) {
    Statement q(db, GossipCollectionBuilder::GetBuilderSql(), "iTibtTiti");
    while (q.Step()) {
        std::unique_ptr<Gossip> row(GossipCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetDescription(), true);
        q.value(2, row->GetErasUntilObsolete());
        q.value(3, row->IsFilter());
        q.hash(4, row->GetGossipTypeHash());
        q.getter(4, row->GetTypeName(), false);
        q.value(6, row->GetLevelRequired());
        q.value(8, row->GetVisibilityLevel());
        row->SetDescription(nullptr);
        q.check(row->GetDescription() == nullptr);
        row->SetGossipType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetGroupType(nullptr);
        row->SetMessage(nullptr);
    }
}

void test_GovernmentBonusName(sqlite3* db) {
    Statement q(db, GovernmentBonusNameCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<GovernmentBonusName> row(GovernmentBonusNameCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_GovernmentBonusType);
        q.hash(1, row->m_GovernmentBonusTypeHash);
        q.getter(1, row->GetTypeName(), false);
        row->SetGovernmentBonusType(nullptr);
        q.check(row->m_GovernmentBonusType.empty() && !row->m_GovernmentBonusTypeHash);
    }
}

void test_GovernmentSlot(sqlite3* db) {
    Statement q(db, GovernmentSlotCollectionBuilder::GetBuilderSql(), "ibtt");
    while (q.Step()) {
        std::unique_ptr<GovernmentSlot> row(GovernmentSlotCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAllowsAnyPolicy());
        q.value(2, row->m_GovernmentSlotType);
        q.hash(2, row->m_GovernmentSlotTypeHash);
        q.value(3, row->m_Name);
        q.getter(3, row->GetName(), false);
        row->SetGovernmentSlotType(nullptr);
        q.check(row->m_GovernmentSlotType.empty() && !row->m_GovernmentSlotTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_GovernmentTier(sqlite3* db) {
    Statement q(db, GovernmentTierCollectionBuilder::GetBuilderSql(), "iit");
    while (q.Step()) {
        std::unique_ptr<GovernmentTier> row(GovernmentTierCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetSorting());
        q.value(2, row->m_TierType);
        q.hash(2, row->GetTierTypeHash());
        q.getter(2, row->GetTypeName(), false);
        row->SetTierType(nullptr);
        q.check(row->m_TierType.empty() && !row->m_TierTypeHash);
    }
}

void test_Government_SlotCount(sqlite3* db) {
    Statement q(db, Government_SlotCountCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<Government_SlotCount> row(Government_SlotCountCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GovernmentSlotType);
        q.value(2, row->m_GovernmentType);
        q.hash(2, row->m_GovernmentTypeHash);
        q.value(3, row->GetNumSlots());
        row->SetGovernmentSlotType(nullptr);
        q.check(row->m_GovernmentSlotType.empty());
        row->SetGovernmentType(nullptr);
        q.check(row->m_GovernmentType.empty() && !row->m_GovernmentTypeHash);
    }
}

void test_Government_XP2(sqlite3* db) {
    Statement q(db, Government_XP2CollectionBuilder::GetBuilderSql(), "iit");
    while (q.Step()) {
        std::unique_ptr<Government_XP2> row(Government_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetFavor());
        q.value(2, row->m_GovernmentType);
        q.hash(2, row->m_GovernmentTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetGovernmentType(nullptr);
        q.check(row->m_GovernmentType.empty() && !row->m_GovernmentTypeHash);
    }
}

void test_GovernorModifiers(sqlite3* db) {
    Statement q(db, GovernorModifiersCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<GovernorModifiers> row(GovernorModifiersCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetGovernorType(nullptr);
        row->SetModifierId(nullptr);
    }
}

void test_GovernorPromotion(sqlite3* db) {
    Statement q(db, GovernorPromotionCollectionBuilder::GetBuilderSql(), "ibittit");
    while (q.Step()) {
        std::unique_ptr<GovernorPromotion> row(GovernorPromotionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsBaseAbility());
        q.value(2, row->m_Column);
        q.value(3, row->m_Description);
        q.value(4, row->m_GovernorPromotionType);
        q.hash(4, row->GetGovernorPromotionTypeHash());
        q.getter(4, row->GetGovernorPromotionType(), false);
        q.value(5, row->GetLevel());
        q.value(6, row->m_Name);
        q.getter(6, row->GetName(), false);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetGovernorPromotionType(nullptr);
        q.check(row->m_GovernorPromotionType.empty() && !row->m_GovernorPromotionTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_GovernorPromotionCondition(sqlite3* db) {
    Statement q(db, GovernorPromotionConditionCollectionBuilder::GetBuilderSql(), "iTtb");
    while (q.Step()) {
        std::unique_ptr<GovernorPromotionCondition> row(GovernorPromotionConditionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_EarliestGameEra);
        q.value(2, row->m_GovernorPromotionType);
        q.hash(2, row->GetGovernorPromotionTypeHash());
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->m_HiddenWithoutPrereqs);
        row->SetEarliestGameEra(nullptr);
        q.check(!row->m_EarliestGameEra);
        row->SetGovernorPromotionType(nullptr);
        q.check(row->m_GovernorPromotionType.empty() && !row->m_GovernorPromotionTypeHash);
    }
}

void test_GovernorPromotionModifier(sqlite3* db) {
    Statement q(db, GovernorPromotionModifierCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<GovernorPromotionModifier> row(GovernorPromotionModifierCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GovernorPromotionType);
        q.value(2, row->m_ModifierId);
        row->SetGovernorPromotionType(nullptr);
        q.check(row->m_GovernorPromotionType.empty());
        row->SetModifierId(nullptr);
        q.check(row->m_ModifierId.empty());
    }
}

void test_GovernorPromotionPrereq(sqlite3* db) {
    Statement q(db, GovernorPromotionPrereqCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<GovernorPromotionPrereq> row(GovernorPromotionPrereqCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetGovernorPromotionType(nullptr);
        row->SetPrereqGovernorPromotion(nullptr);
    }
}

void test_GovernorPromotionSet(sqlite3* db) {
    Statement q(db, GovernorPromotionSetCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<GovernorPromotionSet> row(GovernorPromotionSetCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetGovernorPromotion(nullptr);
        row->SetGovernorType(nullptr);
    }
}

void test_GovernorReplace(sqlite3* db) {
    Statement q(db, GovernorReplaceCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<GovernorReplace> row(GovernorReplaceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ReplacesGovernorType);
        q.value(2, row->m_UniqueGovernorType);
        row->SetReplacesGovernorType(nullptr);
        q.check(row->m_ReplacesGovernorType.empty());
        row->SetUniqueGovernorType(nullptr);
        q.check(row->m_UniqueGovernorType.empty());
    }
}

void test_Governor_XP2(sqlite3* db) {
    Statement q(db, Governor_XP2CollectionBuilder::GetBuilderSql(), "ibt");
    while (q.Step()) {
        std::unique_ptr<Governor_XP2> row(Governor_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->IsAssignToMajor());
        q.value(2, row->m_GovernorType);
        q.hash(2, row->m_GovernorTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetGovernorType(nullptr);
        q.check(row->m_GovernorType.empty() && !row->m_GovernorTypeHash);
    }
}

void test_GreatPersonClass(sqlite3* db) {
    Statement q(db, GreatPersonClassCollectionBuilder::GetBuilderSql(), "itbtbttItTt");
    while (q.Step()) {
        std::unique_ptr<GreatPersonClass> row(GreatPersonClassCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ActionIcon);
        q.value(2, row->IsAvailableInTimeline());
        q.value(3, row->m_DistrictType);
        q.value(4, row->IsGenerateDuplicateIndividuals());
        q.value(5, row->m_GreatPersonClassType);
        q.hash(5, row->GetGreatPersonClassTypeHash());
        q.value(6, row->m_IconString);
        q.getter(6, row->GetIconString(), false);
        q.value(7, row->GetMaxPlayerInstances());
        q.value(8, row->m_Name);
        q.value(9, row->m_PseudoYieldType);
        q.value(10, row->m_UnitType);
        q.hash(10, row->GetUnitTypeHash());
        row->SetActionIcon(nullptr);
        q.check(row->m_ActionIcon.empty());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty());
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty() && !row->m_GreatPersonClassTypeHash);
        row->SetIconString(nullptr);
        q.check(row->m_IconString.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetPseudoYieldType(nullptr);
        q.check(!row->m_PseudoYieldType);
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty() && !row->m_UnitTypeHash);
    }
}

void test_GreatPersonIndividual(sqlite3* db) {
    Statement q(db, GreatPersonIndividualCollectionBuilder::GetBuilderSql(), "iiTbTbbbTbTIbIbbITTTTbbTbbbbbTbbITTttttt");
    while (q.Step()) {
        std::unique_ptr<GreatPersonIndividual> row(GreatPersonIndividualCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetActionCharges());
        q.value(2, row->m_ActionEffectTextOverride);
        q.hash(2, row->m_ActionEffectTextOverrideHash);
        q.value(3, row->m_ActionEffectTileHighlighting);
        q.value(4, row->m_ActionNameTextOverride);
        q.hash(4, row->m_ActionNameTextOverrideHash);
        q.value(5, row->IsActionRequiresAdjacentBarbarianUnit());
        q.value(6, row->IsActionRequiresAdjacentMountain());
        q.value(7, row->IsActionRequiresAdjacentOwnedTile());
        q.value(8, row->m_ActionRequiresCityGreatWorkObjectType);
        q.hash(8, row->m_ActionRequiresCityGreatWorkObjectTypeHash);
        q.value(9, row->IsActionRequiresCityStateTerritory());
        q.value(10, row->m_ActionRequiresCompletedDistrictType);
        q.hash(10, row->m_ActionRequiresCompletedDistrictTypeHash);
        q.value(11, row->GetActionRequiresEnemyMilitaryUnitWithinXTiles());
        q.value(12, row->IsActionRequiresEnemyTerritory());
        q.value(13, row->GetActionRequiresGoldCost());
        q.value(14, row->IsActionRequiresIncompleteSpaceRaceProject());
        q.value(15, row->IsActionRequiresIncompleteWonder());
        q.value(16, row->GetActionRequiresLandMilitaryUnitWithinXTiles());
        q.value(17, row->m_ActionRequiresMilitaryUnitDomain);
        q.hash(17, row->GetActionRequiresMilitaryUnitDomainHash());
        q.value(18, row->m_ActionRequiresMissingBuildingType);
        q.hash(18, row->m_ActionRequiresMissingBuildingTypeHash);
        q.value(19, row->m_ActionRequiresNearbyUnitWithTagA);
        q.value(20, row->m_ActionRequiresNearbyUnitWithTagB);
        q.value(21, row->IsActionRequiresNoMilitaryUnit());
        q.value(22, row->IsActionRequiresNonHostileTerritory());
        q.value(23, row->m_ActionRequiresOnOrAdjacentFeatureType);
        q.hash(23, row->m_ActionRequiresOnOrAdjacentFeatureTypeHash);
        q.value(24, row->IsActionRequiresOnOrAdjacentNaturalWonder());
        q.value(25, row->IsActionRequiresOwnedTile());
        q.value(26, row->IsActionRequiresPlayerRelicSlot());
        q.value(27, row->IsActionRequiresSuzerainTerritory());
        q.value(28, row->IsActionRequiresUnitCanGainExperience());
        q.value(29, row->m_ActionRequiresUnitMilitaryFormation);
        q.hash(29, row->GetActionRequiresUnitMilitaryFormationHash());
        q.value(30, row->IsActionRequiresUnownedTile());
        q.value(31, row->IsActionRequiresVisibleLuxury());
        q.value(32, row->GetAreaHighlightRadius());
        q.value(33, row->m_BirthEffectTextOverride);
        q.hash(33, row->m_BirthEffectTextOverrideHash);
        q.getter(33, row->GetBirthEffectTextOverride(), true);
        q.value(34, row->m_BirthNameTextOverride);
        q.hash(34, row->m_BirthNameTextOverrideHash);
        q.getter(34, row->GetBirthNameTextOverride(), true);
        q.value(35, row->m_EraType);
        q.value(36, row->m_Gender);
        q.hash(36, row->m_GenderHash);
        q.value(37, row->m_GreatPersonClassType);
        q.getter(37, row->GetGreatPersonClassType(), false);
        q.value(38, row->m_GreatPersonIndividualType);
        q.hash(38, row->GetGreatPersonIndividualTypeHash());
        q.value(39, row->m_Name);
        row->SetActionEffectTextOverride(nullptr);
        q.check(!row->m_ActionEffectTextOverride && !row->m_ActionEffectTextOverrideHash);
        row->SetActionNameTextOverride(nullptr);
        q.check(!row->m_ActionNameTextOverride && !row->m_ActionNameTextOverrideHash);
        row->SetActionRequiresCityGreatWorkObjectType(nullptr);
        q.check(!row->m_ActionRequiresCityGreatWorkObjectType && !row->m_ActionRequiresCityGreatWorkObjectTypeHash);
        row->SetActionRequiresCompletedDistrictType(nullptr);
        q.check(!row->m_ActionRequiresCompletedDistrictType && !row->m_ActionRequiresCompletedDistrictTypeHash);
        row->SetActionRequiresMilitaryUnitDomain(nullptr);
        q.check(!row->m_ActionRequiresMilitaryUnitDomain && !row->m_ActionRequiresMilitaryUnitDomainHash);
        row->SetActionRequiresMissingBuildingType(nullptr);
        q.check(!row->m_ActionRequiresMissingBuildingType && !row->m_ActionRequiresMissingBuildingTypeHash);
        row->SetActionRequiresNearbyUnitWithTagA(nullptr);
        q.check(!row->m_ActionRequiresNearbyUnitWithTagA);
        row->SetActionRequiresNearbyUnitWithTagB(nullptr);
        q.check(!row->m_ActionRequiresNearbyUnitWithTagB);
        row->SetActionRequiresOnOrAdjacentFeatureType(nullptr);
        q.check(!row->m_ActionRequiresOnOrAdjacentFeatureType && !row->m_ActionRequiresOnOrAdjacentFeatureTypeHash);
        row->SetActionRequiresUnitMilitaryFormation(nullptr);
        q.check(!row->m_ActionRequiresUnitMilitaryFormation && !row->m_ActionRequiresUnitMilitaryFormationHash);
        row->SetBirthEffectTextOverride(nullptr);
        q.check(!row->m_BirthEffectTextOverride && !row->m_BirthEffectTextOverrideHash);
        row->SetBirthNameTextOverride(nullptr);
        q.check(!row->m_BirthNameTextOverride && !row->m_BirthNameTextOverrideHash);
        row->SetEraType(nullptr);
        q.check(row->m_EraType.empty());
        row->SetGender(nullptr);
        q.check(row->m_Gender.empty() && !row->m_GenderHash);
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty());
        row->SetGreatPersonIndividualType(nullptr);
        q.check(row->m_GreatPersonIndividualType.empty() && !row->m_GreatPersonIndividualTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_GreatWork(sqlite3* db) {
    Statement q(db, GreatWorkCollectionBuilder::GetBuilderSql(), "iTTTttTtTi");
    while (q.Step()) {
        std::unique_ptr<GreatWork> row(GreatWorkCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Audio);
        q.value(2, row->m_EraType);
        q.value(3, row->m_GreatPersonIndividualType);
        q.value(4, row->m_GreatWorkObjectType);
        q.hash(4, row->GetGreatWorkObjectTypeHash());
        q.value(5, row->m_GreatWorkType);
        q.hash(5, row->GetGreatWorkTypeHash());
        q.getter(5, row->GetGreatWorkType(), false);
        q.value(6, row->m_Image);
        q.value(7, row->m_Name);
        q.value(8, row->m_Quote);
        q.value(9, row->GetTourism());
        row->SetAudio(nullptr);
        q.check(!row->m_Audio);
        row->SetEraType(nullptr);
        q.check(!row->m_EraType);
        row->SetGreatPersonIndividualType(nullptr);
        q.check(!row->m_GreatPersonIndividualType);
        row->SetGreatWorkObjectType(nullptr);
        q.check(row->m_GreatWorkObjectType.empty() && !row->m_GreatWorkObjectTypeHash);
        row->SetGreatWorkType(nullptr);
        q.check(row->m_GreatWorkType.empty() && !row->m_GreatWorkTypeHash);
        row->SetImage(nullptr);
        q.check(!row->m_Image);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetQuote(nullptr);
        q.check(!row->m_Quote);
    }
}

void test_GreatWorkModifier(sqlite3* db) {
    Statement q(db, GreatWorkModifierCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<GreatWorkModifier> row(GreatWorkModifierCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetGreatWorkType(nullptr);
        row->SetModifierID(nullptr);
    }
}

void test_GreatWorkObjectType(sqlite3* db) {
    Statement q(db, GreatWorkObjectTypeCollectionBuilder::GetBuilderSql(), "itttti");
    while (q.Step()) {
        std::unique_ptr<GreatWorkObjectType> row(GreatWorkObjectTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GreatWorkObjectType);
        q.hash(1, row->GetGreatWorkObjectTypeHash());
        q.value(2, row->m_IconString);
        q.value(3, row->m_Name);
        q.value(4, row->m_PseudoYieldType);
        q.value(5, row->m_Value);
        row->SetGreatWorkObjectType(nullptr);
        q.check(row->m_GreatWorkObjectType.empty() && !row->m_GreatWorkObjectTypeHash);
        row->SetIconString(nullptr);
        q.check(row->m_IconString.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetPseudoYieldType(nullptr);
        q.check(row->m_PseudoYieldType.empty());
    }
}

void test_GreatWorkSlotType(sqlite3* db) {
    Statement q(db, GreatWorkSlotTypeCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<GreatWorkSlotType> row(GreatWorkSlotTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GreatWorkSlotType);
        q.hash(1, row->m_GreatWorkSlotTypeHash);
        q.getter(1, row->GetTypeName(), false);
        row->SetGreatWorkSlotType(nullptr);
        q.check(row->m_GreatWorkSlotType.empty() && !row->m_GreatWorkSlotTypeHash);
    }
}

void test_GreatWork_ImprovementType(sqlite3* db) {
    Statement q(db, GreatWork_ImprovementTypeCollectionBuilder::GetBuilderSql(), "itTT");
    while (q.Step()) {
        std::unique_ptr<GreatWork_ImprovementType> row(GreatWork_ImprovementTypeCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetTypeName(), false);
        q.hash(3, row->GetResourceTypeHash());
        row->SetGreatWorkType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetImprovementType(nullptr);
        row->SetResourceType(nullptr);
    }
}

void test_GreatWork_MODE(sqlite3* db) {
    Statement q(db, GreatWork_MODECollectionBuilder::GetBuilderSql(), "itT");
    while (q.Step()) {
        std::unique_ptr<GreatWork_MODE> row(GreatWork_MODECollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_GreatWorkType);
        q.hash(1, row->m_GreatWorkTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_RequiredGovernor);
        q.hash(2, row->GetRequiredGovernorHash());
        row->SetGreatWorkType(nullptr);
        q.check(row->m_GreatWorkType.empty() && !row->m_GreatWorkTypeHash);
        row->SetRequiredGovernor(nullptr);
        q.check(!row->m_RequiredGovernor && !row->m_RequiredGovernorHash);
    }
}

void test_GreatWork_ValidSubType(sqlite3* db) {
    Statement q(db, GreatWork_ValidSubTypeCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<GreatWork_ValidSubType> row(GreatWork_ValidSubTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GreatWorkObjectType);
        q.hash(1, row->GetGreatWorkObjectTypeHash());
        q.value(2, row->m_GreatWorkSlotType);
        q.hash(2, row->GetGreatWorkSlotTypeHash());
        row->SetGreatWorkObjectType(nullptr);
        q.check(row->m_GreatWorkObjectType.empty() && !row->m_GreatWorkObjectTypeHash);
        row->SetGreatWorkSlotType(nullptr);
        q.check(row->m_GreatWorkSlotType.empty() && !row->m_GreatWorkSlotTypeHash);
    }
}

void test_GreatWork_YieldChange(sqlite3* db) {
    Statement q(db, GreatWork_YieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<GreatWork_YieldChange> row(GreatWork_YieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GreatWorkType);
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        row->SetGreatWorkType(nullptr);
        q.check(row->m_GreatWorkType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Happiness(sqlite3* db) {
    Statement q(db, HappinessCollectionBuilder::GetBuilderSql(), "iFtIItFi");
    while (q.Step()) {
        std::unique_ptr<Happiness> row(HappinessCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetGrowthModifier());
        q.value(2, row->m_HappinessType);
        q.hash(2, row->m_HappinessTypeHash);
        q.getter(2, row->GetHappinessType(), false);
        q.value(3, row->GetMaximumAmenityScore());
        q.value(4, row->GetMinimumAmenityScore());
        q.value(5, row->m_Name);
        q.getter(5, row->GetName(), false);
        q.value(6, row->GetNonFoodYieldModifier());
        q.value(7, row->m_RebellionPoints);
        row->SetHappinessType(nullptr);
        q.check(row->m_HappinessType.empty() && !row->m_HappinessTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_Happiness_XP1(sqlite3* db) {
    Statement q(db, Happiness_XP1CollectionBuilder::GetBuilderSql(), "iti");
    while (q.Step()) {
        std::unique_ptr<Happiness_XP1> row(Happiness_XP1CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_HappinessType);
        q.hash(1, row->m_HappinessTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetIdentityPerTurnChange());
        row->SetHappinessType(nullptr);
        q.check(row->m_HappinessType.empty() && !row->m_HappinessTypeHash);
    }
}

void test_HeroClass(sqlite3* db) {
    Statement q(db, HeroClassCollectionBuilder::GetBuilderSql(), "iTttTTttt");
    while (q.Step()) {
        std::unique_ptr<HeroClass> row(HeroClassCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetArtifactGreatWorkTypeHash());
        q.getter(1, row->GetArtifactGreatWorkType(), true);
        q.hash(2, row->GetCreationProjectTypeHash());
        q.hash(5, row->GetEpicGreatWorkTypeHash());
        q.getter(5, row->GetEpicGreatWorkType(), true);
        q.getter(6, row->GetTypeName(), false);
        q.getter(7, row->GetName(), false);
        q.hash(8, row->GetUnitTypeHash());
        row->SetArtifactGreatWorkType(nullptr);
        q.check(row->GetArtifactGreatWorkType() == nullptr);
        row->SetCreationProjectType(nullptr);
        row->SetDescription(nullptr);
        row->SetDiscoveryMinEraType(nullptr);
        row->SetEpicGreatWorkType(nullptr);
        q.check(row->GetEpicGreatWorkType() == nullptr);
        row->SetHeroClassType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetName(nullptr);
        q.check(row->GetName()[0] == 0);
        row->SetUnitType(nullptr);
    }
}

void test_HeroClassProgression(sqlite3* db) {
    Statement q(db, HeroClassProgressionCollectionBuilder::GetBuilderSql(), "iIIttI");
    while (q.Step()) {
        std::unique_ptr<HeroClassProgression> row(HeroClassProgressionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetAbilityCharges());
        q.value(2, row->GetCombatStrength());
        q.hash(3, row->GetEraTypeHash());
        q.hash(4, row->GetHeroClassTypeHash());
        q.value(5, row->GetRangedCombatStrength());
        row->SetEraType(nullptr);
        row->SetHeroClassType(nullptr);
    }
}

void test_HeroClassUnitCommand(sqlite3* db) {
    Statement q(db, HeroClassUnitCommandCollectionBuilder::GetBuilderSql(), "itBt");
    while (q.Step()) {
        std::unique_ptr<HeroClassUnitCommand> row(HeroClassUnitCommandCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(2, row->IsPassive());
        q.hash(3, row->GetUnitCommandTypeHash());
        row->SetHeroClassType(nullptr);
        row->SetUnitCommandType(nullptr);
    }
}

void test_Improvement(sqlite3* db) {
    Statement q(db, ImprovementCollectionBuilder::GetBuilderSql(), "ibbiibbbbbbbiTitbbbIiitTtIitbbbitTTibbbbibIiTiibTi");
    while (q.Step()) {
        std::unique_ptr<Improvement> row(ImprovementCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAdjacentSeaResource());
        q.value(2, row->IsAdjacentToLand());
        q.value(3, row->m_AirSlots);
        q.value(4, row->m_Appeal);
        q.value(5, row->m_BarbarianCamp);
        q.value(6, row->IsBuildable());
        q.value(7, row->IsBuildInLine());
        q.value(8, row->IsBuildOnFrontier());
        q.value(9, row->IsCanBuildOutsideTerritory());
        q.value(10, row->IsCapturable());
        q.value(11, row->IsCoast());
        q.value(12, row->GetDefenseModifier());
        q.value(13, row->m_Description);
        q.value(14, row->m_DispersalGold);
        q.value(15, row->m_Domain);
        q.hash(15, row->GetDomainHash());
        q.value(16, row->IsEnforceTerrain());
        q.value(17, row->m_Goody);
        q.value(18, row->IsGoodyNotify());
        q.value(19, row->m_GoodyRange);
        q.value(20, row->GetGrantFortification());
        q.value(21, row->m_Housing);
        q.value(22, row->m_Icon);
        q.value(23, row->m_ImprovementOnRemove);
        q.hash(23, row->m_ImprovementOnRemoveHash);
        q.value(24, row->m_ImprovementType);
        q.hash(24, row->GetImprovementTypeHash());
        q.value(25, row->GetMinimumAppeal());
        q.value(26, row->GetMovementChange());
        q.value(27, row->m_Name);
        q.value(28, row->IsNoAdjacentSpecialtyDistrict());
        q.value(29, row->IsOnePerCity());
        q.value(30, row->IsOnlyOpenBorders());
        q.value(31, row->GetPlunderAmount());
        q.value(32, row->m_PlunderType);
        q.hash(32, row->GetPlunderTypeHash());
        q.value(33, row->m_PrereqCivic);
        q.value(34, row->m_PrereqTech);
        q.value(35, row->GetReligiousUnitHealRate());
        q.value(36, row->m_Removable);
        q.value(37, row->m_RemoveOnEntry);
        q.value(38, row->IsRequiresAdjacentBonusOrLuxury());
        q.value(39, row->IsRequiresAdjacentLuxury());
        q.value(40, row->GetRequiresRiver());
        q.value(41, row->IsSameAdjacentValid());
        q.value(42, row->m_TilesPerGoody);
        q.value(43, row->m_TilesRequired);
        q.value(44, row->m_TraitType);
        q.value(45, row->GetValidAdjacentTerrainAmount());
        q.value(46, row->GetWeaponSlots());
        q.value(47, row->IsWorkable());
        q.value(48, row->m_YieldFromAppeal);
        q.hash(48, row->GetYieldFromAppealHash());
        q.value(49, row->GetYieldFromAppealPercent());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetDomain(nullptr);
        q.check(row->m_Domain.empty() && !row->m_DomainHash);
        row->SetIcon(nullptr);
        q.check(row->m_Icon.empty());
        row->SetImprovementOnRemove(nullptr);
        q.check(!row->m_ImprovementOnRemove && !row->m_ImprovementOnRemoveHash);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty() && !row->m_ImprovementTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetPlunderType(nullptr);
        q.check(row->m_PlunderType.empty() && !row->m_PlunderTypeHash);
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetTraitType(nullptr);
        q.check(!row->m_TraitType);
        row->SetYieldFromAppeal(nullptr);
        q.check(!row->m_YieldFromAppeal && !row->m_YieldFromAppealHash);
    }
}

void test_Improvement_Adjacency(sqlite3* db) {
    Statement q(db, Improvement_AdjacencyCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Improvement_Adjacency> row(Improvement_AdjacencyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.value(2, row->m_YieldChangeId);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetYieldChangeId(nullptr);
        q.check(row->m_YieldChangeId.empty());
    }
}

void test_Improvement_BonusYieldChange(sqlite3* db) {
    Statement q(db, Improvement_BonusYieldChangeCollectionBuilder::GetBuilderSql(), "iiitTTt");
    while (q.Step()) {
        std::unique_ptr<Improvement_BonusYieldChange> row(Improvement_BonusYieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetBonusYieldChange());
        q.value(2, row->m_Id);
        q.value(3, row->m_ImprovementType);
        q.value(4, row->m_PrereqCivic);
        q.value(5, row->m_PrereqTech);
        q.value(6, row->m_YieldType);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Improvement_InvalidAdjacentFeature(sqlite3* db) {
    Statement q(db, Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Improvement_InvalidAdjacentFeature> row(Improvement_InvalidAdjacentFeatureCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_FeatureType);
        q.value(2, row->m_ImprovementType);
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty());
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
    }
}

void test_Improvement_MODE(sqlite3* db) {
    Statement q(db, Improvement_MODECollectionBuilder::GetBuilderSql(), "ibtb");
    while (q.Step()) {
        std::unique_ptr<Improvement_MODE> row(Improvement_MODECollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->IsCorporation());
        q.value(2, row->m_ImprovementType);
        q.hash(2, row->m_ImprovementTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->IsIndustry());
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty() && !row->m_ImprovementTypeHash);
    }
}

void test_Improvement_Tourism(sqlite3* db) {
    Statement q(db, Improvement_TourismCollectionBuilder::GetBuilderSql(), "itTTit");
    while (q.Step()) {
        std::unique_ptr<Improvement_Tourism> row(Improvement_TourismCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.hash(1, row->m_ImprovementTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_PrereqCivic);
        q.value(3, row->m_PrereqTech);
        q.value(4, row->GetScalingFactor());
        q.value(5, row->m_TourismSource);
        q.hash(5, row->GetTourismSourceHash());
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty() && !row->m_ImprovementTypeHash);
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetTourismSource(nullptr);
        q.check(row->m_TourismSource.empty() && !row->m_TourismSourceHash);
    }
}

void test_Improvement_ValidAdjacentResource(sqlite3* db) {
    Statement q(db, Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Improvement_ValidAdjacentResource> row(Improvement_ValidAdjacentResourceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.value(2, row->m_ResourceType);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty());
    }
}

void test_Improvement_ValidAdjacentTerrain(sqlite3* db) {
    Statement q(db, Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Improvement_ValidAdjacentTerrain> row(Improvement_ValidAdjacentTerrainCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.value(2, row->m_TerrainType);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetTerrainType(nullptr);
        q.check(row->m_TerrainType.empty());
    }
}

void test_Improvement_ValidBuildUnit(sqlite3* db) {
    Statement q(db, Improvement_ValidBuildUnitCollectionBuilder::GetBuilderSql(), "ibttb");
    while (q.Step()) {
        std::unique_ptr<Improvement_ValidBuildUnit> row(Improvement_ValidBuildUnitCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsConsumesCharge());
        q.value(2, row->m_ImprovementType);
        q.value(3, row->m_UnitType);
        q.value(4, row->IsValidRepairOnly());
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty());
    }
}

void test_Improvement_ValidFeature(sqlite3* db) {
    Statement q(db, Improvement_ValidFeatureCollectionBuilder::GetBuilderSql(), "ittTT");
    while (q.Step()) {
        std::unique_ptr<Improvement_ValidFeature> row(Improvement_ValidFeatureCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_FeatureType);
        q.value(2, row->m_ImprovementType);
        q.value(3, row->m_PrereqCivic);
        q.value(4, row->m_PrereqTech);
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty());
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
    }
}

void test_Improvement_ValidResource(sqlite3* db) {
    Statement q(db, Improvement_ValidResourceCollectionBuilder::GetBuilderSql(), "itbt");
    while (q.Step()) {
        std::unique_ptr<Improvement_ValidResource> row(Improvement_ValidResourceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.value(2, row->IsMustRemoveFeature());
        q.value(3, row->m_ResourceType);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty());
    }
}

void test_Improvement_ValidTerrain(sqlite3* db) {
    Statement q(db, Improvement_ValidTerrainCollectionBuilder::GetBuilderSql(), "itTTt");
    while (q.Step()) {
        std::unique_ptr<Improvement_ValidTerrain> row(Improvement_ValidTerrainCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.value(2, row->m_PrereqCivic);
        q.value(3, row->m_PrereqTech);
        q.value(4, row->m_TerrainType);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetTerrainType(nullptr);
        q.check(row->m_TerrainType.empty());
    }
}

void test_Improvement_YieldChange(sqlite3* db) {
    Statement q(db, Improvement_YieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Improvement_YieldChange> row(Improvement_YieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Improvement_YieldsOutsideTerritory(sqlite3* db) {
    Statement q(db, Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<Improvement_YieldsOutsideTerritory> row(Improvement_YieldsOutsideTerritoryCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.hash(1, row->GetImprovementTypeHash());
        q.getter(1, row->GetTypeName(), false);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty() && !row->m_ImprovementTypeHash);
    }
}

void test_Kind(sqlite3* db) {
    Statement q(db, KindCollectionBuilder::GetBuilderSql(), "iit");
    while (q.Step()) {
        std::unique_ptr<Kind> row(KindCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetKind(nullptr);
    }
}

void test_Leader(sqlite3* db) {
    Statement q(db, LeaderCollectionBuilder::GetBuilderSql(), "iTbttTiit");
    while (q.Step()) {
        std::unique_ptr<Leader> row(LeaderCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_InheritFrom);
        q.value(2, row->IsIsBarbarianLeader());
        q.value(3, row->m_LeaderType);
        q.hash(3, row->GetLeaderTypeHash());
        q.value(4, row->m_Name);
        q.value(5, row->m_OperationList);
        q.getter(5, row->GetOperationList(), true);
        q.value(6, row->m_SameSexPercentage);
        q.value(7, row->m_SceneLayers);
        q.value(8, row->m_Sex);
        row->SetInheritFrom(nullptr);
        q.check(!row->m_InheritFrom);
        row->SetLeaderType(nullptr);
        q.check(row->m_LeaderType.empty() && !row->m_LeaderTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetOperationList(nullptr);
        q.check(!row->m_OperationList);
        row->SetSex(nullptr);
        q.check(row->m_Sex.empty());
    }
}

void test_LeaderTrait(sqlite3* db) {
    Statement q(db, LeaderTraitCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<LeaderTrait> row(LeaderTraitCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetLeaderType(nullptr);
        row->SetTraitType(nullptr);
    }
}

void test_Leader_XP2(sqlite3* db) {
    Statement q(db, Leader_XP2CollectionBuilder::GetBuilderSql(), "itTb");
    while (q.Step()) {
        std::unique_ptr<Leader_XP2> row(Leader_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_LeaderType);
        q.hash(1, row->m_LeaderTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_MinorCivBonusType);
        q.value(3, row->m_OceanStart);
        row->SetLeaderType(nullptr);
        q.check(row->m_LeaderType.empty() && !row->m_LeaderTypeHash);
        row->SetMinorCivBonusType(nullptr);
        q.check(!row->m_MinorCivBonusType);
    }
}

void test_LoyaltyLevel(sqlite3* db) {
    Statement q(db, LoyaltyLevelCollectionBuilder::GetBuilderSql(), "iTfftiitf");
    while (q.Step()) {
        std::unique_ptr<LoyaltyLevel> row(LoyaltyLevelCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_Description);
        q.value(2, row->GetGrowthChange());
        q.value(3, row->m_IdentityChange);
        q.value(4, row->m_LoyaltyLevelType);
        q.hash(4, row->m_LoyaltyLevelTypeHash);
        q.getter(4, row->GetTypeName(), false);
        q.value(5, row->GetLoyaltyMax());
        q.value(6, row->GetLoyaltyMin());
        q.value(7, row->m_Name);
        q.value(8, row->GetYieldChange());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetLoyaltyLevelType(nullptr);
        q.check(row->m_LoyaltyLevelType.empty() && !row->m_LoyaltyLevelTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_MajorStartingUnit(sqlite3* db) {
    Statement q(db, MajorStartingUnitCollectionBuilder::GetBuilderSql(), "ibfttTbbit");
    while (q.Step()) {
        std::unique_ptr<MajorStartingUnit> row(MajorStartingUnitCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAiOnly());
        q.value(2, row->GetDifficultyDelta());
        q.value(3, row->m_District);
        q.hash(3, row->GetDistrictHash());
        q.value(4, row->m_Era);
        q.value(5, row->m_MinDifficulty);
        q.value(6, row->IsNotStartTile());
        q.value(7, row->IsOnDistrictCreated());
        q.value(8, row->GetQuantity());
        q.value(9, row->m_Unit);
        row->SetDistrict(nullptr);
        q.check(row->m_District.empty() && !row->m_DistrictHash);
        row->SetEra(nullptr);
        q.check(row->m_Era.empty());
        row->SetMinDifficulty(nullptr);
        q.check(!row->m_MinDifficulty);
        row->SetUnit(nullptr);
        q.check(row->m_Unit.empty());
    }
}

void test_Map(sqlite3* db) {
    Statement q(db, MapCollectionBuilder::GetBuilderSql(), "iiiTiiiiittiiiiiiiii");
    while (q.Step()) {
        std::unique_ptr<Map> row(MapCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetContinents());
        q.value(2, row->m_DefaultPlayers);
        q.value(3, row->m_Description);
        q.value(4, row->m_EstimatedNumCities);
        q.value(5, row->m_FeatureGrainChange);
        q.value(6, row->m_FogTilesPerBarbarianCamp);
        q.value(7, row->GetGridHeight());
        q.value(8, row->GetGridWidth());
        q.value(9, row->m_MapSizeType);
        q.hash(9, row->GetMapSizeTypeHash());
        q.getter(9, row->GetTypeName(), false);
        q.getter(9, row->GetMapSizeType(), false);
        q.value(10, row->m_Name);
        q.getter(10, row->GetName(), false);
        q.value(11, row->m_NumCitiesPolicyCostMod);
        q.value(12, row->m_NumCitiesTechCostMod);
        q.value(13, row->m_NumCitiesUnhealthPercent);
        q.value(14, row->m_NumNaturalWonders);
        q.value(15, row->m_PlateValue);
        q.value(16, row->m_ResearchPercent);
        q.value(17, row->m_TargetNumCities);
        q.value(18, row->m_TerrainGrainChange);
        q.value(19, row->m_UnitNameModifier);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetMapSizeType(nullptr);
        q.check(row->m_MapSizeType.empty() && !row->m_MapSizeTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_MapTemperature(sqlite3* db) {
    Statement q(db, MapTemperatureCollectionBuilder::GetBuilderSql(), "iFtttF");
    while (q.Step()) {
        std::unique_ptr<MapTemperature> row(MapTemperatureCollectionBuilder::BuildDefinition(&q));
        q.value(1, row->GetAverageStartingTemperature());
        q.getter(3, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        row->SetMapTemperatureType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetName(nullptr);
    }
}

void test_Map_GreatPersonClass(sqlite3* db) {
    Statement q(db, Map_GreatPersonClassCollectionBuilder::GetBuilderSql(), "ittI");
    while (q.Step()) {
        std::unique_ptr<Map_GreatPersonClass> row(Map_GreatPersonClassCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GreatPersonClassType);
        q.value(2, row->m_MapSizeType);
        q.value(3, row->GetMaxWorldInstances());
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty());
        row->SetMapSizeType(nullptr);
        q.check(row->m_MapSizeType.empty());
    }
}

void test_Map_XP2(sqlite3* db) {
    Statement q(db, Map_XP2CollectionBuilder::GetBuilderSql(), "iiiitiii");
    while (q.Step()) {
        std::unique_ptr<Map_XP2> row(Map_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetCO2For1DegreeTempRise());
        q.value(2, row->GetDesertPlotCountToLabel());
        q.value(3, row->GetLakePlotCountToLabel());
        q.value(4, row->m_MapSizeType);
        q.hash(4, row->m_MapSizeTypeHash);
        q.getter(4, row->GetTypeName(), false);
        q.value(5, row->GetMountainPlotCountToLabel());
        q.value(6, row->GetOceanPlotCountToLabel());
        q.value(7, row->GetSeaPlotCountToLabel());
        row->SetMapSizeType(nullptr);
        q.check(row->m_MapSizeType.empty() && !row->m_MapSizeTypeHash);
    }
}

void test_MinorCivBonus(sqlite3* db) {
    Statement q(db, MinorCivBonusCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<MinorCivBonus> row(MinorCivBonusCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_MinorCivBonusType);
        q.hash(1, row->GetMinorCivBonusTypeHash());
        q.value(2, row->m_Name);
        q.getter(2, row->GetName(), false);
        row->SetMinorCivBonusType(nullptr);
        q.check(row->m_MinorCivBonusType.empty() && !row->m_MinorCivBonusTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_Moment(sqlite3* db) {
    Statement q(db, MomentCollectionBuilder::GetBuilderSql(), "iTTtITTiTTTttTI");
    while (q.Step()) {
        std::unique_ptr<Moment> row(MomentCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BackgroundTexture);
        q.value(2, row->m_CommemorationType);
        q.getter(2, row->GetCommemorationType(), true);
        q.value(3, row->m_Description);
        q.value(4, row->GetEraScore());
        q.value(5, row->m_IconTexture);
        q.value(6, row->m_InstanceDescription);
        q.value(7, row->GetInterestLevel());
        q.value(8, row->m_MaximumGameEra);
        q.value(9, row->m_MinimumGameEra);
        q.value(10, row->m_MomentIllustrationType);
        q.value(11, row->m_MomentType);
        q.hash(11, row->m_MomentTypeHash);
        q.getter(11, row->GetTypeName(), false);
        q.getter(11, row->GetMomentType(), false);
        q.value(12, row->m_Name);
        q.value(13, row->m_ObsoleteEra);
        q.value(14, row->GetRepeatTurnCooldown());
        row->SetBackgroundTexture(nullptr);
        q.check(!row->m_BackgroundTexture);
        row->SetCommemorationType(nullptr);
        q.check(!row->m_CommemorationType);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetIconTexture(nullptr);
        q.check(!row->m_IconTexture);
        row->SetInstanceDescription(nullptr);
        q.check(!row->m_InstanceDescription);
        row->SetMaximumGameEra(nullptr);
        q.check(!row->m_MaximumGameEra);
        row->SetMinimumGameEra(nullptr);
        q.check(!row->m_MinimumGameEra);
        row->SetMomentIllustrationType(nullptr);
        q.check(!row->m_MomentIllustrationType);
        row->SetMomentType(nullptr);
        q.check(row->m_MomentType.empty() && !row->m_MomentTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetObsoleteEra(nullptr);
        q.check(!row->m_ObsoleteEra);
    }
}

void test_MomentDataType(sqlite3* db) {
    Statement q(db, MomentDataTypeCollectionBuilder::GetBuilderSql(), "itI");
    while (q.Step()) {
        std::unique_ptr<MomentDataType> row(MomentDataTypeCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetTypeName(), false);
        row->SetMomentDataType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_MomentIllustration(sqlite3* db) {
    Statement q(db, MomentIllustrationCollectionBuilder::GetBuilderSql(), "itttt");
    while (q.Step()) {
        std::unique_ptr<MomentIllustration> row(MomentIllustrationCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetGameDataType(nullptr);
        row->SetMomentDataType(nullptr);
        row->SetMomentIllustrationType(nullptr);
        row->SetTexture(nullptr);
    }
}

void test_MomentIllustrationType(sqlite3* db) {
    Statement q(db, MomentIllustrationTypeCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<MomentIllustrationType> row(MomentIllustrationTypeCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetTypeName(), false);
        row->SetMomentIllustrationType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_Month(sqlite3* db) {
    Statement q(db, MonthCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Month> row(MonthCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetDescription(), false);
        q.getter(2, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        q.check(row->GetDescription()[0] == 0);
        row->SetMonthType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_MutuallyExclusiveBuilding(sqlite3* db) {
    Statement q(db, MutuallyExclusiveBuildingCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<MutuallyExclusiveBuilding> row(MutuallyExclusiveBuildingCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Building);
        q.value(2, row->m_MutuallyExclusiveBuilding);
        row->SetBuilding(nullptr);
        q.check(row->m_Building.empty());
        row->SetMutuallyExclusiveBuilding(nullptr);
        q.check(row->m_MutuallyExclusiveBuilding.empty());
    }
}

void test_MutuallyExclusiveDistrict(sqlite3* db) {
    Statement q(db, MutuallyExclusiveDistrictCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<MutuallyExclusiveDistrict> row(MutuallyExclusiveDistrictCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_District);
        q.value(2, row->m_MutuallyExclusiveDistrict);
        row->SetDistrict(nullptr);
        q.check(row->m_District.empty());
        row->SetMutuallyExclusiveDistrict(nullptr);
        q.check(row->m_MutuallyExclusiveDistrict.empty());
    }
}

void test_NamedDesert(sqlite3* db) {
    Statement q(db, NamedDesertCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedDesert> row(NamedDesertCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_NamedDesertType);
        q.hash(2, row->m_NamedDesertTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNamedDesertType(nullptr);
        q.check(row->m_NamedDesertType.empty() && !row->m_NamedDesertTypeHash);
    }
}

void test_NamedDesertCivilization(sqlite3* db) {
    Statement q(db, NamedDesertCivilizationCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedDesertCivilization> row(NamedDesertCivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivilizationType);
        q.value(2, row->m_NamedDesertType);
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
        row->SetNamedDesertType(nullptr);
        q.check(row->m_NamedDesertType.empty());
    }
}

void test_NamedLake(sqlite3* db) {
    Statement q(db, NamedLakeCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedLake> row(NamedLakeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_NamedLakeType);
        q.hash(2, row->m_NamedLakeTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNamedLakeType(nullptr);
        q.check(row->m_NamedLakeType.empty() && !row->m_NamedLakeTypeHash);
    }
}

void test_NamedLakeCivilization(sqlite3* db) {
    Statement q(db, NamedLakeCivilizationCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedLakeCivilization> row(NamedLakeCivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivilizationType);
        q.value(2, row->m_NamedLakeType);
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
        row->SetNamedLakeType(nullptr);
        q.check(row->m_NamedLakeType.empty());
    }
}

void test_NamedMountain(sqlite3* db) {
    Statement q(db, NamedMountainCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedMountain> row(NamedMountainCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_NamedMountainType);
        q.hash(2, row->m_NamedMountainTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNamedMountainType(nullptr);
        q.check(row->m_NamedMountainType.empty() && !row->m_NamedMountainTypeHash);
    }
}

void test_NamedMountainCivilization(sqlite3* db) {
    Statement q(db, NamedMountainCivilizationCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedMountainCivilization> row(NamedMountainCivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivilizationType);
        q.value(2, row->m_NamedMountainType);
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
        row->SetNamedMountainType(nullptr);
        q.check(row->m_NamedMountainType.empty());
    }
}

void test_NamedOcean(sqlite3* db) {
    Statement q(db, NamedOceanCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedOcean> row(NamedOceanCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_NamedOceanType);
        q.hash(2, row->m_NamedOceanTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNamedOceanType(nullptr);
        q.check(row->m_NamedOceanType.empty() && !row->m_NamedOceanTypeHash);
    }
}

void test_NamedOceanCivilization(sqlite3* db) {
    Statement q(db, NamedOceanCivilizationCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedOceanCivilization> row(NamedOceanCivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivilizationType);
        q.value(2, row->m_NamedOceanType);
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
        row->SetNamedOceanType(nullptr);
        q.check(row->m_NamedOceanType.empty());
    }
}

void test_NamedRiver(sqlite3* db) {
    Statement q(db, NamedRiverCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedRiver> row(NamedRiverCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_NamedRiverType);
        q.hash(2, row->m_NamedRiverTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNamedRiverType(nullptr);
        q.check(row->m_NamedRiverType.empty() && !row->m_NamedRiverTypeHash);
    }
}

void test_NamedRiverCivilization(sqlite3* db) {
    Statement q(db, NamedRiverCivilizationCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedRiverCivilization> row(NamedRiverCivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivilizationType);
        q.value(2, row->m_NamedRiverType);
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
        row->SetNamedRiverType(nullptr);
        q.check(row->m_NamedRiverType.empty());
    }
}

void test_NamedSea(sqlite3* db) {
    Statement q(db, NamedSeaCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedSea> row(NamedSeaCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_NamedSeaType);
        q.hash(2, row->m_NamedSeaTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNamedSeaType(nullptr);
        q.check(row->m_NamedSeaType.empty() && !row->m_NamedSeaTypeHash);
    }
}

void test_NamedSeaCivilization(sqlite3* db) {
    Statement q(db, NamedSeaCivilizationCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedSeaCivilization> row(NamedSeaCivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivilizationType);
        q.value(2, row->m_NamedSeaType);
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
        row->SetNamedSeaType(nullptr);
        q.check(row->m_NamedSeaType.empty());
    }
}

void test_NamedVolcano(sqlite3* db) {
    Statement q(db, NamedVolcanoCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedVolcano> row(NamedVolcanoCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_NamedVolcanoType);
        q.hash(2, row->m_NamedVolcanoTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNamedVolcanoType(nullptr);
        q.check(row->m_NamedVolcanoType.empty() && !row->m_NamedVolcanoTypeHash);
    }
}

void test_NamedVolcanoCivilization(sqlite3* db) {
    Statement q(db, NamedVolcanoCivilizationCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<NamedVolcanoCivilization> row(NamedVolcanoCivilizationCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivilizationType);
        q.value(2, row->m_NamedVolcanoType);
        row->SetCivilizationType(nullptr);
        q.check(row->m_CivilizationType.empty());
        row->SetNamedVolcanoType(nullptr);
        q.check(row->m_NamedVolcanoType.empty());
    }
}

void test_NodeDefinition(sqlite3* db) {
    Statement q(db, NodeDefinitionCollectionBuilder::GetBuilderSql(), "ititi");
    while (q.Step()) {
        std::unique_ptr<NodeDefinition> row(NodeDefinitionCollectionBuilder::BuildDefinition(&q));
        q.getter(3, row->GetTypeName(), false);
        q.getter(3, row->GetNodeType(), false);
        row->SetDescription(nullptr);
        row->SetNodeType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_Notification(sqlite3* db) {
    Statement q(db, NotificationCollectionBuilder::GetBuilderSql(), "ibbbbTTTtTbTTb");
    while (q.Step()) {
        std::unique_ptr<Notification> row(NotificationCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->IsAutoActivate());
        q.value(2, row->IsAutoNotify());
        q.value(3, row->IsExpiresEndOfNextTurn());
        q.value(4, row->IsExpiresEndOfTurn());
        q.value(5, row->m_GroupType);
        q.hash(5, row->GetGroupTypeHash());
        q.value(6, row->m_Icon);
        q.getter(6, row->GetIcon(), true);
        q.value(7, row->m_Message);
        q.value(8, row->m_NotificationType);
        q.hash(8, row->m_NotificationTypeHash);
        q.getter(8, row->GetTypeName(), false);
        q.value(9, row->m_SeverityType);
        q.hash(9, row->GetSeverityTypeHash());
        q.value(10, row->IsShowIconSinglePlayer());
        q.value(11, row->m_SubType);
        q.hash(11, row->m_SubTypeHash);
        q.value(12, row->m_Summary);
        q.value(13, row->IsVisibleInUI());
        row->SetGroupType(nullptr);
        q.check(!row->m_GroupType && !row->m_GroupTypeHash);
        row->SetIcon(nullptr);
        q.check(!row->m_Icon);
        row->SetMessage(nullptr);
        q.check(!row->m_Message);
        row->SetNotificationType(nullptr);
        q.check(row->m_NotificationType.empty() && !row->m_NotificationTypeHash);
        row->SetSeverityType(nullptr);
        q.check(!row->m_SeverityType && !row->m_SeverityTypeHash);
        row->SetSubType(nullptr);
        q.check(!row->m_SubType && !row->m_SubTypeHash);
        row->SetSummary(nullptr);
        q.check(!row->m_Summary);
    }
}

void test_ObsoletePolicy(sqlite3* db) {
    Statement q(db, ObsoletePolicyCollectionBuilder::GetBuilderSql(), "iTtT");
    while (q.Step()) {
        std::unique_ptr<ObsoletePolicy> row(ObsoletePolicyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ObsoletePolicy);
        q.value(2, row->m_PolicyType);
        q.value(3, row->m_RequiresAvailableGreatPersonClass);
        row->SetObsoletePolicy(nullptr);
        q.check(!row->m_ObsoletePolicy);
        row->SetPolicyType(nullptr);
        q.check(row->m_PolicyType.empty());
        row->SetRequiresAvailableGreatPersonClass(nullptr);
        q.check(!row->m_RequiresAvailableGreatPersonClass);
    }
}

void test_PlotEvalCondition(sqlite3* db) {
    Statement q(db, PlotEvalConditionCollectionBuilder::GetBuilderSql(), "itTiTii");
    while (q.Step()) {
        std::unique_ptr<PlotEvalCondition> row(PlotEvalConditionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        q.getter(2, row->GetGoodTooltipString(), true);
        q.value(3, row->GetGoodValue());
        q.getter(4, row->GetPoorTooltipString(), true);
        q.value(5, row->GetPoorValue());
        row->SetConditionType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetGoodTooltipString(nullptr);
        q.check(row->GetGoodTooltipString() == nullptr);
        row->SetPoorTooltipString(nullptr);
        q.check(row->GetPoorTooltipString() == nullptr);
    }
}

void test_Policy(sqlite3* db) {
    Statement q(db, PolicyCollectionBuilder::GetBuilderSql(), "iTbtttTTB");
    while (q.Step()) {
        std::unique_ptr<Policy> row(PolicyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Description);
        q.value(2, row->IsExplicitUnlock());
        q.value(3, row->m_GovernmentSlotType);
        q.getter(3, row->GetGovernmentSlotType(), false);
        q.value(4, row->m_Name);
        q.getter(4, row->GetName(), false);
        q.value(5, row->m_PolicyType);
        q.hash(5, row->GetPolicyTypeHash());
        q.value(6, row->m_PrereqCivic);
        q.value(7, row->m_PrereqTech);
        q.value(8, row->IsRequiresGovernmentUnlock());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetGovernmentSlotType(nullptr);
        q.check(row->m_GovernmentSlotType.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetPolicyType(nullptr);
        q.check(row->m_PolicyType.empty() && !row->m_PolicyTypeHash);
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
    }
}

void test_PolicyModifier(sqlite3* db) {
    Statement q(db, PolicyModifierCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<PolicyModifier> row(PolicyModifierCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetModifierId(nullptr);
        row->SetPolicyType(nullptr);
    }
}

void test_Policy_GovernmentExclusive_XP2(sqlite3* db) {
    Statement q(db, Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderSql(), "iTT");
    while (q.Step()) {
        std::unique_ptr<Policy_GovernmentExclusive_XP2> row(Policy_GovernmentExclusive_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_GovernmentType);
        q.value(2, row->m_PolicyType);
        row->SetGovernmentType(nullptr);
        q.check(!row->m_GovernmentType);
        row->SetPolicyType(nullptr);
        q.check(!row->m_PolicyType);
    }
}

void test_Policy_XP1(sqlite3* db) {
    Statement q(db, Policy_XP1CollectionBuilder::GetBuilderSql(), "iTTtbb");
    while (q.Step()) {
        std::unique_ptr<Policy_XP1> row(Policy_XP1CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_MaximumGameEra);
        q.value(2, row->m_MinimumGameEra);
        q.value(3, row->m_PolicyType);
        q.hash(3, row->m_PolicyTypeHash);
        q.getter(3, row->GetTypeName(), false);
        q.value(4, row->IsRequiresDarkAge());
        q.value(5, row->IsRequiresGoldenAge());
        row->SetMaximumGameEra(nullptr);
        q.check(!row->m_MaximumGameEra);
        row->SetMinimumGameEra(nullptr);
        q.check(!row->m_MinimumGameEra);
        row->SetPolicyType(nullptr);
        q.check(row->m_PolicyType.empty() && !row->m_PolicyTypeHash);
    }
}

void test_PrevailingWind(sqlite3* db) {
    Statement q(db, PrevailingWindCollectionBuilder::GetBuilderSql(), "itiii");
    while (q.Step()) {
        std::unique_ptr<PrevailingWind> row(PrevailingWindCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_DirectionType);
        q.value(2, row->GetMaximumLatitude());
        q.value(3, row->GetMinimumLatitude());
        q.value(4, row->GetWeight());
        row->SetDirectionType(nullptr);
        q.check(row->m_DirectionType.empty());
    }
}

void test_ProjectPrereq(sqlite3* db) {
    Statement q(db, ProjectPrereqCollectionBuilder::GetBuilderSql(), "iitt");
    while (q.Step()) {
        std::unique_ptr<ProjectPrereq> row(ProjectPrereqCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetMinimumPlayerInstances());
        q.value(2, row->m_PrereqProjectType);
        q.value(3, row->m_ProjectType);
        row->SetPrereqProjectType(nullptr);
        q.check(row->m_PrereqProjectType.empty());
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty());
    }
}

void test_Project_BuildingCost(sqlite3* db) {
    Statement q(db, Project_BuildingCostCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Project_BuildingCost> row(Project_BuildingCostCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ConsumedBuildingType);
        q.hash(1, row->m_ConsumedBuildingTypeHash);
        q.value(2, row->m_ProjectType);
        q.hash(2, row->GetProjectTypeHash());
        row->SetConsumedBuildingType(nullptr);
        q.check(row->m_ConsumedBuildingType.empty() && !row->m_ConsumedBuildingTypeHash);
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty() && !row->m_ProjectTypeHash);
    }
}

void test_Project_GreatPersonPoint(sqlite3* db) {
    Statement q(db, Project_GreatPersonPointCollectionBuilder::GetBuilderSql(), "ittiit");
    while (q.Step()) {
        std::unique_ptr<Project_GreatPersonPoint> row(Project_GreatPersonPointCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_GreatPersonClassType);
        q.value(2, row->m_PointProgressionModel);
        q.hash(2, row->GetPointProgressionModelHash());
        q.value(3, row->GetPointProgressionParam1());
        q.value(4, row->GetPoints());
        q.value(5, row->m_ProjectType);
        row->SetGreatPersonClassType(nullptr);
        q.check(row->m_GreatPersonClassType.empty());
        row->SetPointProgressionModel(nullptr);
        q.check(row->m_PointProgressionModel.empty() && !row->m_PointProgressionModelHash);
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty());
    }
}

void test_Project_MODE(sqlite3* db) {
    Statement q(db, Project_MODECollectionBuilder::GetBuilderSql(), "iTtT");
    while (q.Step()) {
        std::unique_ptr<Project_MODE> row(Project_MODECollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_PrereqImprovement);
        q.hash(1, row->m_PrereqImprovementHash);
        q.value(2, row->m_ProjectType);
        q.hash(2, row->m_ProjectTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->m_ResourceType);
        q.hash(3, row->GetResourceTypeHash());
        row->SetPrereqImprovement(nullptr);
        q.check(!row->m_PrereqImprovement && !row->m_PrereqImprovementHash);
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty() && !row->m_ProjectTypeHash);
        row->SetResourceType(nullptr);
        q.check(!row->m_ResourceType && !row->m_ResourceTypeHash);
    }
}

void test_Project_ResourceCost(sqlite3* db) {
    Statement q(db, Project_ResourceCostCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<Project_ResourceCost> row(Project_ResourceCostCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ProjectType);
        q.value(2, row->m_ResourceType);
        q.value(3, row->GetStartProductionCost());
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty());
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty());
    }
}

void test_Project_XP1(sqlite3* db) {
    Statement q(db, Project_XP1CollectionBuilder::GetBuilderSql(), "iftb");
    while (q.Step()) {
        std::unique_ptr<Project_XP1> row(Project_XP1CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetIdentityPerCitizenChange());
        q.value(2, row->m_ProjectType);
        q.hash(2, row->m_ProjectTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->IsUnlocksFromEffect());
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty() && !row->m_ProjectTypeHash);
    }
}

void test_Project_XP2(sqlite3* db) {
    Statement q(db, Project_XP2CollectionBuilder::GetBuilderSql(), "iTBItiTib");
    while (q.Step()) {
        std::unique_ptr<Project_XP2> row(Project_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CreateBuilding);
        q.hash(1, row->m_CreateBuildingHash);
        q.getter(1, row->GetCreateBuilding(), true);
        q.value(2, row->IsFullyPoweredWhileActive());
        q.value(3, row->GetMaxSimultaneousInstances());
        q.value(4, row->m_ProjectType);
        q.hash(4, row->m_ProjectTypeHash);
        q.getter(4, row->GetTypeName(), false);
        q.value(5, row->GetReligiousPressureModifier());
        q.value(6, row->m_RequiredBuilding);
        q.hash(6, row->m_RequiredBuildingHash);
        q.value(7, row->GetRequiredPowerWhileActive());
        q.value(8, row->IsUnlocksFromEffect());
        row->SetCreateBuilding(nullptr);
        q.check(!row->m_CreateBuilding && !row->m_CreateBuildingHash);
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty() && !row->m_ProjectTypeHash);
        row->SetRequiredBuilding(nullptr);
        q.check(!row->m_RequiredBuilding && !row->m_RequiredBuildingHash);
    }
}

void test_Project_YieldConversion(sqlite3* db) {
    Statement q(db, Project_YieldConversionCollectionBuilder::GetBuilderSql(), "iitt");
    while (q.Step()) {
        std::unique_ptr<Project_YieldConversion> row(Project_YieldConversionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetPercentOfProductionRate());
        q.value(2, row->m_ProjectType);
        q.value(3, row->m_YieldType);
        row->SetProjectType(nullptr);
        q.check(row->m_ProjectType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_ProposalBlocker(sqlite3* db) {
    Statement q(db, ProposalBlockerCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<ProposalBlocker> row(ProposalBlockerCollectionBuilder::BuildDefinition(&q));
        q.getter(2, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        row->SetProposalBlockerType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_ProposalType(sqlite3* db) {
    Statement q(db, ProposalTypeCollectionBuilder::GetBuilderSql(), "ibtItTi");
    while (q.Step()) {
        std::unique_ptr<ProposalType> row(ProposalTypeCollectionBuilder::BuildDefinition(&q));
        q.hash(5, row->GetProposalTypeHash());
        q.getter(5, row->GetTypeName(), true);
        row->SetDescription(nullptr);
        row->SetName(nullptr);
        row->SetProposalType(nullptr);
        q.check(row->GetTypeName() == nullptr);
    }
}

void test_PseudoYield(sqlite3* db) {
    Statement q(db, PseudoYieldCollectionBuilder::GetBuilderSql(), "ift");
    while (q.Step()) {
        std::unique_ptr<PseudoYield> row(PseudoYieldCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetDefaultValue());
        q.value(2, row->m_PseudoYieldType);
        q.hash(2, row->m_PseudoYieldTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetPseudoYieldType(nullptr);
        q.check(row->m_PseudoYieldType.empty() && !row->m_PseudoYieldTypeHash);
    }
}

void test_Quest(sqlite3* db) {
    Statement q(db, QuestCollectionBuilder::GetBuilderSql(), "ittTTTttt");
    while (q.Step()) {
        std::unique_ptr<Quest> row(QuestCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_Description);
        q.getter(1, row->GetDescription(), false);
        q.value(2, row->m_IconString);
        q.value(3, row->m_InstanceDescription);
        q.getter(3, row->GetInstanceDescription(), true);
        q.value(4, row->m_InstanceName);
        q.value(5, row->m_InstanceReward);
        q.value(6, row->m_Name);
        q.value(7, row->m_QuestType);
        q.hash(7, row->m_QuestTypeHash);
        q.getter(7, row->GetTypeName(), false);
        q.value(8, row->m_Reward);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetIconString(nullptr);
        q.check(row->m_IconString.empty());
        row->SetInstanceDescription(nullptr);
        q.check(!row->m_InstanceDescription);
        row->SetInstanceName(nullptr);
        q.check(!row->m_InstanceName);
        row->SetInstanceReward(nullptr);
        q.check(!row->m_InstanceReward);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetQuestType(nullptr);
        q.check(row->m_QuestType.empty() && !row->m_QuestTypeHash);
        row->SetReward(nullptr);
        q.check(row->m_Reward.empty());
    }
}

void test_RandomAgenda(sqlite3* db) {
    Statement q(db, RandomAgendaCollectionBuilder::GetBuilderSql(), "iti");
    while (q.Step()) {
        std::unique_ptr<RandomAgenda> row(RandomAgendaCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AgendaType);
        q.hash(1, row->GetAgendaTypeHash());
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetGameLimit());
        row->SetAgendaType(nullptr);
        q.check(row->m_AgendaType.empty() && !row->m_AgendaTypeHash);
    }
}

void test_RandomAgendaCivicTag(sqlite3* db) {
    Statement q(db, RandomAgendaCivicTagCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomAgendaCivicTag> row(RandomAgendaCivicTagCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetAgendaTag(nullptr);
        row->SetCivicType(nullptr);
    }
}

void test_RandomAgendaEraTag(sqlite3* db) {
    Statement q(db, RandomAgendaEraTagCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomAgendaEraTag> row(RandomAgendaEraTagCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetAgendaTag(nullptr);
        row->SetEraType(nullptr);
    }
}

void test_RandomAgendaForCivic(sqlite3* db) {
    Statement q(db, RandomAgendaForCivicCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<RandomAgendaForCivic> row(RandomAgendaForCivicCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivicType);
        q.hash(1, row->m_CivicTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetNumAgendas());
        q.value(3, row->m_VisibilityType);
        row->SetCivicType(nullptr);
        q.check(row->m_CivicType.empty() && !row->m_CivicTypeHash);
        row->SetVisibilityType(nullptr);
        q.check(row->m_VisibilityType.empty());
    }
}

void test_RandomAgendaInEra(sqlite3* db) {
    Statement q(db, RandomAgendaInEraCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<RandomAgendaInEra> row(RandomAgendaInEraCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_EraType);
        q.hash(1, row->m_EraTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetNumAgendas());
        q.value(3, row->m_VisibilityType);
        row->SetEraType(nullptr);
        q.check(row->m_EraType.empty() && !row->m_EraTypeHash);
        row->SetVisibilityType(nullptr);
        q.check(row->m_VisibilityType.empty());
    }
}

void test_RandomAgenda_XP2(sqlite3* db) {
    Statement q(db, RandomAgenda_XP2CollectionBuilder::GetBuilderSql(), "ittb");
    while (q.Step()) {
        std::unique_ptr<RandomAgenda_XP2> row(RandomAgenda_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AgendaTag);
        q.value(2, row->m_AgendaType);
        q.hash(2, row->m_AgendaTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->IsRequiresReligion());
        row->SetAgendaTag(nullptr);
        q.check(row->m_AgendaTag.empty());
        row->SetAgendaType(nullptr);
        q.check(row->m_AgendaType.empty() && !row->m_AgendaTypeHash);
    }
}

void test_RandomEvent(sqlite3* db) {
    Statement q(db, RandomEventCollectionBuilder::GetBuilderSql(), "ibiitiTTibbbiiTTTiiitTtiibb");
    while (q.Step()) {
        std::unique_ptr<RandomEvent> row(RandomEventCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsAvoidTerritory());
        q.value(2, row->GetChanceIncreasePerDegree());
        q.value(3, row->GetClimateChangePoints());
        q.value(4, row->m_Description);
        q.value(5, row->GetDuration());
        q.value(6, row->m_EffectOperatorType);
        q.hash(6, row->GetEffectOperatorTypeHash());
        q.value(7, row->m_EffectString);
        q.value(8, row->GetFertilityRemovalChance());
        q.value(9, row->IsGlobal());
        q.value(10, row->IsHaltsFloodFertility());
        q.value(11, row->IsHaltsStormFertility());
        q.value(12, row->GetHexes());
        q.value(13, row->GetIceLoss());
        q.value(14, row->m_IconLarge);
        q.value(15, row->m_IconSmall);
        q.value(16, row->m_LongDescription);
        q.value(17, row->GetMinTurnAtRisk());
        q.value(18, row->GetMitigatedYieldReduction());
        q.value(19, row->GetMovement());
        q.value(20, row->m_Name);
        q.value(21, row->m_NaturalWonder);
        q.value(22, row->m_RandomEventType);
        q.hash(22, row->GetRandomEventTypeHash());
        q.value(23, row->GetSeverity());
        q.value(24, row->GetSpacing());
        q.value(25, row->IsTargetCities());
        q.value(26, row->IsUnitTriggered());
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetEffectOperatorType(nullptr);
        q.check(!row->m_EffectOperatorType && !row->m_EffectOperatorTypeHash);
        row->SetEffectString(nullptr);
        q.check(!row->m_EffectString);
        row->SetIconLarge(nullptr);
        q.check(!row->m_IconLarge);
        row->SetIconSmall(nullptr);
        q.check(!row->m_IconSmall);
        row->SetLongDescription(nullptr);
        q.check(!row->m_LongDescription);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetNaturalWonder(nullptr);
        q.check(!row->m_NaturalWonder);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
    }
}

void test_RandomEvent_Damage(sqlite3* db) {
    Statement q(db, RandomEvent_DamageCollectionBuilder::GetBuilderSql(), "iItiiiIiIit");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_Damage> row(RandomEvent_DamageCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetCoastalLowlandPercentage());
        q.value(2, row->m_DamageType);
        q.hash(2, row->GetDamageTypeHash());
        q.value(3, row->GetExtraRangePercentage());
        q.value(4, row->GetFalloutDuration());
        q.value(5, row->GetMaxHP());
        q.value(6, row->GetMaxTurn());
        q.value(7, row->GetMinHP());
        q.value(8, row->GetMinTurn());
        q.value(9, row->GetPercentage());
        q.value(10, row->m_RandomEventType);
        q.hash(10, row->GetRandomEventTypeHash());
        row->SetDamageType(nullptr);
        q.check(row->m_DamageType.empty() && !row->m_DamageTypeHash);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
    }
}

void test_RandomEvent_DamagedUnit(sqlite3* db) {
    Statement q(db, RandomEvent_DamagedUnitCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_DamagedUnit> row(RandomEvent_DamagedUnitCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_RandomEventType);
        q.hash(1, row->GetRandomEventTypeHash());
        q.value(2, row->m_UnitType);
        q.hash(2, row->GetUnitTypeHash());
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty() && !row->m_UnitTypeHash);
    }
}

void test_RandomEvent_Feature(sqlite3* db) {
    Statement q(db, RandomEvent_FeatureCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_Feature> row(RandomEvent_FeatureCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_FeatureType);
        q.hash(1, row->GetFeatureTypeHash());
        q.value(2, row->m_RandomEventType);
        q.hash(2, row->GetRandomEventTypeHash());
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty() && !row->m_FeatureTypeHash);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
    }
}

void test_RandomEvent_Frequency(sqlite3* db) {
    Statement q(db, RandomEvent_FrequencyCollectionBuilder::GetBuilderSql(), "iftt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_Frequency> row(RandomEvent_FrequencyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetOccurrencesPerGame());
        q.value(2, row->m_RandomEventType);
        q.hash(2, row->m_RandomEventTypeHash);
        q.value(3, row->m_RealismSettingType);
        q.hash(3, row->GetRealismSettingTypeHash());
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
        row->SetRealismSettingType(nullptr);
        q.check(row->m_RealismSettingType.empty() && !row->m_RealismSettingTypeHash);
    }
}

void test_RandomEvent_ImprovementPlacement(sqlite3* db) {
    Statement q(db, RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_ImprovementPlacement> row(RandomEvent_ImprovementPlacementCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.hash(1, row->GetImprovementTypeHash());
        q.value(2, row->m_RandomEventType);
        q.hash(2, row->GetRandomEventTypeHash());
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty() && !row->m_ImprovementTypeHash);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
    }
}

void test_RandomEvent_Notification(sqlite3* db) {
    Statement q(db, RandomEvent_NotificationCollectionBuilder::GetBuilderSql(), "iIIItttt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_Notification> row(RandomEvent_NotificationCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetCompilationRadius());
        q.value(2, row->GetMaxTurn());
        q.value(3, row->GetMinTurn());
        q.value(4, row->m_NotificationType);
        q.hash(4, row->GetNotificationTypeHash());
        q.value(5, row->m_RandomEventType);
        q.hash(5, row->GetRandomEventTypeHash());
        q.value(6, row->m_Summary);
        q.value(7, row->m_Title);
        row->SetNotificationType(nullptr);
        q.check(row->m_NotificationType.empty() && !row->m_NotificationTypeHash);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
        row->SetSummary(nullptr);
        q.check(row->m_Summary.empty());
        row->SetTitle(nullptr);
        q.check(row->m_Title.empty());
    }
}

void test_RandomEvent_PillagedBuilding(sqlite3* db) {
    Statement q(db, RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_PillagedBuilding> row(RandomEvent_PillagedBuildingCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->GetBuildingTypeHash());
        q.value(2, row->m_RandomEventType);
        q.hash(2, row->GetRandomEventTypeHash());
        row->SetBuildingType(nullptr);
        q.check(row->m_BuildingType.empty() && !row->m_BuildingTypeHash);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
    }
}

void test_RandomEvent_PillagedDistrict(sqlite3* db) {
    Statement q(db, RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_PillagedDistrict> row(RandomEvent_PillagedDistrictCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_DistrictType);
        q.hash(1, row->GetDistrictTypeHash());
        q.value(2, row->m_RandomEventType);
        q.hash(2, row->GetRandomEventTypeHash());
        row->SetDistrictType(nullptr);
        q.check(row->m_DistrictType.empty() && !row->m_DistrictTypeHash);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
    }
}

void test_RandomEvent_PillagedImprovement(sqlite3* db) {
    Statement q(db, RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_PillagedImprovement> row(RandomEvent_PillagedImprovementCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ImprovementType);
        q.value(2, row->m_RandomEventType);
        row->SetImprovementType(nullptr);
        q.check(row->m_ImprovementType.empty());
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty());
    }
}

void test_RandomEvent_Terrain(sqlite3* db) {
    Statement q(db, RandomEvent_TerrainCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_Terrain> row(RandomEvent_TerrainCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_RandomEventType);
        q.hash(1, row->m_RandomEventTypeHash);
        q.value(2, row->m_TerrainType);
        q.hash(2, row->GetTerrainTypeHash());
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
        row->SetTerrainType(nullptr);
        q.check(row->m_TerrainType.empty() && !row->m_TerrainTypeHash);
    }
}

void test_RandomEvent_Yield(sqlite3* db) {
    Statement q(db, RandomEvent_YieldCollectionBuilder::GetBuilderSql(), "iititbIt");
    while (q.Step()) {
        std::unique_ptr<RandomEvent_Yield> row(RandomEvent_YieldCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetAmount());
        q.value(2, row->m_FeatureType);
        q.hash(2, row->GetFeatureTypeHash());
        q.value(3, row->GetPercentage());
        q.value(4, row->m_RandomEventType);
        q.hash(4, row->m_RandomEventTypeHash);
        q.value(5, row->IsReplaceFeature());
        q.value(6, row->GetTurn());
        q.value(7, row->m_YieldType);
        q.hash(7, row->GetYieldTypeHash());
        row->SetFeatureType(nullptr);
        q.check(row->m_FeatureType.empty() && !row->m_FeatureTypeHash);
        row->SetRandomEventType(nullptr);
        q.check(row->m_RandomEventType.empty() && !row->m_RandomEventTypeHash);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

void test_RealismSetting(sqlite3* db) {
    Statement q(db, RealismSettingCollectionBuilder::GetBuilderSql(), "iibtit");
    while (q.Step()) {
        std::unique_ptr<RealismSetting> row(RealismSettingCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetClimateChangePoints());
        q.value(2, row->IsExtraRange());
        q.value(3, row->m_Name);
        q.getter(3, row->GetName(), false);
        q.value(4, row->GetPercentVolcanoesActive());
        q.value(5, row->m_RealismSettingType);
        q.hash(5, row->GetRealismSettingTypeHash());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetRealismSettingType(nullptr);
        q.check(row->m_RealismSettingType.empty() && !row->m_RealismSettingTypeHash);
    }
}

void test_Religion(sqlite3* db) {
    Statement q(db, ReligionCollectionBuilder::GetBuilderSql(), "itttbtb");
    while (q.Step()) {
        std::unique_ptr<Religion> row(ReligionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Color);
        q.value(2, row->m_IconString);
        q.value(3, row->m_Name);
        q.value(4, row->m_Pantheon);
        q.value(5, row->m_ReligionType);
        q.hash(5, row->GetReligionTypeHash());
        q.value(6, row->IsRequiresCustomName());
        row->SetColor(nullptr);
        q.check(row->m_Color.empty());
        row->SetIconString(nullptr);
        q.check(row->m_IconString.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetReligionType(nullptr);
        q.check(row->m_ReligionType.empty() && !row->m_ReligionTypeHash);
    }
}

void test_ResolutionEffect(sqlite3* db) {
    Statement q(db, ResolutionEffectCollectionBuilder::GetBuilderSql(), "ititi");
    while (q.Step()) {
        std::unique_ptr<ResolutionEffect> row(ResolutionEffectCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ModifierId);
        q.value(2, row->m_ResolutionEffectId);
        q.value(3, row->m_ResolutionType);
        q.value(4, row->GetWhichEffect());
        row->SetModifierId(nullptr);
        q.check(row->m_ModifierId.empty());
        row->SetResolutionType(nullptr);
        q.check(row->m_ResolutionType.empty());
    }
}

void test_ResourceCorporation(sqlite3* db) {
    Statement q(db, ResourceCorporationCollectionBuilder::GetBuilderSql(), "iTTt");
    while (q.Step()) {
        std::unique_ptr<ResourceCorporation> row(ResourceCorporationCollectionBuilder::BuildDefinition(&q));
        q.getter(2, row->GetResourceEffectTExt(), true);
        q.getter(3, row->GetTypeName(), false);
        row->SetResourceEffect(nullptr);
        row->SetResourceEffectTExt(nullptr);
        q.check(row->GetResourceEffectTExt() == nullptr);
        row->SetResourceType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_ResourceIndustry(sqlite3* db) {
    Statement q(db, ResourceIndustryCollectionBuilder::GetBuilderSql(), "iTTt");
    while (q.Step()) {
        std::unique_ptr<ResourceIndustry> row(ResourceIndustryCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_ResourceEffect);
        q.value(2, row->m_ResourceEffectTExt);
        q.value(3, row->m_ResourceType);
        q.hash(3, row->m_ResourceTypeHash);
        q.getter(3, row->GetTypeName(), false);
        row->SetResourceEffect(nullptr);
        q.check(!row->m_ResourceEffect);
        row->SetResourceEffectTExt(nullptr);
        q.check(!row->m_ResourceEffectTExt);
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty() && !row->m_ResourceTypeHash);
    }
}

void test_Resource_Condition(sqlite3* db) {
    Statement q(db, Resource_ConditionCollectionBuilder::GetBuilderSql(), "itb");
    while (q.Step()) {
        std::unique_ptr<Resource_Condition> row(Resource_ConditionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ResourceType);
        q.hash(1, row->GetResourceTypeHash());
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->IsUnlocksFromEffect());
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty() && !row->m_ResourceTypeHash);
    }
}

void test_Resource_Distribution(sqlite3* db) {
    Statement q(db, Resource_DistributionCollectionBuilder::GetBuilderSql(), "iiiiii");
    while (q.Step()) {
        std::unique_ptr<Resource_Distribution> row(Resource_DistributionCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
    }
}

void test_Resource_Harvest(sqlite3* db) {
    Statement q(db, Resource_HarvestCollectionBuilder::GetBuilderSql(), "iiTtt");
    while (q.Step()) {
        std::unique_ptr<Resource_Harvest> row(Resource_HarvestCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetAmount());
        q.value(2, row->m_PrereqTech);
        q.value(3, row->m_ResourceType);
        q.value(4, row->m_YieldType);
        q.hash(4, row->GetYieldTypeHash());
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

void test_Resource_SeaLuxury(sqlite3* db) {
    Statement q(db, Resource_SeaLuxuryCollectionBuilder::GetBuilderSql(), "iiIIiIII");
    while (q.Step()) {
        std::unique_ptr<Resource_SeaLuxury> row(Resource_SeaLuxuryCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
    }
}

void test_Resource_SeaStrategic(sqlite3* db) {
    Statement q(db, Resource_SeaStrategicCollectionBuilder::GetBuilderSql(), "iiIIiIII");
    while (q.Step()) {
        std::unique_ptr<Resource_SeaStrategic> row(Resource_SeaStrategicCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
    }
}

void test_Resource_TradeRouteYield(sqlite3* db) {
    Statement q(db, Resource_TradeRouteYieldCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Resource_TradeRouteYield> row(Resource_TradeRouteYieldCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetResourceType(nullptr);
        row->SetYieldType(nullptr);
    }
}

void test_Resource_YieldChange(sqlite3* db) {
    Statement q(db, Resource_YieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Resource_YieldChange> row(Resource_YieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_ResourceType);
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        row->SetResourceType(nullptr);
        q.check(row->m_ResourceType.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty());
    }
}

void test_Route_ValidBuildUnit(sqlite3* db) {
    Statement q(db, Route_ValidBuildUnitCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Route_ValidBuildUnit> row(Route_ValidBuildUnitCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_RouteType);
        q.value(2, row->m_UnitType);
        row->SetRouteType(nullptr);
        q.check(row->m_RouteType.empty());
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty());
    }
}

void test_SavingType(sqlite3* db) {
    Statement q(db, SavingTypeCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<SavingType> row(SavingTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        row->SetSavingType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_ScenarioSpecificCommand(sqlite3* db) {
    Statement q(db, ScenarioSpecificCommandCollectionBuilder::GetBuilderSql(), "itTt");
    while (q.Step()) {
        std::unique_ptr<ScenarioSpecificCommand> row(ScenarioSpecificCommandCollectionBuilder::BuildDefinition(&q));
        q.check(row != nullptr);
        row->SetCommandName(nullptr);
        row->SetTargetHeuristic(nullptr);
        row->SetTraitName(nullptr);
    }
}

void test_ScoringCategory(sqlite3* db) {
    Statement q(db, ScoringCategoryCollectionBuilder::GetBuilderSql(), "itft");
    while (q.Step()) {
        std::unique_ptr<ScoringCategory> row(ScoringCategoryCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CategoryType);
        q.hash(1, row->m_CategoryTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->GetMultiplier());
        q.value(3, row->m_Name);
        row->SetCategoryType(nullptr);
        q.check(row->m_CategoryType.empty() && !row->m_CategoryTypeHash);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
    }
}

void test_Season(sqlite3* db) {
    Statement q(db, SeasonCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Season> row(SeasonCollectionBuilder::BuildDefinition(&q));
        q.getter(1, row->GetDescription(), false);
        q.getter(2, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        q.check(row->GetDescription()[0] == 0);
        row->SetSeasonType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_SecretSociety(sqlite3* db) {
    Statement q(db, SecretSocietyCollectionBuilder::GetBuilderSql(), "itiiiitTttttt");
    while (q.Step()) {
        std::unique_ptr<SecretSociety> row(SecretSocietyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(2, row->GetDiscoverAtBarbarianCampBaseChance());
        q.value(3, row->GetDiscoverAtCityStateBaseChance());
        q.value(4, row->GetDiscoverAtGoodyHutBaseChance());
        q.value(5, row->GetDiscoverAtNaturalWonderBaseChance());
        q.getter(10, row->GetName(), false);
        q.getter(11, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        row->SetDiscoveryText(nullptr);
        row->SetGovernorType(nullptr);
        row->SetIconString(nullptr);
        row->SetMembershipText(nullptr);
        row->SetName(nullptr);
        q.check(row->GetName()[0] == 0);
        row->SetSecretSocietyType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetSmallIcon(nullptr);
    }
}

void test_SettlementPreference(sqlite3* db) {
    Statement q(db, SettlementPreferenceCollectionBuilder::GetBuilderSql(), "iT");
    while (q.Step()) {
        std::unique_ptr<SettlementPreference> row(SettlementPreferenceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), true);
        row->SetPreferenceType(nullptr);
        q.check(row->GetTypeName() == nullptr);
    }
}

void test_StartBiasFeature(sqlite3* db) {
    Statement q(db, StartBiasFeatureCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<StartBiasFeature> row(StartBiasFeatureCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetCivilizationType(nullptr);
        row->SetFeatureType(nullptr);
    }
}

void test_StartBiasResource(sqlite3* db) {
    Statement q(db, StartBiasResourceCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<StartBiasResource> row(StartBiasResourceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetCivilizationType(nullptr);
        row->SetResourceType(nullptr);
    }
}

void test_StartBiasRiver(sqlite3* db) {
    Statement q(db, StartBiasRiverCollectionBuilder::GetBuilderSql(), "iti");
    while (q.Step()) {
        std::unique_ptr<StartBiasRiver> row(StartBiasRiverCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetTypeName(), false);
        row->SetCivilizationType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_StartBiasTerrain(sqlite3* db) {
    Statement q(db, StartBiasTerrainCollectionBuilder::GetBuilderSql(), "itti");
    while (q.Step()) {
        std::unique_ptr<StartBiasTerrain> row(StartBiasTerrainCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        row->SetCivilizationType(nullptr);
        row->SetTerrainType(nullptr);
    }
}

void test_StartEra_XP2(sqlite3* db) {
    Statement q(db, StartEra_XP2CollectionBuilder::GetBuilderSql(), "iiT");
    while (q.Step()) {
        std::unique_ptr<StartEra_XP2> row(StartEra_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetDiploVP());
        q.value(2, row->m_EraType);
        q.hash(2, row->m_EraTypeHash);
        q.getter(2, row->GetTypeName(), true);
        row->SetEraType(nullptr);
        q.check(!row->m_EraType && !row->m_EraTypeHash);
    }
}

void test_StartingBoostedCivic(sqlite3* db) {
    Statement q(db, StartingBoostedCivicCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<StartingBoostedCivic> row(StartingBoostedCivicCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Civic);
        q.value(2, row->m_Era);
        row->SetCivic(nullptr);
        q.check(row->m_Civic.empty());
        row->SetEra(nullptr);
        q.check(row->m_Era.empty());
    }
}

void test_StartingBoostedTechnology(sqlite3* db) {
    Statement q(db, StartingBoostedTechnologyCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<StartingBoostedTechnology> row(StartingBoostedTechnologyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Era);
        q.value(2, row->m_Technology);
        row->SetEra(nullptr);
        q.check(row->m_Era.empty());
        row->SetTechnology(nullptr);
        q.check(row->m_Technology.empty());
    }
}

void test_StartingBuilding(sqlite3* db) {
    Statement q(db, StartingBuildingCollectionBuilder::GetBuilderSql(), "itTtTb");
    while (q.Step()) {
        std::unique_ptr<StartingBuilding> row(StartingBuildingCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Building);
        q.value(2, row->m_District);
        q.value(3, row->m_Era);
        q.value(4, row->m_MinDifficulty);
        q.value(5, row->IsMinorOnly());
        row->SetBuilding(nullptr);
        q.check(row->m_Building.empty());
        row->SetDistrict(nullptr);
        q.check(!row->m_District);
        row->SetEra(nullptr);
        q.check(row->m_Era.empty());
        row->SetMinDifficulty(nullptr);
        q.check(!row->m_MinDifficulty);
    }
}

void test_StartingCivic(sqlite3* db) {
    Statement q(db, StartingCivicCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<StartingCivic> row(StartingCivicCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Civic);
        q.value(2, row->m_Era);
        row->SetCivic(nullptr);
        q.check(row->m_Civic.empty());
        row->SetEra(nullptr);
        q.check(row->m_Era.empty());
    }
}

void test_StartingGovernment(sqlite3* db) {
    Statement q(db, StartingGovernmentCollectionBuilder::GetBuilderSql(), "ibtt");
    while (q.Step()) {
        std::unique_ptr<StartingGovernment> row(StartingGovernmentCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsChange());
        q.value(2, row->m_Era);
        q.value(3, row->m_Government);
        row->SetEra(nullptr);
        q.check(row->m_Era.empty());
        row->SetGovernment(nullptr);
        q.check(row->m_Government.empty());
    }
}

void test_Strategy(sqlite3* db) {
    Statement q(db, StrategyCollectionBuilder::GetBuilderSql(), "iitT");
    while (q.Step()) {
        std::unique_ptr<Strategy> row(StrategyCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetNumConditionsNeeded());
        q.getter(2, row->GetTypeName(), false);
        q.getter(2, row->GetStrategyType(), false);
        row->SetStrategyType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
        row->SetVictoryType(nullptr);
    }
}

void test_StrategyCondition(sqlite3* db) {
    Statement q(db, StrategyConditionCollectionBuilder::GetBuilderSql(), "iTbbbTTi");
    while (q.Step()) {
        std::unique_ptr<StrategyCondition> row(StrategyConditionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetConditionFunctionHash());
        q.value(2, row->IsDisqualifier());
        q.value(3, row->IsExclusive());
        q.value(4, row->IsForbidden());
        q.getter(6, row->GetStringValue(), true);
        q.value(7, row->GetThresholdValue());
        row->SetConditionFunction(nullptr);
        row->SetStrategyType(nullptr);
        row->SetStringValue(nullptr);
        q.check(row->GetStringValue() == nullptr);
    }
}

void test_Strategy_Priority(sqlite3* db) {
    Statement q(db, Strategy_PriorityCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<Strategy_Priority> row(Strategy_PriorityCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetListType(), false);
        row->SetListType(nullptr);
        q.check(row->GetListType()[0] == 0);
        row->SetStrategyType(nullptr);
    }
}

void test_Strategy_YieldPriority(sqlite3* db) {
    Statement q(db, Strategy_YieldPriorityCollectionBuilder::GetBuilderSql(), "iiTTT");
    while (q.Step()) {
        std::unique_ptr<Strategy_YieldPriority> row(Strategy_YieldPriorityCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetPercentageDelta());
        row->SetPseudoYieldType(nullptr);
        row->SetStrategyType(nullptr);
        row->SetYieldType(nullptr);
    }
}

void test_TargetType(sqlite3* db) {
    Statement q(db, TargetTypeCollectionBuilder::GetBuilderSql(), "it");
    while (q.Step()) {
        std::unique_ptr<TargetType> row(TargetTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_TargetType);
        q.hash(1, row->m_TargetTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.getter(1, row->GetTargetType(), false);
        row->SetTargetType(nullptr);
        q.check(row->m_TargetType.empty() && !row->m_TargetTypeHash);
    }
}

void test_TerrainClass(sqlite3* db) {
    Statement q(db, TerrainClassCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<TerrainClass> row(TerrainClassCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.hash(1, row->m_NameHash);
        q.getter(1, row->GetName(), false);
        q.value(2, row->m_TerrainClassType);
        q.hash(2, row->GetTerrainClassTypeHash());
        row->SetName(nullptr);
        q.check(row->m_Name.empty() && !row->m_NameHash);
        row->SetTerrainClassType(nullptr);
        q.check(row->m_TerrainClassType.empty() && !row->m_TerrainClassTypeHash);
    }
}

void test_Terrain_YieldChange(sqlite3* db) {
    Statement q(db, Terrain_YieldChangeCollectionBuilder::GetBuilderSql(), "itit");
    while (q.Step()) {
        std::unique_ptr<Terrain_YieldChange> row(Terrain_YieldChangeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_TerrainType);
        q.hash(1, row->GetTerrainTypeHash());
        q.value(2, row->GetYieldChange());
        q.value(3, row->m_YieldType);
        q.hash(3, row->GetYieldTypeHash());
        row->SetTerrainType(nullptr);
        q.check(row->m_TerrainType.empty() && !row->m_TerrainTypeHash);
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

void test_Trait(sqlite3* db) {
    Statement q(db, TraitCollectionBuilder::GetBuilderSql(), "iTbTt");
    while (q.Step()) {
        std::unique_ptr<Trait> row(TraitCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Description);
        q.value(2, row->m_InternalOnly);
        q.value(3, row->m_Name);
        q.value(4, row->m_TraitType);
        q.hash(4, row->GetTraitTypeHash());
        q.getter(4, row->GetTypeName(), false);
        q.getter(4, row->GetTraitType(), false);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetName(nullptr);
        q.check(!row->m_Name);
        row->SetTraitType(nullptr);
        q.check(row->m_TraitType.empty() && !row->m_TraitTypeHash);
    }
}

void test_TraitModifier(sqlite3* db) {
    Statement q(db, TraitModifierCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<TraitModifier> row(TraitModifierCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetModifierIdHash());
        row->SetModifierId(nullptr);
        row->SetTraitType(nullptr);
    }
}

void test_TriggeredBehaviorTree(sqlite3* db) {
    Statement q(db, TriggeredBehaviorTreeCollectionBuilder::GetBuilderSql(), "itTitt");
    while (q.Step()) {
        std::unique_ptr<TriggeredBehaviorTree> row(TriggeredBehaviorTreeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(2, row->GetOperationName(), true);
        q.value(3, row->GetPriority());
        q.getter(4, row->GetTreeName(), false);
        q.getter(5, row->GetTypeName(), false);
        row->SetAIEvent(nullptr);
        row->SetOperationName(nullptr);
        q.check(row->GetOperationName() == nullptr);
        row->SetTreeName(nullptr);
        q.check(row->GetTreeName()[0] == 0);
        row->SetTriggerType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_TurnTimer(sqlite3* db) {
    Statement q(db, TurnTimerCollectionBuilder::GetBuilderSql(), "ittt");
    while (q.Step()) {
        std::unique_ptr<TurnTimer> row(TurnTimerCollectionBuilder::BuildDefinition(&q));
        q.getter(2, row->GetName(), false);
        q.getter(3, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        row->SetName(nullptr);
        q.check(row->GetName()[0] == 0);
        row->SetTurnTimerType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_Type(sqlite3* db) {
    Statement q(db, TypeCollectionBuilder::GetBuilderSql(), "iitt");
    while (q.Step()) {
        std::unique_ptr<Type> row(TypeCollectionBuilder::BuildDefinition(&q));
        q.hash(3, row->GetTypeHash());
        q.getter(3, row->GetTypeName(), false);
        row->SetKind(nullptr);
        row->SetType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_Unit(sqlite3* db) {
    Statement q(db, UnitCollectionBuilder::GetBuilderSql(), "iTibiiiiibbbbbiitiTitbbbTtbbbbibTibTTbtiTTiITTITTTTiiiiibibbTbbTtbbb");
    while (q.Step()) {
        std::unique_ptr<Unit> row(UnitCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_AdvisorType);
        q.value(2, row->GetAirSlots());
        q.value(3, row->IsAllowBarbarians());
        q.value(4, row->GetAntiAirCombat());
        q.value(5, row->m_BaseMoves);
        q.value(6, row->GetBaseSightRange());
        q.value(7, row->GetBombard());
        q.value(8, row->m_BuildCharges);
        q.value(9, row->IsCanCapture());
        q.value(10, row->IsCanEarnExperience());
        q.value(11, row->IsCanRetreatWhenCaptured());
        q.value(12, row->IsCanTargetAir());
        q.value(13, row->IsCanTrain());
        q.value(14, row->GetCombat());
        q.value(15, row->GetCost());
        q.value(16, row->m_CostProgressionModel);
        q.hash(16, row->GetCostProgressionModelHash());
        q.value(17, row->GetCostProgressionParam1());
        q.value(18, row->m_Description);
        q.value(19, row->GetDisasterCharges());
        q.value(20, row->m_Domain);
        q.hash(20, row->GetDomainHash());
        q.value(21, row->IsEnabledByReligion());
        q.value(22, row->IsEvangelizeBelief());
        q.value(23, row->IsExtractsArtifacts());
        q.value(24, row->m_Flavor);
        q.value(25, row->m_FormationClass);
        q.hash(25, row->GetFormationClassHash());
        q.value(26, row->IsFoundCity());
        q.value(27, row->m_FoundReligion);
        q.value(28, row->m_IgnoreMoves);
        q.value(29, row->IsImmediatelyName());
        q.value(30, row->m_InitialLevel);
        q.value(31, row->IsLaunchInquisition());
        q.value(32, row->m_LeaderType);
        q.value(33, row->GetMaintenance());
        q.value(34, row->m_MakeTradeRoute);
        q.value(35, row->m_MandatoryObsoleteCivic);
        q.value(36, row->m_MandatoryObsoleteTech);
        q.value(37, row->IsMustPurchase());
        q.value(38, row->m_Name);
        q.value(39, row->GetNumRandomChoices());
        q.value(40, row->m_ObsoleteCivic);
        q.value(41, row->m_ObsoleteTech);
        q.value(42, row->GetParkCharges());
        q.value(43, row->GetPopulationCost());
        q.value(44, row->m_PrereqCivic);
        q.value(45, row->m_PrereqDistrict);
        q.value(46, row->GetPrereqPopulation());
        q.value(47, row->m_PrereqTech);
        q.value(48, row->m_PromotionClass);
        q.hash(48, row->GetPromotionClassHash());
        q.value(49, row->m_PseudoYieldType);
        q.value(50, row->m_PurchaseYield);
        q.hash(50, row->GetPurchaseYieldHash());
        q.value(51, row->GetRange());
        q.value(52, row->GetRangedCombat());
        q.value(53, row->GetReligionEvictPercent());
        q.value(54, row->GetReligiousHealCharges());
        q.value(55, row->GetReligiousStrength());
        q.value(56, row->IsRequiresInquisition());
        q.value(57, row->GetSpreadCharges());
        q.value(58, row->m_Spy);
        q.value(59, row->IsStackable());
        q.value(60, row->m_StrategicResource);
        q.value(61, row->IsTeamVisibility());
        q.value(62, row->IsTrackReligion());
        q.value(63, row->m_TraitType);
        q.getter(63, row->GetTraitType(), true);
        q.value(64, row->m_UnitType);
        q.hash(64, row->GetUnitTypeHash());
        q.value(65, row->IsUseMaxMeleeTrainedStrength());
        q.value(66, row->IsWMDCapable());
        q.value(67, row->IsZoneOfControl());
        row->SetAdvisorType(nullptr);
        q.check(!row->m_AdvisorType);
        row->SetCostProgressionModel(nullptr);
        q.check(row->m_CostProgressionModel.empty() && !row->m_CostProgressionModelHash);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetDomain(nullptr);
        q.check(row->m_Domain.empty() && !row->m_DomainHash);
        row->SetFlavor(nullptr);
        q.check(!row->m_Flavor);
        row->SetFormationClass(nullptr);
        q.check(row->m_FormationClass.empty() && !row->m_FormationClassHash);
        row->SetLeaderType(nullptr);
        q.check(!row->m_LeaderType);
        row->SetMandatoryObsoleteCivic(nullptr);
        q.check(!row->m_MandatoryObsoleteCivic);
        row->SetMandatoryObsoleteTech(nullptr);
        q.check(!row->m_MandatoryObsoleteTech);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetObsoleteCivic(nullptr);
        q.check(!row->m_ObsoleteCivic);
        row->SetObsoleteTech(nullptr);
        q.check(!row->m_ObsoleteTech);
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqDistrict(nullptr);
        q.check(!row->m_PrereqDistrict);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetPromotionClass(nullptr);
        q.check(!row->m_PromotionClass && !row->m_PromotionClassHash);
        row->SetPseudoYieldType(nullptr);
        q.check(!row->m_PseudoYieldType);
        row->SetPurchaseYield(nullptr);
        q.check(!row->m_PurchaseYield && !row->m_PurchaseYieldHash);
        row->SetStrategicResource(nullptr);
        q.check(!row->m_StrategicResource);
        row->SetTraitType(nullptr);
        q.check(!row->m_TraitType);
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty() && !row->m_UnitTypeHash);
    }
}

void test_UnitAbility(sqlite3* db) {
    Statement q(db, UnitAbilityCollectionBuilder::GetBuilderSql(), "iTbTbbt");
    while (q.Step()) {
        std::unique_ptr<UnitAbility> row(UnitAbilityCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Description);
        q.value(2, row->IsInactive());
        q.value(3, row->m_Name);
        q.getter(3, row->GetName(), true);
        q.value(4, row->IsPermanent());
        q.value(5, row->m_ShowFloatTextWhenEarned);
        q.value(6, row->m_UnitAbilityType);
        q.hash(6, row->m_UnitAbilityTypeHash);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetName(nullptr);
        q.check(!row->m_Name);
        row->SetUnitAbilityType(nullptr);
        q.check(row->m_UnitAbilityType.empty() && !row->m_UnitAbilityTypeHash);
    }
}

void test_UnitAbilityModifier(sqlite3* db) {
    Statement q(db, UnitAbilityModifierCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<UnitAbilityModifier> row(UnitAbilityModifierCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.getter(1, row->GetModifierId(), false);
        row->SetModifierId(nullptr);
        q.check(row->GetModifierId()[0] == 0);
        row->SetUnitAbilityType(nullptr);
    }
}

void test_UnitAiInfo(sqlite3* db) {
    Statement q(db, UnitAiInfoCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<UnitAiInfo> row(UnitAiInfoCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetAiTypeHash());
        q.getter(2, row->GetUnitType(), false);
        row->SetAiType(nullptr);
        row->SetUnitType(nullptr);
        q.check(row->GetUnitType()[0] == 0);
    }
}

void test_UnitAiType(sqlite3* db) {
    Statement q(db, UnitAiTypeCollectionBuilder::GetBuilderSql(), "itBI");
    while (q.Step()) {
        std::unique_ptr<UnitAiType> row(UnitAiTypeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.hash(1, row->GetAiTypeHash());
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->IsPriority());
        row->SetAiType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_UnitCapture(sqlite3* db) {
    Statement q(db, UnitCaptureCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<UnitCapture> row(UnitCaptureCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_BecomesUnitType);
        q.value(2, row->m_CapturedUnitType);
        row->SetBecomesUnitType(nullptr);
        q.check(row->m_BecomesUnitType.empty());
        row->SetCapturedUnitType(nullptr);
        q.check(row->m_CapturedUnitType.empty());
    }
}

void test_UnitCommand(sqlite3* db) {
    Statement q(db, UnitCommandCollectionBuilder::GetBuilderSql(), "iTttTTbTtTiTTTb");
    while (q.Step()) {
        std::unique_ptr<UnitCommand> row(UnitCommandCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CategoryInUI);
        q.value(2, row->m_CommandType);
        q.hash(2, row->m_CommandTypeHash);
        q.getter(2, row->GetTypeName(), false);
        q.value(3, row->m_Description);
        q.getter(3, row->GetDescription(), false);
        q.value(4, row->m_DisabledHelp);
        q.value(5, row->m_Help);
        q.value(6, row->IsHoldCycling());
        q.value(7, row->m_HotkeyId);
        q.value(8, row->m_Icon);
        q.value(9, row->m_InterfaceMode);
        q.value(10, row->GetMaxEra());
        q.value(11, row->m_PrereqCivic);
        q.value(12, row->m_PrereqTech);
        q.value(13, row->m_Sound);
        q.value(14, row->m_VisibleInUI);
        row->SetCategoryInUI(nullptr);
        q.check(!row->m_CategoryInUI);
        row->SetCommandType(nullptr);
        q.check(row->m_CommandType.empty() && !row->m_CommandTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetDisabledHelp(nullptr);
        q.check(!row->m_DisabledHelp);
        row->SetHelp(nullptr);
        q.check(!row->m_Help);
        row->SetHotkeyId(nullptr);
        q.check(!row->m_HotkeyId);
        row->SetIcon(nullptr);
        q.check(row->m_Icon.empty());
        row->SetInterfaceMode(nullptr);
        q.check(!row->m_InterfaceMode);
        row->SetPrereqCivic(nullptr);
        q.check(!row->m_PrereqCivic);
        row->SetPrereqTech(nullptr);
        q.check(!row->m_PrereqTech);
        row->SetSound(nullptr);
        q.check(!row->m_Sound);
    }
}

void test_UnitOperation_XP2(sqlite3* db) {
    Statement q(db, UnitOperation_XP2CollectionBuilder::GetBuilderSql(), "iibt");
    while (q.Step()) {
        std::unique_ptr<UnitOperation_XP2> row(UnitOperation_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetCO2Production());
        q.value(2, row->IsIsDisabled());
        q.value(3, row->m_OperationType);
        q.hash(3, row->GetOperationTypeHash());
        q.getter(3, row->GetTypeName(), false);
        row->SetOperationType(nullptr);
        q.check(row->m_OperationType.empty() && !row->m_OperationTypeHash);
    }
}

void test_UnitPromotion(sqlite3* db) {
    Statement q(db, UnitPromotionCollectionBuilder::GetBuilderSql(), "iititTTt");
    while (q.Step()) {
        std::unique_ptr<UnitPromotion> row(UnitPromotionCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Column);
        q.value(2, row->m_Description);
        q.value(3, row->GetLevel());
        q.value(4, row->m_Name);
        q.getter(4, row->GetName(), false);
        q.value(5, row->m_PromotionClass);
        q.hash(5, row->GetPromotionClassHash());
        q.value(6, row->m_Specialization);
        q.value(7, row->m_UnitPromotionType);
        q.hash(7, row->m_UnitPromotionTypeHash);
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetPromotionClass(nullptr);
        q.check(!row->m_PromotionClass && !row->m_PromotionClassHash);
        row->SetSpecialization(nullptr);
        q.check(!row->m_Specialization);
        row->SetUnitPromotionType(nullptr);
        q.check(row->m_UnitPromotionType.empty() && !row->m_UnitPromotionTypeHash);
    }
}

void test_UnitPromotionClass(sqlite3* db) {
    Statement q(db, UnitPromotionClassCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<UnitPromotionClass> row(UnitPromotionClassCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.getter(1, row->GetName(), false);
        q.value(2, row->m_PromotionClassType);
        q.hash(2, row->GetPromotionClassTypeHash());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetPromotionClassType(nullptr);
        q.check(row->m_PromotionClassType.empty() && !row->m_PromotionClassTypeHash);
    }
}

void test_UnitPromotionPrereq(sqlite3* db) {
    Statement q(db, UnitPromotionPrereqCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<UnitPromotionPrereq> row(UnitPromotionPrereqCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_PrereqUnitPromotion);
        q.value(2, row->m_UnitPromotion);
        row->SetPrereqUnitPromotion(nullptr);
        q.check(row->m_PrereqUnitPromotion.empty());
        row->SetUnitPromotion(nullptr);
        q.check(row->m_UnitPromotion.empty());
    }
}

void test_UnitReplace(sqlite3* db) {
    Statement q(db, UnitReplaceCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<UnitReplace> row(UnitReplaceCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_CivUniqueUnitType);
        q.hash(1, row->m_CivUniqueUnitTypeHash);
        q.getter(1, row->GetTypeName(), false);
        q.value(2, row->m_ReplacesUnitType);
        row->SetCivUniqueUnitType(nullptr);
        q.check(row->m_CivUniqueUnitType.empty() && !row->m_CivUniqueUnitTypeHash);
        row->SetReplacesUnitType(nullptr);
        q.check(row->m_ReplacesUnitType.empty());
    }
}

void test_UnitRetreat_XP1(sqlite3* db) {
    Statement q(db, UnitRetreat_XP1CollectionBuilder::GetBuilderSql(), "iTTtt");
    while (q.Step()) {
        std::unique_ptr<UnitRetreat_XP1> row(UnitRetreat_XP1CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_BuildingType);
        q.hash(1, row->GetBuildingTypeHash());
        q.value(2, row->m_ImprovementType);
        q.hash(2, row->GetImprovementTypeHash());
        q.value(3, row->m_UnitRetreatType);
        q.hash(3, row->m_UnitRetreatTypeHash);
        q.value(4, row->m_UnitType);
        q.hash(4, row->GetUnitTypeHash());
        row->SetBuildingType(nullptr);
        q.check(!row->m_BuildingType && !row->m_BuildingTypeHash);
        row->SetImprovementType(nullptr);
        q.check(!row->m_ImprovementType && !row->m_ImprovementTypeHash);
        row->SetUnitRetreatType(nullptr);
        q.check(row->m_UnitRetreatType.empty() && !row->m_UnitRetreatTypeHash);
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty() && !row->m_UnitTypeHash);
    }
}

void test_UnitUpgrade(sqlite3* db) {
    Statement q(db, UnitUpgradeCollectionBuilder::GetBuilderSql(), "itt");
    while (q.Step()) {
        std::unique_ptr<UnitUpgrade> row(UnitUpgradeCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Unit);
        q.hash(1, row->m_UnitHash);
        q.value(2, row->m_UpgradeUnit);
        row->SetUnit(nullptr);
        q.check(row->m_Unit.empty() && !row->m_UnitHash);
        row->SetUpgradeUnit(nullptr);
        q.check(row->m_UpgradeUnit.empty());
    }
}

void test_Unit_BuildingPrereq(sqlite3* db) {
    Statement q(db, Unit_BuildingPrereqCollectionBuilder::GetBuilderSql(), "iitt");
    while (q.Step()) {
        std::unique_ptr<Unit_BuildingPrereq> row(Unit_BuildingPrereqCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetNumSupported());
        q.value(2, row->m_PrereqBuilding);
        q.value(3, row->m_Unit);
        row->SetPrereqBuilding(nullptr);
        q.check(row->m_PrereqBuilding.empty());
        row->SetUnit(nullptr);
        q.check(row->m_Unit.empty());
    }
}

void test_Unit_MODE(sqlite3* db) {
    Statement q(db, Unit_MODECollectionBuilder::GetBuilderSql(), "iit");
    while (q.Step()) {
        std::unique_ptr<Unit_MODE> row(Unit_MODECollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetActionCharges());
        q.value(2, row->m_UnitType);
        q.hash(2, row->m_UnitTypeHash);
        q.getter(2, row->GetTypeName(), false);
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty() && !row->m_UnitTypeHash);
    }
}

void test_Unit_RebellionTag(sqlite3* db) {
    Statement q(db, Unit_RebellionTagCollectionBuilder::GetBuilderSql(), "iTiit");
    while (q.Step()) {
        std::unique_ptr<Unit_RebellionTag> row(Unit_RebellionTagCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_ForbiddenTag);
        q.value(2, row->GetNumCreated());
        q.value(3, row->GetRebellionLevel());
        q.value(4, row->m_Tag);
        row->SetForbiddenTag(nullptr);
        q.check(!row->m_ForbiddenTag);
        row->SetTag(nullptr);
        q.check(row->m_Tag.empty());
    }
}

void test_Unit_RockbandResult_XP2(sqlite3* db) {
    Statement q(db, Unit_RockbandResult_XP2CollectionBuilder::GetBuilderSql(), "iiitbbbtiti");
    while (q.Step()) {
        std::unique_ptr<Unit_RockbandResult_XP2> row(Unit_RockbandResult_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->GetAlbumSales());
        q.value(2, row->GetBaseProbability());
        q.value(3, row->m_Description);
        q.value(4, row->IsDies());
        q.value(5, row->IsExtraPromotion());
        q.value(6, row->IsGainsLevel());
        q.value(7, row->m_Name);
        q.getter(7, row->GetName(), false);
        q.value(8, row->m_PerformanceStars);
        q.value(9, row->m_ResultType);
        q.hash(9, row->m_ResultTypeHash);
        q.getter(9, row->GetTypeName(), false);
        q.value(10, row->GetTourismBomb());
        row->SetDescription(nullptr);
        q.check(row->m_Description.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetResultType(nullptr);
        q.check(row->m_ResultType.empty() && !row->m_ResultTypeHash);
    }
}

void test_Unit_XP2(sqlite3* db) {
    Statement q(db, Unit_XP2CollectionBuilder::GetBuilderSql(), "ibbbbbiiTibt");
    while (q.Step()) {
        std::unique_ptr<Unit_XP2> row(Unit_XP2CollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->IsCanCauseDisasters());
        q.value(2, row->IsCanEarnExperience());
        q.value(3, row->IsCanFormMilitaryFormation());
        q.value(4, row->m_CanSacrificeUnits);
        q.value(5, row->IsMajorCivOnly());
        q.value(6, row->GetResourceCost());
        q.value(7, row->GetResourceMaintenanceAmount());
        q.value(8, row->m_ResourceMaintenanceType);
        q.hash(8, row->GetResourceMaintenanceTypeHash());
        q.value(9, row->GetTourismBomb());
        q.value(10, row->IsTourismBombPossible());
        q.value(11, row->m_UnitType);
        q.hash(11, row->m_UnitTypeHash);
        q.getter(11, row->GetTypeName(), false);
        row->SetResourceMaintenanceType(nullptr);
        q.check(!row->m_ResourceMaintenanceType && !row->m_ResourceMaintenanceTypeHash);
        row->SetUnitType(nullptr);
        q.check(row->m_UnitType.empty() && !row->m_UnitTypeHash);
    }
}

void test_Victory(sqlite3* db) {
    Statement q(db, VictoryCollectionBuilder::GetBuilderSql(), "itiTbTtBtbt");
    while (q.Step()) {
        std::unique_ptr<Victory> row(VictoryCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Blurb);
        q.value(2, row->GetCriticalPercentage());
        q.value(3, row->m_Description);
        q.value(4, row->IsEnabledByDefault());
        q.value(5, row->m_Icon);
        q.value(6, row->m_Name);
        q.getter(6, row->GetName(), false);
        q.value(7, row->m_OneMoreTurn);
        q.value(8, row->m_RequirementSetId);
        q.value(9, row->IsRequiresMultipleTeams());
        q.value(10, row->m_VictoryType);
        q.hash(10, row->GetVictoryTypeHash());
        q.getter(10, row->GetVictoryType(), false);
        row->SetBlurb(nullptr);
        q.check(row->m_Blurb.empty());
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetIcon(nullptr);
        q.check(!row->m_Icon);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetRequirementSetId(nullptr);
        q.check(row->m_RequirementSetId.empty());
        row->SetVictoryType(nullptr);
        q.check(row->m_VictoryType.empty() && !row->m_VictoryTypeHash);
    }
}

void test_Visibility(sqlite3* db) {
    Statement q(db, VisibilityCollectionBuilder::GetBuilderSql(), "itbt");
    while (q.Step()) {
        std::unique_ptr<Visibility> row(VisibilityCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->m_Name);
        q.value(2, row->m_RevealAgendas);
        q.value(3, row->m_VisibilityType);
        q.hash(3, row->m_VisibilityTypeHash);
        q.getter(3, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetVisibilityType(nullptr);
        q.check(row->m_VisibilityType.empty() && !row->m_VisibilityTypeHash);
    }
}

void test_Visibility_XP2(sqlite3* db) {
    Statement q(db, Visibility_XP2CollectionBuilder::GetBuilderSql(), "ibbt");
    while (q.Step()) {
        std::unique_ptr<Visibility_XP2> row(Visibility_XP2CollectionBuilder::BuildDefinition(&q));
        q.getter(3, row->GetTypeName(), false);
        row->SetVisibilityType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_VotingBlocker(sqlite3* db) {
    Statement q(db, VotingBlockerCollectionBuilder::GetBuilderSql(), "itbbt");
    while (q.Step()) {
        std::unique_ptr<VotingBlocker> row(VotingBlockerCollectionBuilder::BuildDefinition(&q));
        q.value(2, row->IsNoDownvote());
        q.value(3, row->IsNoUpvote());
        q.getter(4, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        row->SetVotingBlockerType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_WMD(sqlite3* db) {
    Statement q(db, WMDCollectionBuilder::GetBuilderSql(), "ibbbbbbiiiitt");
    while (q.Step()) {
        std::unique_ptr<WMD> row(WMDCollectionBuilder::BuildDefinition(&q));
        q.value(1, row->IsAffectBuildings());
        q.value(2, row->IsAffectImprovements());
        q.value(3, row->IsAffectPopulation());
        q.value(5, row->IsAffectRoutes());
        q.value(6, row->IsAffectUnits());
        q.value(7, row->GetBlastRadius());
        q.value(8, row->GetFalloutDuration());
        q.value(9, row->GetICBMStrikeRange());
        q.value(10, row->GetMaintenance());
        q.getter(11, row->GetName(), false);
        q.getter(12, row->GetTypeName(), false);
        row->SetName(nullptr);
        q.check(row->GetName()[0] == 0);
        row->SetWeaponType(nullptr);
        q.check(row->GetTypeName()[0] == 0);
    }
}

void test_War(sqlite3* db) {
    Statement q(db, WarCollectionBuilder::GetBuilderSql(), "iTTt");
    while (q.Step()) {
        std::unique_ptr<War> row(WarCollectionBuilder::BuildDefinition(&q));
        q.check(row->m_DatabaseRowId == q.pass - 5);
        q.value(1, row->m_Description);
        q.value(2, row->m_Name);
        q.value(3, row->m_WarType);
        q.hash(3, row->GetWarTypeHash());
        q.getter(3, row->GetTypeName(), false);
        row->SetDescription(nullptr);
        q.check(!row->m_Description);
        row->SetName(nullptr);
        q.check(!row->m_Name);
        row->SetWarType(nullptr);
        q.check(row->m_WarType.empty() && !row->m_WarTypeHash);
    }
}

void test_Yield(sqlite3* db) {
    Statement q(db, YieldCollectionBuilder::GetBuilderSql(), "ifttft");
    while (q.Step()) {
        std::unique_ptr<Yield> row(YieldCollectionBuilder::BuildDefinition(&q));
        q.check(row->GetDatabaseRowId() == q.pass - 5);
        q.value(1, row->GetDefaultValue());
        q.value(2, row->m_IconString);
        q.value(3, row->m_Name);
        q.value(4, row->m_OccupiedCityChange);
        q.value(5, row->m_YieldType);
        q.hash(5, row->GetYieldTypeHash());
        row->SetIconString(nullptr);
        q.check(row->m_IconString.empty());
        row->SetName(nullptr);
        q.check(row->m_Name.empty());
        row->SetYieldType(nullptr);
        q.check(row->m_YieldType.empty() && !row->m_YieldTypeHash);
    }
}

} // namespace

int main() {
    sqlite3* db{};
    if (sqlite3_open(":memory:", &db)) throw std::runtime_error("open");
    test_Boost(db);
    test_Building_XP2(db);
    test_Feature(db);
    test_GameSpeed(db);
    test_Government(db);
    test_GovernorCannotAssign(db);
    test_Governor(db);
    test_Improvement_XP2(db);
    test_Project(db);
    test_Resolution(db);
    test_Resource(db);
    test_Resource_Consumption(db);
    test_Resource_ValidFeature(db);
    test_Route(db);
    test_Route_ResourceCost(db);
    test_Route_XP2(db);
    test_ScoringLineItem(db);
    test_StartEra(db);
    test_Terrain(db);
    test_TurnPhase(db);
    test_TurnSegment(db);
    test_UnitOperation(db);
    test_Adjacency_YieldChange(db);
    test_Adjacent_AppealYieldChange(db);
    test_Agenda(db);
    test_AgendaPreferredLeader(db);
    test_AgendaTag(db);
    test_AgendaTrait(db);
    test_AiBuildSpecialization(db);
    test_AiEvent(db);
    test_AiList(db);
    test_AiOperationType(db);
    test_AiScoutUse(db);
    test_Alliance(db);
    test_AllianceEffect(db);
    test_AllowedMove(db);
    test_AppealHousingChange(db);
    test_BarbarianAttackForce(db);
    test_BarbarianTribe(db);
    test_BarbarianTribeForce(db);
    test_BarbarianTribeName(db);
    test_BarbarianTribe_ExtraUnit(db);
    test_BarbarianTribe_MapCondition(db);
    test_BarbarianTribe_MapConditionSet(db);
    test_BarbarianTribe_UnitCondition(db);
    test_BehaviorTree(db);
    test_Belief(db);
    test_BeliefClass(db);
    test_BonusMinorStartingUnit(db);
    test_BoostHandler(db);
    test_BoostName(db);
    test_Building(db);
    test_BuildingCondition(db);
    test_BuildingPrereq(db);
    test_BuildingReplace(db);
    test_Building_BuildChargeProduction(db);
    test_Building_CitizenYieldChange(db);
    test_Building_GreatPersonPoint(db);
    test_Building_GreatWork(db);
    test_Building_ResourceCost(db);
    test_Building_TourismBomb_XP2(db);
    test_Building_YieldChange(db);
    test_Building_YieldChangeBonusWithPower(db);
    test_Building_YieldDistrictCopy(db);
    test_Building_YieldPerEra(db);
    test_Calendar(db);
    test_CityEvent(db);
    test_CityName(db);
    test_Civilization(db);
    test_CivilizationCitizenName(db);
    test_CivilizationLeader(db);
    test_CivilizationLevel(db);
    test_CivilizationTrait(db);
    test_CoastalLowland(db);
    test_CommemorationModifiers(db);
    test_CommemorationType(db);
    test_ComplimentModifiers(db);
    test_CongressAiChange(db);
    test_Continent(db);
    test_CorporationName(db);
    test_DealItem(db);
    test_Defeat(db);
    test_DeforestationEffect(db);
    test_DeforestationLevel(db);
    test_Difficulty(db);
    test_DiplomaticAction(db);
    test_DiplomaticAction_XP1(db);
    test_DiplomaticAction_XP2(db);
    test_DiplomaticStartState(db);
    test_DiplomaticState(db);
    test_DiplomaticStateAction(db);
    test_DiplomaticStateTransition(db);
    test_DiplomaticTrigger(db);
    test_DiplomaticTriggeredTransition(db);
    test_DiplomaticTriggers_RequiredState(db);
    test_DiplomaticVisibilitySource(db);
    test_DiplomaticVisibilitySource_XP1(db);
    test_Discussion(db);
    test_District(db);
    test_DistrictReplace(db);
    test_District_BuildChargeProduction(db);
    test_District_CitizenGreatPersonPoint(db);
    test_District_CitizenYieldChange(db);
    test_District_GreatPersonPoint(db);
    test_District_TradeRouteYield(db);
    test_District_XP2(db);
    test_EmergencyAlliance(db);
    test_EmergencyAlliance_XP2(db);
    test_EmergencyBuff(db);
    test_EmergencyGoalText(db);
    test_EmergencyReward(db);
    test_EmergencyScoreSource(db);
    test_EmergencyText(db);
    test_Era(db);
    test_Era_XP1(db);
    test_Era_XP2(db);
    test_ExcludedAdjacency(db);
    test_ExcludedDistrict(db);
    test_ExcludedGreatPersonClass(db);
    test_ExclusiveAgenda(db);
    test_FavoredReligion(db);
    test_Feature_AdjacentYield(db);
    test_Feature_Floodplain(db);
    test_Feature_Remove(db);
    test_Feature_UnitMovement(db);
    test_Feature_XP2(db);
    test_Feature_YieldChange(db);
    test_Flavor(db);
    test_GameSpeed_Duration(db);
    test_GameSpeed_Scaling(db);
    test_GameSpeed_Turn(db);
    test_GoodyHut(db);
    test_GoodyHutSubType(db);
    test_GoodyHutSubType_XP2(db);
    test_Gossip(db);
    test_GovernmentBonusName(db);
    test_GovernmentSlot(db);
    test_GovernmentTier(db);
    test_Government_SlotCount(db);
    test_Government_XP2(db);
    test_GovernorModifiers(db);
    test_GovernorPromotion(db);
    test_GovernorPromotionCondition(db);
    test_GovernorPromotionModifier(db);
    test_GovernorPromotionPrereq(db);
    test_GovernorPromotionSet(db);
    test_GovernorReplace(db);
    test_Governor_XP2(db);
    test_GreatPersonClass(db);
    test_GreatPersonIndividual(db);
    test_GreatWork(db);
    test_GreatWorkModifier(db);
    test_GreatWorkObjectType(db);
    test_GreatWorkSlotType(db);
    test_GreatWork_ImprovementType(db);
    test_GreatWork_MODE(db);
    test_GreatWork_ValidSubType(db);
    test_GreatWork_YieldChange(db);
    test_Happiness(db);
    test_Happiness_XP1(db);
    test_HeroClass(db);
    test_HeroClassProgression(db);
    test_HeroClassUnitCommand(db);
    test_Improvement(db);
    test_Improvement_Adjacency(db);
    test_Improvement_BonusYieldChange(db);
    test_Improvement_InvalidAdjacentFeature(db);
    test_Improvement_MODE(db);
    test_Improvement_Tourism(db);
    test_Improvement_ValidAdjacentResource(db);
    test_Improvement_ValidAdjacentTerrain(db);
    test_Improvement_ValidBuildUnit(db);
    test_Improvement_ValidFeature(db);
    test_Improvement_ValidResource(db);
    test_Improvement_ValidTerrain(db);
    test_Improvement_YieldChange(db);
    test_Improvement_YieldsOutsideTerritory(db);
    test_Kind(db);
    test_Leader(db);
    test_LeaderTrait(db);
    test_Leader_XP2(db);
    test_LoyaltyLevel(db);
    test_MajorStartingUnit(db);
    test_Map(db);
    test_MapTemperature(db);
    test_Map_GreatPersonClass(db);
    test_Map_XP2(db);
    test_MinorCivBonus(db);
    test_Moment(db);
    test_MomentDataType(db);
    test_MomentIllustration(db);
    test_MomentIllustrationType(db);
    test_Month(db);
    test_MutuallyExclusiveBuilding(db);
    test_MutuallyExclusiveDistrict(db);
    test_NamedDesert(db);
    test_NamedDesertCivilization(db);
    test_NamedLake(db);
    test_NamedLakeCivilization(db);
    test_NamedMountain(db);
    test_NamedMountainCivilization(db);
    test_NamedOcean(db);
    test_NamedOceanCivilization(db);
    test_NamedRiver(db);
    test_NamedRiverCivilization(db);
    test_NamedSea(db);
    test_NamedSeaCivilization(db);
    test_NamedVolcano(db);
    test_NamedVolcanoCivilization(db);
    test_NodeDefinition(db);
    test_Notification(db);
    test_ObsoletePolicy(db);
    test_PlotEvalCondition(db);
    test_Policy(db);
    test_PolicyModifier(db);
    test_Policy_GovernmentExclusive_XP2(db);
    test_Policy_XP1(db);
    test_PrevailingWind(db);
    test_ProjectPrereq(db);
    test_Project_BuildingCost(db);
    test_Project_GreatPersonPoint(db);
    test_Project_MODE(db);
    test_Project_ResourceCost(db);
    test_Project_XP1(db);
    test_Project_XP2(db);
    test_Project_YieldConversion(db);
    test_ProposalBlocker(db);
    test_ProposalType(db);
    test_PseudoYield(db);
    test_Quest(db);
    test_RandomAgenda(db);
    test_RandomAgendaCivicTag(db);
    test_RandomAgendaEraTag(db);
    test_RandomAgendaForCivic(db);
    test_RandomAgendaInEra(db);
    test_RandomAgenda_XP2(db);
    test_RandomEvent(db);
    test_RandomEvent_Damage(db);
    test_RandomEvent_DamagedUnit(db);
    test_RandomEvent_Feature(db);
    test_RandomEvent_Frequency(db);
    test_RandomEvent_ImprovementPlacement(db);
    test_RandomEvent_Notification(db);
    test_RandomEvent_PillagedBuilding(db);
    test_RandomEvent_PillagedDistrict(db);
    test_RandomEvent_PillagedImprovement(db);
    test_RandomEvent_Terrain(db);
    test_RandomEvent_Yield(db);
    test_RealismSetting(db);
    test_Religion(db);
    test_ResolutionEffect(db);
    test_ResourceCorporation(db);
    test_ResourceIndustry(db);
    test_Resource_Condition(db);
    test_Resource_Distribution(db);
    test_Resource_Harvest(db);
    test_Resource_SeaLuxury(db);
    test_Resource_SeaStrategic(db);
    test_Resource_TradeRouteYield(db);
    test_Resource_YieldChange(db);
    test_Route_ValidBuildUnit(db);
    test_SavingType(db);
    test_ScenarioSpecificCommand(db);
    test_ScoringCategory(db);
    test_Season(db);
    test_SecretSociety(db);
    test_SettlementPreference(db);
    test_StartBiasFeature(db);
    test_StartBiasResource(db);
    test_StartBiasRiver(db);
    test_StartBiasTerrain(db);
    test_StartEra_XP2(db);
    test_StartingBoostedCivic(db);
    test_StartingBoostedTechnology(db);
    test_StartingBuilding(db);
    test_StartingCivic(db);
    test_StartingGovernment(db);
    test_Strategy(db);
    test_StrategyCondition(db);
    test_Strategy_Priority(db);
    test_Strategy_YieldPriority(db);
    test_TargetType(db);
    test_TerrainClass(db);
    test_Terrain_YieldChange(db);
    test_Trait(db);
    test_TraitModifier(db);
    test_TriggeredBehaviorTree(db);
    test_TurnTimer(db);
    test_Type(db);
    test_Unit(db);
    test_UnitAbility(db);
    test_UnitAbilityModifier(db);
    test_UnitAiInfo(db);
    test_UnitAiType(db);
    test_UnitCapture(db);
    test_UnitCommand(db);
    test_UnitOperation_XP2(db);
    test_UnitPromotion(db);
    test_UnitPromotionClass(db);
    test_UnitPromotionPrereq(db);
    test_UnitReplace(db);
    test_UnitRetreat_XP1(db);
    test_UnitUpgrade(db);
    test_Unit_BuildingPrereq(db);
    test_Unit_MODE(db);
    test_Unit_RebellionTag(db);
    test_Unit_RockbandResult_XP2(db);
    test_Unit_XP2(db);
    test_Victory(db);
    test_Visibility(db);
    test_Visibility_XP2(db);
    test_VotingBlocker(db);
    test_WMD(db);
    test_War(db);
    test_Yield(db);
    if (sqlite3_close(db)) throw std::runtime_error("close");
}
