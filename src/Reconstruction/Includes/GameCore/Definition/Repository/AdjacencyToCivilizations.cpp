#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChangeYieldTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.parts/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaSecondExclusionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.parts/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecializationPriorityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.parts/AiListMaxDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.parts/AiListMinDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/AllianceActionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllianceEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForceMinDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeAttackCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.parts/BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.parts/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostingCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostingTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostGovernmentTierReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.parts/BoostHandlerBoostTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostUnit1ReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostUnit2ReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.parts/BuildingConditionBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDependentBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.parts/BuildingPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.parts/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPurchaseYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceBaseBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceReplacementBuildingReferencePropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.parts/Building_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPointBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCostBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.parts/Building_TourismBomb_XP2BuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2BuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.parts/Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicBoostCollectionRefPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicBuildingCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicDistrictCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicGovernmentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicImprovementTourismCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicMandatoryObsoleteCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicObsoleteCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicPolicyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicPrereqCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.parts/CivicRandomCostCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicStartingCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationCitizenNameCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationCityNameCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationReligionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "au/GameCore/Definition/Repository/AdjacencyToCivilizations.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7cc0
void ResolveReferences_Adjacency_YieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    Adjacency_YieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7cd0
void ResolveReferences_Adjacency_YieldChangeFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Adjacency_YieldChangeFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7ce0
void ResolveReferences_Adjacency_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Adjacency_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7cf0
void ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d00
void ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d10
void ResolveReferences_Adjacency_YieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d20
void ResolveReferences_Adjacency_YieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Adjacency_YieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d30
void ResolveReferences_Adjacency_YieldChangeTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Adjacency_YieldChangeTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d40
void ResolveReferences_Adjacency_YieldChangeYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7f70
void ResolveReferences_Adjacent_AppealYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacent_AppealYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81a0
void ResolveReferences_AgendaFirstExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaFirstExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81b0
void ResolveReferences_AgendaRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    AgendaRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81c0
void ResolveReferences_AgendaSecondExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaSecondExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81d0
void ResolveReferences_AgendaTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    AgendaTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8300
void ResolveReferences_AgendaPreferredLeaderLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    AgendaPreferredLeaderLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8310
void ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8400
void ResolveReferences_AgendaTagRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaTagCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaTagRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8750
void ResolveReferences_AiBuildSpecializationPriorityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    AiBuildSpecializationPriorityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8760
void ResolveReferences_AiBuildSpecializationYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    AiBuildSpecializationYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8bd0
void ResolveReferences_AiListMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    AiListMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8be0
void ResolveReferences_AiListMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    AiListMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8fa0
void ResolveReferences_AllianceActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AllianceCollection & rows, const GameCore::Definition::DiplomaticActionCollection & targets) {
    AllianceActionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9970
void ResolveReferences_BarbarianAttackForceMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9980
void ResolveReferences_BarbarianAttackForceMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BarbarianAttackForceMinDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f40
void ResolveReferences_BarbarianTribeAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::BarbarianAttackForceCollection & targets) {
    BarbarianTribeAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f50
void ResolveReferences_BarbarianTribeRequiredResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BarbarianTribeRequiredResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e9f60
void ResolveReferences_BarbarianTribeTribeNames(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & rows, const GameCore::Definition::BarbarianTribeNameCollection & targets) {
    BarbarianTribeTribeNamesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ea610
void ResolveReferences_BarbarianTribeNameAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & rows, const GameCore::Definition::BarbarianAttackForceCollection & targets) {
    BarbarianTribeNameAttackCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ea620
void ResolveReferences_BarbarianTribeNameTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & rows, const GameCore::Definition::BarbarianTribeCollection & targets) {
    BarbarianTribeNameTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eaaf0
void ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionCollection & rows, const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & targets) {
    BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eacc0
void ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionSetCollection & rows, const GameCore::Definition::BarbarianTribeCollection & targets) {
    BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eafd0
void ResolveReferences_BehaviorTreeTriggerCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BehaviorTreeCollection & rows, const GameCore::Definition::TriggeredBehaviorTreeCollection & targets) {
    BehaviorTreeTriggerCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb1a0
void ResolveReferences_BeliefBeliefClassTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BeliefCollection & rows, const GameCore::Definition::BeliefClassCollection & targets) {
    BeliefBeliefClassTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb570
void ResolveReferences_BonusMinorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    BonusMinorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb580
void ResolveReferences_BonusMinorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::EraCollection & targets) {
    BonusMinorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb590
void ResolveReferences_BonusMinorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BonusMinorStartingUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BonusMinorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfb0
void ResolveReferences_BoostBoostingCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BoostBoostingCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfc0
void ResolveReferences_BoostBoostingTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BoostBoostingTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfd0
void ResolveReferences_BoostBoostReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::BoostNameCollection & targets) {
    BoostBoostReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfe0
void ResolveReferences_BoostBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BoostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebff0
void ResolveReferences_BoostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BoostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec000
void ResolveReferences_BoostDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BoostDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec010
void ResolveReferences_BoostGovernmentTierReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::GovernmentTierCollection & targets) {
    BoostGovernmentTierReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec020
void ResolveReferences_BoostImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    BoostImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec030
void ResolveReferences_BoostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BoostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec040
void ResolveReferences_BoostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BoostTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec050
void ResolveReferences_BoostUnit1Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BoostUnit1ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec060
void ResolveReferences_BoostUnit2Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BoostUnit2ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec560
void ResolveReferences_BoostHandlerBoostTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostHandlerCollection & rows, const GameCore::Definition::BoostNameCollection & targets) {
    BoostHandlerBoostTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed560
void ResolveReferences_BuildingAdjacentDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BuildingAdjacentDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed570
void ResolveReferences_BuildingAdjacentImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    BuildingAdjacentImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed580
void ResolveReferences_BuildingAdjacentResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BuildingAdjacentResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed590
void ResolveReferences_BuildingCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_CitizenYieldChangeCollection & targets) {
    BuildingCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5a0
void ResolveReferences_BuildingCityAdjacentTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    BuildingCityAdjacentTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5b0
void ResolveReferences_BuildingDependentBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingDependentBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5c0
void ResolveReferences_BuildingGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_GreatPersonPointCollection & targets) {
    BuildingGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5d0
void ResolveReferences_BuildingGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_GreatWorkCollection & targets) {
    BuildingGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5e0
void ResolveReferences_BuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::MutuallyExclusiveBuildingCollection & targets) {
    BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5f0
void ResolveReferences_BuildingPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed600
void ResolveReferences_BuildingPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BuildingPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed610
void ResolveReferences_BuildingPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BuildingPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed620
void ResolveReferences_BuildingPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BuildingPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed630
void ResolveReferences_BuildingPurchaseYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    BuildingPurchaseYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed640
void ResolveReferences_BuildingReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingReplaceCollection & targets) {
    BuildingReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed650
void ResolveReferences_BuildingReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingReplaceCollection & targets) {
    BuildingReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed660
void ResolveReferences_BuildingRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    BuildingRequiredFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed670
void ResolveReferences_BuildingStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    BuildingStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed680
void ResolveReferences_BuildingTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    BuildingTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed690
void ResolveReferences_BuildingUnitsPermittedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BuildingUnitsPermittedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6a0
void ResolveReferences_BuildingValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    BuildingValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6b0
void ResolveReferences_BuildingValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    BuildingValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6c0
void ResolveReferences_BuildingYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldChangeCollection & targets) {
    BuildingYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6d0
void ResolveReferences_BuildingYieldDistrictCopyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldDistrictCopyCollection & targets) {
    BuildingYieldDistrictCopyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6e0
void ResolveReferences_BuildingYieldsPerEra(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldPerEraCollection & targets) {
    BuildingYieldsPerEraPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed7f0
void ResolveReferences_BuildingConditionBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingConditionCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingConditionBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed900
void ResolveReferences_BuildingPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingPrereqCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed910
void ResolveReferences_BuildingPrereqPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingPrereqCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eda40
void ResolveReferences_BuildingReplaceBaseBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingReplaceBaseBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eda50
void ResolveReferences_BuildingReplaceReplacementBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingReplaceReplacementBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21edce0
void ResolveReferences_Building_CitizenYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_CitizenYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ede10
void ResolveReferences_Building_GreatPersonPointBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatPersonPointCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_GreatPersonPointBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ede20
void ResolveReferences_Building_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee0f0
void ResolveReferences_Building_GreatWorkValidObjectTypes(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatWorkCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    Building_GreatWorkValidObjectTypesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee240
void ResolveReferences_Building_ResourceCostBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_ResourceCostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_ResourceCostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee250
void ResolveReferences_Building_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Building_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee360
void ResolveReferences_Building_TourismBomb_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_TourismBomb_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_TourismBomb_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee630
void ResolveReferences_Building_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee640
void ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee790
void ResolveReferences_Building_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee8e0
void ResolveReferences_Building_YieldChangeBonusWithPowerYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea30
void ResolveReferences_Building_YieldDistrictCopyBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_YieldDistrictCopyBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea40
void ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eea50
void ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef540
void ResolveReferences_CivicBoostCollectionRef(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::BoostCollection & targets) {
    CivicBoostCollectionRefPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef550
void ResolveReferences_CivicBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    CivicBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef560
void ResolveReferences_CivicDistrictCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    CivicDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef570
void ResolveReferences_CivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef580
void ResolveReferences_CivicGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    CivicGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef590
void ResolveReferences_CivicImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    CivicImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5a0
void ResolveReferences_CivicMandatoryObsoleteCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    CivicMandatoryObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5b0
void ResolveReferences_CivicObsoleteCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    CivicObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5c0
void ResolveReferences_CivicPolicyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    CivicPolicyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5d0
void ResolveReferences_CivicPrereqCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::CivicPrereqCollection & targets) {
    CivicPrereqCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5e0
void ResolveReferences_CivicStartingCivicCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::StartingCivicCollection & targets) {
    CivicStartingCivicCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef5f0
void ResolveReferences_CivicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    CivicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef700
void ResolveReferences_CivicPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef710
void ResolveReferences_CivicPrereqPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicPrereqPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef800
void ResolveReferences_CivicRandomCostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicRandomCostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicRandomCostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc10
void ResolveReferences_CivilizationCitizenNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::CivilizationCitizenNameCollection & targets) {
    CivilizationCitizenNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc20
void ResolveReferences_CivilizationCityNameCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::CityNameCollection & targets) {
    CivilizationCityNameCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc30
void ResolveReferences_CivilizationReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::ReligionCollection & targets) {
    CivilizationReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc40
void ResolveReferences_CivilizationStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasFeatureCollection & targets) {
    CivilizationStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc50
void ResolveReferences_CivilizationStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasResourceCollection & targets) {
    CivilizationStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc60
void ResolveReferences_CivilizationStartBiasRiverCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasRiverCollection & targets) {
    CivilizationStartBiasRiverCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc70
void ResolveReferences_CivilizationStartBiasTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::StartBiasTerrainCollection & targets) {
    CivilizationStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21efc80
void ResolveReferences_CivilizationTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    CivilizationTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
