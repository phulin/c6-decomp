#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.parts/StartBiasTerrainCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.parts/StartBiasTerrainTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEraEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.parts/StartingBoostedCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.parts/StartingBoostedCivicEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.parts/StartingBoostedTechnologyEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.parts/StartingBoostedTechnologyTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.parts/StartingCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.parts/StartingCivicEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.parts/StartingGovernmentEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.parts/StartingGovernmentGovernmentReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyConditionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.parts/StrategyConditionStrategyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyPriorityCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyVictoryReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyYieldCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.parts/Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.parts/Strategy_YieldPriorityYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyBoostCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyBuildingCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyDistrictCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyEmbarkUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyImprovementTourismCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyMandatoryObsoleteTechCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyObsoleteTechCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyPolicyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereqPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyPrereqTechCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereqTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.parts/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClassTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainTerrainClassesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainValidResourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.parts/Terrain_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.parts/TraitModifierCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhaseActiveSegmentPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhaseInactiveSegmentPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnTimer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Type.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityUnitAbilityModifierCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.parts/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitBaseUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCaptureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommandPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMandatoryObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMandatoryObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.parts/UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.parts/UnitPromotionPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplaceBaseUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplaceReplacementUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitReplacesCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitStrategicResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitUpgradeUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgradeUpgradeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RebellionTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2ResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldImprovementChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldResourceChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldTerrainChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "au/GameCore/Definition/Repository/StartBiasToYields.cpp.h"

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
