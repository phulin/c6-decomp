#include "GameCore/Definition/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/KindCollectionBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/LeaderTraitCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/MapCollectionBuilder.hpp"
#include "GameCore/Definition/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/Map_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/MomentCollectionBuilder.hpp"
#include "GameCore/Definition/MomentCommemorationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentObsoleteEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Month.hpp"
#include "GameCore/Definition/MonthCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "GameCore/Definition/NamedOceanCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedOceanCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedSeaCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicySlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Policy_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/PrevailingWindCollectionBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/ProjectPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectVisualBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Project_XP2BuildingCostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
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
#include "GameCore/Definition/Building_ResourceCost.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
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
#include "GameCore/Definition/Discussion.hpp"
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
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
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
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "au/GameCore/Definition/Repository/ImprovementsToProjects.cpp.h"

namespace GameCore::Definition {



















































































































































} // namespace GameCore::Definition
