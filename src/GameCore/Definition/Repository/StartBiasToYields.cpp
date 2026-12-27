#include "GameCore/Definition/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/StartBiasTerrainCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definition/StartEraCollectionBuilder.hpp"
#include "GameCore/Definition/StartEraEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Definition/StartEra_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "GameCore/Definition/StartingBoostedCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBoostedCivicCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBoostedCivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/StartingBuildingDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuildingDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingBuildingEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/StartingCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingCivicCollectionBuilder.hpp"
#include "GameCore/Definition/StartingCivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/StartingGovernmentCollectionBuilder.hpp"
#include "GameCore/Definition/StartingGovernmentEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartingGovernmentGovernmentReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCollectionBuilder.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/StrategyConditionCollectionBuilder.hpp"
#include "GameCore/Definition/StrategyConditionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/StrategyConditionStrategyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StrategyPriorityCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/StrategyVictoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StrategyYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_PriorityCollectionBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityCollectionBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/TechnologyBoostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyEmbarkUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyMandatoryObsoleteTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyObsoleteTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPolicyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TechnologyUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/Technology_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/TerrainClassCollectionBuilder.hpp"
#include "GameCore/Definition/TerrainClassTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainTerrainClassesPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainValidResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Terrain_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Terrain_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/TraitCollectionBuilder.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TraitModifierCollectionBuilder.hpp"
#include "GameCore/Definition/TraitModifierCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Definition/TurnPhaseActiveSegmentPropertyBuilder.hpp"
#include "GameCore/Definition/TurnPhaseCollectionBuilder.hpp"
#include "GameCore/Definition/TurnPhaseInactiveSegmentPropertyBuilder.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Definition/TurnSegmentCollectionBuilder.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/TurnTimerCollectionBuilder.hpp"
#include "GameCore/Definition/Type.hpp"
#include "GameCore/Definition/TypeCollectionBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAbilityModifierCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAbilityUnitAbilityModifierCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitBaseUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitCaptureCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCaptureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollectionBuilder.hpp"
#include "GameCore/Definition/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitCommandPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitMandatoryObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitMandatoryObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/UnitOperationCollectionBuilder.hpp"
#include "GameCore/Definition/UnitOperationPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitOperationPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definition/UnitOperation_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/UnitPrereqBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitPromotionClassCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
#include "GameCore/Definition/UnitPromotionPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/UnitReplaceBaseUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/UnitReplaceReplacementUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/UnitRetreat_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/UnitStrategicResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/UnitUpgradeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitUpgradeUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitUpgradeUpgradeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "GameCore/Definition/Unit_RebellionTagCollectionBuilder.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Unit_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Unit_XP2ResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/VictoryCollectionBuilder.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/VisibilityCollectionBuilder.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Definition/Visibility_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/VotingBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/WMDCollectionBuilder.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/WarCollectionBuilder.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/YieldCollectionBuilder.hpp"
#include "GameCore/Definition/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/YieldImprovementChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/YieldResourceChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/YieldTerrainChange_RefsPropertyBuilder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "au/GameCore/Definition/Repository/StartBiasToYields.cpp.h"

namespace GameCore::Definition {

































































































































































































} // namespace GameCore::Definition
