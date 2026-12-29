#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllianceEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CorporationName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP2.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_FavoredReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Flavor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentBonusName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Kind.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LeaderTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MapTemperature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentDataType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustrationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PrevailingWind.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalBlocker.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaCivicTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaEraTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_DamagedUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_ImprovementPlacement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Distribution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaLuxury.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceIndustry.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScenarioSpecificCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnTimer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Type.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RebellionTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "au/GameCore/Definition/Repository.cpp.h"

#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaSecondExclusionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.parts/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecializationPriorityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.parts/AiListMaxDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.parts/AiListMinDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/AllianceActionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForceMinDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeAttackCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.parts/BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.parts/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.parts/BonusMinorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostingCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBoostingTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostGovernmentTierReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.parts/BoostHandlerBoostTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostUnit1ReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostUnit2ReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingAdjacentResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.parts/BuildingConditionBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDependentBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.parts/BuildingPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.parts/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPurchaseYieldReferencePropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.parts/Building_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPointBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCostBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.parts/Building_TourismBomb_XP2BuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2BuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.parts/Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChangeYieldReferencePropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.parts/CivicRandomCostCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicStartingCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationCitizenNameCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationCityNameCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevelDiplomaticStartCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationReligionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeMaximumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeResolutionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransitionBaseStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateTransitionsOutPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateValidActionsPropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceReplacementDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictReplacesCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictRequiredFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictStartingBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValidTerrainsPropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.parts/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.parts/GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.parts/GovernorReplaceBaseGovernorReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.parts/GovernorReplaceReplacementGovernorReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/GovernorSecretSocietyCollectionPropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.parts/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.parts/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClassDiscoveryMinEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.parts/HeroClassProgressionHeroClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.parts/HeroClassUnitCommandHeroClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.parts/HeroClassUnitCommandUnitCommandReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClassUnitReferencePropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.parts/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.parts/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.parts/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.parts/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.parts/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.parts/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.parts/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.parts/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.parts/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.parts/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.parts/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.parts/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereqProjectReferencePropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversionYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.parts/StrategyConditionStrategyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyPriorityCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyVictoryReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyYieldCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.parts/Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.parts/Strategy_YieldPriorityYieldReferencePropertyBuilder.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereqPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyPrereqTechCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereqTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.parts/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClassTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainTerrainClassesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainValidResourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.parts/Terrain_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.parts/TraitModifierCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhaseActiveSegmentPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhaseInactiveSegmentPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityUnitAbilityModifierCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.parts/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitBaseUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCaptureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommandPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMandatoryObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMandatoryObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitObsoleteTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.parts/UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.parts/UnitPromotionPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplaceBaseUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplaceReplacementUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitReplacesCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitStrategicResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitUpgradeUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgradeUpgradeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.parts/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2ResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldImprovementChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldResourceChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldTerrainChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
namespace GameCore::Definition {

// Linux XP2 RVA 0x220c0b0
void Repository::Initialize(::Database::IDatabaseConnection1 * db) {
    DefinitionCollectionBuilder builder(db);

    builder.BuildCollection<Adjacency_YieldChangeCollectionBuilder>(m_Adjacency_YieldChangeDefinitions);
    builder.BuildCollection<Adjacent_AppealYieldChangeCollectionBuilder>(m_Adjacent_AppealYieldChangeDefinitions);
    builder.BuildCollection<AgendaCollectionBuilder>(m_AgendaDefinitions);
    builder.BuildCollection<AgendaPreferredLeaderCollectionBuilder>(m_AgendaPreferredLeaderDefinitions);
    builder.BuildCollection<AgendaTagCollectionBuilder>(m_AgendaTagDefinitions);
    builder.BuildCollection<AgendaTraitCollectionBuilder>(m_AgendaTraitDefinitions);
    builder.BuildCollection<AiBuildSpecializationCollectionBuilder>(m_AiBuildSpecializationDefinitions);
    builder.BuildCollection<AiEventCollectionBuilder>(m_AiEventDefinitions);
    builder.BuildCollection<AiListCollectionBuilder>(m_AiListDefinitions);
    builder.BuildCollection<AiOperationTypeCollectionBuilder>(m_AiOperationTypeDefinitions);
    builder.BuildCollection<AiScoutUseCollectionBuilder>(m_AiScoutUseDefinitions);
    builder.BuildCollection<AllianceCollectionBuilder>(m_AllianceDefinitions);
    builder.BuildCollection<AllianceEffectCollectionBuilder>(m_AllianceEffectDefinitions);
    builder.BuildCollection<AllowedMoveCollectionBuilder>(m_AllowedMoveDefinitions);
    builder.BuildCollection<AppealHousingChangeCollectionBuilder>(m_AppealHousingChangeDefinitions);
    builder.BuildCollection<BarbarianAttackForceCollectionBuilder>(m_BarbarianAttackForceDefinitions);
    builder.BuildCollection<BarbarianTribeCollectionBuilder>(m_BarbarianTribeDefinitions);
    builder.BuildCollection<BarbarianTribe_ExtraUnitCollectionBuilder>(m_BarbarianTribe_ExtraUnitDefinitions);
    builder.BuildCollection<BarbarianTribe_MapConditionCollectionBuilder>(m_BarbarianTribe_MapConditionDefinitions);
    builder.BuildCollection<BarbarianTribe_MapConditionSetCollectionBuilder>(m_BarbarianTribe_MapConditionSetDefinitions);
    builder.BuildCollection<BarbarianTribe_UnitConditionCollectionBuilder>(m_BarbarianTribe_UnitConditionDefinitions);
    builder.BuildCollection<BarbarianTribeForceCollectionBuilder>(m_BarbarianTribeForceDefinitions);
    builder.BuildCollection<BarbarianTribeNameCollectionBuilder>(m_BarbarianTribeNameDefinitions);
    builder.BuildCollection<BehaviorTreeCollectionBuilder>(m_BehaviorTreeDefinitions);
    builder.BuildCollection<BeliefCollectionBuilder>(m_BeliefDefinitions);
    builder.BuildCollection<BeliefClassCollectionBuilder>(m_BeliefClassDefinitions);
    builder.BuildCollection<BonusMinorStartingUnitCollectionBuilder>(m_BonusMinorStartingUnitDefinitions);
    builder.BuildCollection<BoostCollectionBuilder>(m_BoostDefinitions);
    builder.BuildCollection<BoostHandlerCollectionBuilder>(m_BoostHandlerDefinitions);
    builder.BuildCollection<BoostNameCollectionBuilder>(m_BoostNameDefinitions);
    builder.BuildCollection<BuildingCollectionBuilder>(m_BuildingDefinitions);
    builder.BuildCollection<Building_BuildChargeProductionCollectionBuilder>(m_Building_BuildChargeProductionDefinitions);
    builder.BuildCollection<Building_CitizenYieldChangeCollectionBuilder>(m_Building_CitizenYieldChangeDefinitions);
    builder.BuildCollection<Building_GreatPersonPointCollectionBuilder>(m_Building_GreatPersonPointDefinitions);
    builder.BuildCollection<Building_GreatWorkCollectionBuilder>(m_Building_GreatWorkDefinitions);
    builder.BuildCollection<Building_ResourceCostCollectionBuilder>(m_Building_ResourceCostDefinitions);
    builder.BuildCollection<Building_TourismBomb_XP2CollectionBuilder>(m_Building_TourismBomb_XP2Definitions);
    builder.BuildCollection<Building_XP2CollectionBuilder>(m_Building_XP2Definitions);
    builder.BuildCollection<Building_YieldChangeCollectionBuilder>(m_Building_YieldChangeDefinitions);
    builder.BuildCollection<Building_YieldChangeBonusWithPowerCollectionBuilder>(m_Building_YieldChangeBonusWithPowerDefinitions);
    builder.BuildCollection<Building_YieldDistrictCopyCollectionBuilder>(m_Building_YieldDistrictCopyDefinitions);
    builder.BuildCollection<Building_YieldPerEraCollectionBuilder>(m_Building_YieldPerEraDefinitions);
    builder.BuildCollection<BuildingConditionCollectionBuilder>(m_BuildingConditionDefinitions);
    builder.BuildCollection<BuildingPrereqCollectionBuilder>(m_BuildingPrereqDefinitions);
    builder.BuildCollection<BuildingReplaceCollectionBuilder>(m_BuildingReplaceDefinitions);
    builder.BuildCollection<CalendarCollectionBuilder>(m_CalendarDefinitions);
    builder.BuildCollection<CityEventCollectionBuilder>(m_CityEventDefinitions);
    builder.BuildCollection<CityNameCollectionBuilder>(m_CityNameDefinitions);
    builder.BuildCollection<CivicCollectionBuilder>(m_CivicDefinitions);
    builder.BuildCollection<Civic_XP2CollectionBuilder>(m_Civic_XP2Definitions);
    builder.BuildCollection<CivicPrereqCollectionBuilder>(m_CivicPrereqDefinitions);
    builder.BuildCollection<CivicRandomCostCollectionBuilder>(m_CivicRandomCostDefinitions);
    builder.BuildCollection<CivilizationCollectionBuilder>(m_CivilizationDefinitions);
    builder.BuildCollection<CivilizationCitizenNameCollectionBuilder>(m_CivilizationCitizenNameDefinitions);
    builder.BuildCollection<CivilizationLeaderCollectionBuilder>(m_CivilizationLeaderDefinitions);
    builder.BuildCollection<CivilizationLevelCollectionBuilder>(m_CivilizationLevelDefinitions);
    builder.BuildCollection<CivilizationTraitCollectionBuilder>(m_CivilizationTraitDefinitions);
    builder.BuildCollection<CoastalLowlandCollectionBuilder>(m_CoastalLowlandDefinitions);
    builder.BuildCollection<CommemorationModifiersCollectionBuilder>(m_CommemorationModifiersDefinitions);
    builder.BuildCollection<CommemorationTypeCollectionBuilder>(m_CommemorationTypeDefinitions);
    builder.BuildCollection<ComplimentModifiersCollectionBuilder>(m_ComplimentModifiersDefinitions);
    builder.BuildCollection<CongressAiChangeCollectionBuilder>(m_CongressAiChangeDefinitions);
    builder.BuildCollection<ContinentCollectionBuilder>(m_ContinentDefinitions);
    builder.BuildCollection<CorporationNameCollectionBuilder>(m_CorporationNameDefinitions);
    builder.BuildCollection<DealItemCollectionBuilder>(m_DealItemDefinitions);
    builder.BuildCollection<DefeatCollectionBuilder>(m_DefeatDefinitions);
    builder.BuildCollection<DeforestationEffectCollectionBuilder>(m_DeforestationEffectDefinitions);
    builder.BuildCollection<DeforestationLevelCollectionBuilder>(m_DeforestationLevelDefinitions);
    builder.BuildCollection<DifficultyCollectionBuilder>(m_DifficultyDefinitions);
    builder.BuildCollection<DiplomaticActionCollectionBuilder>(m_DiplomaticActionDefinitions);
    builder.BuildCollection<DiplomaticAction_XP1CollectionBuilder>(m_DiplomaticAction_XP1Definitions);
    builder.BuildCollection<DiplomaticAction_XP2CollectionBuilder>(m_DiplomaticAction_XP2Definitions);
    builder.BuildCollection<DiplomaticStartStateCollectionBuilder>(m_DiplomaticStartStateDefinitions);
    builder.BuildCollection<DiplomaticStateCollectionBuilder>(m_DiplomaticStateDefinitions);
    builder.BuildCollection<DiplomaticStateActionCollectionBuilder>(m_DiplomaticStateActionDefinitions);
    builder.BuildCollection<DiplomaticStateTransitionCollectionBuilder>(m_DiplomaticStateTransitionDefinitions);
    builder.BuildCollection<DiplomaticTriggerCollectionBuilder>(m_DiplomaticTriggerDefinitions);
    builder.BuildCollection<DiplomaticTriggeredTransitionCollectionBuilder>(m_DiplomaticTriggeredTransitionDefinitions);
    builder.BuildCollection<DiplomaticTriggers_RequiredStateCollectionBuilder>(m_DiplomaticTriggers_RequiredStateDefinitions);
    builder.BuildCollection<DiplomaticVisibilitySourceCollectionBuilder>(m_DiplomaticVisibilitySourceDefinitions);
    builder.BuildCollection<DiplomaticVisibilitySource_XP1CollectionBuilder>(m_DiplomaticVisibilitySource_XP1Definitions);
    builder.BuildCollection<DiscussionCollectionBuilder>(m_DiscussionDefinitions);
    builder.BuildCollection<DistrictCollectionBuilder>(m_DistrictDefinitions);
    builder.BuildCollection<District_AdjacencyCollectionBuilder>(m_District_AdjacencyDefinitions);
    builder.BuildCollection<District_BuildChargeProductionCollectionBuilder>(m_District_BuildChargeProductionDefinitions);
    builder.BuildCollection<District_CitizenGreatPersonPointCollectionBuilder>(m_District_CitizenGreatPersonPointDefinitions);
    builder.BuildCollection<District_CitizenYieldChangeCollectionBuilder>(m_District_CitizenYieldChangeDefinitions);
    builder.BuildCollection<District_GreatPersonPointCollectionBuilder>(m_District_GreatPersonPointDefinitions);
    builder.BuildCollection<District_TradeRouteYieldCollectionBuilder>(m_District_TradeRouteYieldDefinitions);
    builder.BuildCollection<District_XP2CollectionBuilder>(m_District_XP2Definitions);
    builder.BuildCollection<DistrictReplaceCollectionBuilder>(m_DistrictReplaceDefinitions);
    builder.BuildCollection<EmergencyAllianceCollectionBuilder>(m_EmergencyAllianceDefinitions);
    builder.BuildCollection<EmergencyAlliance_XP2CollectionBuilder>(m_EmergencyAlliance_XP2Definitions);
    builder.BuildCollection<EmergencyBuffCollectionBuilder>(m_EmergencyBuffDefinitions);
    builder.BuildCollection<EmergencyGoalTextCollectionBuilder>(m_EmergencyGoalTextDefinitions);
    builder.BuildCollection<EmergencyRewardCollectionBuilder>(m_EmergencyRewardDefinitions);
    builder.BuildCollection<EmergencyScoreSourceCollectionBuilder>(m_EmergencyScoreSourceDefinitions);
    builder.BuildCollection<EmergencyTextCollectionBuilder>(m_EmergencyTextDefinitions);
    builder.BuildCollection<EraCollectionBuilder>(m_EraDefinitions);
    builder.BuildCollection<Era_XP1CollectionBuilder>(m_Era_XP1Definitions);
    builder.BuildCollection<Era_XP2CollectionBuilder>(m_Era_XP2Definitions);
    builder.BuildCollection<ExcludedAdjacencyCollectionBuilder>(m_ExcludedAdjacencyDefinitions);
    builder.BuildCollection<ExcludedDistrictCollectionBuilder>(m_ExcludedDistrictDefinitions);
    builder.BuildCollection<ExcludedGreatPersonClassCollectionBuilder>(m_ExcludedGreatPersonClassDefinitions);
    builder.BuildCollection<ExclusiveAgendaCollectionBuilder>(m_ExclusiveAgendaDefinitions);
    builder.BuildCollection<FavoredReligionCollectionBuilder>(m_FavoredReligionDefinitions);
    builder.BuildCollection<FeatureCollectionBuilder>(m_FeatureDefinitions);
    builder.BuildCollection<Feature_AdjacentYieldCollectionBuilder>(m_Feature_AdjacentYieldDefinitions);
    builder.BuildCollection<Feature_FloodplainCollectionBuilder>(m_Feature_FloodplainDefinitions);
    builder.BuildCollection<Feature_RemoveCollectionBuilder>(m_Feature_RemoveDefinitions);
    builder.BuildCollection<Feature_UnitMovementCollectionBuilder>(m_Feature_UnitMovementDefinitions);
    builder.BuildCollection<Feature_XP2CollectionBuilder>(m_Feature_XP2Definitions);
    builder.BuildCollection<Feature_YieldChangeCollectionBuilder>(m_Feature_YieldChangeDefinitions);
    builder.BuildCollection<FlavorCollectionBuilder>(m_FlavorDefinitions);
    builder.BuildCollection<GameSpeedCollectionBuilder>(m_GameSpeedDefinitions);
    builder.BuildCollection<GameSpeed_DurationCollectionBuilder>(m_GameSpeed_DurationDefinitions);
    builder.BuildCollection<GameSpeed_ScalingCollectionBuilder>(m_GameSpeed_ScalingDefinitions);
    builder.BuildCollection<GameSpeed_TurnCollectionBuilder>(m_GameSpeed_TurnDefinitions);
    builder.BuildCollection<GoodyHutCollectionBuilder>(m_GoodyHutDefinitions);
    builder.BuildCollection<GoodyHutSubTypeCollectionBuilder>(m_GoodyHutSubTypeDefinitions);
    builder.BuildCollection<GoodyHutSubType_XP2CollectionBuilder>(m_GoodyHutSubType_XP2Definitions);
    builder.BuildCollection<GossipCollectionBuilder>(m_GossipDefinitions);
    builder.BuildCollection<GovernmentCollectionBuilder>(m_GovernmentDefinitions);
    builder.BuildCollection<Government_SlotCountCollectionBuilder>(m_Government_SlotCountDefinitions);
    builder.BuildCollection<Government_XP2CollectionBuilder>(m_Government_XP2Definitions);
    builder.BuildCollection<GovernmentBonusNameCollectionBuilder>(m_GovernmentBonusNameDefinitions);
    builder.BuildCollection<GovernmentSlotCollectionBuilder>(m_GovernmentSlotDefinitions);
    builder.BuildCollection<GovernmentTierCollectionBuilder>(m_GovernmentTierDefinitions);
    builder.BuildCollection<GovernorCollectionBuilder>(m_GovernorDefinitions);
    builder.BuildCollection<Governor_XP2CollectionBuilder>(m_Governor_XP2Definitions);
    builder.BuildCollection<GovernorCannotAssignCollectionBuilder>(m_GovernorCannotAssignDefinitions);
    builder.BuildCollection<GovernorModifiersCollectionBuilder>(m_GovernorModifiersDefinitions);
    builder.BuildCollection<GovernorPromotionCollectionBuilder>(m_GovernorPromotionDefinitions);
    builder.BuildCollection<GovernorPromotionConditionCollectionBuilder>(m_GovernorPromotionConditionDefinitions);
    builder.BuildCollection<GovernorPromotionModifierCollectionBuilder>(m_GovernorPromotionModifierDefinitions);
    builder.BuildCollection<GovernorPromotionPrereqCollectionBuilder>(m_GovernorPromotionPrereqDefinitions);
    builder.BuildCollection<GovernorPromotionSetCollectionBuilder>(m_GovernorPromotionSetDefinitions);
    builder.BuildCollection<GovernorReplaceCollectionBuilder>(m_GovernorReplaceDefinitions);
    builder.BuildCollection<GreatPersonClassCollectionBuilder>(m_GreatPersonClassDefinitions);
    builder.BuildCollection<GreatPersonIndividualCollectionBuilder>(m_GreatPersonIndividualDefinitions);
    builder.BuildCollection<GreatWorkCollectionBuilder>(m_GreatWorkDefinitions);
    builder.BuildCollection<GreatWork_ImprovementTypeCollectionBuilder>(m_GreatWork_ImprovementTypeDefinitions);
    builder.BuildCollection<GreatWork_MODECollectionBuilder>(m_GreatWork_MODEDefinitions);
    builder.BuildCollection<GreatWork_ValidSubTypeCollectionBuilder>(m_GreatWork_ValidSubTypeDefinitions);
    builder.BuildCollection<GreatWork_YieldChangeCollectionBuilder>(m_GreatWork_YieldChangeDefinitions);
    builder.BuildCollection<GreatWorkModifierCollectionBuilder>(m_GreatWorkModifierDefinitions);
    builder.BuildCollection<GreatWorkObjectTypeCollectionBuilder>(m_GreatWorkObjectTypeDefinitions);
    builder.BuildCollection<GreatWorkSlotTypeCollectionBuilder>(m_GreatWorkSlotTypeDefinitions);
    builder.BuildCollection<HappinessCollectionBuilder>(m_HappinessDefinitions);
    builder.BuildCollection<Happiness_XP1CollectionBuilder>(m_Happiness_XP1Definitions);
    builder.BuildCollection<HeroClassCollectionBuilder>(m_HeroClassDefinitions);
    builder.BuildCollection<HeroClassProgressionCollectionBuilder>(m_HeroClassProgressionDefinitions);
    builder.BuildCollection<HeroClassUnitCommandCollectionBuilder>(m_HeroClassUnitCommandDefinitions);
    builder.BuildCollection<ImprovementCollectionBuilder>(m_ImprovementDefinitions);
    builder.BuildCollection<Improvement_AdjacencyCollectionBuilder>(m_Improvement_AdjacencyDefinitions);
    builder.BuildCollection<Improvement_BonusYieldChangeCollectionBuilder>(m_Improvement_BonusYieldChangeDefinitions);
    builder.BuildCollection<Improvement_InvalidAdjacentFeatureCollectionBuilder>(m_Improvement_InvalidAdjacentFeatureDefinitions);
    builder.BuildCollection<Improvement_MODECollectionBuilder>(m_Improvement_MODEDefinitions);
    builder.BuildCollection<Improvement_TourismCollectionBuilder>(m_Improvement_TourismDefinitions);
    builder.BuildCollection<Improvement_ValidAdjacentResourceCollectionBuilder>(m_Improvement_ValidAdjacentResourceDefinitions);
    builder.BuildCollection<Improvement_ValidAdjacentTerrainCollectionBuilder>(m_Improvement_ValidAdjacentTerrainDefinitions);
    builder.BuildCollection<Improvement_ValidBuildUnitCollectionBuilder>(m_Improvement_ValidBuildUnitDefinitions);
    builder.BuildCollection<Improvement_ValidFeatureCollectionBuilder>(m_Improvement_ValidFeatureDefinitions);
    builder.BuildCollection<Improvement_ValidResourceCollectionBuilder>(m_Improvement_ValidResourceDefinitions);
    builder.BuildCollection<Improvement_ValidTerrainCollectionBuilder>(m_Improvement_ValidTerrainDefinitions);
    builder.BuildCollection<Improvement_XP2CollectionBuilder>(m_Improvement_XP2Definitions);
    builder.BuildCollection<Improvement_YieldChangeCollectionBuilder>(m_Improvement_YieldChangeDefinitions);
    builder.BuildCollection<Improvement_YieldsOutsideTerritoryCollectionBuilder>(m_Improvement_YieldsOutsideTerritoryDefinitions);
    builder.BuildCollection<KindCollectionBuilder>(m_KindDefinitions);
    builder.BuildCollection<LeaderCollectionBuilder>(m_LeaderDefinitions);
    builder.BuildCollection<Leader_XP2CollectionBuilder>(m_Leader_XP2Definitions);
    builder.BuildCollection<LeaderTraitCollectionBuilder>(m_LeaderTraitDefinitions);
    builder.BuildCollection<LoyaltyLevelCollectionBuilder>(m_LoyaltyLevelDefinitions);
    builder.BuildCollection<MajorStartingUnitCollectionBuilder>(m_MajorStartingUnitDefinitions);
    builder.BuildCollection<MapCollectionBuilder>(m_MapDefinitions);
    builder.BuildCollection<Map_GreatPersonClassCollectionBuilder>(m_Map_GreatPersonClassDefinitions);
    builder.BuildCollection<Map_XP2CollectionBuilder>(m_Map_XP2Definitions);
    builder.BuildCollection<MapTemperatureCollectionBuilder>(m_MapTemperatureDefinitions);
    builder.BuildCollection<MinorCivBonusCollectionBuilder>(m_MinorCivBonusDefinitions);
    builder.BuildCollection<MomentCollectionBuilder>(m_MomentDefinitions);
    builder.BuildCollection<MomentDataTypeCollectionBuilder>(m_MomentDataTypeDefinitions);
    builder.BuildCollection<MomentIllustrationCollectionBuilder>(m_MomentIllustrationDefinitions);
    builder.BuildCollection<MomentIllustrationTypeCollectionBuilder>(m_MomentIllustrationTypeDefinitions);
    builder.BuildCollection<MonthCollectionBuilder>(m_MonthDefinitions);
    builder.BuildCollection<MutuallyExclusiveBuildingCollectionBuilder>(m_MutuallyExclusiveBuildingDefinitions);
    builder.BuildCollection<MutuallyExclusiveDistrictCollectionBuilder>(m_MutuallyExclusiveDistrictDefinitions);
    builder.BuildCollection<NamedDesertCollectionBuilder>(m_NamedDesertDefinitions);
    builder.BuildCollection<NamedDesertCivilizationCollectionBuilder>(m_NamedDesertCivilizationDefinitions);
    builder.BuildCollection<NamedLakeCollectionBuilder>(m_NamedLakeDefinitions);
    builder.BuildCollection<NamedLakeCivilizationCollectionBuilder>(m_NamedLakeCivilizationDefinitions);
    builder.BuildCollection<NamedMountainCollectionBuilder>(m_NamedMountainDefinitions);
    builder.BuildCollection<NamedMountainCivilizationCollectionBuilder>(m_NamedMountainCivilizationDefinitions);
    builder.BuildCollection<NamedOceanCollectionBuilder>(m_NamedOceanDefinitions);
    builder.BuildCollection<NamedOceanCivilizationCollectionBuilder>(m_NamedOceanCivilizationDefinitions);
    builder.BuildCollection<NamedRiverCollectionBuilder>(m_NamedRiverDefinitions);
    builder.BuildCollection<NamedRiverCivilizationCollectionBuilder>(m_NamedRiverCivilizationDefinitions);
    builder.BuildCollection<NamedSeaCollectionBuilder>(m_NamedSeaDefinitions);
    builder.BuildCollection<NamedSeaCivilizationCollectionBuilder>(m_NamedSeaCivilizationDefinitions);
    builder.BuildCollection<NamedVolcanoCollectionBuilder>(m_NamedVolcanoDefinitions);
    builder.BuildCollection<NamedVolcanoCivilizationCollectionBuilder>(m_NamedVolcanoCivilizationDefinitions);
    builder.BuildCollection<NodeDefinitionCollectionBuilder>(m_NodeDefinitionDefinitions);
    builder.BuildCollection<NotificationCollectionBuilder>(m_NotificationDefinitions);
    builder.BuildCollection<ObsoletePolicyCollectionBuilder>(m_ObsoletePolicyDefinitions);
    builder.BuildCollection<PlotEvalConditionCollectionBuilder>(m_PlotEvalConditionDefinitions);
    builder.BuildCollection<PolicyCollectionBuilder>(m_PolicyDefinitions);
    builder.BuildCollection<Policy_GovernmentExclusive_XP2CollectionBuilder>(m_Policy_GovernmentExclusive_XP2Definitions);
    builder.BuildCollection<Policy_XP1CollectionBuilder>(m_Policy_XP1Definitions);
    builder.BuildCollection<PolicyModifierCollectionBuilder>(m_PolicyModifierDefinitions);
    builder.BuildCollection<PrevailingWindCollectionBuilder>(m_PrevailingWindDefinitions);
    builder.BuildCollection<ProjectCollectionBuilder>(m_ProjectDefinitions);
    builder.BuildCollection<Project_BuildingCostCollectionBuilder>(m_Project_BuildingCostDefinitions);
    builder.BuildCollection<Project_GreatPersonPointCollectionBuilder>(m_Project_GreatPersonPointDefinitions);
    builder.BuildCollection<Project_MODECollectionBuilder>(m_Project_MODEDefinitions);
    builder.BuildCollection<Project_ResourceCostCollectionBuilder>(m_Project_ResourceCostDefinitions);
    builder.BuildCollection<Project_XP1CollectionBuilder>(m_Project_XP1Definitions);
    builder.BuildCollection<Project_XP2CollectionBuilder>(m_Project_XP2Definitions);
    builder.BuildCollection<Project_YieldConversionCollectionBuilder>(m_Project_YieldConversionDefinitions);
    builder.BuildCollection<ProjectPrereqCollectionBuilder>(m_ProjectPrereqDefinitions);
    builder.BuildCollection<ProposalBlockerCollectionBuilder>(m_ProposalBlockerDefinitions);
    builder.BuildCollection<ProposalTypeCollectionBuilder>(m_ProposalTypeDefinitions);
    builder.BuildCollection<PseudoYieldCollectionBuilder>(m_PseudoYieldDefinitions);
    builder.BuildCollection<QuestCollectionBuilder>(m_QuestDefinitions);
    builder.BuildCollection<RandomAgendaCollectionBuilder>(m_RandomAgendaDefinitions);
    builder.BuildCollection<RandomAgenda_XP2CollectionBuilder>(m_RandomAgenda_XP2Definitions);
    builder.BuildCollection<RandomAgendaCivicTagCollectionBuilder>(m_RandomAgendaCivicTagDefinitions);
    builder.BuildCollection<RandomAgendaEraTagCollectionBuilder>(m_RandomAgendaEraTagDefinitions);
    builder.BuildCollection<RandomAgendaForCivicCollectionBuilder>(m_RandomAgendaForCivicDefinitions);
    builder.BuildCollection<RandomAgendaInEraCollectionBuilder>(m_RandomAgendaInEraDefinitions);
    builder.BuildCollection<RandomEventCollectionBuilder>(m_RandomEventDefinitions);
    builder.BuildCollection<RandomEvent_DamageCollectionBuilder>(m_RandomEvent_DamageDefinitions);
    builder.BuildCollection<RandomEvent_DamagedUnitCollectionBuilder>(m_RandomEvent_DamagedUnitDefinitions);
    builder.BuildCollection<RandomEvent_FeatureCollectionBuilder>(m_RandomEvent_FeatureDefinitions);
    builder.BuildCollection<RandomEvent_FrequencyCollectionBuilder>(m_RandomEvent_FrequencyDefinitions);
    builder.BuildCollection<RandomEvent_ImprovementPlacementCollectionBuilder>(m_RandomEvent_ImprovementPlacementDefinitions);
    builder.BuildCollection<RandomEvent_NotificationCollectionBuilder>(m_RandomEvent_NotificationDefinitions);
    builder.BuildCollection<RandomEvent_PillagedBuildingCollectionBuilder>(m_RandomEvent_PillagedBuildingDefinitions);
    builder.BuildCollection<RandomEvent_PillagedDistrictCollectionBuilder>(m_RandomEvent_PillagedDistrictDefinitions);
    builder.BuildCollection<RandomEvent_PillagedImprovementCollectionBuilder>(m_RandomEvent_PillagedImprovementDefinitions);
    builder.BuildCollection<RandomEvent_TerrainCollectionBuilder>(m_RandomEvent_TerrainDefinitions);
    builder.BuildCollection<RandomEvent_YieldCollectionBuilder>(m_RandomEvent_YieldDefinitions);
    builder.BuildCollection<RealismSettingCollectionBuilder>(m_RealismSettingDefinitions);
    builder.BuildCollection<ReligionCollectionBuilder>(m_ReligionDefinitions);
    builder.BuildCollection<ResolutionCollectionBuilder>(m_ResolutionDefinitions);
    builder.BuildCollection<ResolutionEffectCollectionBuilder>(m_ResolutionEffectDefinitions);
    builder.BuildCollection<ResourceCollectionBuilder>(m_ResourceDefinitions);
    builder.BuildCollection<Resource_ConditionCollectionBuilder>(m_Resource_ConditionDefinitions);
    builder.BuildCollection<Resource_ConsumptionCollectionBuilder>(m_Resource_ConsumptionDefinitions);
    builder.BuildCollection<Resource_DistributionCollectionBuilder>(m_Resource_DistributionDefinitions);
    builder.BuildCollection<Resource_HarvestCollectionBuilder>(m_Resource_HarvestDefinitions);
    builder.BuildCollection<Resource_SeaLuxuryCollectionBuilder>(m_Resource_SeaLuxuryDefinitions);
    builder.BuildCollection<Resource_SeaStrategicCollectionBuilder>(m_Resource_SeaStrategicDefinitions);
    builder.BuildCollection<Resource_TradeRouteYieldCollectionBuilder>(m_Resource_TradeRouteYieldDefinitions);
    builder.BuildCollection<Resource_ValidFeatureCollectionBuilder>(m_Resource_ValidFeatureDefinitions);
    builder.BuildCollection<Resource_YieldChangeCollectionBuilder>(m_Resource_YieldChangeDefinitions);
    builder.BuildCollection<ResourceCorporationCollectionBuilder>(m_ResourceCorporationDefinitions);
    builder.BuildCollection<ResourceIndustryCollectionBuilder>(m_ResourceIndustryDefinitions);
    builder.BuildCollection<RouteCollectionBuilder>(m_RouteDefinitions);
    builder.BuildCollection<Route_ResourceCostCollectionBuilder>(m_Route_ResourceCostDefinitions);
    builder.BuildCollection<Route_ValidBuildUnitCollectionBuilder>(m_Route_ValidBuildUnitDefinitions);
    builder.BuildCollection<Route_XP2CollectionBuilder>(m_Route_XP2Definitions);
    builder.BuildCollection<SavingTypeCollectionBuilder>(m_SavingTypeDefinitions);
    builder.BuildCollection<ScenarioSpecificCommandCollectionBuilder>(m_ScenarioSpecificCommandDefinitions);
    builder.BuildCollection<ScoringCategoryCollectionBuilder>(m_ScoringCategoryDefinitions);
    builder.BuildCollection<ScoringLineItemCollectionBuilder>(m_ScoringLineItemDefinitions);
    builder.BuildCollection<SeasonCollectionBuilder>(m_SeasonDefinitions);
    builder.BuildCollection<SecretSocietyCollectionBuilder>(m_SecretSocietyDefinitions);
    builder.BuildCollection<SettlementPreferenceCollectionBuilder>(m_SettlementPreferenceDefinitions);
    builder.BuildCollection<StartBiasFeatureCollectionBuilder>(m_StartBiasFeatureDefinitions);
    builder.BuildCollection<StartBiasResourceCollectionBuilder>(m_StartBiasResourceDefinitions);
    builder.BuildCollection<StartBiasRiverCollectionBuilder>(m_StartBiasRiverDefinitions);
    builder.BuildCollection<StartBiasTerrainCollectionBuilder>(m_StartBiasTerrainDefinitions);
    builder.BuildCollection<StartEraCollectionBuilder>(m_StartEraDefinitions);
    builder.BuildCollection<StartEra_XP2CollectionBuilder>(m_StartEra_XP2Definitions);
    builder.BuildCollection<StartingBoostedCivicCollectionBuilder>(m_StartingBoostedCivicDefinitions);
    builder.BuildCollection<StartingBoostedTechnologyCollectionBuilder>(m_StartingBoostedTechnologyDefinitions);
    builder.BuildCollection<StartingBuildingCollectionBuilder>(m_StartingBuildingDefinitions);
    builder.BuildCollection<StartingCivicCollectionBuilder>(m_StartingCivicDefinitions);
    builder.BuildCollection<StartingGovernmentCollectionBuilder>(m_StartingGovernmentDefinitions);
    builder.BuildCollection<StrategyCollectionBuilder>(m_StrategyDefinitions);
    builder.BuildCollection<Strategy_PriorityCollectionBuilder>(m_Strategy_PriorityDefinitions);
    builder.BuildCollection<Strategy_YieldPriorityCollectionBuilder>(m_Strategy_YieldPriorityDefinitions);
    builder.BuildCollection<StrategyConditionCollectionBuilder>(m_StrategyConditionDefinitions);
    builder.BuildCollection<TargetTypeCollectionBuilder>(m_TargetTypeDefinitions);
    builder.BuildCollection<TechnologyCollectionBuilder>(m_TechnologyDefinitions);
    builder.BuildCollection<Technology_XP2CollectionBuilder>(m_Technology_XP2Definitions);
    builder.BuildCollection<TechnologyPrereqCollectionBuilder>(m_TechnologyPrereqDefinitions);
    builder.BuildCollection<TechnologyRandomCostCollectionBuilder>(m_TechnologyRandomCostDefinitions);
    builder.BuildCollection<TerrainCollectionBuilder>(m_TerrainDefinitions);
    builder.BuildCollection<Terrain_YieldChangeCollectionBuilder>(m_Terrain_YieldChangeDefinitions);
    builder.BuildCollection<TerrainClassCollectionBuilder>(m_TerrainClassDefinitions);
    builder.BuildCollection<TraitCollectionBuilder>(m_TraitDefinitions);
    builder.BuildCollection<TraitModifierCollectionBuilder>(m_TraitModifierDefinitions);
    builder.BuildCollection<TriggeredBehaviorTreeCollectionBuilder>(m_TriggeredBehaviorTreeDefinitions);
    builder.BuildCollection<TurnPhaseCollectionBuilder>(m_TurnPhaseDefinitions);
    builder.BuildCollection<TurnSegmentCollectionBuilder>(m_TurnSegmentDefinitions);
    builder.BuildCollection<TurnTimerCollectionBuilder>(m_TurnTimerDefinitions);
    builder.BuildCollection<TypeCollectionBuilder>(m_TypeDefinitions);
    builder.BuildCollection<UnitCollectionBuilder>(m_UnitDefinitions);
    builder.BuildCollection<Unit_BuildingPrereqCollectionBuilder>(m_Unit_BuildingPrereqDefinitions);
    builder.BuildCollection<Unit_MODECollectionBuilder>(m_Unit_MODEDefinitions);
    builder.BuildCollection<Unit_RebellionTagCollectionBuilder>(m_Unit_RebellionTagDefinitions);
    builder.BuildCollection<Unit_RockbandResult_XP2CollectionBuilder>(m_Unit_RockbandResult_XP2Definitions);
    builder.BuildCollection<Unit_XP2CollectionBuilder>(m_Unit_XP2Definitions);
    builder.BuildCollection<UnitAbilityCollectionBuilder>(m_UnitAbilityDefinitions);
    builder.BuildCollection<UnitAbilityModifierCollectionBuilder>(m_UnitAbilityModifierDefinitions);
    builder.BuildCollection<UnitAiInfoCollectionBuilder>(m_UnitAiInfoDefinitions);
    builder.BuildCollection<UnitAiTypeCollectionBuilder>(m_UnitAiTypeDefinitions);
    builder.BuildCollection<UnitCaptureCollectionBuilder>(m_UnitCaptureDefinitions);
    builder.BuildCollection<UnitCommandCollectionBuilder>(m_UnitCommandDefinitions);
    builder.BuildCollection<UnitOperationCollectionBuilder>(m_UnitOperationDefinitions);
    builder.BuildCollection<UnitOperation_XP2CollectionBuilder>(m_UnitOperation_XP2Definitions);
    builder.BuildCollection<UnitPromotionCollectionBuilder>(m_UnitPromotionDefinitions);
    builder.BuildCollection<UnitPromotionClassCollectionBuilder>(m_UnitPromotionClassDefinitions);
    builder.BuildCollection<UnitPromotionPrereqCollectionBuilder>(m_UnitPromotionPrereqDefinitions);
    builder.BuildCollection<UnitReplaceCollectionBuilder>(m_UnitReplaceDefinitions);
    builder.BuildCollection<UnitRetreat_XP1CollectionBuilder>(m_UnitRetreat_XP1Definitions);
    builder.BuildCollection<UnitUpgradeCollectionBuilder>(m_UnitUpgradeDefinitions);
    builder.BuildCollection<VictoryCollectionBuilder>(m_VictoryDefinitions);
    builder.BuildCollection<VisibilityCollectionBuilder>(m_VisibilityDefinitions);
    builder.BuildCollection<Visibility_XP2CollectionBuilder>(m_Visibility_XP2Definitions);
    builder.BuildCollection<VotingBlockerCollectionBuilder>(m_VotingBlockerDefinitions);
    builder.BuildCollection<WarCollectionBuilder>(m_WarDefinitions);
    builder.BuildCollection<WMDCollectionBuilder>(m_WMDDefinitions);
    builder.BuildCollection<YieldCollectionBuilder>(m_YieldDefinitions);

    Adjacency_YieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_DistrictDefinitions);
    Adjacency_YieldChangeFeatureReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_FeatureDefinitions);
    Adjacency_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_ImprovementDefinitions);
    Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_CivicDefinitions);
    Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_TechnologyDefinitions);
    Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_CivicDefinitions);
    Adjacency_YieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_TechnologyDefinitions);
    Adjacency_YieldChangeTerrainReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_TerrainDefinitions);
    Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::ResolveReferences(db, m_Adjacency_YieldChangeDefinitions, m_YieldDefinitions);
    Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Adjacent_AppealYieldChangeDefinitions, m_YieldDefinitions);
    AgendaFirstExclusionsPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_AgendaDefinitions);
    AgendaRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_RandomAgendaDefinitions);
    AgendaSecondExclusionsPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_AgendaDefinitions);
    AgendaTraitCollectionPropertyBuilder::ResolveReferences(db, m_AgendaDefinitions, m_TraitDefinitions);
    AgendaPreferredLeaderLeaderReferencePropertyBuilder::ResolveReferences(db, m_AgendaPreferredLeaderDefinitions, m_LeaderDefinitions);
    AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::ResolveReferences(db, m_AgendaPreferredLeaderDefinitions, m_RandomAgendaDefinitions);
    AgendaTagRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, m_AgendaTagDefinitions, m_AgendaDefinitions);
    AiBuildSpecializationPriorityReferencePropertyBuilder::ResolveReferences(db, m_AiBuildSpecializationDefinitions, m_YieldDefinitions);
    AiBuildSpecializationYieldReferencePropertyBuilder::ResolveReferences(db, m_AiBuildSpecializationDefinitions, m_YieldDefinitions);
    AiListMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, m_AiListDefinitions, m_DifficultyDefinitions);
    AiListMinDifficultyReferencePropertyBuilder::ResolveReferences(db, m_AiListDefinitions, m_DifficultyDefinitions);
    AllianceActionCollectionPropertyBuilder::ResolveReferences(db, m_AllianceDefinitions, m_DiplomaticActionDefinitions);
    BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::ResolveReferences(db, m_BarbarianAttackForceDefinitions, m_DifficultyDefinitions);
    BarbarianAttackForceMinDifficultyReferencePropertyBuilder::ResolveReferences(db, m_BarbarianAttackForceDefinitions, m_DifficultyDefinitions);
    BarbarianTribeAttackCollectionPropertyBuilder::ResolveReferences(db, m_BarbarianTribeDefinitions, m_BarbarianAttackForceDefinitions);
    BarbarianTribeRequiredResourceReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribeDefinitions, m_ResourceDefinitions);
    BarbarianTribeTribeNamesPropertyBuilder::ResolveReferences(db, m_BarbarianTribeDefinitions, m_BarbarianTribeNameDefinitions);
    BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribe_MapConditionDefinitions, m_BarbarianTribe_MapConditionSetDefinitions);
    BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribe_MapConditionSetDefinitions, m_BarbarianTribeDefinitions);
    BarbarianTribeNameAttackCollectionPropertyBuilder::ResolveReferences(db, m_BarbarianTribeNameDefinitions, m_BarbarianAttackForceDefinitions);
    BarbarianTribeNameTribeTypeReferencePropertyBuilder::ResolveReferences(db, m_BarbarianTribeNameDefinitions, m_BarbarianTribeDefinitions);
    BehaviorTreeTriggerCollectionPropertyBuilder::ResolveReferences(db, m_BehaviorTreeDefinitions, m_TriggeredBehaviorTreeDefinitions);
    BeliefBeliefClassTypeReferencePropertyBuilder::ResolveReferences(db, m_BeliefDefinitions, m_BeliefClassDefinitions);
    BonusMinorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, m_BonusMinorStartingUnitDefinitions, m_DifficultyDefinitions);
    BonusMinorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, m_BonusMinorStartingUnitDefinitions, m_EraDefinitions);
    BonusMinorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_BonusMinorStartingUnitDefinitions, m_UnitDefinitions);
    BoostBoostingCivicReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_CivicDefinitions);
    BoostBoostingTechReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_TechnologyDefinitions);
    BoostBoostReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_BoostNameDefinitions);
    BoostBuildingReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_BuildingDefinitions);
    BoostCivicReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_CivicDefinitions);
    BoostDistrictReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_DistrictDefinitions);
    BoostGovernmentTierReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_GovernmentTierDefinitions);
    BoostImprovementReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_ImprovementDefinitions);
    BoostResourceReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_ResourceDefinitions);
    BoostTechnologyReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_TechnologyDefinitions);
    BoostUnit1ReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_UnitDefinitions);
    BoostUnit2ReferencePropertyBuilder::ResolveReferences(db, m_BoostDefinitions, m_UnitDefinitions);
    BoostHandlerBoostTypeReferencePropertyBuilder::ResolveReferences(db, m_BoostHandlerDefinitions, m_BoostNameDefinitions);
    BuildingAdjacentDistrictReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_DistrictDefinitions);
    BuildingAdjacentImprovementReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_ImprovementDefinitions);
    BuildingAdjacentResourceReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_ResourceDefinitions);
    BuildingCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_CitizenYieldChangeDefinitions);
    BuildingCityAdjacentTerrainReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TerrainDefinitions);
    BuildingDependentBuildingCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingDefinitions);
    BuildingGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_GreatPersonPointDefinitions);
    BuildingGreatWorkCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_GreatWorkDefinitions);
    BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_MutuallyExclusiveBuildingDefinitions);
    BuildingPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingDefinitions);
    BuildingPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_CivicDefinitions);
    BuildingPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_DistrictDefinitions);
    BuildingPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TechnologyDefinitions);
    BuildingPurchaseYieldReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_YieldDefinitions);
    BuildingReplacedByCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingReplaceDefinitions);
    BuildingReplacesCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_BuildingReplaceDefinitions);
    BuildingRequiredFeaturesPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_FeatureDefinitions);
    BuildingStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_StartingBuildingDefinitions);
    BuildingTraitReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TraitDefinitions);
    BuildingUnitsPermittedCollectionPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_UnitDefinitions);
    BuildingValidFeaturesPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_FeatureDefinitions);
    BuildingValidTerrainsPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_TerrainDefinitions);
    BuildingYieldChangesPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_YieldChangeDefinitions);
    BuildingYieldDistrictCopyReferencePropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_YieldDistrictCopyDefinitions);
    BuildingYieldsPerEraPropertyBuilder::ResolveReferences(db, m_BuildingDefinitions, m_Building_YieldPerEraDefinitions);
    Building_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Building_CitizenYieldChangeDefinitions, m_YieldDefinitions);
    Building_GreatPersonPointBuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_GreatPersonPointDefinitions, m_BuildingDefinitions);
    Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_Building_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    Building_GreatWorkValidObjectTypesPropertyBuilder::ResolveReferences(db, m_Building_GreatWorkDefinitions, m_GreatWorkObjectTypeDefinitions);
    Building_ResourceCostBuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_ResourceCostDefinitions, m_BuildingDefinitions);
    Building_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, m_Building_ResourceCostDefinitions, m_ResourceDefinitions);
    Building_TourismBomb_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_TourismBomb_XP2Definitions, m_BuildingDefinitions);
    Building_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_XP2Definitions, m_BuildingDefinitions);
    Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::ResolveReferences(db, m_Building_XP2Definitions, m_ResourceDefinitions);
    Building_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldChangeDefinitions, m_YieldDefinitions);
    Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldChangeBonusWithPowerDefinitions, m_YieldDefinitions);
    Building_YieldDistrictCopyBuildingReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldDistrictCopyDefinitions, m_BuildingDefinitions);
    Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldDistrictCopyDefinitions, m_YieldDefinitions);
    Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::ResolveReferences(db, m_Building_YieldDistrictCopyDefinitions, m_YieldDefinitions);
    BuildingConditionBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingConditionDefinitions, m_BuildingDefinitions);
    BuildingPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingPrereqDefinitions, m_BuildingDefinitions);
    BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingPrereqDefinitions, m_BuildingDefinitions);
    BuildingReplaceBaseBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingReplaceDefinitions, m_BuildingDefinitions);
    BuildingReplaceReplacementBuildingReferencePropertyBuilder::ResolveReferences(db, m_BuildingReplaceDefinitions, m_BuildingDefinitions);
    CivicBoostCollectionRefPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_BoostDefinitions);
    CivicBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_BuildingDefinitions);
    CivicDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_DistrictDefinitions);
    CivicEraReferencePropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_EraDefinitions);
    CivicGovernmentCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_GovernmentDefinitions);
    CivicImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_Improvement_TourismDefinitions);
    CivicMandatoryObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_UnitDefinitions);
    CivicObsoleteCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_UnitDefinitions);
    CivicPolicyCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_PolicyDefinitions);
    CivicPrereqCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_CivicPrereqDefinitions);
    CivicStartingCivicCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_StartingCivicDefinitions);
    CivicUnitCollectionPropertyBuilder::ResolveReferences(db, m_CivicDefinitions, m_UnitDefinitions);
    CivicPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_CivicPrereqDefinitions, m_CivicDefinitions);
    CivicPrereqPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_CivicPrereqDefinitions, m_CivicDefinitions);
    CivicRandomCostCivicReferencePropertyBuilder::ResolveReferences(db, m_CivicRandomCostDefinitions, m_CivicDefinitions);
    CivilizationCitizenNameCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_CivilizationCitizenNameDefinitions);
    CivilizationCityNameCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_CityNameDefinitions);
    CivilizationReligionCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_ReligionDefinitions);
    CivilizationStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasFeatureDefinitions);
    CivilizationStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasResourceDefinitions);
    CivilizationStartBiasRiverCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasRiverDefinitions);
    CivilizationStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_StartBiasTerrainDefinitions);
    CivilizationTraitCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationDefinitions, m_TraitDefinitions);
    CivilizationLevelDiplomaticStartCollectionPropertyBuilder::ResolveReferences(db, m_CivilizationLevelDefinitions, m_DiplomaticStartStateDefinitions);
    CommemorationTypeCommemorationCollectionPropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_CommemorationModifiersDefinitions);
    CommemorationTypeComplimentCollectionPropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_ComplimentModifiersDefinitions);
    CommemorationTypeMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_EraDefinitions);
    CommemorationTypeMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, m_CommemorationTypeDefinitions, m_EraDefinitions);
    CongressAiChangeDiscussionReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_DiscussionDefinitions);
    CongressAiChangePseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_PseudoYieldDefinitions);
    CongressAiChangeResolutionReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_ResolutionDefinitions);
    CongressAiChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_CongressAiChangeDefinitions, m_YieldDefinitions);
    DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_TechnologyDefinitions);
    DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_CivicDefinitions);
    DiplomaticActionTargetPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_TechnologyDefinitions);
    DiplomaticActionValidStatesPropertyBuilder::ResolveReferences(db, m_DiplomaticActionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticAction_XP1AllianceReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticAction_XP1Definitions, m_AllianceDefinitions);
    DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticAction_XP1Definitions, m_CommemorationTypeDefinitions);
    DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStartStateDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStartStateDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStartStateDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticStateTransitionActionCollectionPropertyBuilder::ResolveReferences(db, m_DiplomaticStateDefinitions, m_DiplomaticStateActionDefinitions);
    DiplomaticStateTransitionsOutPropertyBuilder::ResolveReferences(db, m_DiplomaticStateDefinitions, m_DiplomaticStateTransitionDefinitions);
    DiplomaticStateValidActionsPropertyBuilder::ResolveReferences(db, m_DiplomaticStateDefinitions, m_DiplomaticStateActionDefinitions);
    DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateActionDefinitions, m_DiplomaticActionDefinitions);
    DiplomaticStateActionTransitionStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateActionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticStateTransitionBaseStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateTransitionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticStateTransitionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticTriggerRequiredStateCollectionPropertyBuilder::ResolveReferences(db, m_DiplomaticTriggerDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_CivilizationLevelDefinitions);
    DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggeredTransitionDefinitions, m_DiplomaticTriggerDefinitions);
    DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticTriggers_RequiredStateDefinitions, m_DiplomaticStateDefinitions);
    DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySourceDefinitions, m_GreatPersonIndividualDefinitions);
    DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySourceDefinitions, m_TechnologyDefinitions);
    DiplomaticVisibilitySourceTraitReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySourceDefinitions, m_TraitDefinitions);
    DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::ResolveReferences(db, m_DiplomaticVisibilitySource_XP1Definitions, m_TraitDefinitions);
    DiscussionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, m_DiscussionDefinitions, m_CongressAiChangeDefinitions);
    DiscussionEmergencyReferencePropertyBuilder::ResolveReferences(db, m_DiscussionDefinitions, m_EmergencyAllianceDefinitions);
    DistrictAdjacencyAppealYieldChangesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_Adjacent_AppealYieldChangeDefinitions);
    DistrictAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_AdjacencyDefinitions);
    DistrictAppealHousingChangeReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_AppealHousingChangeDefinitions);
    DistrictBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_BuildingDefinitions);
    DistrictCitizenGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_CitizenGreatPersonPointDefinitions);
    DistrictCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_CitizenYieldChangeDefinitions);
    DistrictExclusionReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_ExcludedDistrictDefinitions);
    DistrictGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_GreatPersonPointDefinitions);
    DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_MutuallyExclusiveDistrictDefinitions);
    DistrictPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_CivicDefinitions);
    DistrictPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_TechnologyDefinitions);
    DistrictProjectCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_ProjectDefinitions);
    DistrictReplacedByCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_DistrictReplaceDefinitions);
    DistrictReplacesCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_DistrictReplaceDefinitions);
    DistrictRequiredFeaturesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_FeatureDefinitions);
    DistrictStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_StartingBuildingDefinitions);
    DistrictTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_District_TradeRouteYieldDefinitions);
    DistrictTraitReferencePropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_TraitDefinitions);
    DistrictValidTerrainsPropertyBuilder::ResolveReferences(db, m_DistrictDefinitions, m_TerrainDefinitions);
    District_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, m_District_AdjacencyDefinitions, m_Adjacency_YieldChangeDefinitions);
    District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenGreatPersonPointDefinitions, m_DistrictDefinitions);
    District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenGreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    District_CitizenYieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenYieldChangeDefinitions, m_DistrictDefinitions);
    District_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_District_CitizenYieldChangeDefinitions, m_YieldDefinitions);
    District_GreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_GreatPersonPointDefinitions, m_DistrictDefinitions);
    District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_District_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    District_TradeRouteYieldDistrictReferencePropertyBuilder::ResolveReferences(db, m_District_TradeRouteYieldDefinitions, m_DistrictDefinitions);
    District_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, m_District_TradeRouteYieldDefinitions, m_YieldDefinitions);
    DistrictReplaceBaseDistrictReferencePropertyBuilder::ResolveReferences(db, m_DistrictReplaceDefinitions, m_DistrictDefinitions);
    DistrictReplaceReplacementDistrictReferencePropertyBuilder::ResolveReferences(db, m_DistrictReplaceDefinitions, m_DistrictDefinitions);
    EmergencyAllianceEffectsPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyBuffDefinitions);
    EmergencyAllianceEmergencyTextBlockPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyTextDefinitions);
    EmergencyAllianceGoalTextBlockPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyGoalTextDefinitions);
    EmergencyAllianceRewardsPropertyBuilder::ResolveReferences(db, m_EmergencyAllianceDefinitions, m_EmergencyRewardDefinitions);
    EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::ResolveReferences(db, m_EmergencyAlliance_XP2Definitions, m_DiscussionDefinitions);
    EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::ResolveReferences(db, m_EmergencyAlliance_XP2Definitions, m_EmergencyAllianceDefinitions);
    EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::ResolveReferences(db, m_EmergencyAlliance_XP2Definitions, m_EmergencyScoreSourceDefinitions);
    EmergencyBuffEmergencyRefPropertyBuilder::ResolveReferences(db, m_EmergencyBuffDefinitions, m_EmergencyAllianceDefinitions);
    EraBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_BonusMinorStartingUnitDefinitions);
    EraCivicCollectionReferencePropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_CivicDefinitions);
    EraMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_MajorStartingUnitDefinitions);
    EraStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingBuildingDefinitions);
    EraStartingCivicBoostedCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingBoostedCivicDefinitions);
    EraStartingCivicCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingCivicDefinitions);
    EraStartingEraCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartEraDefinitions);
    EraStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingGovernmentDefinitions);
    EraStartingTechnologyBoostedCollectionPropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_StartingBoostedTechnologyDefinitions);
    EraTechCollectionReferencePropertyBuilder::ResolveReferences(db, m_EraDefinitions, m_TechnologyDefinitions);
    ExcludedAdjacencyTraitReferencePropertyBuilder::ResolveReferences(db, m_ExcludedAdjacencyDefinitions, m_TraitDefinitions);
    ExcludedDistrictTraitReferencePropertyBuilder::ResolveReferences(db, m_ExcludedDistrictDefinitions, m_TraitDefinitions);
    ExcludedGreatPersonClassTraitReferencePropertyBuilder::ResolveReferences(db, m_ExcludedGreatPersonClassDefinitions, m_TraitDefinitions);
    ExclusiveAgendaAgendaOneReferencePropertyBuilder::ResolveReferences(db, m_ExclusiveAgendaDefinitions, m_AgendaDefinitions);
    ExclusiveAgendaAgendaTwoReferencePropertyBuilder::ResolveReferences(db, m_ExclusiveAgendaDefinitions, m_AgendaDefinitions);
    FeatureAddCivicReferencePropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_CivicDefinitions);
    FeatureAdjacentFeaturesPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_FeatureDefinitions);
    FeatureAdjacentTerrainsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TerrainDefinitions);
    FeatureAdjacentYieldsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_AdjacentYieldDefinitions);
    FeatureFeatureRemoveCollectionPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_RemoveDefinitions);
    FeatureNotAdjacentTerrainsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TerrainDefinitions);
    FeatureNotNearFeaturesPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_FeatureDefinitions);
    FeatureRemoveTechReferencePropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TechnologyDefinitions);
    FeatureStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_StartBiasFeatureDefinitions);
    FeatureUnitMovementsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_UnitMovementDefinitions);
    FeatureValidTerrainsPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_TerrainDefinitions);
    FeatureYieldChangesPropertyBuilder::ResolveReferences(db, m_FeatureDefinitions, m_Feature_YieldChangeDefinitions);
    Feature_AdjacentYieldYieldReferencePropertyBuilder::ResolveReferences(db, m_Feature_AdjacentYieldDefinitions, m_YieldDefinitions);
    Feature_RemoveFeatureReferencePropertyBuilder::ResolveReferences(db, m_Feature_RemoveDefinitions, m_FeatureDefinitions);
    Feature_RemoveYieldReferencePropertyBuilder::ResolveReferences(db, m_Feature_RemoveDefinitions, m_YieldDefinitions);
    Feature_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Feature_YieldChangeDefinitions, m_YieldDefinitions);
    GameSpeedGameSpeedScalingCollectionPropertyBuilder::ResolveReferences(db, m_GameSpeedDefinitions, m_GameSpeed_ScalingDefinitions);
    GameSpeedGameSpeedTurnCollectionPropertyBuilder::ResolveReferences(db, m_GameSpeedDefinitions, m_GameSpeed_TurnDefinitions);
    GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::ResolveReferences(db, m_GameSpeed_ScalingDefinitions, m_GameSpeed_DurationDefinitions);
    GameSpeed_TurnGameSpeedReferencePropertyBuilder::ResolveReferences(db, m_GameSpeed_TurnDefinitions, m_GameSpeedDefinitions);
    GoodyHutImprovementReferencePropertyBuilder::ResolveReferences(db, m_GoodyHutDefinitions, m_ImprovementDefinitions);
    GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::ResolveReferences(db, m_GoodyHutDefinitions, m_GoodyHutSubTypeDefinitions);
    GovernmentGovernmentSlotsReferencePropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_Government_SlotCountDefinitions);
    GovernmentPolicyToUnlockReferencePropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_PolicyDefinitions);
    GovernmentPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_CivicDefinitions);
    GovernmentStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, m_GovernmentDefinitions, m_StartingGovernmentDefinitions);
    Government_SlotCountGovernmentReferencePropertyBuilder::ResolveReferences(db, m_Government_SlotCountDefinitions, m_GovernmentDefinitions);
    Government_SlotCountSlotReferencePropertyBuilder::ResolveReferences(db, m_Government_SlotCountDefinitions, m_GovernmentSlotDefinitions);
    GovernmentTierGovernmentsOfTierPropertyBuilder::ResolveReferences(db, m_GovernmentTierDefinitions, m_GovernmentDefinitions);
    GovernorPromotionCollectionPropertyBuilder::ResolveReferences(db, m_GovernorDefinitions, m_GovernorPromotionDefinitions);
    GovernorSecretSocietyCollectionPropertyBuilder::ResolveReferences(db, m_GovernorDefinitions, m_SecretSocietyDefinitions);
    GovernorPromotionGovernorCollectionPropertyBuilder::ResolveReferences(db, m_GovernorPromotionDefinitions, m_GovernorDefinitions);
    GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::ResolveReferences(db, m_GovernorPromotionDefinitions, m_GovernorPromotionDefinitions);
    GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::ResolveReferences(db, m_GovernorPromotionConditionDefinitions, m_EraDefinitions);
    GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::ResolveReferences(db, m_GovernorPromotionModifierDefinitions, m_GovernorPromotionDefinitions);
    GovernorReplaceBaseGovernorReferencePropertyBuilder::ResolveReferences(db, m_GovernorReplaceDefinitions, m_GovernorDefinitions);
    GovernorReplaceReplacementGovernorReferencePropertyBuilder::ResolveReferences(db, m_GovernorReplaceDefinitions, m_GovernorDefinitions);
    GreatPersonClassDistrictReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_DistrictDefinitions);
    GreatPersonClassExclusionReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_ExcludedGreatPersonClassDefinitions);
    GreatPersonClassPseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_PseudoYieldDefinitions);
    GreatPersonClassUnitReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonClassDefinitions, m_UnitDefinitions);
    GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_GreatWorkObjectTypeDefinitions);
    GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_DistrictDefinitions);
    GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_BuildingDefinitions);
    GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_FeatureDefinitions);
    GreatPersonIndividualEraReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_EraDefinitions);
    GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_GreatPersonClassDefinitions);
    GreatPersonIndividualGreatWorkCollectionPropertyBuilder::ResolveReferences(db, m_GreatPersonIndividualDefinitions, m_GreatWorkDefinitions);
    GreatWorkBuildingCollectionPropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_BuildingDefinitions);
    GreatWorkEraReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_EraDefinitions);
    GreatWorkGreatPersonReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_GreatPersonIndividualDefinitions);
    GreatWorkGreatWorkObjectReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_GreatWorkObjectTypeDefinitions);
    GreatWorkYieldChangesPropertyBuilder::ResolveReferences(db, m_GreatWorkDefinitions, m_GreatWork_YieldChangeDefinitions);
    GreatWork_ValidSubTypeObjectReferencePropertyBuilder::ResolveReferences(db, m_GreatWork_ValidSubTypeDefinitions, m_GreatWorkObjectTypeDefinitions);
    GreatWork_ValidSubTypeSlotReferencePropertyBuilder::ResolveReferences(db, m_GreatWork_ValidSubTypeDefinitions, m_GreatWorkSlotTypeDefinitions);
    GreatWork_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_GreatWork_YieldChangeDefinitions, m_YieldDefinitions);
    GreatWorkObjectTypeBuildingCollectionPropertyBuilder::ResolveReferences(db, m_GreatWorkObjectTypeDefinitions, m_BuildingDefinitions);
    GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_GreatWorkObjectTypeDefinitions, m_PseudoYieldDefinitions);
    HeroClassDiscoveryMinEraReferencePropertyBuilder::ResolveReferences(db, m_HeroClassDefinitions, m_EraDefinitions);
    HeroClassUnitReferencePropertyBuilder::ResolveReferences(db, m_HeroClassDefinitions, m_UnitDefinitions);
    HeroClassProgressionHeroClassReferencePropertyBuilder::ResolveReferences(db, m_HeroClassProgressionDefinitions, m_HeroClassDefinitions);
    HeroClassUnitCommandHeroClassReferencePropertyBuilder::ResolveReferences(db, m_HeroClassUnitCommandDefinitions, m_HeroClassDefinitions);
    HeroClassUnitCommandUnitCommandReferencePropertyBuilder::ResolveReferences(db, m_HeroClassUnitCommandDefinitions, m_UnitCommandDefinitions);
    ImprovementAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_AdjacencyDefinitions);
    ImprovementBonusYieldChangesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_BonusYieldChangeDefinitions);
    ImprovementInvalidAdjacentFeaturePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_InvalidAdjacentFeatureDefinitions);
    ImprovementPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_CivicDefinitions);
    ImprovementPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_TechnologyDefinitions);
    ImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_TourismDefinitions);
    ImprovementTraitReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_TraitDefinitions);
    ImprovementValidAdjacentResourcesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidAdjacentResourceDefinitions);
    ImprovementValidAdjacentTerrainsPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidAdjacentTerrainDefinitions);
    ImprovementValidBuildUnitsPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidBuildUnitDefinitions);
    ImprovementValidFeaturesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_FeatureDefinitions);
    ImprovementValidResourcesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_ValidResourceDefinitions);
    ImprovementValidTerrainsPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_TerrainDefinitions);
    ImprovementYieldChangesPropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_Improvement_YieldChangeDefinitions);
    ImprovementYieldFromAppealReferencePropertyBuilder::ResolveReferences(db, m_ImprovementDefinitions, m_YieldDefinitions);
    Improvement_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, m_Improvement_AdjacencyDefinitions, m_Adjacency_YieldChangeDefinitions);
    Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_ImprovementDefinitions);
    Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_CivicDefinitions);
    Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_TechnologyDefinitions);
    Improvement_BonusYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Improvement_BonusYieldChangeDefinitions, m_YieldDefinitions);
    Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, m_Improvement_InvalidAdjacentFeatureDefinitions, m_FeatureDefinitions);
    Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_InvalidAdjacentFeatureDefinitions, m_ImprovementDefinitions);
    Improvement_TourismImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_TourismDefinitions, m_ImprovementDefinitions);
    Improvement_TourismPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_TourismDefinitions, m_CivicDefinitions);
    Improvement_TourismPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_TourismDefinitions, m_TechnologyDefinitions);
    Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentResourceDefinitions, m_ImprovementDefinitions);
    Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentResourceDefinitions, m_ResourceDefinitions);
    Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentTerrainDefinitions, m_ImprovementDefinitions);
    Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidAdjacentTerrainDefinitions, m_TerrainDefinitions);
    Improvement_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidBuildUnitDefinitions, m_UnitDefinitions);
    Improvement_ValidFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidFeatureDefinitions, m_FeatureDefinitions);
    Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidFeatureDefinitions, m_CivicDefinitions);
    Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidFeatureDefinitions, m_TechnologyDefinitions);
    Improvement_ValidResourceImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidResourceDefinitions, m_ImprovementDefinitions);
    Improvement_ValidResourceResourceReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidResourceDefinitions, m_ResourceDefinitions);
    Improvement_ValidTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_ImprovementDefinitions);
    Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_CivicDefinitions);
    Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_TechnologyDefinitions);
    Improvement_ValidTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, m_Improvement_ValidTerrainDefinitions, m_TerrainDefinitions);
    Improvement_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, m_Improvement_YieldChangeDefinitions, m_ImprovementDefinitions);
    Improvement_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Improvement_YieldChangeDefinitions, m_YieldDefinitions);
    LeaderCivilizationCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_CivilizationDefinitions);
    LeaderInheritLeaderReferencePropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_LeaderDefinitions);
    LeaderPreferredAgendaCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_AgendaPreferredLeaderDefinitions);
    LeaderReligionCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_ReligionDefinitions);
    LeaderTraitCollectionPropertyBuilder::ResolveReferences(db, m_LeaderDefinitions, m_TraitDefinitions);
    MajorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, m_MajorStartingUnitDefinitions, m_DifficultyDefinitions);
    MajorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, m_MajorStartingUnitDefinitions, m_EraDefinitions);
    MajorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_MajorStartingUnitDefinitions, m_UnitDefinitions);
    MapGreatPersonClassesReferencePropertyBuilder::ResolveReferences(db, m_MapDefinitions, m_Map_GreatPersonClassDefinitions);
    Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_Map_GreatPersonClassDefinitions, m_GreatPersonClassDefinitions);
    Map_GreatPersonClassMapSizeReferencePropertyBuilder::ResolveReferences(db, m_Map_GreatPersonClassDefinitions, m_MapDefinitions);
    MomentCommemorationReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_CommemorationTypeDefinitions);
    MomentMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_EraDefinitions);
    MomentMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_EraDefinitions);
    MomentObsoleteEraReferencePropertyBuilder::ResolveReferences(db, m_MomentDefinitions, m_EraDefinitions);
    MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveBuildingDefinitions, m_BuildingDefinitions);
    MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveBuildingDefinitions, m_BuildingDefinitions);
    MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveDistrictDefinitions, m_DistrictDefinitions);
    MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, m_MutuallyExclusiveDistrictDefinitions, m_DistrictDefinitions);
    NamedDesertDesertCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedDesertDefinitions, m_CivilizationDefinitions);
    NamedDesertCivilizationNamedDesertReferencePropertyBuilder::ResolveReferences(db, m_NamedDesertCivilizationDefinitions, m_NamedDesertDefinitions);
    NamedLakeLakeCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedLakeDefinitions, m_CivilizationDefinitions);
    NamedLakeCivilizationNamedLakeReferencePropertyBuilder::ResolveReferences(db, m_NamedLakeCivilizationDefinitions, m_NamedLakeDefinitions);
    NamedMountainMountainCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedMountainDefinitions, m_CivilizationDefinitions);
    NamedMountainCivilizationNamedMountainReferencePropertyBuilder::ResolveReferences(db, m_NamedMountainCivilizationDefinitions, m_NamedMountainDefinitions);
    NamedOceanOceanCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedOceanDefinitions, m_CivilizationDefinitions);
    NamedOceanCivilizationNamedOceanReferencePropertyBuilder::ResolveReferences(db, m_NamedOceanCivilizationDefinitions, m_NamedOceanDefinitions);
    NamedRiverRiverCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedRiverDefinitions, m_CivilizationDefinitions);
    NamedRiverCivilizationNamedRiverReferencePropertyBuilder::ResolveReferences(db, m_NamedRiverCivilizationDefinitions, m_NamedRiverDefinitions);
    NamedSeaSeaCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedSeaDefinitions, m_CivilizationDefinitions);
    NamedSeaCivilizationNamedSeaReferencePropertyBuilder::ResolveReferences(db, m_NamedSeaCivilizationDefinitions, m_NamedSeaDefinitions);
    NamedVolcanoVolcanoCivilizationsPropertyBuilder::ResolveReferences(db, m_NamedVolcanoDefinitions, m_CivilizationDefinitions);
    NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::ResolveReferences(db, m_NamedVolcanoCivilizationDefinitions, m_NamedVolcanoDefinitions);
    ObsoletePolicyObsoletePolicyReferencePropertyBuilder::ResolveReferences(db, m_ObsoletePolicyDefinitions, m_PolicyDefinitions);
    ObsoletePolicyPolicyReferencePropertyBuilder::ResolveReferences(db, m_ObsoletePolicyDefinitions, m_PolicyDefinitions);
    ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_ObsoletePolicyDefinitions, m_GreatPersonClassDefinitions);
    PolicyPolicyModifiersPropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_PolicyModifierDefinitions);
    PolicyPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_CivicDefinitions);
    PolicyPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_TechnologyDefinitions);
    PolicySlotReferencePropertyBuilder::ResolveReferences(db, m_PolicyDefinitions, m_GovernmentSlotDefinitions);
    Policy_XP1MaximumGameEraReferencePropertyBuilder::ResolveReferences(db, m_Policy_XP1Definitions, m_EraDefinitions);
    Policy_XP1MinimumGameEraReferencePropertyBuilder::ResolveReferences(db, m_Policy_XP1Definitions, m_EraDefinitions);
    ProjectAntecedantProjectCollectionReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_ProjectPrereqDefinitions);
    ProjectGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_Project_GreatPersonPointDefinitions);
    ProjectPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_CivicDefinitions);
    ProjectPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_DistrictDefinitions);
    ProjectPrereqProjectCollectionReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_ProjectPrereqDefinitions);
    ProjectPrereqResourceReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_ResourceDefinitions);
    ProjectPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_TechnologyDefinitions);
    ProjectRequiredBuildingReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_BuildingDefinitions);
    ProjectVisualBuildingReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_BuildingDefinitions);
    ProjectYieldConversionsCollectionReferencePropertyBuilder::ResolveReferences(db, m_ProjectDefinitions, m_Project_YieldConversionDefinitions);
    Project_BuildingCostConsumedBuildingReferencePropertyBuilder::ResolveReferences(db, m_Project_BuildingCostDefinitions, m_BuildingDefinitions);
    Project_BuildingCostProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_BuildingCostDefinitions, m_ProjectDefinitions);
    Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, m_Project_GreatPersonPointDefinitions, m_GreatPersonClassDefinitions);
    Project_GreatPersonPointProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_GreatPersonPointDefinitions, m_ProjectDefinitions);
    Project_ResourceCostProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_ResourceCostDefinitions, m_ProjectDefinitions);
    Project_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, m_Project_ResourceCostDefinitions, m_ResourceDefinitions);
    Project_XP2BuildingCostCollectionReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_Project_BuildingCostDefinitions);
    Project_XP2CreateBuildingReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_BuildingDefinitions);
    Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_EmergencyScoreSourceDefinitions);
    Project_XP2RequiredBuildingReferencePropertyBuilder::ResolveReferences(db, m_Project_XP2Definitions, m_BuildingDefinitions);
    Project_YieldConversionProjectReferencePropertyBuilder::ResolveReferences(db, m_Project_YieldConversionDefinitions, m_ProjectDefinitions);
    Project_YieldConversionYieldReferencePropertyBuilder::ResolveReferences(db, m_Project_YieldConversionDefinitions, m_YieldDefinitions);
    ProjectPrereqPrereqProjectReferencePropertyBuilder::ResolveReferences(db, m_ProjectPrereqDefinitions, m_ProjectDefinitions);
    ProjectPrereqProjectReferencePropertyBuilder::ResolveReferences(db, m_ProjectPrereqDefinitions, m_ProjectDefinitions);
    RandomAgendaAgendaReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaDefinitions, m_AgendaDefinitions);
    RandomAgendaLeaderCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgendaDefinitions, m_LeaderDefinitions);
    RandomAgenda_XP2AgendaReferencePropertyBuilder::ResolveReferences(db, m_RandomAgenda_XP2Definitions, m_AgendaDefinitions);
    RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgenda_XP2Definitions, m_RandomAgendaDefinitions);
    RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgendaForCivicDefinitions, m_AgendaTagDefinitions);
    RandomAgendaForCivicCivicReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaForCivicDefinitions, m_CivicDefinitions);
    RandomAgendaForCivicVisibilityReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaForCivicDefinitions, m_VisibilityDefinitions);
    RandomAgendaInEraAgendaTagCollectionPropertyBuilder::ResolveReferences(db, m_RandomAgendaInEraDefinitions, m_AgendaTagDefinitions);
    RandomAgendaInEraEraReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaInEraDefinitions, m_EraDefinitions);
    RandomAgendaInEraVisibilityReferencePropertyBuilder::ResolveReferences(db, m_RandomAgendaInEraDefinitions, m_VisibilityDefinitions);
    RandomEventDamageCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_DamageDefinitions);
    RandomEventFrequencyCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_FrequencyDefinitions);
    RandomEventNaturalWonderReferencePropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_FeatureDefinitions);
    RandomEventPillagedImprovementCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_PillagedImprovementDefinitions);
    RandomEventTerrainCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_TerrainDefinitions);
    RandomEventYieldCollectionPropertyBuilder::ResolveReferences(db, m_RandomEventDefinitions, m_RandomEvent_YieldDefinitions);
    RandomEvent_DamageRandomEventReferencePropertyBuilder::ResolveReferences(db, m_RandomEvent_DamageDefinitions, m_RandomEventDefinitions);
    ResolutionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, m_ResolutionDefinitions, m_CongressAiChangeDefinitions);
    ResolutionEffectsPropertyBuilder::ResolveReferences(db, m_ResolutionDefinitions, m_ResolutionEffectDefinitions);
    ResourceHarvestsPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Resource_HarvestDefinitions);
    ResourceImprovementAdjacentResourceCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Improvement_ValidAdjacentResourceDefinitions);
    ResourceImprovementCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Improvement_ValidResourceDefinitions);
    ResourcePrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_CivicDefinitions);
    ResourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_TechnologyDefinitions);
    ResourceResourceProjectCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_ProjectDefinitions);
    ResourceStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_StartBiasResourceDefinitions);
    ResourceStrategicUnitCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_UnitDefinitions);
    ResourceTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Resource_TradeRouteYieldDefinitions);
    ResourceValidTerrainsPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_TerrainDefinitions);
    ResourceYieldChangeCollectionPropertyBuilder::ResolveReferences(db, m_ResourceDefinitions, m_Resource_YieldChangeDefinitions);
    Resource_ConditionResourceReferencePropertyBuilder::ResolveReferences(db, m_Resource_ConditionDefinitions, m_ResourceDefinitions);
    Resource_ConsumptionResourceReferencePropertyBuilder::ResolveReferences(db, m_Resource_ConsumptionDefinitions, m_ResourceDefinitions);
    Resource_ConsumptionTechnologyReferencePropertyBuilder::ResolveReferences(db, m_Resource_ConsumptionDefinitions, m_TechnologyDefinitions);
    Resource_HarvestPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Resource_HarvestDefinitions, m_TechnologyDefinitions);
    Resource_HarvestYieldReferencePropertyBuilder::ResolveReferences(db, m_Resource_HarvestDefinitions, m_YieldDefinitions);
    Resource_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, m_Resource_TradeRouteYieldDefinitions, m_YieldDefinitions);
    Resource_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Resource_YieldChangeDefinitions, m_YieldDefinitions);
    RoutePrereqEraReferencePropertyBuilder::ResolveReferences(db, m_RouteDefinitions, m_EraDefinitions);
    RouteValidBuildUnitsPropertyBuilder::ResolveReferences(db, m_RouteDefinitions, m_Route_ValidBuildUnitDefinitions);
    Route_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, m_Route_ResourceCostDefinitions, m_ResourceDefinitions);
    Route_ResourceCostRouteReferencePropertyBuilder::ResolveReferences(db, m_Route_ResourceCostDefinitions, m_RouteDefinitions);
    Route_ValidBuildUnitRouteReferencePropertyBuilder::ResolveReferences(db, m_Route_ValidBuildUnitDefinitions, m_RouteDefinitions);
    Route_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, m_Route_ValidBuildUnitDefinitions, m_UnitDefinitions);
    Route_XP2PrereqTechReferencePropertyBuilder::ResolveReferences(db, m_Route_XP2Definitions, m_TechnologyDefinitions);
    Route_XP2RouteReferencePropertyBuilder::ResolveReferences(db, m_Route_XP2Definitions, m_RouteDefinitions);
    ScoringCategoryScoringLineItemCollectionPropertyBuilder::ResolveReferences(db, m_ScoringCategoryDefinitions, m_ScoringLineItemDefinitions);
    ScoringLineItemCategoryReferencePropertyBuilder::ResolveReferences(db, m_ScoringLineItemDefinitions, m_ScoringCategoryDefinitions);
    SecretSocietyGovernorReferencePropertyBuilder::ResolveReferences(db, m_SecretSocietyDefinitions, m_GovernorDefinitions);
    StartBiasFeatureCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasFeatureDefinitions, m_CivilizationDefinitions);
    StartBiasFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, m_StartBiasFeatureDefinitions, m_FeatureDefinitions);
    StartBiasResourceCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasResourceDefinitions, m_CivilizationDefinitions);
    StartBiasResourceResourceReferencePropertyBuilder::ResolveReferences(db, m_StartBiasResourceDefinitions, m_ResourceDefinitions);
    StartBiasRiverCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasRiverDefinitions, m_CivilizationDefinitions);
    StartBiasTerrainCivilizationReferencePropertyBuilder::ResolveReferences(db, m_StartBiasTerrainDefinitions, m_CivilizationDefinitions);
    StartBiasTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, m_StartBiasTerrainDefinitions, m_TerrainDefinitions);
    StartEraEraReferencePropertyBuilder::ResolveReferences(db, m_StartEraDefinitions, m_EraDefinitions);
    StartingBoostedCivicCivicReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedCivicDefinitions, m_CivicDefinitions);
    StartingBoostedCivicEraReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedCivicDefinitions, m_EraDefinitions);
    StartingBoostedTechnologyEraReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedTechnologyDefinitions, m_EraDefinitions);
    StartingBoostedTechnologyTechnologyReferencePropertyBuilder::ResolveReferences(db, m_StartingBoostedTechnologyDefinitions, m_TechnologyDefinitions);
    StartingBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_BuildingDefinitions);
    StartingBuildingDifficultyReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_DifficultyDefinitions);
    StartingBuildingDistrictReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_DistrictDefinitions);
    StartingBuildingEraReferencePropertyBuilder::ResolveReferences(db, m_StartingBuildingDefinitions, m_EraDefinitions);
    StartingCivicCivicReferencePropertyBuilder::ResolveReferences(db, m_StartingCivicDefinitions, m_CivicDefinitions);
    StartingCivicEraReferencePropertyBuilder::ResolveReferences(db, m_StartingCivicDefinitions, m_EraDefinitions);
    StartingGovernmentEraReferencePropertyBuilder::ResolveReferences(db, m_StartingGovernmentDefinitions, m_EraDefinitions);
    StartingGovernmentGovernmentReferencePropertyBuilder::ResolveReferences(db, m_StartingGovernmentDefinitions, m_GovernmentDefinitions);
    StrategyConditionCollectionPropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_StrategyConditionDefinitions);
    StrategyPriorityCollectionPropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_Strategy_PriorityDefinitions);
    StrategyVictoryReferencePropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_VictoryDefinitions);
    StrategyYieldCollectionPropertyBuilder::ResolveReferences(db, m_StrategyDefinitions, m_Strategy_YieldPriorityDefinitions);
    Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_Strategy_YieldPriorityDefinitions, m_PseudoYieldDefinitions);
    Strategy_YieldPriorityYieldReferencePropertyBuilder::ResolveReferences(db, m_Strategy_YieldPriorityDefinitions, m_YieldDefinitions);
    StrategyConditionStrategyReferencePropertyBuilder::ResolveReferences(db, m_StrategyConditionDefinitions, m_StrategyDefinitions);
    TechnologyBoostCollectionReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_BoostDefinitions);
    TechnologyBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_BuildingDefinitions);
    TechnologyDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_DistrictDefinitions);
    TechnologyEmbarkUnitReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyEraReferencePropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_EraDefinitions);
    TechnologyImprovementCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_ImprovementDefinitions);
    TechnologyImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_Improvement_TourismDefinitions);
    TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyPolicyCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_PolicyDefinitions);
    TechnologyPrereqTechCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_TechnologyPrereqDefinitions);
    TechnologyProjectCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_ProjectDefinitions);
    TechnologyUnitCollectionPropertyBuilder::ResolveReferences(db, m_TechnologyDefinitions, m_UnitDefinitions);
    TechnologyPrereqPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_TechnologyPrereqDefinitions, m_TechnologyDefinitions);
    TechnologyPrereqTechnologyReferencePropertyBuilder::ResolveReferences(db, m_TechnologyPrereqDefinitions, m_TechnologyDefinitions);
    TechnologyRandomCostTechnologyReferencePropertyBuilder::ResolveReferences(db, m_TechnologyRandomCostDefinitions, m_TechnologyDefinitions);
    TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_Improvement_ValidAdjacentTerrainDefinitions);
    TerrainImprovementCollectionPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_Improvement_ValidTerrainDefinitions);
    TerrainStartBiasTerrainCollectionPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_StartBiasTerrainDefinitions);
    TerrainTerrainClassesPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_TerrainClassDefinitions);
    TerrainValidResourcesPropertyBuilder::ResolveReferences(db, m_TerrainDefinitions, m_ResourceDefinitions);
    Terrain_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, m_Terrain_YieldChangeDefinitions, m_YieldDefinitions);
    TerrainClassTerrainsPropertyBuilder::ResolveReferences(db, m_TerrainClassDefinitions, m_TerrainDefinitions);
    TraitModifierCollectionPropertyBuilder::ResolveReferences(db, m_TraitDefinitions, m_TraitModifierDefinitions);
    TriggeredBehaviorTreeEventReferencePropertyBuilder::ResolveReferences(db, m_TriggeredBehaviorTreeDefinitions, m_AiEventDefinitions);
    TriggeredBehaviorTreeTreeReferencePropertyBuilder::ResolveReferences(db, m_TriggeredBehaviorTreeDefinitions, m_BehaviorTreeDefinitions);
    TurnPhaseActiveSegmentPropertyBuilder::ResolveReferences(db, m_TurnPhaseDefinitions, m_TurnSegmentDefinitions);
    TurnPhaseInactiveSegmentPropertyBuilder::ResolveReferences(db, m_TurnPhaseDefinitions, m_TurnSegmentDefinitions);
    UnitAiInfoCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitAiInfoDefinitions);
    UnitBaseUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitUpgradeDefinitions);
    UnitBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_BonusMinorStartingUnitDefinitions);
    UnitCaptureCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitCaptureDefinitions);
    UnitMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_MajorStartingUnitDefinitions);
    UnitMandatoryObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_CivicDefinitions);
    UnitMandatoryObsoleteTechReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TechnologyDefinitions);
    UnitObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_CivicDefinitions);
    UnitObsoleteTechReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TechnologyDefinitions);
    UnitPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_BuildingDefinitions);
    UnitPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_CivicDefinitions);
    UnitPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_DistrictDefinitions);
    UnitPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TechnologyDefinitions);
    UnitPromotionClassReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitPromotionClassDefinitions);
    UnitPseudoYieldReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_PseudoYieldDefinitions);
    UnitReplacedByCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitReplaceDefinitions);
    UnitReplacesCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitReplaceDefinitions);
    UnitStrategicResourceReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_ResourceDefinitions);
    UnitTraitReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_TraitDefinitions);
    UnitUpgradeUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_UnitUpgradeDefinitions);
    UnitYieldReferencePropertyBuilder::ResolveReferences(db, m_UnitDefinitions, m_YieldDefinitions);
    Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::ResolveReferences(db, m_Unit_BuildingPrereqDefinitions, m_BuildingDefinitions);
    Unit_BuildingPrereqUnitReferencePropertyBuilder::ResolveReferences(db, m_Unit_BuildingPrereqDefinitions, m_UnitDefinitions);
    Unit_XP2ResourceReferencePropertyBuilder::ResolveReferences(db, m_Unit_XP2Definitions, m_ResourceDefinitions);
    UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::ResolveReferences(db, m_UnitAbilityDefinitions, m_UnitAbilityModifierDefinitions);
    UnitAiInfoUnitAiTypeReferencePropertyBuilder::ResolveReferences(db, m_UnitAiInfoDefinitions, m_UnitAiTypeDefinitions);
    UnitCaptureBecomeUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitCaptureDefinitions, m_UnitDefinitions);
    UnitCommandPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitCommandDefinitions, m_CivicDefinitions);
    UnitCommandPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_UnitCommandDefinitions, m_TechnologyDefinitions);
    UnitOperationPrereqCivicReferencePropertyBuilder::ResolveReferences(db, m_UnitOperationDefinitions, m_CivicDefinitions);
    UnitOperationPrereqTechReferencePropertyBuilder::ResolveReferences(db, m_UnitOperationDefinitions, m_TechnologyDefinitions);
    UnitOperationTargetDistrictReferencePropertyBuilder::ResolveReferences(db, m_UnitOperationDefinitions, m_DistrictDefinitions);
    UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::ResolveReferences(db, m_UnitPromotionDefinitions, m_UnitPromotionPrereqDefinitions);
    UnitPromotionPromotionClassReferencePropertyBuilder::ResolveReferences(db, m_UnitPromotionDefinitions, m_UnitPromotionClassDefinitions);
    UnitPromotionClassPromotionCollectionPropertyBuilder::ResolveReferences(db, m_UnitPromotionClassDefinitions, m_UnitPromotionDefinitions);
    UnitPromotionClassUnitCollectionPropertyBuilder::ResolveReferences(db, m_UnitPromotionClassDefinitions, m_UnitDefinitions);
    UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, m_UnitPromotionPrereqDefinitions, m_UnitPromotionDefinitions);
    UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::ResolveReferences(db, m_UnitPromotionPrereqDefinitions, m_UnitPromotionDefinitions);
    UnitReplaceBaseUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitReplaceDefinitions, m_UnitDefinitions);
    UnitReplaceReplacementUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitReplaceDefinitions, m_UnitDefinitions);
    UnitUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitUpgradeDefinitions, m_UnitDefinitions);
    UnitUpgradeUpgradeUnitReferencePropertyBuilder::ResolveReferences(db, m_UnitUpgradeDefinitions, m_UnitDefinitions);
    YieldFeatureChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Feature_YieldChangeDefinitions);
    YieldImprovementChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Improvement_BonusYieldChangeDefinitions);
    YieldResourceChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Resource_YieldChangeDefinitions);
    YieldTerrainChange_RefsPropertyBuilder::ResolveReferences(db, m_YieldDefinitions, m_Terrain_YieldChangeDefinitions);

    builder.ResolveProperties<Adjacency_YieldChangeCollectionBuilder>(m_Adjacency_YieldChangeDefinitions);
    builder.ResolveProperties<Adjacent_AppealYieldChangeCollectionBuilder>(m_Adjacent_AppealYieldChangeDefinitions);
    builder.ResolveProperties<AgendaCollectionBuilder>(m_AgendaDefinitions);
    builder.ResolveProperties<AgendaPreferredLeaderCollectionBuilder>(m_AgendaPreferredLeaderDefinitions);
    builder.ResolveProperties<AgendaTagCollectionBuilder>(m_AgendaTagDefinitions);
    builder.ResolveProperties<AgendaTraitCollectionBuilder>(m_AgendaTraitDefinitions);
    builder.ResolveProperties<AiBuildSpecializationCollectionBuilder>(m_AiBuildSpecializationDefinitions);
    builder.ResolveProperties<AiEventCollectionBuilder>(m_AiEventDefinitions);
    builder.ResolveProperties<AiListCollectionBuilder>(m_AiListDefinitions);
    builder.ResolveProperties<AiOperationTypeCollectionBuilder>(m_AiOperationTypeDefinitions);
    builder.ResolveProperties<AiScoutUseCollectionBuilder>(m_AiScoutUseDefinitions);
    builder.ResolveProperties<AllianceCollectionBuilder>(m_AllianceDefinitions);
    builder.ResolveProperties<AllianceEffectCollectionBuilder>(m_AllianceEffectDefinitions);
    builder.ResolveProperties<AllowedMoveCollectionBuilder>(m_AllowedMoveDefinitions);
    builder.ResolveProperties<AppealHousingChangeCollectionBuilder>(m_AppealHousingChangeDefinitions);
    builder.ResolveProperties<BarbarianAttackForceCollectionBuilder>(m_BarbarianAttackForceDefinitions);
    builder.ResolveProperties<BarbarianTribeCollectionBuilder>(m_BarbarianTribeDefinitions);
    builder.ResolveProperties<BarbarianTribe_ExtraUnitCollectionBuilder>(m_BarbarianTribe_ExtraUnitDefinitions);
    builder.ResolveProperties<BarbarianTribe_MapConditionCollectionBuilder>(m_BarbarianTribe_MapConditionDefinitions);
    builder.ResolveProperties<BarbarianTribe_MapConditionSetCollectionBuilder>(m_BarbarianTribe_MapConditionSetDefinitions);
    builder.ResolveProperties<BarbarianTribe_UnitConditionCollectionBuilder>(m_BarbarianTribe_UnitConditionDefinitions);
    builder.ResolveProperties<BarbarianTribeForceCollectionBuilder>(m_BarbarianTribeForceDefinitions);
    builder.ResolveProperties<BarbarianTribeNameCollectionBuilder>(m_BarbarianTribeNameDefinitions);
    builder.ResolveProperties<BehaviorTreeCollectionBuilder>(m_BehaviorTreeDefinitions);
    builder.ResolveProperties<BeliefCollectionBuilder>(m_BeliefDefinitions);
    builder.ResolveProperties<BeliefClassCollectionBuilder>(m_BeliefClassDefinitions);
    builder.ResolveProperties<BonusMinorStartingUnitCollectionBuilder>(m_BonusMinorStartingUnitDefinitions);
    builder.ResolveProperties<BoostCollectionBuilder>(m_BoostDefinitions);
    builder.ResolveProperties<BoostHandlerCollectionBuilder>(m_BoostHandlerDefinitions);
    builder.ResolveProperties<BoostNameCollectionBuilder>(m_BoostNameDefinitions);
    builder.ResolveProperties<BuildingCollectionBuilder>(m_BuildingDefinitions);
    builder.ResolveProperties<Building_BuildChargeProductionCollectionBuilder>(m_Building_BuildChargeProductionDefinitions);
    builder.ResolveProperties<Building_CitizenYieldChangeCollectionBuilder>(m_Building_CitizenYieldChangeDefinitions);
    builder.ResolveProperties<Building_GreatPersonPointCollectionBuilder>(m_Building_GreatPersonPointDefinitions);
    builder.ResolveProperties<Building_GreatWorkCollectionBuilder>(m_Building_GreatWorkDefinitions);
    builder.ResolveProperties<Building_ResourceCostCollectionBuilder>(m_Building_ResourceCostDefinitions);
    builder.ResolveProperties<Building_TourismBomb_XP2CollectionBuilder>(m_Building_TourismBomb_XP2Definitions);
    builder.ResolveProperties<Building_XP2CollectionBuilder>(m_Building_XP2Definitions);
    builder.ResolveProperties<Building_YieldChangeCollectionBuilder>(m_Building_YieldChangeDefinitions);
    builder.ResolveProperties<Building_YieldChangeBonusWithPowerCollectionBuilder>(m_Building_YieldChangeBonusWithPowerDefinitions);
    builder.ResolveProperties<Building_YieldDistrictCopyCollectionBuilder>(m_Building_YieldDistrictCopyDefinitions);
    builder.ResolveProperties<Building_YieldPerEraCollectionBuilder>(m_Building_YieldPerEraDefinitions);
    builder.ResolveProperties<BuildingConditionCollectionBuilder>(m_BuildingConditionDefinitions);
    builder.ResolveProperties<BuildingPrereqCollectionBuilder>(m_BuildingPrereqDefinitions);
    builder.ResolveProperties<BuildingReplaceCollectionBuilder>(m_BuildingReplaceDefinitions);
    builder.ResolveProperties<CalendarCollectionBuilder>(m_CalendarDefinitions);
    builder.ResolveProperties<CityEventCollectionBuilder>(m_CityEventDefinitions);
    builder.ResolveProperties<CityNameCollectionBuilder>(m_CityNameDefinitions);
    builder.ResolveProperties<CivicCollectionBuilder>(m_CivicDefinitions);
    builder.ResolveProperties<Civic_XP2CollectionBuilder>(m_Civic_XP2Definitions);
    builder.ResolveProperties<CivicPrereqCollectionBuilder>(m_CivicPrereqDefinitions);
    builder.ResolveProperties<CivicRandomCostCollectionBuilder>(m_CivicRandomCostDefinitions);
    builder.ResolveProperties<CivilizationCollectionBuilder>(m_CivilizationDefinitions);
    builder.ResolveProperties<CivilizationCitizenNameCollectionBuilder>(m_CivilizationCitizenNameDefinitions);
    builder.ResolveProperties<CivilizationLeaderCollectionBuilder>(m_CivilizationLeaderDefinitions);
    builder.ResolveProperties<CivilizationLevelCollectionBuilder>(m_CivilizationLevelDefinitions);
    builder.ResolveProperties<CivilizationTraitCollectionBuilder>(m_CivilizationTraitDefinitions);
    builder.ResolveProperties<CoastalLowlandCollectionBuilder>(m_CoastalLowlandDefinitions);
    builder.ResolveProperties<CommemorationModifiersCollectionBuilder>(m_CommemorationModifiersDefinitions);
    builder.ResolveProperties<CommemorationTypeCollectionBuilder>(m_CommemorationTypeDefinitions);
    builder.ResolveProperties<ComplimentModifiersCollectionBuilder>(m_ComplimentModifiersDefinitions);
    builder.ResolveProperties<CongressAiChangeCollectionBuilder>(m_CongressAiChangeDefinitions);
    builder.ResolveProperties<ContinentCollectionBuilder>(m_ContinentDefinitions);
    builder.ResolveProperties<CorporationNameCollectionBuilder>(m_CorporationNameDefinitions);
    builder.ResolveProperties<DealItemCollectionBuilder>(m_DealItemDefinitions);
    builder.ResolveProperties<DefeatCollectionBuilder>(m_DefeatDefinitions);
    builder.ResolveProperties<DeforestationEffectCollectionBuilder>(m_DeforestationEffectDefinitions);
    builder.ResolveProperties<DeforestationLevelCollectionBuilder>(m_DeforestationLevelDefinitions);
    builder.ResolveProperties<DifficultyCollectionBuilder>(m_DifficultyDefinitions);
    builder.ResolveProperties<DiplomaticActionCollectionBuilder>(m_DiplomaticActionDefinitions);
    builder.ResolveProperties<DiplomaticAction_XP1CollectionBuilder>(m_DiplomaticAction_XP1Definitions);
    builder.ResolveProperties<DiplomaticAction_XP2CollectionBuilder>(m_DiplomaticAction_XP2Definitions);
    builder.ResolveProperties<DiplomaticStartStateCollectionBuilder>(m_DiplomaticStartStateDefinitions);
    builder.ResolveProperties<DiplomaticStateCollectionBuilder>(m_DiplomaticStateDefinitions);
    builder.ResolveProperties<DiplomaticStateActionCollectionBuilder>(m_DiplomaticStateActionDefinitions);
    builder.ResolveProperties<DiplomaticStateTransitionCollectionBuilder>(m_DiplomaticStateTransitionDefinitions);
    builder.ResolveProperties<DiplomaticTriggerCollectionBuilder>(m_DiplomaticTriggerDefinitions);
    builder.ResolveProperties<DiplomaticTriggeredTransitionCollectionBuilder>(m_DiplomaticTriggeredTransitionDefinitions);
    builder.ResolveProperties<DiplomaticTriggers_RequiredStateCollectionBuilder>(m_DiplomaticTriggers_RequiredStateDefinitions);
    builder.ResolveProperties<DiplomaticVisibilitySourceCollectionBuilder>(m_DiplomaticVisibilitySourceDefinitions);
    builder.ResolveProperties<DiplomaticVisibilitySource_XP1CollectionBuilder>(m_DiplomaticVisibilitySource_XP1Definitions);
    builder.ResolveProperties<DiscussionCollectionBuilder>(m_DiscussionDefinitions);
    builder.ResolveProperties<DistrictCollectionBuilder>(m_DistrictDefinitions);
    builder.ResolveProperties<District_AdjacencyCollectionBuilder>(m_District_AdjacencyDefinitions);
    builder.ResolveProperties<District_BuildChargeProductionCollectionBuilder>(m_District_BuildChargeProductionDefinitions);
    builder.ResolveProperties<District_CitizenGreatPersonPointCollectionBuilder>(m_District_CitizenGreatPersonPointDefinitions);
    builder.ResolveProperties<District_CitizenYieldChangeCollectionBuilder>(m_District_CitizenYieldChangeDefinitions);
    builder.ResolveProperties<District_GreatPersonPointCollectionBuilder>(m_District_GreatPersonPointDefinitions);
    builder.ResolveProperties<District_TradeRouteYieldCollectionBuilder>(m_District_TradeRouteYieldDefinitions);
    builder.ResolveProperties<District_XP2CollectionBuilder>(m_District_XP2Definitions);
    builder.ResolveProperties<DistrictReplaceCollectionBuilder>(m_DistrictReplaceDefinitions);
    builder.ResolveProperties<EmergencyAllianceCollectionBuilder>(m_EmergencyAllianceDefinitions);
    builder.ResolveProperties<EmergencyAlliance_XP2CollectionBuilder>(m_EmergencyAlliance_XP2Definitions);
    builder.ResolveProperties<EmergencyBuffCollectionBuilder>(m_EmergencyBuffDefinitions);
    builder.ResolveProperties<EmergencyGoalTextCollectionBuilder>(m_EmergencyGoalTextDefinitions);
    builder.ResolveProperties<EmergencyRewardCollectionBuilder>(m_EmergencyRewardDefinitions);
    builder.ResolveProperties<EmergencyScoreSourceCollectionBuilder>(m_EmergencyScoreSourceDefinitions);
    builder.ResolveProperties<EmergencyTextCollectionBuilder>(m_EmergencyTextDefinitions);
    builder.ResolveProperties<EraCollectionBuilder>(m_EraDefinitions);
    builder.ResolveProperties<Era_XP1CollectionBuilder>(m_Era_XP1Definitions);
    builder.ResolveProperties<Era_XP2CollectionBuilder>(m_Era_XP2Definitions);
    builder.ResolveProperties<ExcludedAdjacencyCollectionBuilder>(m_ExcludedAdjacencyDefinitions);
    builder.ResolveProperties<ExcludedDistrictCollectionBuilder>(m_ExcludedDistrictDefinitions);
    builder.ResolveProperties<ExcludedGreatPersonClassCollectionBuilder>(m_ExcludedGreatPersonClassDefinitions);
    builder.ResolveProperties<ExclusiveAgendaCollectionBuilder>(m_ExclusiveAgendaDefinitions);
    builder.ResolveProperties<FavoredReligionCollectionBuilder>(m_FavoredReligionDefinitions);
    builder.ResolveProperties<FeatureCollectionBuilder>(m_FeatureDefinitions);
    builder.ResolveProperties<Feature_AdjacentYieldCollectionBuilder>(m_Feature_AdjacentYieldDefinitions);
    builder.ResolveProperties<Feature_FloodplainCollectionBuilder>(m_Feature_FloodplainDefinitions);
    builder.ResolveProperties<Feature_RemoveCollectionBuilder>(m_Feature_RemoveDefinitions);
    builder.ResolveProperties<Feature_UnitMovementCollectionBuilder>(m_Feature_UnitMovementDefinitions);
    builder.ResolveProperties<Feature_XP2CollectionBuilder>(m_Feature_XP2Definitions);
    builder.ResolveProperties<Feature_YieldChangeCollectionBuilder>(m_Feature_YieldChangeDefinitions);
    builder.ResolveProperties<FlavorCollectionBuilder>(m_FlavorDefinitions);
    builder.ResolveProperties<GameSpeedCollectionBuilder>(m_GameSpeedDefinitions);
    builder.ResolveProperties<GameSpeed_DurationCollectionBuilder>(m_GameSpeed_DurationDefinitions);
    builder.ResolveProperties<GameSpeed_ScalingCollectionBuilder>(m_GameSpeed_ScalingDefinitions);
    builder.ResolveProperties<GameSpeed_TurnCollectionBuilder>(m_GameSpeed_TurnDefinitions);
    builder.ResolveProperties<GoodyHutCollectionBuilder>(m_GoodyHutDefinitions);
    builder.ResolveProperties<GoodyHutSubTypeCollectionBuilder>(m_GoodyHutSubTypeDefinitions);
    builder.ResolveProperties<GoodyHutSubType_XP2CollectionBuilder>(m_GoodyHutSubType_XP2Definitions);
    builder.ResolveProperties<GossipCollectionBuilder>(m_GossipDefinitions);
    builder.ResolveProperties<GovernmentCollectionBuilder>(m_GovernmentDefinitions);
    builder.ResolveProperties<Government_SlotCountCollectionBuilder>(m_Government_SlotCountDefinitions);
    builder.ResolveProperties<Government_XP2CollectionBuilder>(m_Government_XP2Definitions);
    builder.ResolveProperties<GovernmentBonusNameCollectionBuilder>(m_GovernmentBonusNameDefinitions);
    builder.ResolveProperties<GovernmentSlotCollectionBuilder>(m_GovernmentSlotDefinitions);
    builder.ResolveProperties<GovernmentTierCollectionBuilder>(m_GovernmentTierDefinitions);
    builder.ResolveProperties<GovernorCollectionBuilder>(m_GovernorDefinitions);
    builder.ResolveProperties<Governor_XP2CollectionBuilder>(m_Governor_XP2Definitions);
    builder.ResolveProperties<GovernorCannotAssignCollectionBuilder>(m_GovernorCannotAssignDefinitions);
    builder.ResolveProperties<GovernorModifiersCollectionBuilder>(m_GovernorModifiersDefinitions);
    builder.ResolveProperties<GovernorPromotionCollectionBuilder>(m_GovernorPromotionDefinitions);
    builder.ResolveProperties<GovernorPromotionConditionCollectionBuilder>(m_GovernorPromotionConditionDefinitions);
    builder.ResolveProperties<GovernorPromotionModifierCollectionBuilder>(m_GovernorPromotionModifierDefinitions);
    builder.ResolveProperties<GovernorPromotionPrereqCollectionBuilder>(m_GovernorPromotionPrereqDefinitions);
    builder.ResolveProperties<GovernorPromotionSetCollectionBuilder>(m_GovernorPromotionSetDefinitions);
    builder.ResolveProperties<GovernorReplaceCollectionBuilder>(m_GovernorReplaceDefinitions);
    builder.ResolveProperties<GreatPersonClassCollectionBuilder>(m_GreatPersonClassDefinitions);
    builder.ResolveProperties<GreatPersonIndividualCollectionBuilder>(m_GreatPersonIndividualDefinitions);
    builder.ResolveProperties<GreatWorkCollectionBuilder>(m_GreatWorkDefinitions);
    builder.ResolveProperties<GreatWork_ImprovementTypeCollectionBuilder>(m_GreatWork_ImprovementTypeDefinitions);
    builder.ResolveProperties<GreatWork_MODECollectionBuilder>(m_GreatWork_MODEDefinitions);
    builder.ResolveProperties<GreatWork_ValidSubTypeCollectionBuilder>(m_GreatWork_ValidSubTypeDefinitions);
    builder.ResolveProperties<GreatWork_YieldChangeCollectionBuilder>(m_GreatWork_YieldChangeDefinitions);
    builder.ResolveProperties<GreatWorkModifierCollectionBuilder>(m_GreatWorkModifierDefinitions);
    builder.ResolveProperties<GreatWorkObjectTypeCollectionBuilder>(m_GreatWorkObjectTypeDefinitions);
    builder.ResolveProperties<GreatWorkSlotTypeCollectionBuilder>(m_GreatWorkSlotTypeDefinitions);
    builder.ResolveProperties<HappinessCollectionBuilder>(m_HappinessDefinitions);
    builder.ResolveProperties<Happiness_XP1CollectionBuilder>(m_Happiness_XP1Definitions);
    builder.ResolveProperties<HeroClassCollectionBuilder>(m_HeroClassDefinitions);
    builder.ResolveProperties<HeroClassProgressionCollectionBuilder>(m_HeroClassProgressionDefinitions);
    builder.ResolveProperties<HeroClassUnitCommandCollectionBuilder>(m_HeroClassUnitCommandDefinitions);
    builder.ResolveProperties<ImprovementCollectionBuilder>(m_ImprovementDefinitions);
    builder.ResolveProperties<Improvement_AdjacencyCollectionBuilder>(m_Improvement_AdjacencyDefinitions);
    builder.ResolveProperties<Improvement_BonusYieldChangeCollectionBuilder>(m_Improvement_BonusYieldChangeDefinitions);
    builder.ResolveProperties<Improvement_InvalidAdjacentFeatureCollectionBuilder>(m_Improvement_InvalidAdjacentFeatureDefinitions);
    builder.ResolveProperties<Improvement_MODECollectionBuilder>(m_Improvement_MODEDefinitions);
    builder.ResolveProperties<Improvement_TourismCollectionBuilder>(m_Improvement_TourismDefinitions);
    builder.ResolveProperties<Improvement_ValidAdjacentResourceCollectionBuilder>(m_Improvement_ValidAdjacentResourceDefinitions);
    builder.ResolveProperties<Improvement_ValidAdjacentTerrainCollectionBuilder>(m_Improvement_ValidAdjacentTerrainDefinitions);
    builder.ResolveProperties<Improvement_ValidBuildUnitCollectionBuilder>(m_Improvement_ValidBuildUnitDefinitions);
    builder.ResolveProperties<Improvement_ValidFeatureCollectionBuilder>(m_Improvement_ValidFeatureDefinitions);
    builder.ResolveProperties<Improvement_ValidResourceCollectionBuilder>(m_Improvement_ValidResourceDefinitions);
    builder.ResolveProperties<Improvement_ValidTerrainCollectionBuilder>(m_Improvement_ValidTerrainDefinitions);
    builder.ResolveProperties<Improvement_XP2CollectionBuilder>(m_Improvement_XP2Definitions);
    builder.ResolveProperties<Improvement_YieldChangeCollectionBuilder>(m_Improvement_YieldChangeDefinitions);
    builder.ResolveProperties<Improvement_YieldsOutsideTerritoryCollectionBuilder>(m_Improvement_YieldsOutsideTerritoryDefinitions);
    builder.ResolveProperties<KindCollectionBuilder>(m_KindDefinitions);
    builder.ResolveProperties<LeaderCollectionBuilder>(m_LeaderDefinitions);
    builder.ResolveProperties<Leader_XP2CollectionBuilder>(m_Leader_XP2Definitions);
    builder.ResolveProperties<LeaderTraitCollectionBuilder>(m_LeaderTraitDefinitions);
    builder.ResolveProperties<LoyaltyLevelCollectionBuilder>(m_LoyaltyLevelDefinitions);
    builder.ResolveProperties<MajorStartingUnitCollectionBuilder>(m_MajorStartingUnitDefinitions);
    builder.ResolveProperties<MapCollectionBuilder>(m_MapDefinitions);
    builder.ResolveProperties<Map_GreatPersonClassCollectionBuilder>(m_Map_GreatPersonClassDefinitions);
    builder.ResolveProperties<Map_XP2CollectionBuilder>(m_Map_XP2Definitions);
    builder.ResolveProperties<MapTemperatureCollectionBuilder>(m_MapTemperatureDefinitions);
    builder.ResolveProperties<MinorCivBonusCollectionBuilder>(m_MinorCivBonusDefinitions);
    builder.ResolveProperties<MomentCollectionBuilder>(m_MomentDefinitions);
    builder.ResolveProperties<MomentDataTypeCollectionBuilder>(m_MomentDataTypeDefinitions);
    builder.ResolveProperties<MomentIllustrationCollectionBuilder>(m_MomentIllustrationDefinitions);
    builder.ResolveProperties<MomentIllustrationTypeCollectionBuilder>(m_MomentIllustrationTypeDefinitions);
    builder.ResolveProperties<MonthCollectionBuilder>(m_MonthDefinitions);
    builder.ResolveProperties<MutuallyExclusiveBuildingCollectionBuilder>(m_MutuallyExclusiveBuildingDefinitions);
    builder.ResolveProperties<MutuallyExclusiveDistrictCollectionBuilder>(m_MutuallyExclusiveDistrictDefinitions);
    builder.ResolveProperties<NamedDesertCollectionBuilder>(m_NamedDesertDefinitions);
    builder.ResolveProperties<NamedDesertCivilizationCollectionBuilder>(m_NamedDesertCivilizationDefinitions);
    builder.ResolveProperties<NamedLakeCollectionBuilder>(m_NamedLakeDefinitions);
    builder.ResolveProperties<NamedLakeCivilizationCollectionBuilder>(m_NamedLakeCivilizationDefinitions);
    builder.ResolveProperties<NamedMountainCollectionBuilder>(m_NamedMountainDefinitions);
    builder.ResolveProperties<NamedMountainCivilizationCollectionBuilder>(m_NamedMountainCivilizationDefinitions);
    builder.ResolveProperties<NamedOceanCollectionBuilder>(m_NamedOceanDefinitions);
    builder.ResolveProperties<NamedOceanCivilizationCollectionBuilder>(m_NamedOceanCivilizationDefinitions);
    builder.ResolveProperties<NamedRiverCollectionBuilder>(m_NamedRiverDefinitions);
    builder.ResolveProperties<NamedRiverCivilizationCollectionBuilder>(m_NamedRiverCivilizationDefinitions);
    builder.ResolveProperties<NamedSeaCollectionBuilder>(m_NamedSeaDefinitions);
    builder.ResolveProperties<NamedSeaCivilizationCollectionBuilder>(m_NamedSeaCivilizationDefinitions);
    builder.ResolveProperties<NamedVolcanoCollectionBuilder>(m_NamedVolcanoDefinitions);
    builder.ResolveProperties<NamedVolcanoCivilizationCollectionBuilder>(m_NamedVolcanoCivilizationDefinitions);
    builder.ResolveProperties<NodeDefinitionCollectionBuilder>(m_NodeDefinitionDefinitions);
    builder.ResolveProperties<NotificationCollectionBuilder>(m_NotificationDefinitions);
    builder.ResolveProperties<ObsoletePolicyCollectionBuilder>(m_ObsoletePolicyDefinitions);
    builder.ResolveProperties<PlotEvalConditionCollectionBuilder>(m_PlotEvalConditionDefinitions);
    builder.ResolveProperties<PolicyCollectionBuilder>(m_PolicyDefinitions);
    builder.ResolveProperties<Policy_GovernmentExclusive_XP2CollectionBuilder>(m_Policy_GovernmentExclusive_XP2Definitions);
    builder.ResolveProperties<Policy_XP1CollectionBuilder>(m_Policy_XP1Definitions);
    builder.ResolveProperties<PolicyModifierCollectionBuilder>(m_PolicyModifierDefinitions);
    builder.ResolveProperties<PrevailingWindCollectionBuilder>(m_PrevailingWindDefinitions);
    builder.ResolveProperties<ProjectCollectionBuilder>(m_ProjectDefinitions);
    builder.ResolveProperties<Project_BuildingCostCollectionBuilder>(m_Project_BuildingCostDefinitions);
    builder.ResolveProperties<Project_GreatPersonPointCollectionBuilder>(m_Project_GreatPersonPointDefinitions);
    builder.ResolveProperties<Project_MODECollectionBuilder>(m_Project_MODEDefinitions);
    builder.ResolveProperties<Project_ResourceCostCollectionBuilder>(m_Project_ResourceCostDefinitions);
    builder.ResolveProperties<Project_XP1CollectionBuilder>(m_Project_XP1Definitions);
    builder.ResolveProperties<Project_XP2CollectionBuilder>(m_Project_XP2Definitions);
    builder.ResolveProperties<Project_YieldConversionCollectionBuilder>(m_Project_YieldConversionDefinitions);
    builder.ResolveProperties<ProjectPrereqCollectionBuilder>(m_ProjectPrereqDefinitions);
    builder.ResolveProperties<ProposalBlockerCollectionBuilder>(m_ProposalBlockerDefinitions);
    builder.ResolveProperties<ProposalTypeCollectionBuilder>(m_ProposalTypeDefinitions);
    builder.ResolveProperties<PseudoYieldCollectionBuilder>(m_PseudoYieldDefinitions);
    builder.ResolveProperties<QuestCollectionBuilder>(m_QuestDefinitions);
    builder.ResolveProperties<RandomAgendaCollectionBuilder>(m_RandomAgendaDefinitions);
    builder.ResolveProperties<RandomAgenda_XP2CollectionBuilder>(m_RandomAgenda_XP2Definitions);
    builder.ResolveProperties<RandomAgendaCivicTagCollectionBuilder>(m_RandomAgendaCivicTagDefinitions);
    builder.ResolveProperties<RandomAgendaEraTagCollectionBuilder>(m_RandomAgendaEraTagDefinitions);
    builder.ResolveProperties<RandomAgendaForCivicCollectionBuilder>(m_RandomAgendaForCivicDefinitions);
    builder.ResolveProperties<RandomAgendaInEraCollectionBuilder>(m_RandomAgendaInEraDefinitions);
    builder.ResolveProperties<RandomEventCollectionBuilder>(m_RandomEventDefinitions);
    builder.ResolveProperties<RandomEvent_DamageCollectionBuilder>(m_RandomEvent_DamageDefinitions);
    builder.ResolveProperties<RandomEvent_DamagedUnitCollectionBuilder>(m_RandomEvent_DamagedUnitDefinitions);
    builder.ResolveProperties<RandomEvent_FeatureCollectionBuilder>(m_RandomEvent_FeatureDefinitions);
    builder.ResolveProperties<RandomEvent_FrequencyCollectionBuilder>(m_RandomEvent_FrequencyDefinitions);
    builder.ResolveProperties<RandomEvent_ImprovementPlacementCollectionBuilder>(m_RandomEvent_ImprovementPlacementDefinitions);
    builder.ResolveProperties<RandomEvent_NotificationCollectionBuilder>(m_RandomEvent_NotificationDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedBuildingCollectionBuilder>(m_RandomEvent_PillagedBuildingDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedDistrictCollectionBuilder>(m_RandomEvent_PillagedDistrictDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedImprovementCollectionBuilder>(m_RandomEvent_PillagedImprovementDefinitions);
    builder.ResolveProperties<RandomEvent_TerrainCollectionBuilder>(m_RandomEvent_TerrainDefinitions);
    builder.ResolveProperties<RandomEvent_YieldCollectionBuilder>(m_RandomEvent_YieldDefinitions);
    builder.ResolveProperties<RealismSettingCollectionBuilder>(m_RealismSettingDefinitions);
    builder.ResolveProperties<ReligionCollectionBuilder>(m_ReligionDefinitions);
    builder.ResolveProperties<ResolutionCollectionBuilder>(m_ResolutionDefinitions);
    builder.ResolveProperties<ResolutionEffectCollectionBuilder>(m_ResolutionEffectDefinitions);
    builder.ResolveProperties<ResourceCollectionBuilder>(m_ResourceDefinitions);
    builder.ResolveProperties<Resource_ConditionCollectionBuilder>(m_Resource_ConditionDefinitions);
    builder.ResolveProperties<Resource_ConsumptionCollectionBuilder>(m_Resource_ConsumptionDefinitions);
    builder.ResolveProperties<Resource_DistributionCollectionBuilder>(m_Resource_DistributionDefinitions);
    builder.ResolveProperties<Resource_HarvestCollectionBuilder>(m_Resource_HarvestDefinitions);
    builder.ResolveProperties<Resource_SeaLuxuryCollectionBuilder>(m_Resource_SeaLuxuryDefinitions);
    builder.ResolveProperties<Resource_SeaStrategicCollectionBuilder>(m_Resource_SeaStrategicDefinitions);
    builder.ResolveProperties<Resource_TradeRouteYieldCollectionBuilder>(m_Resource_TradeRouteYieldDefinitions);
    builder.ResolveProperties<Resource_ValidFeatureCollectionBuilder>(m_Resource_ValidFeatureDefinitions);
    builder.ResolveProperties<Resource_YieldChangeCollectionBuilder>(m_Resource_YieldChangeDefinitions);
    builder.ResolveProperties<ResourceCorporationCollectionBuilder>(m_ResourceCorporationDefinitions);
    builder.ResolveProperties<ResourceIndustryCollectionBuilder>(m_ResourceIndustryDefinitions);
    builder.ResolveProperties<RouteCollectionBuilder>(m_RouteDefinitions);
    builder.ResolveProperties<Route_ResourceCostCollectionBuilder>(m_Route_ResourceCostDefinitions);
    builder.ResolveProperties<Route_ValidBuildUnitCollectionBuilder>(m_Route_ValidBuildUnitDefinitions);
    builder.ResolveProperties<Route_XP2CollectionBuilder>(m_Route_XP2Definitions);
    builder.ResolveProperties<SavingTypeCollectionBuilder>(m_SavingTypeDefinitions);
    builder.ResolveProperties<ScenarioSpecificCommandCollectionBuilder>(m_ScenarioSpecificCommandDefinitions);
    builder.ResolveProperties<ScoringCategoryCollectionBuilder>(m_ScoringCategoryDefinitions);
    builder.ResolveProperties<ScoringLineItemCollectionBuilder>(m_ScoringLineItemDefinitions);
    builder.ResolveProperties<SeasonCollectionBuilder>(m_SeasonDefinitions);
    builder.ResolveProperties<SecretSocietyCollectionBuilder>(m_SecretSocietyDefinitions);
    builder.ResolveProperties<SettlementPreferenceCollectionBuilder>(m_SettlementPreferenceDefinitions);
    builder.ResolveProperties<StartBiasFeatureCollectionBuilder>(m_StartBiasFeatureDefinitions);
    builder.ResolveProperties<StartBiasResourceCollectionBuilder>(m_StartBiasResourceDefinitions);
    builder.ResolveProperties<StartBiasRiverCollectionBuilder>(m_StartBiasRiverDefinitions);
    builder.ResolveProperties<StartBiasTerrainCollectionBuilder>(m_StartBiasTerrainDefinitions);
    builder.ResolveProperties<StartEraCollectionBuilder>(m_StartEraDefinitions);
    builder.ResolveProperties<StartEra_XP2CollectionBuilder>(m_StartEra_XP2Definitions);
    builder.ResolveProperties<StartingBoostedCivicCollectionBuilder>(m_StartingBoostedCivicDefinitions);
    builder.ResolveProperties<StartingBoostedTechnologyCollectionBuilder>(m_StartingBoostedTechnologyDefinitions);
    builder.ResolveProperties<StartingBuildingCollectionBuilder>(m_StartingBuildingDefinitions);
    builder.ResolveProperties<StartingCivicCollectionBuilder>(m_StartingCivicDefinitions);
    builder.ResolveProperties<StartingGovernmentCollectionBuilder>(m_StartingGovernmentDefinitions);
    builder.ResolveProperties<StrategyCollectionBuilder>(m_StrategyDefinitions);
    builder.ResolveProperties<Strategy_PriorityCollectionBuilder>(m_Strategy_PriorityDefinitions);
    builder.ResolveProperties<Strategy_YieldPriorityCollectionBuilder>(m_Strategy_YieldPriorityDefinitions);
    builder.ResolveProperties<StrategyConditionCollectionBuilder>(m_StrategyConditionDefinitions);
    builder.ResolveProperties<TargetTypeCollectionBuilder>(m_TargetTypeDefinitions);
    builder.ResolveProperties<TechnologyCollectionBuilder>(m_TechnologyDefinitions);
    builder.ResolveProperties<Technology_XP2CollectionBuilder>(m_Technology_XP2Definitions);
    builder.ResolveProperties<TechnologyPrereqCollectionBuilder>(m_TechnologyPrereqDefinitions);
    builder.ResolveProperties<TechnologyRandomCostCollectionBuilder>(m_TechnologyRandomCostDefinitions);
    builder.ResolveProperties<TerrainCollectionBuilder>(m_TerrainDefinitions);
    builder.ResolveProperties<Terrain_YieldChangeCollectionBuilder>(m_Terrain_YieldChangeDefinitions);
    builder.ResolveProperties<TerrainClassCollectionBuilder>(m_TerrainClassDefinitions);
    builder.ResolveProperties<TraitCollectionBuilder>(m_TraitDefinitions);
    builder.ResolveProperties<TraitModifierCollectionBuilder>(m_TraitModifierDefinitions);
    builder.ResolveProperties<TriggeredBehaviorTreeCollectionBuilder>(m_TriggeredBehaviorTreeDefinitions);
    builder.ResolveProperties<TurnPhaseCollectionBuilder>(m_TurnPhaseDefinitions);
    builder.ResolveProperties<TurnSegmentCollectionBuilder>(m_TurnSegmentDefinitions);
    builder.ResolveProperties<TurnTimerCollectionBuilder>(m_TurnTimerDefinitions);
    builder.ResolveProperties<TypeCollectionBuilder>(m_TypeDefinitions);
    builder.ResolveProperties<UnitCollectionBuilder>(m_UnitDefinitions);
    builder.ResolveProperties<Unit_BuildingPrereqCollectionBuilder>(m_Unit_BuildingPrereqDefinitions);
    builder.ResolveProperties<Unit_MODECollectionBuilder>(m_Unit_MODEDefinitions);
    builder.ResolveProperties<Unit_RebellionTagCollectionBuilder>(m_Unit_RebellionTagDefinitions);
    builder.ResolveProperties<Unit_RockbandResult_XP2CollectionBuilder>(m_Unit_RockbandResult_XP2Definitions);
    builder.ResolveProperties<Unit_XP2CollectionBuilder>(m_Unit_XP2Definitions);
    builder.ResolveProperties<UnitAbilityCollectionBuilder>(m_UnitAbilityDefinitions);
    builder.ResolveProperties<UnitAbilityModifierCollectionBuilder>(m_UnitAbilityModifierDefinitions);
    builder.ResolveProperties<UnitAiInfoCollectionBuilder>(m_UnitAiInfoDefinitions);
    builder.ResolveProperties<UnitAiTypeCollectionBuilder>(m_UnitAiTypeDefinitions);
    builder.ResolveProperties<UnitCaptureCollectionBuilder>(m_UnitCaptureDefinitions);
    builder.ResolveProperties<UnitCommandCollectionBuilder>(m_UnitCommandDefinitions);
    builder.ResolveProperties<UnitOperationCollectionBuilder>(m_UnitOperationDefinitions);
    builder.ResolveProperties<UnitOperation_XP2CollectionBuilder>(m_UnitOperation_XP2Definitions);
    builder.ResolveProperties<UnitPromotionCollectionBuilder>(m_UnitPromotionDefinitions);
    builder.ResolveProperties<UnitPromotionClassCollectionBuilder>(m_UnitPromotionClassDefinitions);
    builder.ResolveProperties<UnitPromotionPrereqCollectionBuilder>(m_UnitPromotionPrereqDefinitions);
    builder.ResolveProperties<UnitReplaceCollectionBuilder>(m_UnitReplaceDefinitions);
    builder.ResolveProperties<UnitRetreat_XP1CollectionBuilder>(m_UnitRetreat_XP1Definitions);
    builder.ResolveProperties<UnitUpgradeCollectionBuilder>(m_UnitUpgradeDefinitions);
    builder.ResolveProperties<VictoryCollectionBuilder>(m_VictoryDefinitions);
    builder.ResolveProperties<VisibilityCollectionBuilder>(m_VisibilityDefinitions);
    builder.ResolveProperties<Visibility_XP2CollectionBuilder>(m_Visibility_XP2Definitions);
    builder.ResolveProperties<VotingBlockerCollectionBuilder>(m_VotingBlockerDefinitions);
    builder.ResolveProperties<WarCollectionBuilder>(m_WarDefinitions);
    builder.ResolveProperties<WMDCollectionBuilder>(m_WMDDefinitions);
    builder.ResolveProperties<YieldCollectionBuilder>(m_YieldDefinitions);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {
Repository::Repository() = default;
}

namespace GameCore::Definition {
Repository::~Repository() = default;
}
