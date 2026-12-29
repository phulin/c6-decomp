#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevelDiplomaticStartCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeResolutionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CorporationName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionTargetPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionTargetPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionValidStatesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1AllianceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStateDiplomaticStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransitionBaseStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateTransitionsOutPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateValidActionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.parts/DiplomaticTriggerRequiredStateCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.parts/DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggers_RequiredState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggers_RequiredState.parts/DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySourceTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergencyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceReplacementDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictReplacesCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictRequiredFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictStartingBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.parts/District_CitizenGreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.parts/District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.parts/District_CitizenYieldChangeDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.parts/District_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.parts/District_TradeRouteYieldDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.parts/District_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceEffectsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceEmergencyTextBlockPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceGoalTextBlockPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceRewardsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2EmergencyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2ScoreSourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.parts/EmergencyBuffEmergencyRefPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.parts/ExcludedAdjacencyTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.parts/ExcludedDistrictTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.parts/ExcludedGreatPersonClassTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.parts/ExclusiveAgendaAgendaOneReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.parts/ExclusiveAgendaAgendaTwoReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_FavoredReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.parts/Feature_AdjacentYieldYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "au/GameCore/Definition/Repository/CivilizationsToFeatures.cpp.h"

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
