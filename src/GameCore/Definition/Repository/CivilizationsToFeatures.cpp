#include "GameCore/Definition/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "GameCore/Definition/CivilizationLeaderCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CivilizationLevelCollectionBuilder.hpp"
#include "GameCore/Definition/CivilizationLevelDiplomaticStartCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/CivilizationTraitCollectionBuilder.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CoastalLowlandCollectionBuilder.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/CommemorationModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/CommemorationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/ComplimentModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/CongressAiChangeCollectionBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeResolutionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/ContinentCollectionBuilder.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "GameCore/Definition/CorporationNameCollectionBuilder.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/DealItemCollectionBuilder.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DefeatCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationEffectCollectionBuilder.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/DeforestationLevelCollectionBuilder.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DifficultyCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticActionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionTargetPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionTargetPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticActionValidStatesPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1AllianceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticStartStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartStateDiplomaticStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateActionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionBaseStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionsOutPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateValidActionsPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggerCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggerRequiredStateCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/DiscussionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiscussionCollectionBuilder.hpp"
#include "GameCore/Definition/DiscussionEmergencyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictAdjacencyAppealYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictAdjacencyYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictAppealHousingChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictCitizenGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictCollectionBuilder.hpp"
#include "GameCore/Definition/DistrictExclusionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/DistrictReplaceReplacementDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictRequiredFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/DistrictTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DistrictValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_AdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "GameCore/Definition/District_BuildChargeProductionCollectionBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/District_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/District_GreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/District_TradeRouteYieldCollectionBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYieldDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/District_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAllianceCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceEmergencyTextBlockPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceGoalTextBlockPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAllianceRewardsPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2EmergencyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2ScoreSourcesPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyBuffCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyBuffEmergencyRefPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyGoalTextCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Definition/EmergencyRewardCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/EmergencyScoreSourceCollectionBuilder.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/EmergencyTextCollectionBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/EraBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraCivicCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EraCollectionBuilder.hpp"
#include "GameCore/Definition/EraMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingCivicBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingEraCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraStartingTechnologyBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/EraTechCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Era_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definition/Era_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/ExcludedAdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedAdjacencyTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "GameCore/Definition/ExcludedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedDistrictTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClassTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/ExclusiveAgendaAgendaOneReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExclusiveAgendaAgendaTwoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExclusiveAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "GameCore/Definition/FavoredReligionCollectionBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/FeatureAddCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/FeatureAdjacentFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureAdjacentYieldsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/FeatureFeatureRemoveCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureNotAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureNotNearFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureRemoveTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/FeatureStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureUnitMovementsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/FeatureYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0120
void ResolveReferences_CivilizationLevelDiplomaticStartCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationLevelCollection & rows, const GameCore::Definition::DiplomaticStartStateCollection & targets) {
    CivilizationLevelDiplomaticStartCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0a50
void ResolveReferences_CommemorationTypeCommemorationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::CommemorationModifiersCollection & targets) {
    CommemorationTypeCommemorationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0a60
void ResolveReferences_CommemorationTypeComplimentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::ComplimentModifiersCollection & targets) {
    CommemorationTypeComplimentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0a70
void ResolveReferences_CommemorationTypeMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CommemorationTypeMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0a80
void ResolveReferences_CommemorationTypeMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CommemorationTypeMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0eb0
void ResolveReferences_CongressAiChangeDiscussionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::DiscussionCollection & targets) {
    CongressAiChangeDiscussionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0ec0
void ResolveReferences_CongressAiChangePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    CongressAiChangePseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0ed0
void ResolveReferences_CongressAiChangeResolutionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::ResolutionCollection & targets) {
    CongressAiChangeResolutionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0ee0
void ResolveReferences_CongressAiChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CongressAiChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    CongressAiChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2ce0
void ResolveReferences_DiplomaticActionInitiatorObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2cf0
void ResolveReferences_DiplomaticActionInitiatorPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d00
void ResolveReferences_DiplomaticActionInitiatorPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d10
void ResolveReferences_DiplomaticActionTargetPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d20
void ResolveReferences_DiplomaticActionTargetPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticActionTargetPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2d30
void ResolveReferences_DiplomaticActionValidStates(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticActionValidStatesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2fc0
void ResolveReferences_DiplomaticAction_XP1AllianceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & rows, const GameCore::Definition::AllianceCollection & targets) {
    DiplomaticAction_XP1AllianceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f2fd0
void ResolveReferences_DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & rows, const GameCore::Definition::CommemorationTypeCollection & targets) {
    DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f33f0
void ResolveReferences_DiplomaticStartStateDiplomaticStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3400
void ResolveReferences_DiplomaticStartStateOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3410
void ResolveReferences_DiplomaticStartStatePlayerCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3590
void ResolveReferences_DiplomaticStateTransitionActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateActionCollection & targets) {
    DiplomaticStateTransitionActionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f35a0
void ResolveReferences_DiplomaticStateTransitionsOut(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateTransitionCollection & targets) {
    DiplomaticStateTransitionsOutPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f35b0
void ResolveReferences_DiplomaticStateValidActions(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & rows, const GameCore::Definition::DiplomaticStateActionCollection & targets) {
    DiplomaticStateValidActionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3790
void ResolveReferences_DiplomaticStateActionDiplomaticActionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & rows, const GameCore::Definition::DiplomaticActionCollection & targets) {
    DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f37a0
void ResolveReferences_DiplomaticStateActionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateActionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3be0
void ResolveReferences_DiplomaticStateTransitionBaseStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateTransitionBaseStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3bf0
void ResolveReferences_DiplomaticStateTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3ce0
void ResolveReferences_DiplomaticTriggerRequiredStateCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggerCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggerRequiredStateCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3e70
void ResolveReferences_DiplomaticTriggeredTransitionCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3e80
void ResolveReferences_DiplomaticTriggeredTransitionOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::CivilizationLevelCollection & targets) {
    DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3e90
void ResolveReferences_DiplomaticTriggeredTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3ea0
void ResolveReferences_DiplomaticTriggeredTransitionTriggerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & rows, const GameCore::Definition::DiplomaticTriggerCollection & targets) {
    DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f3fb0
void ResolveReferences_DiplomaticTriggers_RequiredStateStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & rows, const GameCore::Definition::DiplomaticStateCollection & targets) {
    DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f43f0
void ResolveReferences_DiplomaticVisibilitySourceGreatPersonIndividualReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::GreatPersonIndividualCollection & targets) {
    DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4400
void ResolveReferences_DiplomaticVisibilitySourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4410
void ResolveReferences_DiplomaticVisibilitySourceTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySourceCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    DiplomaticVisibilitySourceTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f45a0
void ResolveReferences_DiplomaticVisibilitySource_XP1TradePostTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & rows, const GameCore::Definition::TraitCollection & targets) {
    DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4840
void ResolveReferences_DiscussionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & rows, const GameCore::Definition::CongressAiChangeCollection & targets) {
    DiscussionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4850
void ResolveReferences_DiscussionEmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    DiscussionEmergencyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f51f0
void ResolveReferences_DistrictAdjacencyAppealYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::Adjacent_AppealYieldChangeCollection & targets) {
    DistrictAdjacencyAppealYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5200
void ResolveReferences_DistrictAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_AdjacencyCollection & targets) {
    DistrictAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5210
void ResolveReferences_DistrictAppealHousingChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::AppealHousingChangeCollection & targets) {
    DistrictAppealHousingChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5220
void ResolveReferences_DistrictBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    DistrictBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5230
void ResolveReferences_DistrictCitizenGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_CitizenGreatPersonPointCollection & targets) {
    DistrictCitizenGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5240
void ResolveReferences_DistrictCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_CitizenYieldChangeCollection & targets) {
    DistrictCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5250
void ResolveReferences_DistrictExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::ExcludedDistrictCollection & targets) {
    DistrictExclusionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5260
void ResolveReferences_DistrictGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_GreatPersonPointCollection & targets) {
    DistrictGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5270
void ResolveReferences_DistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::MutuallyExclusiveDistrictCollection & targets) {
    DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5280
void ResolveReferences_DistrictPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DistrictPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5290
void ResolveReferences_DistrictPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DistrictPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52a0
void ResolveReferences_DistrictProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    DistrictProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52b0
void ResolveReferences_DistrictReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::DistrictReplaceCollection & targets) {
    DistrictReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52c0
void ResolveReferences_DistrictReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::DistrictReplaceCollection & targets) {
    DistrictReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52d0
void ResolveReferences_DistrictRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    DistrictRequiredFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52e0
void ResolveReferences_DistrictStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    DistrictStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52f0
void ResolveReferences_DistrictTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_TradeRouteYieldCollection & targets) {
    DistrictTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5300
void ResolveReferences_DistrictTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    DistrictTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5310
void ResolveReferences_DistrictValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    DistrictValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5440
void ResolveReferences_DistrictReplaceBaseDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    DistrictReplaceBaseDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5450
void ResolveReferences_DistrictReplaceReplacementDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    DistrictReplaceReplacementDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5560
void ResolveReferences_District_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_AdjacencyCollection & rows, const GameCore::Definition::Adjacency_YieldChangeCollection & targets) {
    District_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f57b0
void ResolveReferences_District_CitizenGreatPersonPointDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenGreatPersonPointCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f57c0
void ResolveReferences_District_CitizenGreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenGreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5910
void ResolveReferences_District_CitizenYieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_CitizenYieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5920
void ResolveReferences_District_CitizenYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    District_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5a50
void ResolveReferences_District_GreatPersonPointDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_GreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5a60
void ResolveReferences_District_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5bc0
void ResolveReferences_District_TradeRouteYieldDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_TradeRouteYieldCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_TradeRouteYieldDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5bd0
void ResolveReferences_District_TradeRouteYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_TradeRouteYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    District_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6230
void ResolveReferences_EmergencyAllianceEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyBuffCollection & targets) {
    EmergencyAllianceEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6240
void ResolveReferences_EmergencyAllianceEmergencyTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyTextCollection & targets) {
    EmergencyAllianceEmergencyTextBlockPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6250
void ResolveReferences_EmergencyAllianceGoalTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyGoalTextCollection & targets) {
    EmergencyAllianceGoalTextBlockPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6260
void ResolveReferences_EmergencyAllianceRewards(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & rows, const GameCore::Definition::EmergencyRewardCollection & targets) {
    EmergencyAllianceRewardsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6580
void ResolveReferences_EmergencyAlliance_XP2DiscussionCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::DiscussionCollection & targets) {
    EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6590
void ResolveReferences_EmergencyAlliance_XP2EmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f65a0
void ResolveReferences_EmergencyAlliance_XP2ScoreSources(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & rows, const GameCore::Definition::EmergencyScoreSourceCollection & targets) {
    EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f6790
void ResolveReferences_EmergencyBuffEmergencyRef(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyBuffCollection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    EmergencyBuffEmergencyRefPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ea0
void ResolveReferences_EraBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::BonusMinorStartingUnitCollection & targets) {
    EraBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7eb0
void ResolveReferences_EraCivicCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    EraCivicCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ec0
void ResolveReferences_EraMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::MajorStartingUnitCollection & targets) {
    EraMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ed0
void ResolveReferences_EraStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    EraStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ee0
void ResolveReferences_EraStartingCivicBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBoostedCivicCollection & targets) {
    EraStartingCivicBoostedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7ef0
void ResolveReferences_EraStartingCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingCivicCollection & targets) {
    EraStartingCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f00
void ResolveReferences_EraStartingEraCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartEraCollection & targets) {
    EraStartingEraCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f10
void ResolveReferences_EraStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingGovernmentCollection & targets) {
    EraStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f20
void ResolveReferences_EraStartingTechnologyBoostedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::StartingBoostedTechnologyCollection & targets) {
    EraStartingTechnologyBoostedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f7f30
void ResolveReferences_EraTechCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EraCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    EraTechCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f83f0
void ResolveReferences_ExcludedAdjacencyTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedAdjacencyCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedAdjacencyTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8500
void ResolveReferences_ExcludedDistrictTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedDistrictCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedDistrictTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8610
void ResolveReferences_ExcludedGreatPersonClassTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedGreatPersonClassCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedGreatPersonClassTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8720
void ResolveReferences_ExclusiveAgendaAgendaOneReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExclusiveAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    ExclusiveAgendaAgendaOneReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8730
void ResolveReferences_ExclusiveAgendaAgendaTwoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExclusiveAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    ExclusiveAgendaAgendaTwoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9160
void ResolveReferences_FeatureAddCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    FeatureAddCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9170
void ResolveReferences_FeatureAdjacentFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    FeatureAdjacentFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9180
void ResolveReferences_FeatureAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9190
void ResolveReferences_FeatureAdjacentYields(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_AdjacentYieldCollection & targets) {
    FeatureAdjacentYieldsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91a0
void ResolveReferences_FeatureFeatureRemoveCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_RemoveCollection & targets) {
    FeatureFeatureRemoveCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91b0
void ResolveReferences_FeatureNotAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureNotAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91c0
void ResolveReferences_FeatureNotNearFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    FeatureNotNearFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91d0
void ResolveReferences_FeatureRemoveTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    FeatureRemoveTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91e0
void ResolveReferences_FeatureStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::StartBiasFeatureCollection & targets) {
    FeatureStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91f0
void ResolveReferences_FeatureUnitMovements(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_UnitMovementCollection & targets) {
    FeatureUnitMovementsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9200
void ResolveReferences_FeatureValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9210
void ResolveReferences_FeatureYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_YieldChangeCollection & targets) {
    FeatureYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9340
void ResolveReferences_Feature_AdjacentYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_AdjacentYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_AdjacentYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
