#pragma once

#include "Libraries.hpp"

#include "GameCore/Definition/Adjacency_YieldChangeCollection.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChangeCollection.hpp"
#include "GameCore/Definition/AgendaCollection.hpp"
#include "GameCore/Definition/AgendaPreferredLeaderCollection.hpp"
#include "GameCore/Definition/AgendaTagCollection.hpp"
#include "GameCore/Definition/AgendaTraitCollection.hpp"
#include "GameCore/Definition/AiBuildSpecializationCollection.hpp"
#include "GameCore/Definition/AiEventCollection.hpp"
#include "GameCore/Definition/AiListCollection.hpp"
#include "GameCore/Definition/AiOperationTypeCollection.hpp"
#include "GameCore/Definition/AiScoutUseCollection.hpp"
#include "GameCore/Definition/AllianceCollection.hpp"
#include "GameCore/Definition/AllianceEffectCollection.hpp"
#include "GameCore/Definition/AllowedMoveCollection.hpp"
#include "GameCore/Definition/AppealHousingChangeCollection.hpp"
#include "GameCore/Definition/BarbarianAttackForceCollection.hpp"
#include "GameCore/Definition/BarbarianTribeCollection.hpp"
#include "GameCore/Definition/BarbarianTribeForceCollection.hpp"
#include "GameCore/Definition/BarbarianTribeNameCollection.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollection.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionCollection.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSetCollection.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitConditionCollection.hpp"
#include "GameCore/Definition/BehaviorTreeCollection.hpp"
#include "GameCore/Definition/BeliefClassCollection.hpp"
#include "GameCore/Definition/BeliefCollection.hpp"
#include "GameCore/Definition/BonusMinorStartingUnitCollection.hpp"
#include "GameCore/Definition/BoostCollection.hpp"
#include "GameCore/Definition/BoostHandlerCollection.hpp"
#include "GameCore/Definition/BoostNameCollection.hpp"
#include "GameCore/Definition/BuildingCollection.hpp"
#include "GameCore/Definition/BuildingConditionCollection.hpp"
#include "GameCore/Definition/BuildingPrereqCollection.hpp"
#include "GameCore/Definition/BuildingReplaceCollection.hpp"
#include "GameCore/Definition/Building_BuildChargeProductionCollection.hpp"
#include "GameCore/Definition/Building_CitizenYieldChangeCollection.hpp"
#include "GameCore/Definition/Building_GreatPersonPointCollection.hpp"
#include "GameCore/Definition/Building_GreatWorkCollection.hpp"
#include "GameCore/Definition/Building_ResourceCostCollection.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2Collection.hpp"
#include "GameCore/Definition/Building_XP2Collection.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollection.hpp"
#include "GameCore/Definition/Building_YieldChangeCollection.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopyCollection.hpp"
#include "GameCore/Definition/Building_YieldPerEraCollection.hpp"
#include "GameCore/Definition/CalendarCollection.hpp"
#include "GameCore/Definition/CityEventCollection.hpp"
#include "GameCore/Definition/CityNameCollection.hpp"
#include "GameCore/Definition/CivicCollection.hpp"
#include "GameCore/Definition/CivicPrereqCollection.hpp"
#include "GameCore/Definition/CivicRandomCostCollection.hpp"
#include "GameCore/Definition/Civic_XP2Collection.hpp"
#include "GameCore/Definition/CivilizationCitizenNameCollection.hpp"
#include "GameCore/Definition/CivilizationCollection.hpp"
#include "GameCore/Definition/CivilizationLeaderCollection.hpp"
#include "GameCore/Definition/CivilizationLevelCollection.hpp"
#include "GameCore/Definition/CivilizationTraitCollection.hpp"
#include "GameCore/Definition/CoastalLowlandCollection.hpp"
#include "GameCore/Definition/CommemorationModifiersCollection.hpp"
#include "GameCore/Definition/CommemorationTypeCollection.hpp"
#include "GameCore/Definition/ComplimentModifiersCollection.hpp"
#include "GameCore/Definition/CongressAiChangeCollection.hpp"
#include "GameCore/Definition/ContinentCollection.hpp"
#include "GameCore/Definition/CorporationNameCollection.hpp"
#include "GameCore/Definition/DealItemCollection.hpp"
#include "GameCore/Definition/DefeatCollection.hpp"
#include "GameCore/Definition/DeforestationEffectCollection.hpp"
#include "GameCore/Definition/DeforestationLevelCollection.hpp"
#include "GameCore/Definition/DifficultyCollection.hpp"
#include "GameCore/Definition/DiplomaticActionCollection.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1Collection.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2Collection.hpp"
#include "GameCore/Definition/DiplomaticStartStateCollection.hpp"
#include "GameCore/Definition/DiplomaticStateActionCollection.hpp"
#include "GameCore/Definition/DiplomaticStateCollection.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionCollection.hpp"
#include "GameCore/Definition/DiplomaticTriggerCollection.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransitionCollection.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredStateCollection.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySourceCollection.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1Collection.hpp"
#include "GameCore/Definition/DiscussionCollection.hpp"
#include "GameCore/Definition/DistrictCollection.hpp"
#include "GameCore/Definition/DistrictReplaceCollection.hpp"
#include "GameCore/Definition/District_AdjacencyCollection.hpp"
#include "GameCore/Definition/District_BuildChargeProductionCollection.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPointCollection.hpp"
#include "GameCore/Definition/District_CitizenYieldChangeCollection.hpp"
#include "GameCore/Definition/District_GreatPersonPointCollection.hpp"
#include "GameCore/Definition/District_TradeRouteYieldCollection.hpp"
#include "GameCore/Definition/District_XP2Collection.hpp"
#include "GameCore/Definition/EmergencyAllianceCollection.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2Collection.hpp"
#include "GameCore/Definition/EmergencyBuffCollection.hpp"
#include "GameCore/Definition/EmergencyGoalTextCollection.hpp"
#include "GameCore/Definition/EmergencyRewardCollection.hpp"
#include "GameCore/Definition/EmergencyScoreSourceCollection.hpp"
#include "GameCore/Definition/EmergencyTextCollection.hpp"
#include "GameCore/Definition/EraCollection.hpp"
#include "GameCore/Definition/Era_XP1Collection.hpp"
#include "GameCore/Definition/Era_XP2Collection.hpp"
#include "GameCore/Definition/ExcludedAdjacencyCollection.hpp"
#include "GameCore/Definition/ExcludedDistrictCollection.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClassCollection.hpp"
#include "GameCore/Definition/ExclusiveAgendaCollection.hpp"
#include "GameCore/Definition/FavoredReligionCollection.hpp"
#include "GameCore/Definition/FeatureCollection.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldCollection.hpp"
#include "GameCore/Definition/Feature_FloodplainCollection.hpp"
#include "GameCore/Definition/Feature_RemoveCollection.hpp"
#include "GameCore/Definition/Feature_UnitMovementCollection.hpp"
#include "GameCore/Definition/Feature_XP2Collection.hpp"
#include "GameCore/Definition/Feature_YieldChangeCollection.hpp"
#include "GameCore/Definition/FlavorCollection.hpp"
#include "GameCore/Definition/GameSpeedCollection.hpp"
#include "GameCore/Definition/GameSpeed_DurationCollection.hpp"
#include "GameCore/Definition/GameSpeed_ScalingCollection.hpp"
#include "GameCore/Definition/GameSpeed_TurnCollection.hpp"
#include "GameCore/Definition/GoodyHutCollection.hpp"
#include "GameCore/Definition/GoodyHutSubTypeCollection.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2Collection.hpp"
#include "GameCore/Definition/GossipCollection.hpp"
#include "GameCore/Definition/GovernmentBonusNameCollection.hpp"
#include "GameCore/Definition/GovernmentCollection.hpp"
#include "GameCore/Definition/GovernmentSlotCollection.hpp"
#include "GameCore/Definition/GovernmentTierCollection.hpp"
#include "GameCore/Definition/Government_SlotCountCollection.hpp"
#include "GameCore/Definition/Government_XP2Collection.hpp"
#include "GameCore/Definition/GovernorCannotAssignCollection.hpp"
#include "GameCore/Definition/GovernorCollection.hpp"
#include "GameCore/Definition/GovernorModifiersCollection.hpp"
#include "GameCore/Definition/GovernorPromotionCollection.hpp"
#include "GameCore/Definition/GovernorPromotionConditionCollection.hpp"
#include "GameCore/Definition/GovernorPromotionModifierCollection.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqCollection.hpp"
#include "GameCore/Definition/GovernorPromotionSetCollection.hpp"
#include "GameCore/Definition/GovernorReplaceCollection.hpp"
#include "GameCore/Definition/Governor_XP2Collection.hpp"
#include "GameCore/Definition/GreatPersonClassCollection.hpp"
#include "GameCore/Definition/GreatPersonIndividualCollection.hpp"
#include "GameCore/Definition/GreatWorkCollection.hpp"
#include "GameCore/Definition/GreatWorkModifierCollection.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeCollection.hpp"
#include "GameCore/Definition/GreatWorkSlotTypeCollection.hpp"
#include "GameCore/Definition/GreatWork_ImprovementTypeCollection.hpp"
#include "GameCore/Definition/GreatWork_MODECollection.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeCollection.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeCollection.hpp"
#include "GameCore/Definition/HappinessCollection.hpp"
#include "GameCore/Definition/Happiness_XP1Collection.hpp"
#include "GameCore/Definition/HeroClassCollection.hpp"
#include "GameCore/Definition/HeroClassProgressionCollection.hpp"
#include "GameCore/Definition/HeroClassUnitCommandCollection.hpp"
#include "GameCore/Definition/ImprovementCollection.hpp"
#include "GameCore/Definition/Improvement_AdjacencyCollection.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeCollection.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollection.hpp"
#include "GameCore/Definition/Improvement_MODECollection.hpp"
#include "GameCore/Definition/Improvement_TourismCollection.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollection.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitCollection.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureCollection.hpp"
#include "GameCore/Definition/Improvement_ValidResourceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainCollection.hpp"
#include "GameCore/Definition/Improvement_XP2Collection.hpp"
#include "GameCore/Definition/Improvement_YieldChangeCollection.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollection.hpp"
#include "GameCore/Definition/KindCollection.hpp"
#include "GameCore/Definition/LeaderCollection.hpp"
#include "GameCore/Definition/LeaderTraitCollection.hpp"
#include "GameCore/Definition/Leader_XP2Collection.hpp"
#include "GameCore/Definition/LoyaltyLevelCollection.hpp"
#include "GameCore/Definition/MajorStartingUnitCollection.hpp"
#include "GameCore/Definition/MapCollection.hpp"
#include "GameCore/Definition/MapTemperatureCollection.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollection.hpp"
#include "GameCore/Definition/Map_XP2Collection.hpp"
#include "GameCore/Definition/MinorCivBonusCollection.hpp"
#include "GameCore/Definition/MomentCollection.hpp"
#include "GameCore/Definition/MomentDataTypeCollection.hpp"
#include "GameCore/Definition/MomentIllustrationCollection.hpp"
#include "GameCore/Definition/MomentIllustrationTypeCollection.hpp"
#include "GameCore/Definition/MonthCollection.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingCollection.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictCollection.hpp"
#include "GameCore/Definition/NamedDesertCivilizationCollection.hpp"
#include "GameCore/Definition/NamedDesertCollection.hpp"
#include "GameCore/Definition/NamedLakeCivilizationCollection.hpp"
#include "GameCore/Definition/NamedLakeCollection.hpp"
#include "GameCore/Definition/NamedMountainCivilizationCollection.hpp"
#include "GameCore/Definition/NamedMountainCollection.hpp"
#include "GameCore/Definition/NamedOceanCivilizationCollection.hpp"
#include "GameCore/Definition/NamedOceanCollection.hpp"
#include "GameCore/Definition/NamedRiverCivilizationCollection.hpp"
#include "GameCore/Definition/NamedRiverCollection.hpp"
#include "GameCore/Definition/NamedSeaCivilizationCollection.hpp"
#include "GameCore/Definition/NamedSeaCollection.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationCollection.hpp"
#include "GameCore/Definition/NamedVolcanoCollection.hpp"
#include "GameCore/Definition/NodeDefinitionCollection.hpp"
#include "GameCore/Definition/NotificationCollection.hpp"
#include "GameCore/Definition/ObsoletePolicyCollection.hpp"
#include "GameCore/Definition/PlotEvalConditionCollection.hpp"
#include "GameCore/Definition/PolicyCollection.hpp"
#include "GameCore/Definition/PolicyModifierCollection.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2Collection.hpp"
#include "GameCore/Definition/Policy_XP1Collection.hpp"
#include "GameCore/Definition/PrevailingWindCollection.hpp"
#include "GameCore/Definition/ProjectCollection.hpp"
#include "GameCore/Definition/ProjectPrereqCollection.hpp"
#include "GameCore/Definition/Project_BuildingCostCollection.hpp"
#include "GameCore/Definition/Project_GreatPersonPointCollection.hpp"
#include "GameCore/Definition/Project_MODECollection.hpp"
#include "GameCore/Definition/Project_ResourceCostCollection.hpp"
#include "GameCore/Definition/Project_XP1Collection.hpp"
#include "GameCore/Definition/Project_XP2Collection.hpp"
#include "GameCore/Definition/Project_YieldConversionCollection.hpp"
#include "GameCore/Definition/ProposalBlockerCollection.hpp"
#include "GameCore/Definition/ProposalTypeCollection.hpp"
#include "GameCore/Definition/PseudoYieldCollection.hpp"
#include "GameCore/Definition/QuestCollection.hpp"
#include "GameCore/Definition/RandomAgendaCivicTagCollection.hpp"
#include "GameCore/Definition/RandomAgendaCollection.hpp"
#include "GameCore/Definition/RandomAgendaEraTagCollection.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCollection.hpp"
#include "GameCore/Definition/RandomAgendaInEraCollection.hpp"
#include "GameCore/Definition/RandomAgenda_XP2Collection.hpp"
#include "GameCore/Definition/RandomEventCollection.hpp"
#include "GameCore/Definition/RandomEvent_DamageCollection.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnitCollection.hpp"
#include "GameCore/Definition/RandomEvent_FeatureCollection.hpp"
#include "GameCore/Definition/RandomEvent_FrequencyCollection.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollection.hpp"
#include "GameCore/Definition/RandomEvent_NotificationCollection.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuildingCollection.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrictCollection.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovementCollection.hpp"
#include "GameCore/Definition/RandomEvent_TerrainCollection.hpp"
#include "GameCore/Definition/RandomEvent_YieldCollection.hpp"
#include "GameCore/Definition/RealismSettingCollection.hpp"
#include "GameCore/Definition/ReligionCollection.hpp"
#include "GameCore/Definition/ResolutionCollection.hpp"
#include "GameCore/Definition/ResolutionEffectCollection.hpp"
#include "GameCore/Definition/ResourceCollection.hpp"
#include "GameCore/Definition/ResourceCorporationCollection.hpp"
#include "GameCore/Definition/ResourceIndustryCollection.hpp"
#include "GameCore/Definition/Resource_ConditionCollection.hpp"
#include "GameCore/Definition/Resource_ConsumptionCollection.hpp"
#include "GameCore/Definition/Resource_DistributionCollection.hpp"
#include "GameCore/Definition/Resource_HarvestCollection.hpp"
#include "GameCore/Definition/Resource_SeaLuxuryCollection.hpp"
#include "GameCore/Definition/Resource_SeaStrategicCollection.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldCollection.hpp"
#include "GameCore/Definition/Resource_ValidFeatureCollection.hpp"
#include "GameCore/Definition/Resource_YieldChangeCollection.hpp"
#include "GameCore/Definition/RouteCollection.hpp"
#include "GameCore/Definition/Route_ResourceCostCollection.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitCollection.hpp"
#include "GameCore/Definition/Route_XP2Collection.hpp"
#include "GameCore/Definition/SavingTypeCollection.hpp"
#include "GameCore/Definition/ScenarioSpecificCommandCollection.hpp"
#include "GameCore/Definition/ScoringCategoryCollection.hpp"
#include "GameCore/Definition/ScoringLineItemCollection.hpp"
#include "GameCore/Definition/SeasonCollection.hpp"
#include "GameCore/Definition/SecretSocietyCollection.hpp"
#include "GameCore/Definition/SettlementPreferenceCollection.hpp"
#include "GameCore/Definition/StartBiasFeatureCollection.hpp"
#include "GameCore/Definition/StartBiasResourceCollection.hpp"
#include "GameCore/Definition/StartBiasRiverCollection.hpp"
#include "GameCore/Definition/StartBiasTerrainCollection.hpp"
#include "GameCore/Definition/StartEraCollection.hpp"
#include "GameCore/Definition/StartEra_XP2Collection.hpp"
#include "GameCore/Definition/StartingBoostedCivicCollection.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyCollection.hpp"
#include "GameCore/Definition/StartingBuildingCollection.hpp"
#include "GameCore/Definition/StartingCivicCollection.hpp"
#include "GameCore/Definition/StartingGovernmentCollection.hpp"
#include "GameCore/Definition/StrategyCollection.hpp"
#include "GameCore/Definition/StrategyConditionCollection.hpp"
#include "GameCore/Definition/Strategy_PriorityCollection.hpp"
#include "GameCore/Definition/Strategy_YieldPriorityCollection.hpp"
#include "GameCore/Definition/TargetTypeCollection.hpp"
#include "GameCore/Definition/TechnologyCollection.hpp"
#include "GameCore/Definition/TechnologyPrereqCollection.hpp"
#include "GameCore/Definition/TechnologyRandomCostCollection.hpp"
#include "GameCore/Definition/Technology_XP2Collection.hpp"
#include "GameCore/Definition/TerrainClassCollection.hpp"
#include "GameCore/Definition/TerrainCollection.hpp"
#include "GameCore/Definition/Terrain_YieldChangeCollection.hpp"
#include "GameCore/Definition/TraitCollection.hpp"
#include "GameCore/Definition/TraitModifierCollection.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeCollection.hpp"
#include "GameCore/Definition/TurnPhaseCollection.hpp"
#include "GameCore/Definition/TurnSegmentCollection.hpp"
#include "GameCore/Definition/TurnTimerCollection.hpp"
#include "GameCore/Definition/TypeCollection.hpp"
#include "GameCore/Definition/UnitAbilityCollection.hpp"
#include "GameCore/Definition/UnitAbilityModifierCollection.hpp"
#include "GameCore/Definition/UnitAiInfoCollection.hpp"
#include "GameCore/Definition/UnitAiTypeCollection.hpp"
#include "GameCore/Definition/UnitCaptureCollection.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definition/UnitOperationCollection.hpp"
#include "GameCore/Definition/UnitOperation_XP2Collection.hpp"
#include "GameCore/Definition/UnitPromotionClassCollection.hpp"
#include "GameCore/Definition/UnitPromotionCollection.hpp"
#include "GameCore/Definition/UnitPromotionPrereqCollection.hpp"
#include "GameCore/Definition/UnitReplaceCollection.hpp"
#include "GameCore/Definition/UnitRetreat_XP1Collection.hpp"
#include "GameCore/Definition/UnitUpgradeCollection.hpp"
#include "GameCore/Definition/Unit_BuildingPrereqCollection.hpp"
#include "GameCore/Definition/Unit_MODECollection.hpp"
#include "GameCore/Definition/Unit_RebellionTagCollection.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2Collection.hpp"
#include "GameCore/Definition/Unit_XP2Collection.hpp"
#include "GameCore/Definition/VictoryCollection.hpp"
#include "GameCore/Definition/VisibilityCollection.hpp"
#include "GameCore/Definition/Visibility_XP2Collection.hpp"
#include "GameCore/Definition/VotingBlockerCollection.hpp"
#include "GameCore/Definition/WMDCollection.hpp"
#include "GameCore/Definition/WarCollection.hpp"
#include "GameCore/Definition/YieldCollection.hpp"
#include "GameCore/Definitions/GetAgendaDefinitions.hpp"
#include "GameCore/Definitions/GetAiScoutUseDefinitions.hpp"
#include "GameCore/Definitions/GetAllianceDefinitions.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/GetDiplomaticActionDefinitions.hpp"
#include "GameCore/Definitions/GetDiscussionDefinitions.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "GameCore/Definitions/GetGovernorDefinitions.hpp"
#include "GameCore/Definitions/GetGovernorPromotionDefinitions.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definitions/GetMinorCivBonusDefinitions.hpp"
#include "GameCore/Definitions/GetNodeDefinitionDefinitions.hpp"
#include "GameCore/Definitions/GetPolicyDefinitions.hpp"
#include "GameCore/Definitions/GetProjectDefinitions.hpp"
#include "GameCore/Definitions/GetPseudoYieldDefinitions.hpp"
#include "GameCore/Definitions/GetQuestDefinitions.hpp"
#include "GameCore/Definitions/GetResolutionDefinitions.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Definitions/GetTargetTypeDefinitions.hpp"
#include "GameCore/Definitions/GetTechnologyDefinitions.hpp"
#include "GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "GameCore/Definitions/GetTurnSegmentDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/Definitions/GetUnitPromotionClassDefinitions.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"

namespace GameCore::Definitions {

// XP2 declaration 0x2213550
const GameCore::Definition::Adjacency_YieldChangeCollection & GetAdjacency_YieldChangeDefinitions();
// XP2 declaration 0x2213560
const GameCore::Definition::Adjacent_AppealYieldChangeCollection & GetAdjacent_AppealYieldChangeDefinitions();
// XP2 declaration 0x2213570
const GameCore::Definition::AgendaCollection & GetAgendaDefinitions();
// XP2 declaration 0x2213580
const GameCore::Definition::AgendaPreferredLeaderCollection & GetAgendaPreferredLeaderDefinitions();
// XP2 declaration 0x2213590
const GameCore::Definition::AgendaTagCollection & GetAgendaTagDefinitions();
// XP2 declaration 0x22135a0
const GameCore::Definition::AgendaTraitCollection & GetAgendaTraitDefinitions();
// XP2 declaration 0x22135b0
const GameCore::Definition::AiBuildSpecializationCollection & GetAiBuildSpecializationDefinitions();
// XP2 declaration 0x22135c0
const GameCore::Definition::AiEventCollection & GetAiEventDefinitions();
// XP2 declaration 0x22135d0
const GameCore::Definition::AiListCollection & GetAiListDefinitions();
// XP2 declaration 0x22135e0
const GameCore::Definition::AiOperationTypeCollection & GetAiOperationTypeDefinitions();
// XP2 declaration 0x22135f0
const GameCore::Definition::AiScoutUseCollection & GetAiScoutUseDefinitions();
// XP2 declaration 0x2213600
const GameCore::Definition::AllianceCollection & GetAllianceDefinitions();
// XP2 declaration 0x2213610
const GameCore::Definition::AllianceEffectCollection & GetAllianceEffectDefinitions();
// XP2 declaration 0x2213620
const GameCore::Definition::AllowedMoveCollection & GetAllowedMoveDefinitions();
// XP2 declaration 0x2213630
const GameCore::Definition::AppealHousingChangeCollection & GetAppealHousingChangeDefinitions();
// XP2 declaration 0x2213640
const GameCore::Definition::BarbarianAttackForceCollection & GetBarbarianAttackForceDefinitions();
// XP2 declaration 0x2213650
const GameCore::Definition::BarbarianTribeCollection & GetBarbarianTribeDefinitions();
// XP2 declaration 0x22136a0
const GameCore::Definition::BarbarianTribeForceCollection & GetBarbarianTribeForceDefinitions();
// XP2 declaration 0x22136b0
const GameCore::Definition::BarbarianTribeNameCollection & GetBarbarianTribeNameDefinitions();
// XP2 declaration 0x2213660
const GameCore::Definition::BarbarianTribe_ExtraUnitCollection & GetBarbarianTribe_ExtraUnitDefinitions();
// XP2 declaration 0x2213670
const GameCore::Definition::BarbarianTribe_MapConditionCollection & GetBarbarianTribe_MapConditionDefinitions();
// XP2 declaration 0x2213680
const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & GetBarbarianTribe_MapConditionSetDefinitions();
// XP2 declaration 0x2213690
const GameCore::Definition::BarbarianTribe_UnitConditionCollection & GetBarbarianTribe_UnitConditionDefinitions();
// XP2 declaration 0x22136c0
const GameCore::Definition::BehaviorTreeCollection & GetBehaviorTreeDefinitions();
// XP2 declaration 0x22136e0
const GameCore::Definition::BeliefClassCollection & GetBeliefClassDefinitions();
// XP2 declaration 0x22136d0
const GameCore::Definition::BeliefCollection & GetBeliefDefinitions();
// XP2 declaration 0x22136f0
const GameCore::Definition::BonusMinorStartingUnitCollection & GetBonusMinorStartingUnitDefinitions();
// XP2 declaration 0x2213700
const GameCore::Definition::BoostCollection & GetBoostDefinitions();
// XP2 declaration 0x2213710
const GameCore::Definition::BoostHandlerCollection & GetBoostHandlerDefinitions();
// XP2 declaration 0x2213720
const GameCore::Definition::BoostNameCollection & GetBoostNameDefinitions();
// XP2 declaration 0x22137f0
const GameCore::Definition::BuildingConditionCollection & GetBuildingConditionDefinitions();
// XP2 declaration 0x2213730
const GameCore::Definition::BuildingCollection & GetBuildingDefinitions();
// XP2 declaration 0x2213800
const GameCore::Definition::BuildingPrereqCollection & GetBuildingPrereqDefinitions();
// XP2 declaration 0x2213810
const GameCore::Definition::BuildingReplaceCollection & GetBuildingReplaceDefinitions();
// XP2 declaration 0x2213740
const GameCore::Definition::Building_BuildChargeProductionCollection & GetBuilding_BuildChargeProductionDefinitions();
// XP2 declaration 0x2213750
const GameCore::Definition::Building_CitizenYieldChangeCollection & GetBuilding_CitizenYieldChangeDefinitions();
// XP2 declaration 0x2213760
const GameCore::Definition::Building_GreatPersonPointCollection & GetBuilding_GreatPersonPointDefinitions();
// XP2 declaration 0x2213770
const GameCore::Definition::Building_GreatWorkCollection & GetBuilding_GreatWorkDefinitions();
// XP2 declaration 0x2213780
const GameCore::Definition::Building_ResourceCostCollection & GetBuilding_ResourceCostDefinitions();
// XP2 declaration 0x2213790
const GameCore::Definition::Building_TourismBomb_XP2Collection & GetBuilding_TourismBomb_XP2Definitions();
// XP2 declaration 0x22137a0
const GameCore::Definition::Building_XP2Collection & GetBuilding_XP2Definitions();
// XP2 declaration 0x22137c0
const GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & GetBuilding_YieldChangeBonusWithPowerDefinitions();
// XP2 declaration 0x22137b0
const GameCore::Definition::Building_YieldChangeCollection & GetBuilding_YieldChangeDefinitions();
// XP2 declaration 0x22137d0
const GameCore::Definition::Building_YieldDistrictCopyCollection & GetBuilding_YieldDistrictCopyDefinitions();
// XP2 declaration 0x22137e0
const GameCore::Definition::Building_YieldPerEraCollection & GetBuilding_YieldPerEraDefinitions();
// XP2 declaration 0x2213820
const GameCore::Definition::CalendarCollection & GetCalendarDefinitions();
// XP2 declaration 0x2213830
const GameCore::Definition::CityEventCollection & GetCityEventDefinitions();
// XP2 declaration 0x2213840
const GameCore::Definition::CityNameCollection & GetCityNameDefinitions();
// XP2 declaration 0x2213850
const GameCore::Definition::CivicCollection & GetCivicDefinitions();
// XP2 declaration 0x2213870
const GameCore::Definition::CivicPrereqCollection & GetCivicPrereqDefinitions();
// XP2 declaration 0x2213880
const GameCore::Definition::CivicRandomCostCollection & GetCivicRandomCostDefinitions();
// XP2 declaration 0x2213860
const GameCore::Definition::Civic_XP2Collection & GetCivic_XP2Definitions();
// XP2 declaration 0x22138a0
const GameCore::Definition::CivilizationCitizenNameCollection & GetCivilizationCitizenNameDefinitions();
// XP2 declaration 0x2213890
const GameCore::Definition::CivilizationCollection & GetCivilizationDefinitions();
// XP2 declaration 0x22138b0
const GameCore::Definition::CivilizationLeaderCollection & GetCivilizationLeaderDefinitions();
// XP2 declaration 0x22138c0
const GameCore::Definition::CivilizationLevelCollection & GetCivilizationLevelDefinitions();
// XP2 declaration 0x22138d0
const GameCore::Definition::CivilizationTraitCollection & GetCivilizationTraitDefinitions();
// XP2 declaration 0x22138e0
const GameCore::Definition::CoastalLowlandCollection & GetCoastalLowlandDefinitions();
// XP2 declaration 0x22138f0
const GameCore::Definition::CommemorationModifiersCollection & GetCommemorationModifiersDefinitions();
// XP2 declaration 0x2213900
const GameCore::Definition::CommemorationTypeCollection & GetCommemorationTypeDefinitions();
// XP2 declaration 0x2213910
const GameCore::Definition::ComplimentModifiersCollection & GetComplimentModifiersDefinitions();
// XP2 declaration 0x2213920
const GameCore::Definition::CongressAiChangeCollection & GetCongressAiChangeDefinitions();
// XP2 declaration 0x2213930
const GameCore::Definition::ContinentCollection & GetContinentDefinitions();
// XP2 declaration 0x2213940
const GameCore::Definition::CorporationNameCollection & GetCorporationNameDefinitions();
// XP2 declaration 0x2213950
const GameCore::Definition::DealItemCollection & GetDealItemDefinitions();
// XP2 declaration 0x2213960
const GameCore::Definition::DefeatCollection & GetDefeatDefinitions();
// XP2 declaration 0x2213970
const GameCore::Definition::DeforestationEffectCollection & GetDeforestationEffectDefinitions();
// XP2 declaration 0x2213980
const GameCore::Definition::DeforestationLevelCollection & GetDeforestationLevelDefinitions();
// XP2 declaration 0x2213990
const GameCore::Definition::DifficultyCollection & GetDifficultyDefinitions();
// XP2 declaration 0x22139a0
const GameCore::Definition::DiplomaticActionCollection & GetDiplomaticActionDefinitions();
// XP2 declaration 0x22139b0
const GameCore::Definition::DiplomaticAction_XP1Collection & GetDiplomaticAction_XP1Definitions();
// XP2 declaration 0x22139c0
const GameCore::Definition::DiplomaticAction_XP2Collection & GetDiplomaticAction_XP2Definitions();
// XP2 declaration 0x22139d0
const GameCore::Definition::DiplomaticStartStateCollection & GetDiplomaticStartStateDefinitions();
// XP2 declaration 0x22139f0
const GameCore::Definition::DiplomaticStateActionCollection & GetDiplomaticStateActionDefinitions();
// XP2 declaration 0x22139e0
const GameCore::Definition::DiplomaticStateCollection & GetDiplomaticStateDefinitions();
// XP2 declaration 0x2213a00
const GameCore::Definition::DiplomaticStateTransitionCollection & GetDiplomaticStateTransitionDefinitions();
// XP2 declaration 0x2213a10
const GameCore::Definition::DiplomaticTriggerCollection & GetDiplomaticTriggerDefinitions();
// XP2 declaration 0x2213a20
const GameCore::Definition::DiplomaticTriggeredTransitionCollection & GetDiplomaticTriggeredTransitionDefinitions();
// XP2 declaration 0x2213a30
const GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & GetDiplomaticTriggers_RequiredStateDefinitions();
// XP2 declaration 0x2213a40
const GameCore::Definition::DiplomaticVisibilitySourceCollection & GetDiplomaticVisibilitySourceDefinitions();
// XP2 declaration 0x2213a50
const GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & GetDiplomaticVisibilitySource_XP1Definitions();
// XP2 declaration 0x2213a60
const GameCore::Definition::DiscussionCollection & GetDiscussionDefinitions();
// XP2 declaration 0x2213a70
const GameCore::Definition::DistrictCollection & GetDistrictDefinitions();
// XP2 declaration 0x2213af0
const GameCore::Definition::DistrictReplaceCollection & GetDistrictReplaceDefinitions();
// XP2 declaration 0x2213a80
const GameCore::Definition::District_AdjacencyCollection & GetDistrict_AdjacencyDefinitions();
// XP2 declaration 0x2213a90
const GameCore::Definition::District_BuildChargeProductionCollection & GetDistrict_BuildChargeProductionDefinitions();
// XP2 declaration 0x2213aa0
const GameCore::Definition::District_CitizenGreatPersonPointCollection & GetDistrict_CitizenGreatPersonPointDefinitions();
// XP2 declaration 0x2213ab0
const GameCore::Definition::District_CitizenYieldChangeCollection & GetDistrict_CitizenYieldChangeDefinitions();
// XP2 declaration 0x2213ac0
const GameCore::Definition::District_GreatPersonPointCollection & GetDistrict_GreatPersonPointDefinitions();
// XP2 declaration 0x2213ad0
const GameCore::Definition::District_TradeRouteYieldCollection & GetDistrict_TradeRouteYieldDefinitions();
// XP2 declaration 0x2213ae0
const GameCore::Definition::District_XP2Collection & GetDistrict_XP2Definitions();
// XP2 declaration 0x2213b00
const GameCore::Definition::EmergencyAllianceCollection & GetEmergencyAllianceDefinitions();
// XP2 declaration 0x2213b10
const GameCore::Definition::EmergencyAlliance_XP2Collection & GetEmergencyAlliance_XP2Definitions();
// XP2 declaration 0x2213b20
const GameCore::Definition::EmergencyBuffCollection & GetEmergencyBuffDefinitions();
// XP2 declaration 0x2213b30
const GameCore::Definition::EmergencyGoalTextCollection & GetEmergencyGoalTextDefinitions();
// XP2 declaration 0x2213b40
const GameCore::Definition::EmergencyRewardCollection & GetEmergencyRewardDefinitions();
// XP2 declaration 0x2213b50
const GameCore::Definition::EmergencyScoreSourceCollection & GetEmergencyScoreSourceDefinitions();
// XP2 declaration 0x2213b60
const GameCore::Definition::EmergencyTextCollection & GetEmergencyTextDefinitions();
// XP2 declaration 0x2213b70
const GameCore::Definition::EraCollection & GetEraDefinitions();
// XP2 declaration 0x2213b80
const GameCore::Definition::Era_XP1Collection & GetEra_XP1Definitions();
// XP2 declaration 0x2213b90
const GameCore::Definition::Era_XP2Collection & GetEra_XP2Definitions();
// XP2 declaration 0x2213ba0
const GameCore::Definition::ExcludedAdjacencyCollection & GetExcludedAdjacencyDefinitions();
// XP2 declaration 0x2213bb0
const GameCore::Definition::ExcludedDistrictCollection & GetExcludedDistrictDefinitions();
// XP2 declaration 0x2213bc0
const GameCore::Definition::ExcludedGreatPersonClassCollection & GetExcludedGreatPersonClassDefinitions();
// XP2 declaration 0x2213bd0
const GameCore::Definition::ExclusiveAgendaCollection & GetExclusiveAgendaDefinitions();
// XP2 declaration 0x2213be0
const GameCore::Definition::FavoredReligionCollection & GetFavoredReligionDefinitions();
// XP2 declaration 0x2213bf0
const GameCore::Definition::FeatureCollection & GetFeatureDefinitions();
// XP2 declaration 0x2213c00
const GameCore::Definition::Feature_AdjacentYieldCollection & GetFeature_AdjacentYieldDefinitions();
// XP2 declaration 0x2213c10
const GameCore::Definition::Feature_FloodplainCollection & GetFeature_FloodplainDefinitions();
// XP2 declaration 0x2213c20
const GameCore::Definition::Feature_RemoveCollection & GetFeature_RemoveDefinitions();
// XP2 declaration 0x2213c30
const GameCore::Definition::Feature_UnitMovementCollection & GetFeature_UnitMovementDefinitions();
// XP2 declaration 0x2213c40
const GameCore::Definition::Feature_XP2Collection & GetFeature_XP2Definitions();
// XP2 declaration 0x2213c50
const GameCore::Definition::Feature_YieldChangeCollection & GetFeature_YieldChangeDefinitions();
// XP2 declaration 0x2213c60
const GameCore::Definition::FlavorCollection & GetFlavorDefinitions();
// XP2 declaration 0x2213c70
const GameCore::Definition::GameSpeedCollection & GetGameSpeedDefinitions();
// XP2 declaration 0x2213c80
const GameCore::Definition::GameSpeed_DurationCollection & GetGameSpeed_DurationDefinitions();
// XP2 declaration 0x2213c90
const GameCore::Definition::GameSpeed_ScalingCollection & GetGameSpeed_ScalingDefinitions();
// XP2 declaration 0x2213ca0
const GameCore::Definition::GameSpeed_TurnCollection & GetGameSpeed_TurnDefinitions();
// XP2 declaration 0x2213cb0
const GameCore::Definition::GoodyHutCollection & GetGoodyHutDefinitions();
// XP2 declaration 0x2213cc0
const GameCore::Definition::GoodyHutSubTypeCollection & GetGoodyHutSubTypeDefinitions();
// XP2 declaration 0x2213cd0
const GameCore::Definition::GoodyHutSubType_XP2Collection & GetGoodyHutSubType_XP2Definitions();
// XP2 declaration 0x2213ce0
const GameCore::Definition::GossipCollection & GetGossipDefinitions();
// XP2 declaration 0x2213d20
const GameCore::Definition::GovernmentBonusNameCollection & GetGovernmentBonusNameDefinitions();
// XP2 declaration 0x2213cf0
const GameCore::Definition::GovernmentCollection & GetGovernmentDefinitions();
// XP2 declaration 0x2213d30
const GameCore::Definition::GovernmentSlotCollection & GetGovernmentSlotDefinitions();
// XP2 declaration 0x2213d40
const GameCore::Definition::GovernmentTierCollection & GetGovernmentTierDefinitions();
// XP2 declaration 0x2213d00
const GameCore::Definition::Government_SlotCountCollection & GetGovernment_SlotCountDefinitions();
// XP2 declaration 0x2213d10
const GameCore::Definition::Government_XP2Collection & GetGovernment_XP2Definitions();
// XP2 declaration 0x2213d70
const GameCore::Definition::GovernorCannotAssignCollection & GetGovernorCannotAssignDefinitions();
// XP2 declaration 0x2213d50
const GameCore::Definition::GovernorCollection & GetGovernorDefinitions();
// XP2 declaration 0x2213d80
const GameCore::Definition::GovernorModifiersCollection & GetGovernorModifiersDefinitions();
// XP2 declaration 0x2213da0
const GameCore::Definition::GovernorPromotionConditionCollection & GetGovernorPromotionConditionDefinitions();
// XP2 declaration 0x2213d90
const GameCore::Definition::GovernorPromotionCollection & GetGovernorPromotionDefinitions();
// XP2 declaration 0x2213db0
const GameCore::Definition::GovernorPromotionModifierCollection & GetGovernorPromotionModifierDefinitions();
// XP2 declaration 0x2213dc0
const GameCore::Definition::GovernorPromotionPrereqCollection & GetGovernorPromotionPrereqDefinitions();
// XP2 declaration 0x2213dd0
const GameCore::Definition::GovernorPromotionSetCollection & GetGovernorPromotionSetDefinitions();
// XP2 declaration 0x2213de0
const GameCore::Definition::GovernorReplaceCollection & GetGovernorReplaceDefinitions();
// XP2 declaration 0x2213d60
const GameCore::Definition::Governor_XP2Collection & GetGovernor_XP2Definitions();
// XP2 declaration 0x2213df0
const GameCore::Definition::GreatPersonClassCollection & GetGreatPersonClassDefinitions();
// XP2 declaration 0x2213e00
const GameCore::Definition::GreatPersonIndividualCollection & GetGreatPersonIndividualDefinitions();
// XP2 declaration 0x2213e10
const GameCore::Definition::GreatWorkCollection & GetGreatWorkDefinitions();
// XP2 declaration 0x2213e60
const GameCore::Definition::GreatWorkModifierCollection & GetGreatWorkModifierDefinitions();
// XP2 declaration 0x2213e70
const GameCore::Definition::GreatWorkObjectTypeCollection & GetGreatWorkObjectTypeDefinitions();
// XP2 declaration 0x2213e80
const GameCore::Definition::GreatWorkSlotTypeCollection & GetGreatWorkSlotTypeDefinitions();
// XP2 declaration 0x2213e20
const GameCore::Definition::GreatWork_ImprovementTypeCollection & GetGreatWork_ImprovementTypeDefinitions();
// XP2 declaration 0x2213e30
const GameCore::Definition::GreatWork_MODECollection & GetGreatWork_MODEDefinitions();
// XP2 declaration 0x2213e40
const GameCore::Definition::GreatWork_ValidSubTypeCollection & GetGreatWork_ValidSubTypeDefinitions();
// XP2 declaration 0x2213e50
const GameCore::Definition::GreatWork_YieldChangeCollection & GetGreatWork_YieldChangeDefinitions();
// XP2 declaration 0x2213e90
const GameCore::Definition::HappinessCollection & GetHappinessDefinitions();
// XP2 declaration 0x2213ea0
const GameCore::Definition::Happiness_XP1Collection & GetHappiness_XP1Definitions();
// XP2 declaration 0x2213eb0
const GameCore::Definition::HeroClassCollection & GetHeroClassDefinitions();
// XP2 declaration 0x2213ec0
const GameCore::Definition::HeroClassProgressionCollection & GetHeroClassProgressionDefinitions();
// XP2 declaration 0x2213ed0
const GameCore::Definition::HeroClassUnitCommandCollection & GetHeroClassUnitCommandDefinitions();
// XP2 declaration 0x2213ee0
const GameCore::Definition::ImprovementCollection & GetImprovementDefinitions();
// XP2 declaration 0x2213ef0
const GameCore::Definition::Improvement_AdjacencyCollection & GetImprovement_AdjacencyDefinitions();
// XP2 declaration 0x2213f00
const GameCore::Definition::Improvement_BonusYieldChangeCollection & GetImprovement_BonusYieldChangeDefinitions();
// XP2 declaration 0x2213f10
const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & GetImprovement_InvalidAdjacentFeatureDefinitions();
// XP2 declaration 0x2213f20
const GameCore::Definition::Improvement_MODECollection & GetImprovement_MODEDefinitions();
// XP2 declaration 0x2213f30
const GameCore::Definition::Improvement_TourismCollection & GetImprovement_TourismDefinitions();
// XP2 declaration 0x2213f40
const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & GetImprovement_ValidAdjacentResourceDefinitions();
// XP2 declaration 0x2213f50
const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & GetImprovement_ValidAdjacentTerrainDefinitions();
// XP2 declaration 0x2213f60
const GameCore::Definition::Improvement_ValidBuildUnitCollection & GetImprovement_ValidBuildUnitDefinitions();
// XP2 declaration 0x2213f70
const GameCore::Definition::Improvement_ValidFeatureCollection & GetImprovement_ValidFeatureDefinitions();
// XP2 declaration 0x2213f80
const GameCore::Definition::Improvement_ValidResourceCollection & GetImprovement_ValidResourceDefinitions();
// XP2 declaration 0x2213f90
const GameCore::Definition::Improvement_ValidTerrainCollection & GetImprovement_ValidTerrainDefinitions();
// XP2 declaration 0x2213fa0
const GameCore::Definition::Improvement_XP2Collection & GetImprovement_XP2Definitions();
// XP2 declaration 0x2213fb0
const GameCore::Definition::Improvement_YieldChangeCollection & GetImprovement_YieldChangeDefinitions();
// XP2 declaration 0x2213fc0
const GameCore::Definition::Improvement_YieldsOutsideTerritoryCollection & GetImprovement_YieldsOutsideTerritoryDefinitions();
// XP2 declaration 0x2213fd0
const GameCore::Definition::KindCollection & GetKindDefinitions();
// XP2 declaration 0x2213fe0
const GameCore::Definition::LeaderCollection & GetLeaderDefinitions();
// XP2 declaration 0x2214000
const GameCore::Definition::LeaderTraitCollection & GetLeaderTraitDefinitions();
// XP2 declaration 0x2213ff0
const GameCore::Definition::Leader_XP2Collection & GetLeader_XP2Definitions();
// XP2 declaration 0x2214010
const GameCore::Definition::LoyaltyLevelCollection & GetLoyaltyLevelDefinitions();
// XP2 declaration 0x2214020
const GameCore::Definition::MajorStartingUnitCollection & GetMajorStartingUnitDefinitions();
// XP2 declaration 0x2214030
const GameCore::Definition::MapCollection & GetMapDefinitions();
// XP2 declaration 0x2214060
const GameCore::Definition::MapTemperatureCollection & GetMapTemperatureDefinitions();
// XP2 declaration 0x2214040
const GameCore::Definition::Map_GreatPersonClassCollection & GetMap_GreatPersonClassDefinitions();
// XP2 declaration 0x2214050
const GameCore::Definition::Map_XP2Collection & GetMap_XP2Definitions();
// XP2 declaration 0x2214070
const GameCore::Definition::MinorCivBonusCollection & GetMinorCivBonusDefinitions();
// XP2 declaration 0x2214090
const GameCore::Definition::MomentDataTypeCollection & GetMomentDataTypeDefinitions();
// XP2 declaration 0x2214080
const GameCore::Definition::MomentCollection & GetMomentDefinitions();
// XP2 declaration 0x22140a0
const GameCore::Definition::MomentIllustrationCollection & GetMomentIllustrationDefinitions();
// XP2 declaration 0x22140b0
const GameCore::Definition::MomentIllustrationTypeCollection & GetMomentIllustrationTypeDefinitions();
// XP2 declaration 0x22140c0
const GameCore::Definition::MonthCollection & GetMonthDefinitions();
// XP2 declaration 0x22140d0
const GameCore::Definition::MutuallyExclusiveBuildingCollection & GetMutuallyExclusiveBuildingDefinitions();
// XP2 declaration 0x22140e0
const GameCore::Definition::MutuallyExclusiveDistrictCollection & GetMutuallyExclusiveDistrictDefinitions();
// XP2 declaration 0x2214100
const GameCore::Definition::NamedDesertCivilizationCollection & GetNamedDesertCivilizationDefinitions();
// XP2 declaration 0x22140f0
const GameCore::Definition::NamedDesertCollection & GetNamedDesertDefinitions();
// XP2 declaration 0x2214120
const GameCore::Definition::NamedLakeCivilizationCollection & GetNamedLakeCivilizationDefinitions();
// XP2 declaration 0x2214110
const GameCore::Definition::NamedLakeCollection & GetNamedLakeDefinitions();
// XP2 declaration 0x2214140
const GameCore::Definition::NamedMountainCivilizationCollection & GetNamedMountainCivilizationDefinitions();
// XP2 declaration 0x2214130
const GameCore::Definition::NamedMountainCollection & GetNamedMountainDefinitions();
// XP2 declaration 0x2214160
const GameCore::Definition::NamedOceanCivilizationCollection & GetNamedOceanCivilizationDefinitions();
// XP2 declaration 0x2214150
const GameCore::Definition::NamedOceanCollection & GetNamedOceanDefinitions();
// XP2 declaration 0x2214180
const GameCore::Definition::NamedRiverCivilizationCollection & GetNamedRiverCivilizationDefinitions();
// XP2 declaration 0x2214170
const GameCore::Definition::NamedRiverCollection & GetNamedRiverDefinitions();
// XP2 declaration 0x22141a0
const GameCore::Definition::NamedSeaCivilizationCollection & GetNamedSeaCivilizationDefinitions();
// XP2 declaration 0x2214190
const GameCore::Definition::NamedSeaCollection & GetNamedSeaDefinitions();
// XP2 declaration 0x22141c0
const GameCore::Definition::NamedVolcanoCivilizationCollection & GetNamedVolcanoCivilizationDefinitions();
// XP2 declaration 0x22141b0
const GameCore::Definition::NamedVolcanoCollection & GetNamedVolcanoDefinitions();
// XP2 declaration 0x22141d0
const GameCore::Definition::NodeDefinitionCollection & GetNodeDefinitionDefinitions();
// XP2 declaration 0x22141e0
const GameCore::Definition::NotificationCollection & GetNotificationDefinitions();
// XP2 declaration 0x22141f0
const GameCore::Definition::ObsoletePolicyCollection & GetObsoletePolicyDefinitions();
// XP2 declaration 0x2214200
const GameCore::Definition::PlotEvalConditionCollection & GetPlotEvalConditionDefinitions();
// XP2 declaration 0x2214210
const GameCore::Definition::PolicyCollection & GetPolicyDefinitions();
// XP2 declaration 0x2214240
const GameCore::Definition::PolicyModifierCollection & GetPolicyModifierDefinitions();
// XP2 declaration 0x2214220
const GameCore::Definition::Policy_GovernmentExclusive_XP2Collection & GetPolicy_GovernmentExclusive_XP2Definitions();
// XP2 declaration 0x2214230
const GameCore::Definition::Policy_XP1Collection & GetPolicy_XP1Definitions();
// XP2 declaration 0x2214250
const GameCore::Definition::PrevailingWindCollection & GetPrevailingWindDefinitions();
// XP2 declaration 0x2214260
const GameCore::Definition::ProjectCollection & GetProjectDefinitions();
// XP2 declaration 0x22142e0
const GameCore::Definition::ProjectPrereqCollection & GetProjectPrereqDefinitions();
// XP2 declaration 0x2214270
const GameCore::Definition::Project_BuildingCostCollection & GetProject_BuildingCostDefinitions();
// XP2 declaration 0x2214280
const GameCore::Definition::Project_GreatPersonPointCollection & GetProject_GreatPersonPointDefinitions();
// XP2 declaration 0x2214290
const GameCore::Definition::Project_MODECollection & GetProject_MODEDefinitions();
// XP2 declaration 0x22142a0
const GameCore::Definition::Project_ResourceCostCollection & GetProject_ResourceCostDefinitions();
// XP2 declaration 0x22142b0
const GameCore::Definition::Project_XP1Collection & GetProject_XP1Definitions();
// XP2 declaration 0x22142c0
const GameCore::Definition::Project_XP2Collection & GetProject_XP2Definitions();
// XP2 declaration 0x22142d0
const GameCore::Definition::Project_YieldConversionCollection & GetProject_YieldConversionDefinitions();
// XP2 declaration 0x22142f0
const GameCore::Definition::ProposalBlockerCollection & GetProposalBlockerDefinitions();
// XP2 declaration 0x2214300
const GameCore::Definition::ProposalTypeCollection & GetProposalTypeDefinitions();
// XP2 declaration 0x2214310
const GameCore::Definition::PseudoYieldCollection & GetPseudoYieldDefinitions();
// XP2 declaration 0x2214320
const GameCore::Definition::QuestCollection & GetQuestDefinitions();
// XP2 declaration 0x2214350
const GameCore::Definition::RandomAgendaCivicTagCollection & GetRandomAgendaCivicTagDefinitions();
// XP2 declaration 0x2214330
const GameCore::Definition::RandomAgendaCollection & GetRandomAgendaDefinitions();
// XP2 declaration 0x2214360
const GameCore::Definition::RandomAgendaEraTagCollection & GetRandomAgendaEraTagDefinitions();
// XP2 declaration 0x2214370
const GameCore::Definition::RandomAgendaForCivicCollection & GetRandomAgendaForCivicDefinitions();
// XP2 declaration 0x2214380
const GameCore::Definition::RandomAgendaInEraCollection & GetRandomAgendaInEraDefinitions();
// XP2 declaration 0x2214340
const GameCore::Definition::RandomAgenda_XP2Collection & GetRandomAgenda_XP2Definitions();
// XP2 declaration 0x2214390
const GameCore::Definition::RandomEventCollection & GetRandomEventDefinitions();
// XP2 declaration 0x22143a0
const GameCore::Definition::RandomEvent_DamageCollection & GetRandomEvent_DamageDefinitions();
// XP2 declaration 0x22143b0
const GameCore::Definition::RandomEvent_DamagedUnitCollection & GetRandomEvent_DamagedUnitDefinitions();
// XP2 declaration 0x22143c0
const GameCore::Definition::RandomEvent_FeatureCollection & GetRandomEvent_FeatureDefinitions();
// XP2 declaration 0x22143d0
const GameCore::Definition::RandomEvent_FrequencyCollection & GetRandomEvent_FrequencyDefinitions();
// XP2 declaration 0x22143e0
const GameCore::Definition::RandomEvent_ImprovementPlacementCollection & GetRandomEvent_ImprovementPlacementDefinitions();
// XP2 declaration 0x22143f0
const GameCore::Definition::RandomEvent_NotificationCollection & GetRandomEvent_NotificationDefinitions();
// XP2 declaration 0x2214400
const GameCore::Definition::RandomEvent_PillagedBuildingCollection & GetRandomEvent_PillagedBuildingDefinitions();
// XP2 declaration 0x2214410
const GameCore::Definition::RandomEvent_PillagedDistrictCollection & GetRandomEvent_PillagedDistrictDefinitions();
// XP2 declaration 0x2214420
const GameCore::Definition::RandomEvent_PillagedImprovementCollection & GetRandomEvent_PillagedImprovementDefinitions();
// XP2 declaration 0x2214430
const GameCore::Definition::RandomEvent_TerrainCollection & GetRandomEvent_TerrainDefinitions();
// XP2 declaration 0x2214440
const GameCore::Definition::RandomEvent_YieldCollection & GetRandomEvent_YieldDefinitions();
// XP2 declaration 0x2214450
const GameCore::Definition::RealismSettingCollection & GetRealismSettingDefinitions();
// XP2 declaration 0x2214460
const GameCore::Definition::ReligionCollection & GetReligionDefinitions();
// XP2 declaration 0x2214470
const GameCore::Definition::ResolutionCollection & GetResolutionDefinitions();
// XP2 declaration 0x2214480
const GameCore::Definition::ResolutionEffectCollection & GetResolutionEffectDefinitions();
// XP2 declaration 0x2214520
const GameCore::Definition::ResourceCorporationCollection & GetResourceCorporationDefinitions();
// XP2 declaration 0x21f17e0
const GameCore::Definition::ResourceCollection & GetResourceDefinitions();
// XP2 declaration 0x2214530
const GameCore::Definition::ResourceIndustryCollection & GetResourceIndustryDefinitions();
// XP2 declaration 0x2214490
const GameCore::Definition::Resource_ConditionCollection & GetResource_ConditionDefinitions();
// XP2 declaration 0x22144a0
const GameCore::Definition::Resource_ConsumptionCollection & GetResource_ConsumptionDefinitions();
// XP2 declaration 0x22144b0
const GameCore::Definition::Resource_DistributionCollection & GetResource_DistributionDefinitions();
// XP2 declaration 0x22144c0
const GameCore::Definition::Resource_HarvestCollection & GetResource_HarvestDefinitions();
// XP2 declaration 0x22144d0
const GameCore::Definition::Resource_SeaLuxuryCollection & GetResource_SeaLuxuryDefinitions();
// XP2 declaration 0x22144e0
const GameCore::Definition::Resource_SeaStrategicCollection & GetResource_SeaStrategicDefinitions();
// XP2 declaration 0x22144f0
const GameCore::Definition::Resource_TradeRouteYieldCollection & GetResource_TradeRouteYieldDefinitions();
// XP2 declaration 0x2214500
const GameCore::Definition::Resource_ValidFeatureCollection & GetResource_ValidFeatureDefinitions();
// XP2 declaration 0x2214510
const GameCore::Definition::Resource_YieldChangeCollection & GetResource_YieldChangeDefinitions();
// XP2 declaration 0x2214540
const GameCore::Definition::RouteCollection & GetRouteDefinitions();
// XP2 declaration 0x2214550
const GameCore::Definition::Route_ResourceCostCollection & GetRoute_ResourceCostDefinitions();
// XP2 declaration 0x2214560
const GameCore::Definition::Route_ValidBuildUnitCollection & GetRoute_ValidBuildUnitDefinitions();
// XP2 declaration 0x2214570
const GameCore::Definition::Route_XP2Collection & GetRoute_XP2Definitions();
// XP2 declaration 0x2214580
const GameCore::Definition::SavingTypeCollection & GetSavingTypeDefinitions();
// XP2 declaration 0x2214590
const GameCore::Definition::ScenarioSpecificCommandCollection & GetScenarioSpecificCommandDefinitions();
// XP2 declaration 0x22145a0
const GameCore::Definition::ScoringCategoryCollection & GetScoringCategoryDefinitions();
// XP2 declaration 0x22145b0
const GameCore::Definition::ScoringLineItemCollection & GetScoringLineItemDefinitions();
// XP2 declaration 0x22145c0
const GameCore::Definition::SeasonCollection & GetSeasonDefinitions();
// XP2 declaration 0x22145d0
const GameCore::Definition::SecretSocietyCollection & GetSecretSocietyDefinitions();
// XP2 declaration 0x22145e0
const GameCore::Definition::SettlementPreferenceCollection & GetSettlementPreferenceDefinitions();
// XP2 declaration 0x22145f0
const GameCore::Definition::StartBiasFeatureCollection & GetStartBiasFeatureDefinitions();
// XP2 declaration 0x2214600
const GameCore::Definition::StartBiasResourceCollection & GetStartBiasResourceDefinitions();
// XP2 declaration 0x2214610
const GameCore::Definition::StartBiasRiverCollection & GetStartBiasRiverDefinitions();
// XP2 declaration 0x2214620
const GameCore::Definition::StartBiasTerrainCollection & GetStartBiasTerrainDefinitions();
// XP2 declaration 0x2214630
const GameCore::Definition::StartEraCollection & GetStartEraDefinitions();
// XP2 declaration 0x2214640
const GameCore::Definition::StartEra_XP2Collection & GetStartEra_XP2Definitions();
// XP2 declaration 0x2214650
const GameCore::Definition::StartingBoostedCivicCollection & GetStartingBoostedCivicDefinitions();
// XP2 declaration 0x2214660
const GameCore::Definition::StartingBoostedTechnologyCollection & GetStartingBoostedTechnologyDefinitions();
// XP2 declaration 0x2214670
const GameCore::Definition::StartingBuildingCollection & GetStartingBuildingDefinitions();
// XP2 declaration 0x2214680
const GameCore::Definition::StartingCivicCollection & GetStartingCivicDefinitions();
// XP2 declaration 0x2214690
const GameCore::Definition::StartingGovernmentCollection & GetStartingGovernmentDefinitions();
// XP2 declaration 0x22146d0
const GameCore::Definition::StrategyConditionCollection & GetStrategyConditionDefinitions();
// XP2 declaration 0x22146a0
const GameCore::Definition::StrategyCollection & GetStrategyDefinitions();
// XP2 declaration 0x22146b0
const GameCore::Definition::Strategy_PriorityCollection & GetStrategy_PriorityDefinitions();
// XP2 declaration 0x22146c0
const GameCore::Definition::Strategy_YieldPriorityCollection & GetStrategy_YieldPriorityDefinitions();
// XP2 declaration 0x22146e0
const GameCore::Definition::TargetTypeCollection & GetTargetTypeDefinitions();
// XP2 declaration 0x22146f0
const GameCore::Definition::TechnologyCollection & GetTechnologyDefinitions();
// XP2 declaration 0x2214710
const GameCore::Definition::TechnologyPrereqCollection & GetTechnologyPrereqDefinitions();
// XP2 declaration 0x2214720
const GameCore::Definition::TechnologyRandomCostCollection & GetTechnologyRandomCostDefinitions();
// XP2 declaration 0x2214700
const GameCore::Definition::Technology_XP2Collection & GetTechnology_XP2Definitions();
// XP2 declaration 0x2214750
const GameCore::Definition::TerrainClassCollection & GetTerrainClassDefinitions();
// XP2 declaration 0x2214730
const GameCore::Definition::TerrainCollection & GetTerrainDefinitions();
// XP2 declaration 0x2214740
const GameCore::Definition::Terrain_YieldChangeCollection & GetTerrain_YieldChangeDefinitions();
// XP2 declaration 0x2214760
const GameCore::Definition::TraitCollection & GetTraitDefinitions();
// XP2 declaration 0x2214770
const GameCore::Definition::TraitModifierCollection & GetTraitModifierDefinitions();
// XP2 declaration 0x2214780
const GameCore::Definition::TriggeredBehaviorTreeCollection & GetTriggeredBehaviorTreeDefinitions();
// XP2 declaration 0x2214790
const GameCore::Definition::TurnPhaseCollection & GetTurnPhaseDefinitions();
// XP2 declaration 0x22147a0
const GameCore::Definition::TurnSegmentCollection & GetTurnSegmentDefinitions();
// XP2 declaration 0x22147b0
const GameCore::Definition::TurnTimerCollection & GetTurnTimerDefinitions();
// XP2 declaration 0x22147c0
const GameCore::Definition::TypeCollection & GetTypeDefinitions();
// XP2 declaration 0x2214830
const GameCore::Definition::UnitAbilityCollection & GetUnitAbilityDefinitions();
// XP2 declaration 0x2214840
const GameCore::Definition::UnitAbilityModifierCollection & GetUnitAbilityModifierDefinitions();
// XP2 declaration 0x2214850
const GameCore::Definition::UnitAiInfoCollection & GetUnitAiInfoDefinitions();
// XP2 declaration 0x2214860
const GameCore::Definition::UnitAiTypeCollection & GetUnitAiTypeDefinitions();
// XP2 declaration 0x2214870
const GameCore::Definition::UnitCaptureCollection & GetUnitCaptureDefinitions();
// XP2 declaration 0x2214880
const GameCore::Definition::UnitCommandCollection & GetUnitCommandDefinitions();
// XP2 declaration 0x22147d0
const GameCore::Definition::UnitCollection & GetUnitDefinitions();
// XP2 declaration 0x2214890
const GameCore::Definition::UnitOperationCollection & GetUnitOperationDefinitions();
// XP2 declaration 0x22148a0
const GameCore::Definition::UnitOperation_XP2Collection & GetUnitOperation_XP2Definitions();
// XP2 declaration 0x22148c0
const GameCore::Definition::UnitPromotionClassCollection & GetUnitPromotionClassDefinitions();
// XP2 declaration 0x22148b0
const GameCore::Definition::UnitPromotionCollection & GetUnitPromotionDefinitions();
// XP2 declaration 0x22148d0
const GameCore::Definition::UnitPromotionPrereqCollection & GetUnitPromotionPrereqDefinitions();
// XP2 declaration 0x22148e0
const GameCore::Definition::UnitReplaceCollection & GetUnitReplaceDefinitions();
// XP2 declaration 0x22148f0
const GameCore::Definition::UnitRetreat_XP1Collection & GetUnitRetreat_XP1Definitions();
// XP2 declaration 0x2214900
const GameCore::Definition::UnitUpgradeCollection & GetUnitUpgradeDefinitions();
// XP2 declaration 0x22147e0
const GameCore::Definition::Unit_BuildingPrereqCollection & GetUnit_BuildingPrereqDefinitions();
// XP2 declaration 0x22147f0
const GameCore::Definition::Unit_MODECollection & GetUnit_MODEDefinitions();
// XP2 declaration 0x2214800
const GameCore::Definition::Unit_RebellionTagCollection & GetUnit_RebellionTagDefinitions();
// XP2 declaration 0x2214810
const GameCore::Definition::Unit_RockbandResult_XP2Collection & GetUnit_RockbandResult_XP2Definitions();
// XP2 declaration 0x2214820
const GameCore::Definition::Unit_XP2Collection & GetUnit_XP2Definitions();
// XP2 declaration 0x2214910
const GameCore::Definition::VictoryCollection & GetVictoryDefinitions();
// XP2 declaration 0x2214920
const GameCore::Definition::VisibilityCollection & GetVisibilityDefinitions();
// XP2 declaration 0x2214930
const GameCore::Definition::Visibility_XP2Collection & GetVisibility_XP2Definitions();
// XP2 declaration 0x2214940
const GameCore::Definition::VotingBlockerCollection & GetVotingBlockerDefinitions();
// XP2 declaration 0x2214960
const GameCore::Definition::WMDCollection & GetWMDDefinitions();
// XP2 declaration 0x2214950
const GameCore::Definition::WarCollection & GetWarDefinitions();
// XP2 declaration 0x2214970
const GameCore::Definition::YieldCollection & GetYieldDefinitions();

} // namespace GameCore::Definitions
