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
#include "au/GameCore/Definition/Repository/CivilizationsToFeatures.cpp.h"

namespace GameCore::Definition {



















































































































































































































} // namespace GameCore::Definition
