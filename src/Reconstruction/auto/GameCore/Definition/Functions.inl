#pragma once
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeYieldTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.parts/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaSecondExclusionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.parts/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecializationPriorityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.parts/AiListMaxDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.parts/AiListMinDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/AllianceActionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForceMinDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeAttackCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.parts/BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.parts/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostingCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostingTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostGovernmentTierReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostUnit1ReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostUnit2ReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.parts/BoostHandlerBoostTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDependentBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPurchaseYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingReplacesCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRequiredFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingStartingBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingUnitsPermittedCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingValidFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingYieldDistrictCopyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingYieldsPerEraPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.parts/BuildingConditionBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.parts/BuildingPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.parts/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceBaseBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceReplacementBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.parts/Building_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPointBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCostBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.parts/Building_TourismBomb_XP2BuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2BuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.parts/Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicBoostCollectionRefPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicBuildingCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicDistrictCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicGovernmentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicImprovementTourismCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicMandatoryObsoleteCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicObsoleteCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicPolicyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicPrereqCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicStartingCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.parts/CivicRandomCostCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationCitizenNameCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationCityNameCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationReligionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevelDiplomaticStartCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeResolutionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionTargetPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionTargetPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionValidStatesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1AllianceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStateDiplomaticStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateTransitionsOutPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateValidActionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransitionBaseStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.parts/DiplomaticTriggerRequiredStateCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggers_RequiredState.parts/DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySourceTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergencyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictAdjacencyAppealYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictAdjacencyYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictAppealHousingChangeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictBuildingCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCitizenGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictExclusionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictReplacesCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictRequiredFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictStartingBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceReplacementDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.parts/District_CitizenGreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.parts/District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.parts/District_CitizenYieldChangeDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.parts/District_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.parts/District_TradeRouteYieldDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.parts/District_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceEffectsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceEmergencyTextBlockPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceGoalTextBlockPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceRewardsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2EmergencyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2ScoreSourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.parts/EmergencyBuffEmergencyRefPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraCivicCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingCivicBoostedCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingEraCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingGovernmentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingTechnologyBoostedCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraTechCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.parts/ExcludedAdjacencyTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.parts/ExcludedDistrictTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.parts/ExcludedGreatPersonClassTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.parts/ExclusiveAgendaAgendaOneReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.parts/ExclusiveAgendaAgendaTwoReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureAddCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureAdjacentFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureAdjacentTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureAdjacentYieldsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureFeatureRemoveCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureNotAdjacentTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureNotNearFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemoveTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureUnitMovementsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.parts/Feature_AdjacentYieldYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_RemoveFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_RemoveYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.parts/Feature_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeedGameSpeedScalingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeedGameSpeedTurnCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.parts/GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.parts/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHutImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHutSubTypeGoodyHutCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/GovernmentGovernmentSlotsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/GovernmentPolicyToUnlockReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/GovernmentPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/GovernmentStartingGovernmentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.parts/GovernmentTierGovernmentsOfTierPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCountGovernmentReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCountSlotReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/GovernorPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/GovernorSecretSocietyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.parts/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.parts/GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.parts/GovernorReplaceBaseGovernorReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.parts/GovernorReplaceReplacementGovernorReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassExclusionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualGreatWorkCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkGreatPersonReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkGreatWorkObjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.parts/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.parts/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClassDiscoveryMinEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClassUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.parts/HeroClassProgressionHeroClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.parts/HeroClassUnitCommandHeroClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.parts/HeroClassUnitCommandUnitCommandReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementAdjacencyYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBonusYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementInvalidAdjacentFeaturePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTourismCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidAdjacentResourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidAdjacentTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidBuildUnitsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidResourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementYieldFromAppealReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChangeImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.parts/Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.parts/Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_TourismImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_TourismPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_TourismPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.parts/Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.parts/Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.parts/Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.parts/Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResourceResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderReligionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.parts/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.parts/MajorStartingUnitEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.parts/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.parts/Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.parts/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentCommemorationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentMaximumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentMinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentObsoleteEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.parts/MutuallyExclusiveDistrictDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.parts/MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.parts/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.parts/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.parts/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.parts/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.parts/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.parts/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.parts/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.parts/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.parts/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.parts/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.parts/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.parts/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicyPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicySlotReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectVisualBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCostProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2BuildingCostCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversionYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.parts/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.parts/RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventNaturalWonderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventYieldCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEffectsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceHarvestsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourcePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourcePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.parts/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_HarvestPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.parts/Resource_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.parts/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.parts/Route_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.parts/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.parts/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.parts/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.parts/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.parts/Route_XP2RouteReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.parts/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.parts/SecretSocietyGovernorReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.parts/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.parts/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.parts/StartBiasResourceCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.parts/StartBiasResourceResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.parts/StartBiasRiverCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.parts/StartBiasTerrainCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.parts/StartBiasTerrainTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEraEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.parts/StartingBoostedCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.parts/StartingBoostedCivicEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.parts/StartingBoostedTechnologyEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.parts/StartingBoostedTechnologyTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.parts/StartingCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.parts/StartingCivicEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.parts/StartingGovernmentEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.parts/StartingGovernmentGovernmentReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyConditionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyPriorityCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyVictoryReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyYieldCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.parts/Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.parts/Strategy_YieldPriorityYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.parts/StrategyConditionStrategyReferencePropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyPrereqTechCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereqPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereqTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.parts/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainTerrainClassesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainValidResourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.parts/Terrain_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClassTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.parts/TraitModifierCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhaseActiveSegmentPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhaseInactiveSegmentPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitBaseUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCaptureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMandatoryObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMandatoryObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitReplacesCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitStrategicResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitUpgradeUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2ResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityUnitAbilityModifierCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.parts/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommandPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.parts/UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.parts/UnitPromotionPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplaceBaseUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplaceReplacementUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgradeUpgradeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldImprovementChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldResourceChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldTerrainChange_RefsPropertyBuilder.hpp"
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    Adjacency_YieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangeFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Adjacency_YieldChangeFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Adjacency_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Adjacency_YieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangeTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Adjacency_YieldChangeTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacency_YieldChangeYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Adjacent_AppealYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacent_AppealYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AgendaFirstExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaFirstExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AgendaRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    AgendaRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AgendaSecondExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaSecondExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AgendaTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    AgendaTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AgendaPreferredLeaderLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    AgendaPreferredLeaderLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AgendaTagRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaTagCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaTagRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AiBuildSpecializationPriorityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    AiBuildSpecializationPriorityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AiBuildSpecializationYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    AiBuildSpecializationYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AiListMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    AiListMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AiListMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    AiListMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_AllianceActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AllianceCollection & rows, const GameCore::Definition::DiplomaticActionCollection & targets) {
    AllianceActionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianAttackForceMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianAttackForceMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BarbarianAttackForceMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianTribeAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::BarbarianAttackForceCollection & targets) {
    BarbarianTribeAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianTribeRequiredResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BarbarianTribeRequiredResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianTribeTribeNames(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::BarbarianTribeNameCollection & targets) {
    BarbarianTribeTribeNamesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianTribeNameAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & rows, const GameCore::Definition::BarbarianAttackForceCollection & targets) {
    BarbarianTribeNameAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianTribeNameTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & rows, const GameCore::Definition::BarbarianTribeCollection & targets) {
    BarbarianTribeNameTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionCollection & rows, const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & targets) {
    BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionSetCollection & rows, const GameCore::Definition::BarbarianTribeCollection & targets) {
    BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BehaviorTreeTriggerCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BehaviorTreeCollection & rows, const GameCore::Definition::TriggeredBehaviorTreeCollection & targets) {
    BehaviorTreeTriggerCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BeliefBeliefClassTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BeliefCollection & rows, const GameCore::Definition::BeliefClassCollection & targets) {
    BeliefBeliefClassTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BonusMinorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BonusMinorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BonusMinorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::EraCollection & targets) {
    BonusMinorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BonusMinorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BonusMinorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostBoostingCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BoostBoostingCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostBoostingTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BoostBoostingTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostBoostReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::BoostNameCollection & targets) {
    BoostBoostReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BoostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BoostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BoostDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostGovernmentTierReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::GovernmentTierCollection & targets) {
    BoostGovernmentTierReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    BoostImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BoostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BoostTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostUnit1Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BoostUnit1ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostUnit2Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BoostUnit2ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BoostHandlerBoostTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostHandlerCollection & rows, const GameCore::Definition::BoostNameCollection & targets) {
    BoostHandlerBoostTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingAdjacentDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BuildingAdjacentDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingAdjacentImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    BuildingAdjacentImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingAdjacentResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BuildingAdjacentResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_CitizenYieldChangeCollection & targets) {
    BuildingCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingCityAdjacentTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    BuildingCityAdjacentTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingDependentBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingDependentBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_GreatPersonPointCollection & targets) {
    BuildingGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_GreatWorkCollection & targets) {
    BuildingGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::MutuallyExclusiveBuildingCollection & targets) {
    BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BuildingPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BuildingPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BuildingPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingPurchaseYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    BuildingPurchaseYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingReplaceCollection & targets) {
    BuildingReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingReplaceCollection & targets) {
    BuildingReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    BuildingRequiredFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    BuildingStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    BuildingTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingUnitsPermittedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BuildingUnitsPermittedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    BuildingValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    BuildingValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldChangeCollection & targets) {
    BuildingYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingYieldDistrictCopyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldDistrictCopyCollection & targets) {
    BuildingYieldDistrictCopyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingYieldsPerEra(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldPerEraCollection & targets) {
    BuildingYieldsPerEraPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingConditionBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingConditionCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingConditionBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingPrereqCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingPrereqPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingPrereqCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingReplaceBaseBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingReplaceBaseBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_BuildingReplaceReplacementBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingReplaceReplacementBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_CitizenYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_CitizenYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_GreatPersonPointBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatPersonPointCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_GreatPersonPointBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_GreatWorkValidObjectTypes(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatWorkCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    Building_GreatWorkValidObjectTypesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_ResourceCostBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_ResourceCostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_ResourceCostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Building_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_TourismBomb_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_TourismBomb_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_TourismBomb_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_YieldChangeBonusWithPowerYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_YieldDistrictCopyBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_YieldDistrictCopyBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicBoostCollectionRef(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::BoostCollection & targets) {
    CivicBoostCollectionRefPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    CivicBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicDistrictCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    CivicDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    CivicGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    CivicImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicMandatoryObsoleteCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    CivicMandatoryObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicObsoleteCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    CivicObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicPolicyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    CivicPolicyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicPrereqCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::CivicPrereqCollection & targets) {
    CivicPrereqCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicStartingCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::StartingCivicCollection & targets) {
    CivicStartingCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    CivicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicPrereqPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicPrereqPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivicRandomCostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicRandomCostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicRandomCostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationCitizenNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::CivilizationCitizenNameCollection & targets) {
    CivilizationCitizenNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationCityNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::CityNameCollection & targets) {
    CivilizationCityNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::ReligionCollection & targets) {
    CivilizationReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasFeatureCollection & targets) {
    CivilizationStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasResourceCollection & targets) {
    CivilizationStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationStartBiasRiverCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasRiverCollection & targets) {
    CivilizationStartBiasRiverCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationStartBiasTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasTerrainCollection & targets) {
    CivilizationStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    CivilizationTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CivilizationLevelDiplomaticStartCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationLevelCollection & rows, const GameCore::Definition::DiplomaticStartStateCollection & targets) {
    CivilizationLevelDiplomaticStartCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CommemorationTypeCommemorationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::CommemorationModifiersCollection & targets) {
    CommemorationTypeCommemorationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CommemorationTypeComplimentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::ComplimentModifiersCollection & targets) {
    CommemorationTypeComplimentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CommemorationTypeMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CommemorationTypeMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CommemorationTypeMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CommemorationTypeMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CongressAiChangeDiscussionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::DiscussionCollection & targets) {
    CongressAiChangeDiscussionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CongressAiChangePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    CongressAiChangePseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CongressAiChangeResolutionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::ResolutionCollection & targets) {
    CongressAiChangeResolutionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_CongressAiChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    CongressAiChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticActionInitiatorObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticActionInitiatorPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticActionInitiatorPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticActionTargetPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticActionTargetPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticActionTargetPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticActionValidStates(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticActionValidStatesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticAction_XP1AllianceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & rows, const GameCore::Definition::AllianceCollection & targets) {
    DiplomaticAction_XP1AllianceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & rows, const GameCore::Definition::CommemorationTypeCollection & targets) {
    DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStartStateDiplomaticStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStartStateOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStartStatePlayerCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStateTransitionActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateActionCollection & targets) {
    DiplomaticStateTransitionActionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStateTransitionsOut(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateTransitionCollection & targets) {
    DiplomaticStateTransitionsOutPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStateValidActions(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateActionCollection & targets) {
    DiplomaticStateValidActionsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStateActionDiplomaticActionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & rows, const GameCore::Definition::DiplomaticActionCollection & targets) {
    DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStateActionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateActionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStateTransitionBaseStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateTransitionBaseStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticStateTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticTriggerRequiredStateCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggerCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggerRequiredStateCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticTriggeredTransitionCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticTriggeredTransitionOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticTriggeredTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticTriggeredTransitionTriggerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::DiplomaticTriggerCollection & targets) {
    DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticTriggers_RequiredStateStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticVisibilitySourceGreatPersonIndividualReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::GreatPersonIndividualCollection & targets) {
    DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticVisibilitySourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticVisibilitySourceTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    DiplomaticVisibilitySourceTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiplomaticVisibilitySource_XP1TradePostTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & rows, const GameCore::Definition::TraitCollection & targets) {
    DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiscussionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & rows, const GameCore::Definition::CongressAiChangeCollection & targets) {
    DiscussionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DiscussionEmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    DiscussionEmergencyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictAdjacencyAppealYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::Adjacent_AppealYieldChangeCollection & targets) {
    DistrictAdjacencyAppealYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_AdjacencyCollection & targets) {
    DistrictAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictAppealHousingChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::AppealHousingChangeCollection & targets) {
    DistrictAppealHousingChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    DistrictBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictCitizenGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_CitizenGreatPersonPointCollection & targets) {
    DistrictCitizenGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_CitizenYieldChangeCollection & targets) {
    DistrictCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::ExcludedDistrictCollection & targets) {
    DistrictExclusionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_GreatPersonPointCollection & targets) {
    DistrictGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::MutuallyExclusiveDistrictCollection & targets) {
    DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DistrictPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DistrictPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    DistrictProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::DistrictReplaceCollection & targets) {
    DistrictReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::DistrictReplaceCollection & targets) {
    DistrictReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    DistrictRequiredFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    DistrictStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_TradeRouteYieldCollection & targets) {
    DistrictTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    DistrictTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    DistrictValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictReplaceBaseDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    DistrictReplaceBaseDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_DistrictReplaceReplacementDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    DistrictReplaceReplacementDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_AdjacencyCollection & rows, const GameCore::Definition::Adjacency_YieldChangeCollection & targets) {
    District_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_CitizenGreatPersonPointDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenGreatPersonPointCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_CitizenGreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenGreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_CitizenYieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_CitizenYieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_CitizenYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    District_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_GreatPersonPointDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_GreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_TradeRouteYieldDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_TradeRouteYieldCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_TradeRouteYieldDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_District_TradeRouteYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_TradeRouteYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    District_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyAllianceEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyBuffCollection & targets) {
    EmergencyAllianceEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyAllianceEmergencyTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyTextCollection & targets) {
    EmergencyAllianceEmergencyTextBlockPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyAllianceGoalTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyGoalTextCollection & targets) {
    EmergencyAllianceGoalTextBlockPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyAllianceRewards(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyRewardCollection & targets) {
    EmergencyAllianceRewardsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyAlliance_XP2DiscussionCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::DiscussionCollection & targets) {
    EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyAlliance_XP2EmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyAlliance_XP2ScoreSources(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::EmergencyScoreSourceCollection & targets) {
    EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EmergencyBuffEmergencyRef(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyBuffCollection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    EmergencyBuffEmergencyRefPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::BonusMinorStartingUnitCollection & targets) {
    EraBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraCivicCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    EraCivicCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::MajorStartingUnitCollection & targets) {
    EraMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    EraStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraStartingCivicBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBoostedCivicCollection & targets) {
    EraStartingCivicBoostedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraStartingCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingCivicCollection & targets) {
    EraStartingCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraStartingEraCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartEraCollection & targets) {
    EraStartingEraCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingGovernmentCollection & targets) {
    EraStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraStartingTechnologyBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBoostedTechnologyCollection & targets) {
    EraStartingTechnologyBoostedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_EraTechCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    EraTechCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ExcludedAdjacencyTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedAdjacencyCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedAdjacencyTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ExcludedDistrictTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedDistrictCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedDistrictTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ExcludedGreatPersonClassTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedGreatPersonClassCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedGreatPersonClassTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ExclusiveAgendaAgendaOneReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExclusiveAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    ExclusiveAgendaAgendaOneReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ExclusiveAgendaAgendaTwoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExclusiveAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    ExclusiveAgendaAgendaTwoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureAddCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    FeatureAddCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureAdjacentFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    FeatureAdjacentFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureAdjacentYields(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_AdjacentYieldCollection & targets) {
    FeatureAdjacentYieldsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureFeatureRemoveCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_RemoveCollection & targets) {
    FeatureFeatureRemoveCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureNotAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureNotAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureNotNearFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    FeatureNotNearFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureRemoveTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    FeatureRemoveTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::StartBiasFeatureCollection & targets) {
    FeatureStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureUnitMovements(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_UnitMovementCollection & targets) {
    FeatureUnitMovementsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_FeatureYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_YieldChangeCollection & targets) {
    FeatureYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Feature_AdjacentYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_AdjacentYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_AdjacentYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Feature_RemoveFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Feature_RemoveFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Feature_RemoveYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_RemoveYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Feature_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GameSpeedGameSpeedScalingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeedCollection & rows, const GameCore::Definition::GameSpeed_ScalingCollection & targets) {
    GameSpeedGameSpeedScalingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GameSpeedGameSpeedTurnCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeedCollection & rows, const GameCore::Definition::GameSpeed_TurnCollection & targets) {
    GameSpeedGameSpeedTurnCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GameSpeed_ScalingGameSpeedDurationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeed_ScalingCollection & rows, const GameCore::Definition::GameSpeed_DurationCollection & targets) {
    GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GameSpeed_TurnGameSpeedReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeed_TurnCollection & rows, const GameCore::Definition::GameSpeedCollection & targets) {
    GameSpeed_TurnGameSpeedReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GoodyHutImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GoodyHutCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    GoodyHutImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GoodyHutSubTypeGoodyHutCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GoodyHutCollection & rows, const GameCore::Definition::GoodyHutSubTypeCollection & targets) {
    GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernmentGovernmentSlotsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::Government_SlotCountCollection & targets) {
    GovernmentGovernmentSlotsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernmentPolicyToUnlockReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    GovernmentPolicyToUnlockReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernmentPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    GovernmentPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernmentStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::StartingGovernmentCollection & targets) {
    GovernmentStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernmentTierGovernmentsOfTier(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentTierCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    GovernmentTierGovernmentsOfTierPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Government_SlotCountGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    Government_SlotCountGovernmentReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Government_SlotCountSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & rows, const GameCore::Definition::GovernmentSlotCollection & targets) {
    Government_SlotCountSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorSecretSocietyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorCollection & rows, const GameCore::Definition::SecretSocietyCollection & targets) {
    GovernorSecretSocietyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorPromotionGovernorCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorPromotionGovernorCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorPromotionPrereqGovernorPromotions(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionConditionCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorPromotionModifierGovernorPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionModifierCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorReplaceBaseGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorReplaceBaseGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GovernorReplaceReplacementGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorReplaceReplacementGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonClassDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    GreatPersonClassDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonClassExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::ExcludedGreatPersonClassCollection & targets) {
    GreatPersonClassExclusionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonClassPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    GreatPersonClassPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    GreatPersonClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonIndividualEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GreatPersonIndividualEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonIndividualGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatPersonIndividualGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatWorkCollection & targets) {
    GreatPersonIndividualGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWorkBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatWorkBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWorkEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GreatWorkEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWorkGreatPersonReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatPersonIndividualCollection & targets) {
    GreatWorkGreatPersonReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWorkGreatWorkObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatWorkGreatWorkObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWorkYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatWork_YieldChangeCollection & targets) {
    GreatWorkYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWorkObjectTypeBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatWorkObjectTypeBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWorkObjectTypePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWork_ValidSubTypeObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatWork_ValidSubTypeObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWork_ValidSubTypeSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & rows, const GameCore::Definition::GreatWorkSlotTypeCollection & targets) {
    GreatWork_ValidSubTypeSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_GreatWork_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    GreatWork_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_HeroClassDiscoveryMinEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & rows, const GameCore::Definition::EraCollection & targets) {
    HeroClassDiscoveryMinEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_HeroClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    HeroClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_HeroClassProgressionHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassProgressionCollection & rows, const GameCore::Definition::HeroClassCollection & targets) {
    HeroClassProgressionHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_HeroClassUnitCommandHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & rows, const GameCore::Definition::HeroClassCollection & targets) {
    HeroClassUnitCommandHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_HeroClassUnitCommandUnitCommandReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & rows, const GameCore::Definition::UnitCommandCollection & targets) {
    HeroClassUnitCommandUnitCommandReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_AdjacencyCollection & targets) {
    ImprovementAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementBonusYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_BonusYieldChangeCollection & targets) {
    ImprovementBonusYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementInvalidAdjacentFeature(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & targets) {
    ImprovementInvalidAdjacentFeaturePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ImprovementPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ImprovementPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    ImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ImprovementTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementValidAdjacentResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & targets) {
    ImprovementValidAdjacentResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementValidAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & targets) {
    ImprovementValidAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidBuildUnitCollection & targets) {
    ImprovementValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    ImprovementValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementValidResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidResourceCollection & targets) {
    ImprovementValidResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    ImprovementValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_YieldChangeCollection & targets) {
    ImprovementYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ImprovementYieldFromAppealReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    ImprovementYieldFromAppealReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_AdjacencyCollection & rows, const GameCore::Definition::Adjacency_YieldChangeCollection & targets) {
    Improvement_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_BonusYieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_BonusYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Improvement_BonusYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_InvalidAdjacentFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_InvalidAdjacentFeatureImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_TourismImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_TourismImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_TourismPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_TourismPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_TourismPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_TourismPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidBuildUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Improvement_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Improvement_ValidFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidFeaturePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Improvement_ValidResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidTerrainPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_ValidTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Improvement_ValidTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Improvement_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Improvement_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_LeaderCivilizationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    LeaderCivilizationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_LeaderInheritLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    LeaderInheritLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_LeaderPreferredAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::AgendaPreferredLeaderCollection & targets) {
    LeaderPreferredAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_LeaderReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::ReligionCollection & targets) {
    LeaderReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_LeaderTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    LeaderTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MajorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    MajorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MajorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MajorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MajorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    MajorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MapGreatPersonClassesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MapCollection & rows, const GameCore::Definition::Map_GreatPersonClassCollection & targets) {
    MapGreatPersonClassesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Map_GreatPersonClassMapSizeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::MapCollection & targets) {
    Map_GreatPersonClassMapSizeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MomentCommemorationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::CommemorationTypeCollection & targets) {
    MomentCommemorationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MomentMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MomentMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MomentObsoleteEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentObsoleteEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MutuallyExclusiveBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MutuallyExclusiveDistrictDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedDesertDesertCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedDesertDesertCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedDesertCivilizationNamedDesertReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCivilizationCollection & rows, const GameCore::Definition::NamedDesertCollection & targets) {
    NamedDesertCivilizationNamedDesertReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedLakeLakeCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedLakeLakeCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedLakeCivilizationNamedLakeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCivilizationCollection & rows, const GameCore::Definition::NamedLakeCollection & targets) {
    NamedLakeCivilizationNamedLakeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedMountainMountainCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedMountainMountainCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedMountainCivilizationNamedMountainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCivilizationCollection & rows, const GameCore::Definition::NamedMountainCollection & targets) {
    NamedMountainCivilizationNamedMountainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedOceanOceanCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedOceanOceanCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedOceanCivilizationNamedOceanReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCivilizationCollection & rows, const GameCore::Definition::NamedOceanCollection & targets) {
    NamedOceanCivilizationNamedOceanReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedRiverRiverCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedRiverRiverCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedRiverCivilizationNamedRiverReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCivilizationCollection & rows, const GameCore::Definition::NamedRiverCollection & targets) {
    NamedRiverCivilizationNamedRiverReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedSeaSeaCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedSeaSeaCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedSeaCivilizationNamedSeaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCivilizationCollection & rows, const GameCore::Definition::NamedSeaCollection & targets) {
    NamedSeaCivilizationNamedSeaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedVolcanoVolcanoCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedVolcanoVolcanoCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCivilizationCollection & rows, const GameCore::Definition::NamedVolcanoCollection & targets) {
    NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ObsoletePolicyObsoletePolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyObsoletePolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ObsoletePolicyPolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyPolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_PolicyPolicyModifiers(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::PolicyModifierCollection & targets) {
    PolicyPolicyModifiersPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_PolicyPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    PolicyPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_PolicyPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    PolicyPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_PolicySlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::GovernmentSlotCollection & targets) {
    PolicySlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Policy_XP1MaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Policy_XP1MinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectAntecedantProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectAntecedantProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_GreatPersonPointCollection & targets) {
    ProjectGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ProjectPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    ProjectPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectPrereqProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectPrereqProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectPrereqResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    ProjectPrereqResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ProjectPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectRequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectRequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectVisualBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectVisualBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectYieldConversionsCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_YieldConversionCollection & targets) {
    ProjectYieldConversionsCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_BuildingCostConsumedBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_BuildingCostConsumedBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_BuildingCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_BuildingCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_GreatPersonPointProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_GreatPersonPointProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_ResourceCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_ResourceCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Project_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_XP2BuildingCostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::Project_BuildingCostCollection & targets) {
    Project_XP2BuildingCostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_XP2CreateBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2CreateBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_XP2EmergencyScoreCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::EmergencyScoreSourceCollection & targets) {
    Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_XP2RequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2RequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectPrereqPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ProjectPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_YieldConversionProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_YieldConversionProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Project_YieldConversionYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Project_YieldConversionYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgendaAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaLeaderCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    RandomAgendaLeaderCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaForCivicAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaForCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    RandomAgendaForCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaForCivicVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaForCivicVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaInEraAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaInEraAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaInEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RandomAgendaInEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgendaInEraVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaInEraVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgenda_XP2AgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgenda_XP2AgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomEventDamageCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_DamageCollection & targets) {
    RandomEventDamageCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomEventFrequencyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_FrequencyCollection & targets) {
    RandomEventFrequencyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomEventNaturalWonderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    RandomEventNaturalWonderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomEventPillagedImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_PillagedImprovementCollection & targets) {
    RandomEventPillagedImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomEventTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_TerrainCollection & targets) {
    RandomEventTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomEventYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_YieldCollection & targets) {
    RandomEventYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RandomEvent_DamageRandomEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEvent_DamageCollection & rows, const GameCore::Definition::RandomEventCollection & targets) {
    RandomEvent_DamageRandomEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResolutionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::CongressAiChangeCollection & targets) {
    ResolutionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResolutionEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::ResolutionEffectCollection & targets) {
    ResolutionEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceHarvests(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_HarvestCollection & targets) {
    ResourceHarvestsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceImprovementAdjacentResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & targets) {
    ResourceImprovementAdjacentResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidResourceCollection & targets) {
    ResourceImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourcePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ResourcePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ResourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceResourceProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ResourceResourceProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::StartBiasResourceCollection & targets) {
    ResourceStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceStrategicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    ResourceStrategicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_TradeRouteYieldCollection & targets) {
    ResourceTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    ResourceValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ResourceYieldChangeCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_YieldChangeCollection & targets) {
    ResourceYieldChangeCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Resource_ConditionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConditionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConditionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Resource_ConsumptionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConsumptionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Resource_ConsumptionTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_ConsumptionTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Resource_HarvestPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_HarvestPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Resource_HarvestYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_HarvestYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Resource_TradeRouteYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_TradeRouteYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Resource_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RoutePrereqEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RoutePrereqEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_RouteValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::Route_ValidBuildUnitCollection & targets) {
    RouteValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Route_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Route_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Route_ResourceCostRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ResourceCostRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Route_ValidBuildUnitRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ValidBuildUnitRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Route_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Route_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Route_XP2PrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Route_XP2PrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Route_XP2RouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_XP2RouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ScoringCategoryScoringLineItemCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringCategoryCollection & rows, const GameCore::Definition::ScoringLineItemCollection & targets) {
    ScoringCategoryScoringLineItemCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_ScoringLineItemCategoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringLineItemCollection & rows, const GameCore::Definition::ScoringCategoryCollection & targets) {
    ScoringLineItemCategoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_SecretSocietyGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::SecretSocietyCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    SecretSocietyGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartBiasFeatureCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasFeatureCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasFeatureCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartBiasFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    StartBiasFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartBiasResourceCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasResourceCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartBiasResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    StartBiasResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartBiasRiverCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasRiverCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartBiasTerrainCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasTerrainCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasTerrainCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartBiasTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    StartBiasTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartEraCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBoostedCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    StartingBoostedCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBoostedCivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedCivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBoostedCivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBoostedTechnologyEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBoostedTechnologyEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBoostedTechnologyTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    StartingBoostedTechnologyTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    StartingBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBuildingDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    StartingBuildingDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBuildingDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    StartingBuildingDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingBuildingEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBuildingEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    StartingCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingCivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingCivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingGovernmentEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingGovernmentEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StartingGovernmentGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    StartingGovernmentGovernmentReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StrategyConditionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::StrategyConditionCollection & targets) {
    StrategyConditionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StrategyPriorityCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::Strategy_PriorityCollection & targets) {
    StrategyPriorityCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StrategyVictoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::VictoryCollection & targets) {
    StrategyVictoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StrategyYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyCollection & rows, const GameCore::Definition::Strategy_YieldPriorityCollection & targets) {
    StrategyYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Strategy_YieldPriorityPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Strategy_YieldPriorityYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Strategy_YieldPriorityYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_StrategyConditionStrategyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StrategyConditionCollection & rows, const GameCore::Definition::StrategyCollection & targets) {
    StrategyConditionStrategyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyBoostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::BoostCollection & targets) {
    TechnologyBoostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    TechnologyBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyDistrictCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    TechnologyDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyEmbarkUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyEmbarkUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::EraCollection & targets) {
    TechnologyEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    TechnologyImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    TechnologyImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyMandatoryObsoleteTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyObsoleteTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyPolicyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    TechnologyPolicyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyPrereqTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::TechnologyPrereqCollection & targets) {
    TechnologyPrereqTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    TechnologyProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyPrereqPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyPrereqPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyPrereqTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyPrereqTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TechnologyRandomCostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyRandomCostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyRandomCostTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TerrainImprovementAdjacentTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & targets) {
    TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TerrainImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::Improvement_ValidTerrainCollection & targets) {
    TerrainImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TerrainStartBiasTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::StartBiasTerrainCollection & targets) {
    TerrainStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TerrainTerrainClasses(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::TerrainClassCollection & targets) {
    TerrainTerrainClassesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TerrainValidResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    TerrainValidResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Terrain_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Terrain_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Terrain_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TerrainClassTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainClassCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    TerrainClassTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TraitModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TraitCollection & rows, const GameCore::Definition::TraitModifierCollection & targets) {
    TraitModifierCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TriggeredBehaviorTreeEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & rows, const GameCore::Definition::AiEventCollection & targets) {
    TriggeredBehaviorTreeEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TriggeredBehaviorTreeTreeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & rows, const GameCore::Definition::BehaviorTreeCollection & targets) {
    TriggeredBehaviorTreeTreeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TurnPhaseActiveSegment(::Database::IDatabaseConnection1 * db, GameCore::Definition::TurnPhaseCollection & rows, const GameCore::Definition::TurnSegmentCollection & targets) {
    TurnPhaseActiveSegmentPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_TurnPhaseInactiveSegment(::Database::IDatabaseConnection1 * db, GameCore::Definition::TurnPhaseCollection & rows, const GameCore::Definition::TurnSegmentCollection & targets) {
    TurnPhaseInactiveSegmentPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitAiInfoCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitAiInfoCollection & targets) {
    UnitAiInfoCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitBaseUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitUpgradeCollection & targets) {
    UnitBaseUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::BonusMinorStartingUnitCollection & targets) {
    UnitBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitCaptureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitCaptureCollection & targets) {
    UnitCaptureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::MajorStartingUnitCollection & targets) {
    UnitMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitMandatoryObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitMandatoryObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitMandatoryObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitMandatoryObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    UnitPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    UnitPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitPromotionClassCollection & targets) {
    UnitPromotionClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    UnitPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitReplaceCollection & targets) {
    UnitReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitReplaceCollection & targets) {
    UnitReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitStrategicResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    UnitStrategicResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    UnitTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitUpgradeUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitUpgradeCollection & targets) {
    UnitUpgradeUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    UnitYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Unit_BuildingPrereqPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Unit_BuildingPrereqUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Unit_BuildingPrereqUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_Unit_XP2ResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_XP2Collection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Unit_XP2ResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitAbilityUnitAbilityModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAbilityCollection & rows, const GameCore::Definition::UnitAbilityModifierCollection & targets) {
    UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitAiInfoUnitAiTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAiInfoCollection & rows, const GameCore::Definition::UnitAiTypeCollection & targets) {
    UnitAiInfoUnitAiTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitCaptureBecomeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCaptureCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitCaptureBecomeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitCommandPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitCommandPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitCommandPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitCommandPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitOperationPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitOperationPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitOperationPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitOperationPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitOperationTargetDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    UnitOperationTargetDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPromotionPrereqUnitPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & rows, const GameCore::Definition::UnitPromotionPrereqCollection & targets) {
    UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPromotionPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & rows, const GameCore::Definition::UnitPromotionClassCollection & targets) {
    UnitPromotionPromotionClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPromotionClassPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionClassPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPromotionClassUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitPromotionClassUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPromotionPrereqPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitPromotionPrereqUnitPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionPrereqCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitReplaceBaseUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitReplaceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitReplaceBaseUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitReplaceReplacementUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitReplaceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitReplaceReplacementUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_UnitUpgradeUpgradeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitUpgradeCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitUpgradeUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_YieldFeatureChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Feature_YieldChangeCollection & targets) {
    YieldFeatureChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_YieldImprovementChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Improvement_BonusYieldChangeCollection & targets) {
    YieldImprovementChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_YieldResourceChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Resource_YieldChangeCollection & targets) {
    YieldResourceChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
namespace GameCore::Definition {
inline void ResolveReferences_YieldTerrainChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & rows, const GameCore::Definition::Terrain_YieldChangeCollection & targets) {
    YieldTerrainChange_RefsPropertyBuilder::ResolveReferences(db, rows, targets);
}
}
