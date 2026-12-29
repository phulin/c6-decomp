#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResourceResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrainTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Kind.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderReligionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LeaderTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.parts/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.parts/MajorStartingUnitEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.parts/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MapTemperature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.parts/Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.parts/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentCommemorationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentDataType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustrationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentMaximumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentMinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentObsoleteEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.parts/MutuallyExclusiveDistrictDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.parts/MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.parts/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.parts/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.parts/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.parts/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.parts/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.parts/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.parts/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.parts/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.parts/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.parts/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.parts/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.parts/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicyPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicySlotReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PrevailingWind.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectVisualBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCostProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2BuildingCostCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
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
#include "au/GameCore/Definition/Repository/ImprovementsToProjects.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200b10
void ResolveReferences_Improvement_ValidFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Improvement_ValidFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b20
void ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b30
void ResolveReferences_Improvement_ValidFeaturePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c60
void ResolveReferences_Improvement_ValidResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c70
void ResolveReferences_Improvement_ValidResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Improvement_ValidResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ec0
void ResolveReferences_Improvement_ValidTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ed0
void ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ee0
void ResolveReferences_Improvement_ValidTerrainPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ef0
void ResolveReferences_Improvement_ValidTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Improvement_ValidTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201170
void ResolveReferences_Improvement_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201180
void ResolveReferences_Improvement_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Improvement_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201660
void ResolveReferences_LeaderCivilizationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    LeaderCivilizationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201670
void ResolveReferences_LeaderInheritLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    LeaderInheritLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201680
void ResolveReferences_LeaderPreferredAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::AgendaPreferredLeaderCollection & targets) {
    LeaderPreferredAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201690
void ResolveReferences_LeaderReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::ReligionCollection & targets) {
    LeaderReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22016a0
void ResolveReferences_LeaderTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    LeaderTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e20
void ResolveReferences_MajorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    MajorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e30
void ResolveReferences_MajorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MajorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e40
void ResolveReferences_MajorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    MajorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22021e0
void ResolveReferences_MapGreatPersonClassesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MapCollection & rows, const GameCore::Definition::Map_GreatPersonClassCollection & targets) {
    MapGreatPersonClassesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202590
void ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22025a0
void ResolveReferences_Map_GreatPersonClassMapSizeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::MapCollection & targets) {
    Map_GreatPersonClassMapSizeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202ff0
void ResolveReferences_MomentCommemorationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::CommemorationTypeCollection & targets) {
    MomentCommemorationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203000
void ResolveReferences_MomentMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203010
void ResolveReferences_MomentMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203020
void ResolveReferences_MomentObsoleteEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentObsoleteEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203600
void ResolveReferences_MutuallyExclusiveBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203610
void ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203720
void ResolveReferences_MutuallyExclusiveDistrictDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203730
void ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203870
void ResolveReferences_NamedDesertDesertCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedDesertDesertCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203980
void ResolveReferences_NamedDesertCivilizationNamedDesertReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCivilizationCollection & rows, const GameCore::Definition::NamedDesertCollection & targets) {
    NamedDesertCivilizationNamedDesertReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203ac0
void ResolveReferences_NamedLakeLakeCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedLakeLakeCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203bd0
void ResolveReferences_NamedLakeCivilizationNamedLakeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCivilizationCollection & rows, const GameCore::Definition::NamedLakeCollection & targets) {
    NamedLakeCivilizationNamedLakeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203d10
void ResolveReferences_NamedMountainMountainCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedMountainMountainCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203e20
void ResolveReferences_NamedMountainCivilizationNamedMountainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCivilizationCollection & rows, const GameCore::Definition::NamedMountainCollection & targets) {
    NamedMountainCivilizationNamedMountainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203f60
void ResolveReferences_NamedOceanOceanCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedOceanOceanCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204070
void ResolveReferences_NamedOceanCivilizationNamedOceanReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCivilizationCollection & rows, const GameCore::Definition::NamedOceanCollection & targets) {
    NamedOceanCivilizationNamedOceanReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22041b0
void ResolveReferences_NamedRiverRiverCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedRiverRiverCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22042c0
void ResolveReferences_NamedRiverCivilizationNamedRiverReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCivilizationCollection & rows, const GameCore::Definition::NamedRiverCollection & targets) {
    NamedRiverCivilizationNamedRiverReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204400
void ResolveReferences_NamedSeaSeaCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedSeaSeaCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204510
void ResolveReferences_NamedSeaCivilizationNamedSeaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCivilizationCollection & rows, const GameCore::Definition::NamedSeaCollection & targets) {
    NamedSeaCivilizationNamedSeaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204650
void ResolveReferences_NamedVolcanoVolcanoCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedVolcanoVolcanoCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204760
void ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCivilizationCollection & rows, const GameCore::Definition::NamedVolcanoCollection & targets) {
    NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205080
void ResolveReferences_ObsoletePolicyObsoletePolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyObsoletePolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205090
void ResolveReferences_ObsoletePolicyPolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyPolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22050a0
void ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22056f0
void ResolveReferences_PolicyPolicyModifiers(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::PolicyModifierCollection & targets) {
    PolicyPolicyModifiersPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205700
void ResolveReferences_PolicyPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    PolicyPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205710
void ResolveReferences_PolicyPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    PolicyPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205720
void ResolveReferences_PolicySlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::GovernmentSlotCollection & targets) {
    PolicySlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205c50
void ResolveReferences_Policy_XP1MaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205c60
void ResolveReferences_Policy_XP1MinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206660
void ResolveReferences_ProjectAntecedantProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectAntecedantProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206670
void ResolveReferences_ProjectGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_GreatPersonPointCollection & targets) {
    ProjectGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206680
void ResolveReferences_ProjectPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ProjectPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206690
void ResolveReferences_ProjectPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    ProjectPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066a0
void ResolveReferences_ProjectPrereqProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectPrereqProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066b0
void ResolveReferences_ProjectPrereqResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    ProjectPrereqResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066c0
void ResolveReferences_ProjectPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ProjectPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066d0
void ResolveReferences_ProjectRequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectRequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066e0
void ResolveReferences_ProjectVisualBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectVisualBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066f0
void ResolveReferences_ProjectYieldConversionsCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_YieldConversionCollection & targets) {
    ProjectYieldConversionsCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206980
void ResolveReferences_Project_BuildingCostConsumedBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_BuildingCostConsumedBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206990
void ResolveReferences_Project_BuildingCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_BuildingCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206b40
void ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206b50
void ResolveReferences_Project_GreatPersonPointProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_GreatPersonPointProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206ee0
void ResolveReferences_Project_ResourceCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_ResourceCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206ef0
void ResolveReferences_Project_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Project_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073c0
void ResolveReferences_Project_XP2BuildingCostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::Project_BuildingCostCollection & targets) {
    Project_XP2BuildingCostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073d0
void ResolveReferences_Project_XP2CreateBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2CreateBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073e0
void ResolveReferences_Project_XP2EmergencyScoreCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::EmergencyScoreSourceCollection & targets) {
    Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073f0
void ResolveReferences_Project_XP2RequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2RequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
