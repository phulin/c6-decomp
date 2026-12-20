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

namespace GameCore::Definition {

// Linux XP2 RVA 0x2211b10
void ResolveReferences_StartBiasTerrainCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasTerrainCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasTerrainCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b20
void ResolveReferences_StartBiasTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    StartBiasTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b30
void ResolveReferences_StartEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartEraCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b40
void ResolveReferences_StartingBoostedCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    StartingBoostedCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b50
void ResolveReferences_StartingBoostedCivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedCivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBoostedCivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b60
void ResolveReferences_StartingBoostedTechnologyEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBoostedTechnologyEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b70
void ResolveReferences_StartingBoostedTechnologyTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    StartingBoostedTechnologyTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b80
void ResolveReferences_StartingBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    StartingBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b90
void ResolveReferences_StartingBuildingDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    StartingBuildingDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ba0
void ResolveReferences_StartingBuildingDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    StartingBuildingDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211bb0
void ResolveReferences_StartingBuildingEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBuildingEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211bc0
void ResolveReferences_StartingCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    StartingCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211bd0
void ResolveReferences_StartingCivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingCivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211be0
void ResolveReferences_StartingGovernmentEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingGovernmentEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211bf0
void ResolveReferences_StartingGovernmentGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    StartingGovernmentGovernmentReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c00
void ResolveReferences_StrategyConditionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::StrategyConditionCollection & targets) {
    StrategyConditionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c10
void ResolveReferences_StrategyPriorityCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::Strategy_PriorityCollection & targets) {
    StrategyPriorityCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c20
void ResolveReferences_StrategyVictoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::VictoryCollection & targets) {
    StrategyVictoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c30
void ResolveReferences_StrategyYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::Strategy_YieldPriorityCollection & targets) {
    StrategyYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c40
void ResolveReferences_Strategy_YieldPriorityPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c50
void ResolveReferences_Strategy_YieldPriorityYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Strategy_YieldPriorityYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c60
void ResolveReferences_StrategyConditionStrategyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyConditionCollection & rows, const GameCore::Definition::StrategyCollection & targets) {
    StrategyConditionStrategyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c70
void ResolveReferences_TechnologyBoostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::BoostCollection & targets) {
    TechnologyBoostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c80
void ResolveReferences_TechnologyBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    TechnologyBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c90
void ResolveReferences_TechnologyDistrictCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    TechnologyDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ca0
void ResolveReferences_TechnologyEmbarkUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyEmbarkUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cb0
void ResolveReferences_TechnologyEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::EraCollection & targets) {
    TechnologyEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cc0
void ResolveReferences_TechnologyImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    TechnologyImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cd0
void ResolveReferences_TechnologyImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    TechnologyImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ce0
void ResolveReferences_TechnologyMandatoryObsoleteTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cf0
void ResolveReferences_TechnologyObsoleteTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d00
void ResolveReferences_TechnologyPolicyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    TechnologyPolicyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d10
void ResolveReferences_TechnologyPrereqTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::TechnologyPrereqCollection & targets) {
    TechnologyPrereqTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d20
void ResolveReferences_TechnologyProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    TechnologyProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d30
void ResolveReferences_TechnologyUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d40
void ResolveReferences_TechnologyPrereqPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyPrereqPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d50
void ResolveReferences_TechnologyPrereqTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyPrereqTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d60
void ResolveReferences_TechnologyRandomCostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyRandomCostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyRandomCostTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d70
void ResolveReferences_TerrainImprovementAdjacentTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & targets) {
    TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d80
void ResolveReferences_TerrainImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::Improvement_ValidTerrainCollection & targets) {
    TerrainImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d90
void ResolveReferences_TerrainStartBiasTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::StartBiasTerrainCollection & targets) {
    TerrainStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211da0
void ResolveReferences_TerrainTerrainClasses(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::TerrainClassCollection & targets) {
    TerrainTerrainClassesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211db0
void ResolveReferences_TerrainValidResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    TerrainValidResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211dc0
void ResolveReferences_Terrain_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Terrain_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Terrain_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211dd0
void ResolveReferences_TerrainClassTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainClassCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    TerrainClassTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211de0
void ResolveReferences_TraitModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TraitCollection & rows, const GameCore::Definition::TraitModifierCollection & targets) {
    TraitModifierCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211df0
void ResolveReferences_TriggeredBehaviorTreeEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & rows, const GameCore::Definition::AiEventCollection & targets) {
    TriggeredBehaviorTreeEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e00
void ResolveReferences_TriggeredBehaviorTreeTreeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & rows, const GameCore::Definition::BehaviorTreeCollection & targets) {
    TriggeredBehaviorTreeTreeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e10
void ResolveReferences_TurnPhaseActiveSegment(::Database::IDatabaseConnection1 * db, GameCore::Definition::TurnPhaseCollection & rows, const GameCore::Definition::TurnSegmentCollection & targets) {
    TurnPhaseActiveSegmentPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e20
void ResolveReferences_TurnPhaseInactiveSegment(::Database::IDatabaseConnection1 * db, GameCore::Definition::TurnPhaseCollection & rows, const GameCore::Definition::TurnSegmentCollection & targets) {
    TurnPhaseInactiveSegmentPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e30
void ResolveReferences_UnitAiInfoCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitAiInfoCollection & targets) {
    UnitAiInfoCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e40
void ResolveReferences_UnitBaseUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitUpgradeCollection & targets) {
    UnitBaseUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e50
void ResolveReferences_UnitBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::BonusMinorStartingUnitCollection & targets) {
    UnitBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e60
void ResolveReferences_UnitCaptureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitCaptureCollection & targets) {
    UnitCaptureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e70
void ResolveReferences_UnitMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::MajorStartingUnitCollection & targets) {
    UnitMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e80
void ResolveReferences_UnitMandatoryObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitMandatoryObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e90
void ResolveReferences_UnitMandatoryObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitMandatoryObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ea0
void ResolveReferences_UnitObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211eb0
void ResolveReferences_UnitObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ec0
void ResolveReferences_UnitPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    UnitPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ed0
void ResolveReferences_UnitPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ee0
void ResolveReferences_UnitPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    UnitPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ef0
void ResolveReferences_UnitPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f00
void ResolveReferences_UnitPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitPromotionClassCollection & targets) {
    UnitPromotionClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f10
void ResolveReferences_UnitPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    UnitPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f20
void ResolveReferences_UnitReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitReplaceCollection & targets) {
    UnitReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f30
void ResolveReferences_UnitReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitReplaceCollection & targets) {
    UnitReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f40
void ResolveReferences_UnitStrategicResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    UnitStrategicResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f50
void ResolveReferences_UnitTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    UnitTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f60
void ResolveReferences_UnitUpgradeUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitUpgradeCollection & targets) {
    UnitUpgradeUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f70
void ResolveReferences_UnitYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    UnitYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f80
void ResolveReferences_Unit_BuildingPrereqPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f90
void ResolveReferences_Unit_BuildingPrereqUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Unit_BuildingPrereqUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211fa0
void ResolveReferences_Unit_XP2ResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_XP2Collection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Unit_XP2ResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211fb0
void ResolveReferences_UnitAbilityUnitAbilityModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAbilityCollection & rows, const GameCore::Definition::UnitAbilityModifierCollection & targets) {
    UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211fc0
void ResolveReferences_UnitAiInfoUnitAiTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAiInfoCollection & rows, const GameCore::Definition::UnitAiTypeCollection & targets) {
    UnitAiInfoUnitAiTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211fd0
void ResolveReferences_UnitCaptureBecomeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCaptureCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitCaptureBecomeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211fe0
void ResolveReferences_UnitCommandPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitCommandPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ff0
void ResolveReferences_UnitCommandPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitCommandPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212000
void ResolveReferences_UnitOperationPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitOperationPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212010
void ResolveReferences_UnitOperationPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitOperationPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212020
void ResolveReferences_UnitOperationTargetDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    UnitOperationTargetDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212030
void ResolveReferences_UnitPromotionPrereqUnitPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & rows, const GameCore::Definition::UnitPromotionPrereqCollection & targets) {
    UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212040
void ResolveReferences_UnitPromotionPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & rows, const GameCore::Definition::UnitPromotionClassCollection & targets) {
    UnitPromotionPromotionClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212050
void ResolveReferences_UnitPromotionClassPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionClassPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212060
void ResolveReferences_UnitPromotionClassUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitPromotionClassUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212070
void ResolveReferences_UnitPromotionPrereqPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212080
void ResolveReferences_UnitPromotionPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212090
void ResolveReferences_UnitReplaceBaseUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitReplaceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitReplaceBaseUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120a0
void ResolveReferences_UnitReplaceReplacementUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitReplaceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitReplaceReplacementUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120b0
void ResolveReferences_UnitUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120c0
void ResolveReferences_UnitUpgradeUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitUpgradeUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120d0
void ResolveReferences_YieldFeatureChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Feature_YieldChangeCollection & targets) {
    YieldFeatureChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120e0
void ResolveReferences_YieldImprovementChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Improvement_BonusYieldChangeCollection & targets) {
    YieldImprovementChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120f0
void ResolveReferences_YieldResourceChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Resource_YieldChangeCollection & targets) {
    YieldResourceChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212100
void ResolveReferences_YieldTerrainChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Terrain_YieldChangeCollection & targets) {
    YieldTerrainChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
