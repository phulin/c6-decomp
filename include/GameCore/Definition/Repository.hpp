#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/collections.hpp"

namespace GameCore::Definition {

class Repository {
public:
    Repository();
    ~Repository();
    void Initialize(Database::IDatabaseConnection1 * db);
    const GameCore::Definition::Adjacency_YieldChangeCollection & GetAdjacency_YieldChangeDefinitions() const;
    const GameCore::Definition::Adjacent_AppealYieldChangeCollection & GetAdjacent_AppealYieldChangeDefinitions() const;
    const GameCore::Definition::AgendaCollection & GetAgendaDefinitions() const;
    const GameCore::Definition::AgendaPreferredLeaderCollection & GetAgendaPreferredLeaderDefinitions() const;
    const GameCore::Definition::AgendaTagCollection & GetAgendaTagDefinitions() const;
    const GameCore::Definition::AgendaTraitCollection & GetAgendaTraitDefinitions() const;
    const GameCore::Definition::AiBuildSpecializationCollection & GetAiBuildSpecializationDefinitions() const;
    const GameCore::Definition::AiEventCollection & GetAiEventDefinitions() const;
    const GameCore::Definition::AiListCollection & GetAiListDefinitions() const;
    const GameCore::Definition::AiOperationTypeCollection & GetAiOperationTypeDefinitions() const;
    const GameCore::Definition::AiScoutUseCollection & GetAiScoutUseDefinitions() const;
    const GameCore::Definition::AllianceCollection & GetAllianceDefinitions() const;
    const GameCore::Definition::AllianceEffectCollection & GetAllianceEffectDefinitions() const;
    const GameCore::Definition::AllowedMoveCollection & GetAllowedMoveDefinitions() const;
    const GameCore::Definition::AppealHousingChangeCollection & GetAppealHousingChangeDefinitions() const;
    const GameCore::Definition::BarbarianAttackForceCollection & GetBarbarianAttackForceDefinitions() const;
    const GameCore::Definition::BarbarianTribeCollection & GetBarbarianTribeDefinitions() const;
    const GameCore::Definition::BarbarianTribe_ExtraUnitCollection & GetBarbarianTribe_ExtraUnitDefinitions() const;
    const GameCore::Definition::BarbarianTribe_MapConditionCollection & GetBarbarianTribe_MapConditionDefinitions() const;
    const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & GetBarbarianTribe_MapConditionSetDefinitions() const;
    const GameCore::Definition::BarbarianTribe_UnitConditionCollection & GetBarbarianTribe_UnitConditionDefinitions() const;
    const GameCore::Definition::BarbarianTribeForceCollection & GetBarbarianTribeForceDefinitions() const;
    const GameCore::Definition::BarbarianTribeNameCollection & GetBarbarianTribeNameDefinitions() const;
    const GameCore::Definition::BehaviorTreeCollection & GetBehaviorTreeDefinitions() const;
    const GameCore::Definition::BeliefCollection & GetBeliefDefinitions() const;
    const GameCore::Definition::BeliefClassCollection & GetBeliefClassDefinitions() const;
    const GameCore::Definition::BonusMinorStartingUnitCollection & GetBonusMinorStartingUnitDefinitions() const;
    const GameCore::Definition::BoostCollection & GetBoostDefinitions() const;
    const GameCore::Definition::BoostHandlerCollection & GetBoostHandlerDefinitions() const;
    const GameCore::Definition::BoostNameCollection & GetBoostNameDefinitions() const;
    const GameCore::Definition::BuildingCollection & GetBuildingDefinitions() const;
    const GameCore::Definition::Building_BuildChargeProductionCollection & GetBuilding_BuildChargeProductionDefinitions() const;
    const GameCore::Definition::Building_CitizenYieldChangeCollection & GetBuilding_CitizenYieldChangeDefinitions() const;
    const GameCore::Definition::Building_GreatPersonPointCollection & GetBuilding_GreatPersonPointDefinitions() const;
    const GameCore::Definition::Building_GreatWorkCollection & GetBuilding_GreatWorkDefinitions() const;
    const GameCore::Definition::Building_ResourceCostCollection & GetBuilding_ResourceCostDefinitions() const;
    const GameCore::Definition::Building_TourismBomb_XP2Collection & GetBuilding_TourismBomb_XP2Definitions() const;
    const GameCore::Definition::Building_XP2Collection & GetBuilding_XP2Definitions() const;
    const GameCore::Definition::Building_YieldChangeCollection & GetBuilding_YieldChangeDefinitions() const;
    const GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & GetBuilding_YieldChangeBonusWithPowerDefinitions() const;
    const GameCore::Definition::Building_YieldDistrictCopyCollection & GetBuilding_YieldDistrictCopyDefinitions() const;
    const GameCore::Definition::Building_YieldPerEraCollection & GetBuilding_YieldPerEraDefinitions() const;
    const GameCore::Definition::BuildingConditionCollection & GetBuildingConditionDefinitions() const;
    const GameCore::Definition::BuildingPrereqCollection & GetBuildingPrereqDefinitions() const;
    const GameCore::Definition::BuildingReplaceCollection & GetBuildingReplaceDefinitions() const;
    const GameCore::Definition::CalendarCollection & GetCalendarDefinitions() const;
    const GameCore::Definition::CityEventCollection & GetCityEventDefinitions() const;
    const GameCore::Definition::CityNameCollection & GetCityNameDefinitions() const;
    const GameCore::Definition::CivicCollection & GetCivicDefinitions() const;
    const GameCore::Definition::Civic_XP2Collection & GetCivic_XP2Definitions() const;
    const GameCore::Definition::CivicPrereqCollection & GetCivicPrereqDefinitions() const;
    const GameCore::Definition::CivicRandomCostCollection & GetCivicRandomCostDefinitions() const;
    const GameCore::Definition::CivilizationCollection & GetCivilizationDefinitions() const;
    const GameCore::Definition::CivilizationCitizenNameCollection & GetCivilizationCitizenNameDefinitions() const;
    const GameCore::Definition::CivilizationLeaderCollection & GetCivilizationLeaderDefinitions() const;
    const GameCore::Definition::CivilizationLevelCollection & GetCivilizationLevelDefinitions() const;
    const GameCore::Definition::CivilizationTraitCollection & GetCivilizationTraitDefinitions() const;
    const GameCore::Definition::CoastalLowlandCollection & GetCoastalLowlandDefinitions() const;
    const GameCore::Definition::CommemorationModifiersCollection & GetCommemorationModifiersDefinitions() const;
    const GameCore::Definition::CommemorationTypeCollection & GetCommemorationTypeDefinitions() const;
    const GameCore::Definition::ComplimentModifiersCollection & GetComplimentModifiersDefinitions() const;
    const GameCore::Definition::CongressAiChangeCollection & GetCongressAiChangeDefinitions() const;
    const GameCore::Definition::ContinentCollection & GetContinentDefinitions() const;
    const GameCore::Definition::CorporationNameCollection & GetCorporationNameDefinitions() const;
    const GameCore::Definition::DealItemCollection & GetDealItemDefinitions() const;
    const GameCore::Definition::DefeatCollection & GetDefeatDefinitions() const;
    const GameCore::Definition::DeforestationEffectCollection & GetDeforestationEffectDefinitions() const;
    const GameCore::Definition::DeforestationLevelCollection & GetDeforestationLevelDefinitions() const;
    const GameCore::Definition::DifficultyCollection & GetDifficultyDefinitions() const;
    const GameCore::Definition::DiplomaticActionCollection & GetDiplomaticActionDefinitions() const;
    const GameCore::Definition::DiplomaticAction_XP1Collection & GetDiplomaticAction_XP1Definitions() const;
    const GameCore::Definition::DiplomaticAction_XP2Collection & GetDiplomaticAction_XP2Definitions() const;
    const GameCore::Definition::DiplomaticStartStateCollection & GetDiplomaticStartStateDefinitions() const;
    const GameCore::Definition::DiplomaticStateCollection & GetDiplomaticStateDefinitions() const;
    const GameCore::Definition::DiplomaticStateActionCollection & GetDiplomaticStateActionDefinitions() const;
    const GameCore::Definition::DiplomaticStateTransitionCollection & GetDiplomaticStateTransitionDefinitions() const;
    const GameCore::Definition::DiplomaticTriggerCollection & GetDiplomaticTriggerDefinitions() const;
    const GameCore::Definition::DiplomaticTriggeredTransitionCollection & GetDiplomaticTriggeredTransitionDefinitions() const;
    const GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & GetDiplomaticTriggers_RequiredStateDefinitions() const;
    const GameCore::Definition::DiplomaticVisibilitySourceCollection & GetDiplomaticVisibilitySourceDefinitions() const;
    const GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & GetDiplomaticVisibilitySource_XP1Definitions() const;
    const GameCore::Definition::DiscussionCollection & GetDiscussionDefinitions() const;
    const GameCore::Definition::DistrictCollection & GetDistrictDefinitions() const;
    const GameCore::Definition::District_AdjacencyCollection & GetDistrict_AdjacencyDefinitions() const;
    const GameCore::Definition::District_BuildChargeProductionCollection & GetDistrict_BuildChargeProductionDefinitions() const;
    const GameCore::Definition::District_CitizenGreatPersonPointCollection & GetDistrict_CitizenGreatPersonPointDefinitions() const;
    const GameCore::Definition::District_CitizenYieldChangeCollection & GetDistrict_CitizenYieldChangeDefinitions() const;
    const GameCore::Definition::District_GreatPersonPointCollection & GetDistrict_GreatPersonPointDefinitions() const;
    const GameCore::Definition::District_TradeRouteYieldCollection & GetDistrict_TradeRouteYieldDefinitions() const;
    const GameCore::Definition::District_XP2Collection & GetDistrict_XP2Definitions() const;
    const GameCore::Definition::DistrictReplaceCollection & GetDistrictReplaceDefinitions() const;
    const GameCore::Definition::EmergencyAllianceCollection & GetEmergencyAllianceDefinitions() const;
    const GameCore::Definition::EmergencyAlliance_XP2Collection & GetEmergencyAlliance_XP2Definitions() const;
    const GameCore::Definition::EmergencyBuffCollection & GetEmergencyBuffDefinitions() const;
    const GameCore::Definition::EmergencyGoalTextCollection & GetEmergencyGoalTextDefinitions() const;
    const GameCore::Definition::EmergencyRewardCollection & GetEmergencyRewardDefinitions() const;
    const GameCore::Definition::EmergencyScoreSourceCollection & GetEmergencyScoreSourceDefinitions() const;
    const GameCore::Definition::EmergencyTextCollection & GetEmergencyTextDefinitions() const;
    const GameCore::Definition::EraCollection & GetEraDefinitions() const;
    const GameCore::Definition::Era_XP1Collection & GetEra_XP1Definitions() const;
    const GameCore::Definition::Era_XP2Collection & GetEra_XP2Definitions() const;
    const GameCore::Definition::ExcludedAdjacencyCollection & GetExcludedAdjacencyDefinitions() const;
    const GameCore::Definition::ExcludedDistrictCollection & GetExcludedDistrictDefinitions() const;
    const GameCore::Definition::ExcludedGreatPersonClassCollection & GetExcludedGreatPersonClassDefinitions() const;
    const GameCore::Definition::ExclusiveAgendaCollection & GetExclusiveAgendaDefinitions() const;
    const GameCore::Definition::FavoredReligionCollection & GetFavoredReligionDefinitions() const;
    const GameCore::Definition::FeatureCollection & GetFeatureDefinitions() const;
    const GameCore::Definition::Feature_AdjacentYieldCollection & GetFeature_AdjacentYieldDefinitions() const;
    const GameCore::Definition::Feature_FloodplainCollection & GetFeature_FloodplainDefinitions() const;
    const GameCore::Definition::Feature_RemoveCollection & GetFeature_RemoveDefinitions() const;
    const GameCore::Definition::Feature_UnitMovementCollection & GetFeature_UnitMovementDefinitions() const;
    const GameCore::Definition::Feature_XP2Collection & GetFeature_XP2Definitions() const;
    const GameCore::Definition::Feature_YieldChangeCollection & GetFeature_YieldChangeDefinitions() const;
    const GameCore::Definition::FlavorCollection & GetFlavorDefinitions() const;
    const GameCore::Definition::GameSpeedCollection & GetGameSpeedDefinitions() const;
    const GameCore::Definition::GameSpeed_DurationCollection & GetGameSpeed_DurationDefinitions() const;
    const GameCore::Definition::GameSpeed_ScalingCollection & GetGameSpeed_ScalingDefinitions() const;
    const GameCore::Definition::GameSpeed_TurnCollection & GetGameSpeed_TurnDefinitions() const;
    const GameCore::Definition::GoodyHutCollection & GetGoodyHutDefinitions() const;
    const GameCore::Definition::GoodyHutSubTypeCollection & GetGoodyHutSubTypeDefinitions() const;
    const GameCore::Definition::GoodyHutSubType_XP2Collection & GetGoodyHutSubType_XP2Definitions() const;
    const GameCore::Definition::GossipCollection & GetGossipDefinitions() const;
    const GameCore::Definition::GovernmentCollection & GetGovernmentDefinitions() const;
    const GameCore::Definition::Government_SlotCountCollection & GetGovernment_SlotCountDefinitions() const;
    const GameCore::Definition::Government_XP2Collection & GetGovernment_XP2Definitions() const;
    const GameCore::Definition::GovernmentBonusNameCollection & GetGovernmentBonusNameDefinitions() const;
    const GameCore::Definition::GovernmentSlotCollection & GetGovernmentSlotDefinitions() const;
    const GameCore::Definition::GovernmentTierCollection & GetGovernmentTierDefinitions() const;
    const GameCore::Definition::GovernorCollection & GetGovernorDefinitions() const;
    const GameCore::Definition::Governor_XP2Collection & GetGovernor_XP2Definitions() const;
    const GameCore::Definition::GovernorCannotAssignCollection & GetGovernorCannotAssignDefinitions() const;
    const GameCore::Definition::GovernorModifiersCollection & GetGovernorModifiersDefinitions() const;
    const GameCore::Definition::GovernorPromotionCollection & GetGovernorPromotionDefinitions() const;
    const GameCore::Definition::GovernorPromotionConditionCollection & GetGovernorPromotionConditionDefinitions() const;
    const GameCore::Definition::GovernorPromotionModifierCollection & GetGovernorPromotionModifierDefinitions() const;
    const GameCore::Definition::GovernorPromotionPrereqCollection & GetGovernorPromotionPrereqDefinitions() const;
    const GameCore::Definition::GovernorPromotionSetCollection & GetGovernorPromotionSetDefinitions() const;
    const GameCore::Definition::GovernorReplaceCollection & GetGovernorReplaceDefinitions() const;
    const GameCore::Definition::GreatPersonClassCollection & GetGreatPersonClassDefinitions() const;
    const GameCore::Definition::GreatPersonIndividualCollection & GetGreatPersonIndividualDefinitions() const;
    const GameCore::Definition::GreatWorkCollection & GetGreatWorkDefinitions() const;
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & GetGreatWork_ImprovementTypeDefinitions() const;
    const GameCore::Definition::GreatWork_MODECollection & GetGreatWork_MODEDefinitions() const;
    const GameCore::Definition::GreatWork_ValidSubTypeCollection & GetGreatWork_ValidSubTypeDefinitions() const;
    const GameCore::Definition::GreatWork_YieldChangeCollection & GetGreatWork_YieldChangeDefinitions() const;
    const GameCore::Definition::GreatWorkModifierCollection & GetGreatWorkModifierDefinitions() const;
    const GameCore::Definition::GreatWorkObjectTypeCollection & GetGreatWorkObjectTypeDefinitions() const;
    const GameCore::Definition::GreatWorkSlotTypeCollection & GetGreatWorkSlotTypeDefinitions() const;
    const GameCore::Definition::HappinessCollection & GetHappinessDefinitions() const;
    const GameCore::Definition::Happiness_XP1Collection & GetHappiness_XP1Definitions() const;
    const GameCore::Definition::HeroClassCollection & GetHeroClassDefinitions() const;
    const GameCore::Definition::HeroClassProgressionCollection & GetHeroClassProgressionDefinitions() const;
    const GameCore::Definition::HeroClassUnitCommandCollection & GetHeroClassUnitCommandDefinitions() const;
    const GameCore::Definition::ImprovementCollection & GetImprovementDefinitions() const;
    const GameCore::Definition::Improvement_AdjacencyCollection & GetImprovement_AdjacencyDefinitions() const;
    const GameCore::Definition::Improvement_BonusYieldChangeCollection & GetImprovement_BonusYieldChangeDefinitions() const;
    const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & GetImprovement_InvalidAdjacentFeatureDefinitions() const;
    const GameCore::Definition::Improvement_MODECollection & GetImprovement_MODEDefinitions() const;
    const GameCore::Definition::Improvement_TourismCollection & GetImprovement_TourismDefinitions() const;
    const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & GetImprovement_ValidAdjacentResourceDefinitions() const;
    const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & GetImprovement_ValidAdjacentTerrainDefinitions() const;
    const GameCore::Definition::Improvement_ValidBuildUnitCollection & GetImprovement_ValidBuildUnitDefinitions() const;
    const GameCore::Definition::Improvement_ValidFeatureCollection & GetImprovement_ValidFeatureDefinitions() const;
    const GameCore::Definition::Improvement_ValidResourceCollection & GetImprovement_ValidResourceDefinitions() const;
    const GameCore::Definition::Improvement_ValidTerrainCollection & GetImprovement_ValidTerrainDefinitions() const;
    const GameCore::Definition::Improvement_XP2Collection & GetImprovement_XP2Definitions() const;
    const GameCore::Definition::Improvement_YieldChangeCollection & GetImprovement_YieldChangeDefinitions() const;
    const GameCore::Definition::Improvement_YieldsOutsideTerritoryCollection & GetImprovement_YieldsOutsideTerritoryDefinitions() const;
    const GameCore::Definition::KindCollection & GetKindDefinitions() const;
    const GameCore::Definition::LeaderCollection & GetLeaderDefinitions() const;
    const GameCore::Definition::Leader_XP2Collection & GetLeader_XP2Definitions() const;
    const GameCore::Definition::LeaderTraitCollection & GetLeaderTraitDefinitions() const;
    const GameCore::Definition::LoyaltyLevelCollection & GetLoyaltyLevelDefinitions() const;
    const GameCore::Definition::MajorStartingUnitCollection & GetMajorStartingUnitDefinitions() const;
    const GameCore::Definition::MapCollection & GetMapDefinitions() const;
    const GameCore::Definition::Map_GreatPersonClassCollection & GetMap_GreatPersonClassDefinitions() const;
    const GameCore::Definition::Map_XP2Collection & GetMap_XP2Definitions() const;
    const GameCore::Definition::MapTemperatureCollection & GetMapTemperatureDefinitions() const;
    const GameCore::Definition::MinorCivBonusCollection & GetMinorCivBonusDefinitions() const;
    const GameCore::Definition::MomentCollection & GetMomentDefinitions() const;
    const GameCore::Definition::MomentDataTypeCollection & GetMomentDataTypeDefinitions() const;
    const GameCore::Definition::MomentIllustrationCollection & GetMomentIllustrationDefinitions() const;
    const GameCore::Definition::MomentIllustrationTypeCollection & GetMomentIllustrationTypeDefinitions() const;
    const GameCore::Definition::MonthCollection & GetMonthDefinitions() const;
    const GameCore::Definition::MutuallyExclusiveBuildingCollection & GetMutuallyExclusiveBuildingDefinitions() const;
    const GameCore::Definition::MutuallyExclusiveDistrictCollection & GetMutuallyExclusiveDistrictDefinitions() const;
    const GameCore::Definition::NamedDesertCollection & GetNamedDesertDefinitions() const;
    const GameCore::Definition::NamedDesertCivilizationCollection & GetNamedDesertCivilizationDefinitions() const;
    const GameCore::Definition::NamedLakeCollection & GetNamedLakeDefinitions() const;
    const GameCore::Definition::NamedLakeCivilizationCollection & GetNamedLakeCivilizationDefinitions() const;
    const GameCore::Definition::NamedMountainCollection & GetNamedMountainDefinitions() const;
    const GameCore::Definition::NamedMountainCivilizationCollection & GetNamedMountainCivilizationDefinitions() const;
    const GameCore::Definition::NamedOceanCollection & GetNamedOceanDefinitions() const;
    const GameCore::Definition::NamedOceanCivilizationCollection & GetNamedOceanCivilizationDefinitions() const;
    const GameCore::Definition::NamedRiverCollection & GetNamedRiverDefinitions() const;
    const GameCore::Definition::NamedRiverCivilizationCollection & GetNamedRiverCivilizationDefinitions() const;
    const GameCore::Definition::NamedSeaCollection & GetNamedSeaDefinitions() const;
    const GameCore::Definition::NamedSeaCivilizationCollection & GetNamedSeaCivilizationDefinitions() const;
    const GameCore::Definition::NamedVolcanoCollection & GetNamedVolcanoDefinitions() const;
    const GameCore::Definition::NamedVolcanoCivilizationCollection & GetNamedVolcanoCivilizationDefinitions() const;
    const GameCore::Definition::NodeDefinitionCollection & GetNodeDefinitionDefinitions() const;
    const GameCore::Definition::NotificationCollection & GetNotificationDefinitions() const;
    const GameCore::Definition::ObsoletePolicyCollection & GetObsoletePolicyDefinitions() const;
    const GameCore::Definition::PlotEvalConditionCollection & GetPlotEvalConditionDefinitions() const;
    const GameCore::Definition::PolicyCollection & GetPolicyDefinitions() const;
    const GameCore::Definition::Policy_GovernmentExclusive_XP2Collection & GetPolicy_GovernmentExclusive_XP2Definitions() const;
    const GameCore::Definition::Policy_XP1Collection & GetPolicy_XP1Definitions() const;
    const GameCore::Definition::PolicyModifierCollection & GetPolicyModifierDefinitions() const;
    const GameCore::Definition::PrevailingWindCollection & GetPrevailingWindDefinitions() const;
    const GameCore::Definition::ProjectCollection & GetProjectDefinitions() const;
    const GameCore::Definition::Project_BuildingCostCollection & GetProject_BuildingCostDefinitions() const;
    const GameCore::Definition::Project_GreatPersonPointCollection & GetProject_GreatPersonPointDefinitions() const;
    const GameCore::Definition::Project_MODECollection & GetProject_MODEDefinitions() const;
    const GameCore::Definition::Project_ResourceCostCollection & GetProject_ResourceCostDefinitions() const;
    const GameCore::Definition::Project_XP1Collection & GetProject_XP1Definitions() const;
    const GameCore::Definition::Project_XP2Collection & GetProject_XP2Definitions() const;
    const GameCore::Definition::Project_YieldConversionCollection & GetProject_YieldConversionDefinitions() const;
    const GameCore::Definition::ProjectPrereqCollection & GetProjectPrereqDefinitions() const;
    const GameCore::Definition::ProposalBlockerCollection & GetProposalBlockerDefinitions() const;
    const GameCore::Definition::ProposalTypeCollection & GetProposalTypeDefinitions() const;
    const GameCore::Definition::PseudoYieldCollection & GetPseudoYieldDefinitions() const;
    const GameCore::Definition::QuestCollection & GetQuestDefinitions() const;
    const GameCore::Definition::RandomAgendaCollection & GetRandomAgendaDefinitions() const;
    const GameCore::Definition::RandomAgenda_XP2Collection & GetRandomAgenda_XP2Definitions() const;
    const GameCore::Definition::RandomAgendaCivicTagCollection & GetRandomAgendaCivicTagDefinitions() const;
    const GameCore::Definition::RandomAgendaEraTagCollection & GetRandomAgendaEraTagDefinitions() const;
    const GameCore::Definition::RandomAgendaForCivicCollection & GetRandomAgendaForCivicDefinitions() const;
    const GameCore::Definition::RandomAgendaInEraCollection & GetRandomAgendaInEraDefinitions() const;
    const GameCore::Definition::RandomEventCollection & GetRandomEventDefinitions() const;
    const GameCore::Definition::RandomEvent_DamageCollection & GetRandomEvent_DamageDefinitions() const;
    const GameCore::Definition::RandomEvent_DamagedUnitCollection & GetRandomEvent_DamagedUnitDefinitions() const;
    const GameCore::Definition::RandomEvent_FeatureCollection & GetRandomEvent_FeatureDefinitions() const;
    const GameCore::Definition::RandomEvent_FrequencyCollection & GetRandomEvent_FrequencyDefinitions() const;
    const GameCore::Definition::RandomEvent_ImprovementPlacementCollection & GetRandomEvent_ImprovementPlacementDefinitions() const;
    const GameCore::Definition::RandomEvent_NotificationCollection & GetRandomEvent_NotificationDefinitions() const;
    const GameCore::Definition::RandomEvent_PillagedBuildingCollection & GetRandomEvent_PillagedBuildingDefinitions() const;
    const GameCore::Definition::RandomEvent_PillagedDistrictCollection & GetRandomEvent_PillagedDistrictDefinitions() const;
    const GameCore::Definition::RandomEvent_PillagedImprovementCollection & GetRandomEvent_PillagedImprovementDefinitions() const;
    const GameCore::Definition::RandomEvent_TerrainCollection & GetRandomEvent_TerrainDefinitions() const;
    const GameCore::Definition::RandomEvent_YieldCollection & GetRandomEvent_YieldDefinitions() const;
    const GameCore::Definition::RealismSettingCollection & GetRealismSettingDefinitions() const;
    const GameCore::Definition::ReligionCollection & GetReligionDefinitions() const;
    const GameCore::Definition::ResolutionCollection & GetResolutionDefinitions() const;
    const GameCore::Definition::ResolutionEffectCollection & GetResolutionEffectDefinitions() const;
    const GameCore::Definition::ResourceCollection & GetResourceDefinitions() const;
    const GameCore::Definition::Resource_ConditionCollection & GetResource_ConditionDefinitions() const;
    const GameCore::Definition::Resource_ConsumptionCollection & GetResource_ConsumptionDefinitions() const;
    const GameCore::Definition::Resource_DistributionCollection & GetResource_DistributionDefinitions() const;
    const GameCore::Definition::Resource_HarvestCollection & GetResource_HarvestDefinitions() const;
    const GameCore::Definition::Resource_SeaLuxuryCollection & GetResource_SeaLuxuryDefinitions() const;
    const GameCore::Definition::Resource_SeaStrategicCollection & GetResource_SeaStrategicDefinitions() const;
    const GameCore::Definition::Resource_TradeRouteYieldCollection & GetResource_TradeRouteYieldDefinitions() const;
    const GameCore::Definition::Resource_ValidFeatureCollection & GetResource_ValidFeatureDefinitions() const;
    const GameCore::Definition::Resource_YieldChangeCollection & GetResource_YieldChangeDefinitions() const;
    const GameCore::Definition::ResourceCorporationCollection & GetResourceCorporationDefinitions() const;
    const GameCore::Definition::ResourceIndustryCollection & GetResourceIndustryDefinitions() const;
    const GameCore::Definition::RouteCollection & GetRouteDefinitions() const;
    const GameCore::Definition::Route_ResourceCostCollection & GetRoute_ResourceCostDefinitions() const;
    const GameCore::Definition::Route_ValidBuildUnitCollection & GetRoute_ValidBuildUnitDefinitions() const;
    const GameCore::Definition::Route_XP2Collection & GetRoute_XP2Definitions() const;
    const GameCore::Definition::SavingTypeCollection & GetSavingTypeDefinitions() const;
    const GameCore::Definition::ScenarioSpecificCommandCollection & GetScenarioSpecificCommandDefinitions() const;
    const GameCore::Definition::ScoringCategoryCollection & GetScoringCategoryDefinitions() const;
    const GameCore::Definition::ScoringLineItemCollection & GetScoringLineItemDefinitions() const;
    const GameCore::Definition::SeasonCollection & GetSeasonDefinitions() const;
    const GameCore::Definition::SecretSocietyCollection & GetSecretSocietyDefinitions() const;
    const GameCore::Definition::SettlementPreferenceCollection & GetSettlementPreferenceDefinitions() const;
    const GameCore::Definition::StartBiasFeatureCollection & GetStartBiasFeatureDefinitions() const;
    const GameCore::Definition::StartBiasResourceCollection & GetStartBiasResourceDefinitions() const;
    const GameCore::Definition::StartBiasRiverCollection & GetStartBiasRiverDefinitions() const;
    const GameCore::Definition::StartBiasTerrainCollection & GetStartBiasTerrainDefinitions() const;
    const GameCore::Definition::StartEraCollection & GetStartEraDefinitions() const;
    const GameCore::Definition::StartEra_XP2Collection & GetStartEra_XP2Definitions() const;
    const GameCore::Definition::StartingBoostedCivicCollection & GetStartingBoostedCivicDefinitions() const;
    const GameCore::Definition::StartingBoostedTechnologyCollection & GetStartingBoostedTechnologyDefinitions() const;
    const GameCore::Definition::StartingBuildingCollection & GetStartingBuildingDefinitions() const;
    const GameCore::Definition::StartingCivicCollection & GetStartingCivicDefinitions() const;
    const GameCore::Definition::StartingGovernmentCollection & GetStartingGovernmentDefinitions() const;
    const GameCore::Definition::StrategyCollection & GetStrategyDefinitions() const;
    const GameCore::Definition::Strategy_PriorityCollection & GetStrategy_PriorityDefinitions() const;
    const GameCore::Definition::Strategy_YieldPriorityCollection & GetStrategy_YieldPriorityDefinitions() const;
    const GameCore::Definition::StrategyConditionCollection & GetStrategyConditionDefinitions() const;
    const GameCore::Definition::TargetTypeCollection & GetTargetTypeDefinitions() const;
    const GameCore::Definition::TechnologyCollection & GetTechnologyDefinitions() const;
    const GameCore::Definition::Technology_XP2Collection & GetTechnology_XP2Definitions() const;
    const GameCore::Definition::TechnologyPrereqCollection & GetTechnologyPrereqDefinitions() const;
    const GameCore::Definition::TechnologyRandomCostCollection & GetTechnologyRandomCostDefinitions() const;
    const GameCore::Definition::TerrainCollection & GetTerrainDefinitions() const;
    const GameCore::Definition::Terrain_YieldChangeCollection & GetTerrain_YieldChangeDefinitions() const;
    const GameCore::Definition::TerrainClassCollection & GetTerrainClassDefinitions() const;
    const GameCore::Definition::TraitCollection & GetTraitDefinitions() const;
    const GameCore::Definition::TraitModifierCollection & GetTraitModifierDefinitions() const;
    const GameCore::Definition::TriggeredBehaviorTreeCollection & GetTriggeredBehaviorTreeDefinitions() const;
    const GameCore::Definition::TurnPhaseCollection & GetTurnPhaseDefinitions() const;
    const GameCore::Definition::TurnSegmentCollection & GetTurnSegmentDefinitions() const;
    const GameCore::Definition::TurnTimerCollection & GetTurnTimerDefinitions() const;
    const GameCore::Definition::TypeCollection & GetTypeDefinitions() const;
    const GameCore::Definition::UnitCollection & GetUnitDefinitions() const;
    const GameCore::Definition::Unit_BuildingPrereqCollection & GetUnit_BuildingPrereqDefinitions() const;
    const GameCore::Definition::Unit_MODECollection & GetUnit_MODEDefinitions() const;
    const GameCore::Definition::Unit_RebellionTagCollection & GetUnit_RebellionTagDefinitions() const;
    const GameCore::Definition::Unit_RockbandResult_XP2Collection & GetUnit_RockbandResult_XP2Definitions() const;
    const GameCore::Definition::Unit_XP2Collection & GetUnit_XP2Definitions() const;
    const GameCore::Definition::UnitAbilityCollection & GetUnitAbilityDefinitions() const;
    const GameCore::Definition::UnitAbilityModifierCollection & GetUnitAbilityModifierDefinitions() const;
    const GameCore::Definition::UnitAiInfoCollection & GetUnitAiInfoDefinitions() const;
    const GameCore::Definition::UnitAiTypeCollection & GetUnitAiTypeDefinitions() const;
    const GameCore::Definition::UnitCaptureCollection & GetUnitCaptureDefinitions() const;
    const GameCore::Definition::UnitCommandCollection & GetUnitCommandDefinitions() const;
    const GameCore::Definition::UnitOperationCollection & GetUnitOperationDefinitions() const;
    const GameCore::Definition::UnitOperation_XP2Collection & GetUnitOperation_XP2Definitions() const;
    const GameCore::Definition::UnitPromotionCollection & GetUnitPromotionDefinitions() const;
    const GameCore::Definition::UnitPromotionClassCollection & GetUnitPromotionClassDefinitions() const;
    const GameCore::Definition::UnitPromotionPrereqCollection & GetUnitPromotionPrereqDefinitions() const;
    const GameCore::Definition::UnitReplaceCollection & GetUnitReplaceDefinitions() const;
    const GameCore::Definition::UnitRetreat_XP1Collection & GetUnitRetreat_XP1Definitions() const;
    const GameCore::Definition::UnitUpgradeCollection & GetUnitUpgradeDefinitions() const;
    const GameCore::Definition::VictoryCollection & GetVictoryDefinitions() const;
    const GameCore::Definition::VisibilityCollection & GetVisibilityDefinitions() const;
    const GameCore::Definition::Visibility_XP2Collection & GetVisibility_XP2Definitions() const;
    const GameCore::Definition::VotingBlockerCollection & GetVotingBlockerDefinitions() const;
    const GameCore::Definition::WarCollection & GetWarDefinitions() const;
    const GameCore::Definition::WMDCollection & GetWMDDefinitions() const;
    const GameCore::Definition::YieldCollection & GetYieldDefinitions() const;
private:
    friend struct RepositoryTest;

    // Keep template instantiations in bounded translation units, in declaration order.
    void BuildAdjacency_YieldChangeToCivilizationCitizenName(DefinitionCollectionBuilder& builder);
    void ResolveAdjacency_YieldChangeToCivilizationCitizenName(DefinitionCollectionBuilder& builder);
    void BuildCivilizationLeaderToFeature_AdjacentYield(DefinitionCollectionBuilder& builder);
    void ResolveCivilizationLeaderToFeature_AdjacentYield(DefinitionCollectionBuilder& builder);
    void BuildFeature_FloodplainToImprovement_ValidBuildUnit(DefinitionCollectionBuilder& builder);
    void ResolveFeature_FloodplainToImprovement_ValidBuildUnit(DefinitionCollectionBuilder& builder);
    void BuildImprovement_ValidFeatureToProject_XP2(DefinitionCollectionBuilder& builder);
    void ResolveImprovement_ValidFeatureToProject_XP2(DefinitionCollectionBuilder& builder);
    void BuildProject_YieldConversionToStartBiasRiver(DefinitionCollectionBuilder& builder);
    void ResolveProject_YieldConversionToStartBiasRiver(DefinitionCollectionBuilder& builder);
    void BuildStartBiasTerrainToYield(DefinitionCollectionBuilder& builder);
    void ResolveStartBiasTerrainToYield(DefinitionCollectionBuilder& builder);

    GameCore::Definition::Adjacency_YieldChangeCollection m_Adjacency_YieldChangeDefinitions;  // 0x0
    GameCore::Definition::Adjacent_AppealYieldChangeCollection m_Adjacent_AppealYieldChangeDefinitions;  // 0x18
    GameCore::Definition::AgendaCollection m_AgendaDefinitions;  // 0x30
    GameCore::Definition::AgendaPreferredLeaderCollection m_AgendaPreferredLeaderDefinitions;  // 0x60
    GameCore::Definition::AgendaTagCollection m_AgendaTagDefinitions;  // 0x78
    GameCore::Definition::AgendaTraitCollection m_AgendaTraitDefinitions;  // 0xa8
    GameCore::Definition::AiBuildSpecializationCollection m_AiBuildSpecializationDefinitions;  // 0xc0
    GameCore::Definition::AiEventCollection m_AiEventDefinitions;  // 0xd8
    GameCore::Definition::AiListCollection m_AiListDefinitions;  // 0x108
    GameCore::Definition::AiOperationTypeCollection m_AiOperationTypeDefinitions;  // 0x120
    GameCore::Definition::AiScoutUseCollection m_AiScoutUseDefinitions;  // 0x150
    GameCore::Definition::AllianceCollection m_AllianceDefinitions;  // 0x180
    GameCore::Definition::AllianceEffectCollection m_AllianceEffectDefinitions;  // 0x1b0
    GameCore::Definition::AllowedMoveCollection m_AllowedMoveDefinitions;  // 0x1c8
    GameCore::Definition::AppealHousingChangeCollection m_AppealHousingChangeDefinitions;  // 0x1f8
    GameCore::Definition::BarbarianAttackForceCollection m_BarbarianAttackForceDefinitions;  // 0x210
    GameCore::Definition::BarbarianTribeCollection m_BarbarianTribeDefinitions;  // 0x240
    GameCore::Definition::BarbarianTribe_ExtraUnitCollection m_BarbarianTribe_ExtraUnitDefinitions;  // 0x270
    GameCore::Definition::BarbarianTribe_MapConditionCollection m_BarbarianTribe_MapConditionDefinitions;  // 0x288
    GameCore::Definition::BarbarianTribe_MapConditionSetCollection m_BarbarianTribe_MapConditionSetDefinitions;  // 0x2a0
    GameCore::Definition::BarbarianTribe_UnitConditionCollection m_BarbarianTribe_UnitConditionDefinitions;  // 0x2d0
    GameCore::Definition::BarbarianTribeForceCollection m_BarbarianTribeForceDefinitions;  // 0x2e8
    GameCore::Definition::BarbarianTribeNameCollection m_BarbarianTribeNameDefinitions;  // 0x300
    GameCore::Definition::BehaviorTreeCollection m_BehaviorTreeDefinitions;  // 0x330
    GameCore::Definition::BeliefCollection m_BeliefDefinitions;  // 0x348
    GameCore::Definition::BeliefClassCollection m_BeliefClassDefinitions;  // 0x378
    GameCore::Definition::BonusMinorStartingUnitCollection m_BonusMinorStartingUnitDefinitions;  // 0x3a8
    GameCore::Definition::BoostCollection m_BoostDefinitions;  // 0x3c0
    GameCore::Definition::BoostHandlerCollection m_BoostHandlerDefinitions;  // 0x3d8
    GameCore::Definition::BoostNameCollection m_BoostNameDefinitions;  // 0x3f0
    GameCore::Definition::BuildingCollection m_BuildingDefinitions;  // 0x420
    GameCore::Definition::Building_BuildChargeProductionCollection m_Building_BuildChargeProductionDefinitions;  // 0x450
    GameCore::Definition::Building_CitizenYieldChangeCollection m_Building_CitizenYieldChangeDefinitions;  // 0x468
    GameCore::Definition::Building_GreatPersonPointCollection m_Building_GreatPersonPointDefinitions;  // 0x480
    GameCore::Definition::Building_GreatWorkCollection m_Building_GreatWorkDefinitions;  // 0x498
    GameCore::Definition::Building_ResourceCostCollection m_Building_ResourceCostDefinitions;  // 0x4b0
    GameCore::Definition::Building_TourismBomb_XP2Collection m_Building_TourismBomb_XP2Definitions;  // 0x4c8
    GameCore::Definition::Building_XP2Collection m_Building_XP2Definitions;  // 0x4f8
    GameCore::Definition::Building_YieldChangeCollection m_Building_YieldChangeDefinitions;  // 0x528
    GameCore::Definition::Building_YieldChangeBonusWithPowerCollection m_Building_YieldChangeBonusWithPowerDefinitions;  // 0x540
    GameCore::Definition::Building_YieldDistrictCopyCollection m_Building_YieldDistrictCopyDefinitions;  // 0x558
    GameCore::Definition::Building_YieldPerEraCollection m_Building_YieldPerEraDefinitions;  // 0x570
    GameCore::Definition::BuildingConditionCollection m_BuildingConditionDefinitions;  // 0x588
    GameCore::Definition::BuildingPrereqCollection m_BuildingPrereqDefinitions;  // 0x5b8
    GameCore::Definition::BuildingReplaceCollection m_BuildingReplaceDefinitions;  // 0x5d0
    GameCore::Definition::CalendarCollection m_CalendarDefinitions;  // 0x5e8
    GameCore::Definition::CityEventCollection m_CityEventDefinitions;  // 0x618
    GameCore::Definition::CityNameCollection m_CityNameDefinitions;  // 0x648
    GameCore::Definition::CivicCollection m_CivicDefinitions;  // 0x660
    GameCore::Definition::Civic_XP2Collection m_Civic_XP2Definitions;  // 0x690
    GameCore::Definition::CivicPrereqCollection m_CivicPrereqDefinitions;  // 0x6c0
    GameCore::Definition::CivicRandomCostCollection m_CivicRandomCostDefinitions;  // 0x6d8
    GameCore::Definition::CivilizationCollection m_CivilizationDefinitions;  // 0x6f0
    GameCore::Definition::CivilizationCitizenNameCollection m_CivilizationCitizenNameDefinitions;  // 0x720
    GameCore::Definition::CivilizationLeaderCollection m_CivilizationLeaderDefinitions;  // 0x738
    GameCore::Definition::CivilizationLevelCollection m_CivilizationLevelDefinitions;  // 0x750
    GameCore::Definition::CivilizationTraitCollection m_CivilizationTraitDefinitions;  // 0x780
    GameCore::Definition::CoastalLowlandCollection m_CoastalLowlandDefinitions;  // 0x798
    GameCore::Definition::CommemorationModifiersCollection m_CommemorationModifiersDefinitions;  // 0x7c8
    GameCore::Definition::CommemorationTypeCollection m_CommemorationTypeDefinitions;  // 0x7e0
    GameCore::Definition::ComplimentModifiersCollection m_ComplimentModifiersDefinitions;  // 0x810
    GameCore::Definition::CongressAiChangeCollection m_CongressAiChangeDefinitions;  // 0x828
    GameCore::Definition::ContinentCollection m_ContinentDefinitions;  // 0x840
    GameCore::Definition::CorporationNameCollection m_CorporationNameDefinitions;  // 0x870
    GameCore::Definition::DealItemCollection m_DealItemDefinitions;  // 0x888
    GameCore::Definition::DefeatCollection m_DefeatDefinitions;  // 0x8b8
    GameCore::Definition::DeforestationEffectCollection m_DeforestationEffectDefinitions;  // 0x8e8
    GameCore::Definition::DeforestationLevelCollection m_DeforestationLevelDefinitions;  // 0x918
    GameCore::Definition::DifficultyCollection m_DifficultyDefinitions;  // 0x948
    GameCore::Definition::DiplomaticActionCollection m_DiplomaticActionDefinitions;  // 0x978
    GameCore::Definition::DiplomaticAction_XP1Collection m_DiplomaticAction_XP1Definitions;  // 0x9a8
    GameCore::Definition::DiplomaticAction_XP2Collection m_DiplomaticAction_XP2Definitions;  // 0x9d8
    GameCore::Definition::DiplomaticStartStateCollection m_DiplomaticStartStateDefinitions;  // 0xa08
    GameCore::Definition::DiplomaticStateCollection m_DiplomaticStateDefinitions;  // 0xa20
    GameCore::Definition::DiplomaticStateActionCollection m_DiplomaticStateActionDefinitions;  // 0xa50
    GameCore::Definition::DiplomaticStateTransitionCollection m_DiplomaticStateTransitionDefinitions;  // 0xa68
    GameCore::Definition::DiplomaticTriggerCollection m_DiplomaticTriggerDefinitions;  // 0xa80
    GameCore::Definition::DiplomaticTriggeredTransitionCollection m_DiplomaticTriggeredTransitionDefinitions;  // 0xab0
    GameCore::Definition::DiplomaticTriggers_RequiredStateCollection m_DiplomaticTriggers_RequiredStateDefinitions;  // 0xac8
    GameCore::Definition::DiplomaticVisibilitySourceCollection m_DiplomaticVisibilitySourceDefinitions;  // 0xae0
    GameCore::Definition::DiplomaticVisibilitySource_XP1Collection m_DiplomaticVisibilitySource_XP1Definitions;  // 0xb10
    GameCore::Definition::DiscussionCollection m_DiscussionDefinitions;  // 0xb40
    GameCore::Definition::DistrictCollection m_DistrictDefinitions;  // 0xb70
    GameCore::Definition::District_AdjacencyCollection m_District_AdjacencyDefinitions;  // 0xba0
    GameCore::Definition::District_BuildChargeProductionCollection m_District_BuildChargeProductionDefinitions;  // 0xbb8
    GameCore::Definition::District_CitizenGreatPersonPointCollection m_District_CitizenGreatPersonPointDefinitions;  // 0xbd0
    GameCore::Definition::District_CitizenYieldChangeCollection m_District_CitizenYieldChangeDefinitions;  // 0xbe8
    GameCore::Definition::District_GreatPersonPointCollection m_District_GreatPersonPointDefinitions;  // 0xc00
    GameCore::Definition::District_TradeRouteYieldCollection m_District_TradeRouteYieldDefinitions;  // 0xc18
    GameCore::Definition::District_XP2Collection m_District_XP2Definitions;  // 0xc30
    GameCore::Definition::DistrictReplaceCollection m_DistrictReplaceDefinitions;  // 0xc60
    GameCore::Definition::EmergencyAllianceCollection m_EmergencyAllianceDefinitions;  // 0xc90
    GameCore::Definition::EmergencyAlliance_XP2Collection m_EmergencyAlliance_XP2Definitions;  // 0xcc0
    GameCore::Definition::EmergencyBuffCollection m_EmergencyBuffDefinitions;  // 0xcf0
    GameCore::Definition::EmergencyGoalTextCollection m_EmergencyGoalTextDefinitions;  // 0xd08
    GameCore::Definition::EmergencyRewardCollection m_EmergencyRewardDefinitions;  // 0xd38
    GameCore::Definition::EmergencyScoreSourceCollection m_EmergencyScoreSourceDefinitions;  // 0xd50
    GameCore::Definition::EmergencyTextCollection m_EmergencyTextDefinitions;  // 0xd80
    GameCore::Definition::EraCollection m_EraDefinitions;  // 0xdb0
    GameCore::Definition::Era_XP1Collection m_Era_XP1Definitions;  // 0xde0
    GameCore::Definition::Era_XP2Collection m_Era_XP2Definitions;  // 0xe10
    GameCore::Definition::ExcludedAdjacencyCollection m_ExcludedAdjacencyDefinitions;  // 0xe40
    GameCore::Definition::ExcludedDistrictCollection m_ExcludedDistrictDefinitions;  // 0xe58
    GameCore::Definition::ExcludedGreatPersonClassCollection m_ExcludedGreatPersonClassDefinitions;  // 0xe70
    GameCore::Definition::ExclusiveAgendaCollection m_ExclusiveAgendaDefinitions;  // 0xe88
    GameCore::Definition::FavoredReligionCollection m_FavoredReligionDefinitions;  // 0xea0
    GameCore::Definition::FeatureCollection m_FeatureDefinitions;  // 0xeb8
    GameCore::Definition::Feature_AdjacentYieldCollection m_Feature_AdjacentYieldDefinitions;  // 0xee8
    GameCore::Definition::Feature_FloodplainCollection m_Feature_FloodplainDefinitions;  // 0xf00
    GameCore::Definition::Feature_RemoveCollection m_Feature_RemoveDefinitions;  // 0xf30
    GameCore::Definition::Feature_UnitMovementCollection m_Feature_UnitMovementDefinitions;  // 0xf48
    GameCore::Definition::Feature_XP2Collection m_Feature_XP2Definitions;  // 0xf78
    GameCore::Definition::Feature_YieldChangeCollection m_Feature_YieldChangeDefinitions;  // 0xfa8
    GameCore::Definition::FlavorCollection m_FlavorDefinitions;  // 0xfc0
    GameCore::Definition::GameSpeedCollection m_GameSpeedDefinitions;  // 0xff0
    GameCore::Definition::GameSpeed_DurationCollection m_GameSpeed_DurationDefinitions;  // 0x1020
    GameCore::Definition::GameSpeed_ScalingCollection m_GameSpeed_ScalingDefinitions;  // 0x1038
    GameCore::Definition::GameSpeed_TurnCollection m_GameSpeed_TurnDefinitions;  // 0x1068
    GameCore::Definition::GoodyHutCollection m_GoodyHutDefinitions;  // 0x1080
    GameCore::Definition::GoodyHutSubTypeCollection m_GoodyHutSubTypeDefinitions;  // 0x10b0
    GameCore::Definition::GoodyHutSubType_XP2Collection m_GoodyHutSubType_XP2Definitions;  // 0x10e0
    GameCore::Definition::GossipCollection m_GossipDefinitions;  // 0x1110
    GameCore::Definition::GovernmentCollection m_GovernmentDefinitions;  // 0x1140
    GameCore::Definition::Government_SlotCountCollection m_Government_SlotCountDefinitions;  // 0x1170
    GameCore::Definition::Government_XP2Collection m_Government_XP2Definitions;  // 0x1188
    GameCore::Definition::GovernmentBonusNameCollection m_GovernmentBonusNameDefinitions;  // 0x11b8
    GameCore::Definition::GovernmentSlotCollection m_GovernmentSlotDefinitions;  // 0x11e8
    GameCore::Definition::GovernmentTierCollection m_GovernmentTierDefinitions;  // 0x1218
    GameCore::Definition::GovernorCollection m_GovernorDefinitions;  // 0x1248
    GameCore::Definition::Governor_XP2Collection m_Governor_XP2Definitions;  // 0x1278
    GameCore::Definition::GovernorCannotAssignCollection m_GovernorCannotAssignDefinitions;  // 0x12a8
    GameCore::Definition::GovernorModifiersCollection m_GovernorModifiersDefinitions;  // 0x12d8
    GameCore::Definition::GovernorPromotionCollection m_GovernorPromotionDefinitions;  // 0x12f0
    GameCore::Definition::GovernorPromotionConditionCollection m_GovernorPromotionConditionDefinitions;  // 0x1320
    GameCore::Definition::GovernorPromotionModifierCollection m_GovernorPromotionModifierDefinitions;  // 0x1350
    GameCore::Definition::GovernorPromotionPrereqCollection m_GovernorPromotionPrereqDefinitions;  // 0x1368
    GameCore::Definition::GovernorPromotionSetCollection m_GovernorPromotionSetDefinitions;  // 0x1380
    GameCore::Definition::GovernorReplaceCollection m_GovernorReplaceDefinitions;  // 0x1398
    GameCore::Definition::GreatPersonClassCollection m_GreatPersonClassDefinitions;  // 0x13b0
    GameCore::Definition::GreatPersonIndividualCollection m_GreatPersonIndividualDefinitions;  // 0x13e0
    GameCore::Definition::GreatWorkCollection m_GreatWorkDefinitions;  // 0x1410
    GameCore::Definition::GreatWork_ImprovementTypeCollection m_GreatWork_ImprovementTypeDefinitions;  // 0x1440
    GameCore::Definition::GreatWork_MODECollection m_GreatWork_MODEDefinitions;  // 0x1470
    GameCore::Definition::GreatWork_ValidSubTypeCollection m_GreatWork_ValidSubTypeDefinitions;  // 0x14a0
    GameCore::Definition::GreatWork_YieldChangeCollection m_GreatWork_YieldChangeDefinitions;  // 0x14b8
    GameCore::Definition::GreatWorkModifierCollection m_GreatWorkModifierDefinitions;  // 0x14d0
    GameCore::Definition::GreatWorkObjectTypeCollection m_GreatWorkObjectTypeDefinitions;  // 0x14e8
    GameCore::Definition::GreatWorkSlotTypeCollection m_GreatWorkSlotTypeDefinitions;  // 0x1518
    GameCore::Definition::HappinessCollection m_HappinessDefinitions;  // 0x1548
    GameCore::Definition::Happiness_XP1Collection m_Happiness_XP1Definitions;  // 0x1578
    GameCore::Definition::HeroClassCollection m_HeroClassDefinitions;  // 0x15a8
    GameCore::Definition::HeroClassProgressionCollection m_HeroClassProgressionDefinitions;  // 0x15d8
    GameCore::Definition::HeroClassUnitCommandCollection m_HeroClassUnitCommandDefinitions;  // 0x15f0
    GameCore::Definition::ImprovementCollection m_ImprovementDefinitions;  // 0x1608
    GameCore::Definition::Improvement_AdjacencyCollection m_Improvement_AdjacencyDefinitions;  // 0x1638
    GameCore::Definition::Improvement_BonusYieldChangeCollection m_Improvement_BonusYieldChangeDefinitions;  // 0x1650
    GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection m_Improvement_InvalidAdjacentFeatureDefinitions;  // 0x1668
    GameCore::Definition::Improvement_MODECollection m_Improvement_MODEDefinitions;  // 0x1680
    GameCore::Definition::Improvement_TourismCollection m_Improvement_TourismDefinitions;  // 0x16b0
    GameCore::Definition::Improvement_ValidAdjacentResourceCollection m_Improvement_ValidAdjacentResourceDefinitions;  // 0x16e0
    GameCore::Definition::Improvement_ValidAdjacentTerrainCollection m_Improvement_ValidAdjacentTerrainDefinitions;  // 0x16f8
    GameCore::Definition::Improvement_ValidBuildUnitCollection m_Improvement_ValidBuildUnitDefinitions;  // 0x1710
    GameCore::Definition::Improvement_ValidFeatureCollection m_Improvement_ValidFeatureDefinitions;  // 0x1728
    GameCore::Definition::Improvement_ValidResourceCollection m_Improvement_ValidResourceDefinitions;  // 0x1740
    GameCore::Definition::Improvement_ValidTerrainCollection m_Improvement_ValidTerrainDefinitions;  // 0x1758
    GameCore::Definition::Improvement_XP2Collection m_Improvement_XP2Definitions;  // 0x1770
    GameCore::Definition::Improvement_YieldChangeCollection m_Improvement_YieldChangeDefinitions;  // 0x17a0
    GameCore::Definition::Improvement_YieldsOutsideTerritoryCollection m_Improvement_YieldsOutsideTerritoryDefinitions;  // 0x17b8
    GameCore::Definition::KindCollection m_KindDefinitions;  // 0x17e8
    GameCore::Definition::LeaderCollection m_LeaderDefinitions;  // 0x1800
    GameCore::Definition::Leader_XP2Collection m_Leader_XP2Definitions;  // 0x1830
    GameCore::Definition::LeaderTraitCollection m_LeaderTraitDefinitions;  // 0x1860
    GameCore::Definition::LoyaltyLevelCollection m_LoyaltyLevelDefinitions;  // 0x1878
    GameCore::Definition::MajorStartingUnitCollection m_MajorStartingUnitDefinitions;  // 0x18a8
    GameCore::Definition::MapCollection m_MapDefinitions;  // 0x18c0
    GameCore::Definition::Map_GreatPersonClassCollection m_Map_GreatPersonClassDefinitions;  // 0x18f0
    GameCore::Definition::Map_XP2Collection m_Map_XP2Definitions;  // 0x1908
    GameCore::Definition::MapTemperatureCollection m_MapTemperatureDefinitions;  // 0x1938
    GameCore::Definition::MinorCivBonusCollection m_MinorCivBonusDefinitions;  // 0x1968
    GameCore::Definition::MomentCollection m_MomentDefinitions;  // 0x1998
    GameCore::Definition::MomentDataTypeCollection m_MomentDataTypeDefinitions;  // 0x19c8
    GameCore::Definition::MomentIllustrationCollection m_MomentIllustrationDefinitions;  // 0x19f8
    GameCore::Definition::MomentIllustrationTypeCollection m_MomentIllustrationTypeDefinitions;  // 0x1a10
    GameCore::Definition::MonthCollection m_MonthDefinitions;  // 0x1a40
    GameCore::Definition::MutuallyExclusiveBuildingCollection m_MutuallyExclusiveBuildingDefinitions;  // 0x1a70
    GameCore::Definition::MutuallyExclusiveDistrictCollection m_MutuallyExclusiveDistrictDefinitions;  // 0x1a88
    GameCore::Definition::NamedDesertCollection m_NamedDesertDefinitions;  // 0x1aa0
    GameCore::Definition::NamedDesertCivilizationCollection m_NamedDesertCivilizationDefinitions;  // 0x1ad0
    GameCore::Definition::NamedLakeCollection m_NamedLakeDefinitions;  // 0x1ae8
    GameCore::Definition::NamedLakeCivilizationCollection m_NamedLakeCivilizationDefinitions;  // 0x1b18
    GameCore::Definition::NamedMountainCollection m_NamedMountainDefinitions;  // 0x1b30
    GameCore::Definition::NamedMountainCivilizationCollection m_NamedMountainCivilizationDefinitions;  // 0x1b60
    GameCore::Definition::NamedOceanCollection m_NamedOceanDefinitions;  // 0x1b78
    GameCore::Definition::NamedOceanCivilizationCollection m_NamedOceanCivilizationDefinitions;  // 0x1ba8
    GameCore::Definition::NamedRiverCollection m_NamedRiverDefinitions;  // 0x1bc0
    GameCore::Definition::NamedRiverCivilizationCollection m_NamedRiverCivilizationDefinitions;  // 0x1bf0
    GameCore::Definition::NamedSeaCollection m_NamedSeaDefinitions;  // 0x1c08
    GameCore::Definition::NamedSeaCivilizationCollection m_NamedSeaCivilizationDefinitions;  // 0x1c38
    GameCore::Definition::NamedVolcanoCollection m_NamedVolcanoDefinitions;  // 0x1c50
    GameCore::Definition::NamedVolcanoCivilizationCollection m_NamedVolcanoCivilizationDefinitions;  // 0x1c80
    GameCore::Definition::NodeDefinitionCollection m_NodeDefinitionDefinitions;  // 0x1c98
    GameCore::Definition::NotificationCollection m_NotificationDefinitions;  // 0x1cc8
    GameCore::Definition::ObsoletePolicyCollection m_ObsoletePolicyDefinitions;  // 0x1cf8
    GameCore::Definition::PlotEvalConditionCollection m_PlotEvalConditionDefinitions;  // 0x1d10
    GameCore::Definition::PolicyCollection m_PolicyDefinitions;  // 0x1d40
    GameCore::Definition::Policy_GovernmentExclusive_XP2Collection m_Policy_GovernmentExclusive_XP2Definitions;  // 0x1d70
    GameCore::Definition::Policy_XP1Collection m_Policy_XP1Definitions;  // 0x1d88
    GameCore::Definition::PolicyModifierCollection m_PolicyModifierDefinitions;  // 0x1db8
    GameCore::Definition::PrevailingWindCollection m_PrevailingWindDefinitions;  // 0x1dd0
    GameCore::Definition::ProjectCollection m_ProjectDefinitions;  // 0x1de8
    GameCore::Definition::Project_BuildingCostCollection m_Project_BuildingCostDefinitions;  // 0x1e18
    GameCore::Definition::Project_GreatPersonPointCollection m_Project_GreatPersonPointDefinitions;  // 0x1e30
    GameCore::Definition::Project_MODECollection m_Project_MODEDefinitions;  // 0x1e48
    GameCore::Definition::Project_ResourceCostCollection m_Project_ResourceCostDefinitions;  // 0x1e78
    GameCore::Definition::Project_XP1Collection m_Project_XP1Definitions;  // 0x1e90
    GameCore::Definition::Project_XP2Collection m_Project_XP2Definitions;  // 0x1ec0
    GameCore::Definition::Project_YieldConversionCollection m_Project_YieldConversionDefinitions;  // 0x1ef0
    GameCore::Definition::ProjectPrereqCollection m_ProjectPrereqDefinitions;  // 0x1f08
    GameCore::Definition::ProposalBlockerCollection m_ProposalBlockerDefinitions;  // 0x1f20
    GameCore::Definition::ProposalTypeCollection m_ProposalTypeDefinitions;  // 0x1f50
    GameCore::Definition::PseudoYieldCollection m_PseudoYieldDefinitions;  // 0x1f80
    GameCore::Definition::QuestCollection m_QuestDefinitions;  // 0x1fb0
    GameCore::Definition::RandomAgendaCollection m_RandomAgendaDefinitions;  // 0x1fe0
    GameCore::Definition::RandomAgenda_XP2Collection m_RandomAgenda_XP2Definitions;  // 0x2010
    GameCore::Definition::RandomAgendaCivicTagCollection m_RandomAgendaCivicTagDefinitions;  // 0x2040
    GameCore::Definition::RandomAgendaEraTagCollection m_RandomAgendaEraTagDefinitions;  // 0x2058
    GameCore::Definition::RandomAgendaForCivicCollection m_RandomAgendaForCivicDefinitions;  // 0x2070
    GameCore::Definition::RandomAgendaInEraCollection m_RandomAgendaInEraDefinitions;  // 0x20a0
    GameCore::Definition::RandomEventCollection m_RandomEventDefinitions;  // 0x20d0
    GameCore::Definition::RandomEvent_DamageCollection m_RandomEvent_DamageDefinitions;  // 0x2100
    GameCore::Definition::RandomEvent_DamagedUnitCollection m_RandomEvent_DamagedUnitDefinitions;  // 0x2118
    GameCore::Definition::RandomEvent_FeatureCollection m_RandomEvent_FeatureDefinitions;  // 0x2130
    GameCore::Definition::RandomEvent_FrequencyCollection m_RandomEvent_FrequencyDefinitions;  // 0x2148
    GameCore::Definition::RandomEvent_ImprovementPlacementCollection m_RandomEvent_ImprovementPlacementDefinitions;  // 0x2160
    GameCore::Definition::RandomEvent_NotificationCollection m_RandomEvent_NotificationDefinitions;  // 0x2178
    GameCore::Definition::RandomEvent_PillagedBuildingCollection m_RandomEvent_PillagedBuildingDefinitions;  // 0x2190
    GameCore::Definition::RandomEvent_PillagedDistrictCollection m_RandomEvent_PillagedDistrictDefinitions;  // 0x21a8
    GameCore::Definition::RandomEvent_PillagedImprovementCollection m_RandomEvent_PillagedImprovementDefinitions;  // 0x21c0
    GameCore::Definition::RandomEvent_TerrainCollection m_RandomEvent_TerrainDefinitions;  // 0x21d8
    GameCore::Definition::RandomEvent_YieldCollection m_RandomEvent_YieldDefinitions;  // 0x21f0
    GameCore::Definition::RealismSettingCollection m_RealismSettingDefinitions;  // 0x2208
    GameCore::Definition::ReligionCollection m_ReligionDefinitions;  // 0x2238
    GameCore::Definition::ResolutionCollection m_ResolutionDefinitions;  // 0x2268
    GameCore::Definition::ResolutionEffectCollection m_ResolutionEffectDefinitions;  // 0x2298
    GameCore::Definition::ResourceCollection m_ResourceDefinitions;  // 0x22b0
    GameCore::Definition::Resource_ConditionCollection m_Resource_ConditionDefinitions;  // 0x22e0
    GameCore::Definition::Resource_ConsumptionCollection m_Resource_ConsumptionDefinitions;  // 0x2310
    GameCore::Definition::Resource_DistributionCollection m_Resource_DistributionDefinitions;  // 0x2340
    GameCore::Definition::Resource_HarvestCollection m_Resource_HarvestDefinitions;  // 0x2358
    GameCore::Definition::Resource_SeaLuxuryCollection m_Resource_SeaLuxuryDefinitions;  // 0x2370
    GameCore::Definition::Resource_SeaStrategicCollection m_Resource_SeaStrategicDefinitions;  // 0x2388
    GameCore::Definition::Resource_TradeRouteYieldCollection m_Resource_TradeRouteYieldDefinitions;  // 0x23a0
    GameCore::Definition::Resource_ValidFeatureCollection m_Resource_ValidFeatureDefinitions;  // 0x23b8
    GameCore::Definition::Resource_YieldChangeCollection m_Resource_YieldChangeDefinitions;  // 0x23d0
    GameCore::Definition::ResourceCorporationCollection m_ResourceCorporationDefinitions;  // 0x23e8
    GameCore::Definition::ResourceIndustryCollection m_ResourceIndustryDefinitions;  // 0x2418
    GameCore::Definition::RouteCollection m_RouteDefinitions;  // 0x2448
    GameCore::Definition::Route_ResourceCostCollection m_Route_ResourceCostDefinitions;  // 0x2478
    GameCore::Definition::Route_ValidBuildUnitCollection m_Route_ValidBuildUnitDefinitions;  // 0x2490
    GameCore::Definition::Route_XP2Collection m_Route_XP2Definitions;  // 0x24a8
    GameCore::Definition::SavingTypeCollection m_SavingTypeDefinitions;  // 0x24d8
    GameCore::Definition::ScenarioSpecificCommandCollection m_ScenarioSpecificCommandDefinitions;  // 0x2508
    GameCore::Definition::ScoringCategoryCollection m_ScoringCategoryDefinitions;  // 0x2520
    GameCore::Definition::ScoringLineItemCollection m_ScoringLineItemDefinitions;  // 0x2550
    GameCore::Definition::SeasonCollection m_SeasonDefinitions;  // 0x2580
    GameCore::Definition::SecretSocietyCollection m_SecretSocietyDefinitions;  // 0x25b0
    GameCore::Definition::SettlementPreferenceCollection m_SettlementPreferenceDefinitions;  // 0x25e0
    GameCore::Definition::StartBiasFeatureCollection m_StartBiasFeatureDefinitions;  // 0x2610
    GameCore::Definition::StartBiasResourceCollection m_StartBiasResourceDefinitions;  // 0x2628
    GameCore::Definition::StartBiasRiverCollection m_StartBiasRiverDefinitions;  // 0x2640
    GameCore::Definition::StartBiasTerrainCollection m_StartBiasTerrainDefinitions;  // 0x2670
    GameCore::Definition::StartEraCollection m_StartEraDefinitions;  // 0x2688
    GameCore::Definition::StartEra_XP2Collection m_StartEra_XP2Definitions;  // 0x26b8
    GameCore::Definition::StartingBoostedCivicCollection m_StartingBoostedCivicDefinitions;  // 0x26e8
    GameCore::Definition::StartingBoostedTechnologyCollection m_StartingBoostedTechnologyDefinitions;  // 0x2700
    GameCore::Definition::StartingBuildingCollection m_StartingBuildingDefinitions;  // 0x2718
    GameCore::Definition::StartingCivicCollection m_StartingCivicDefinitions;  // 0x2730
    GameCore::Definition::StartingGovernmentCollection m_StartingGovernmentDefinitions;  // 0x2748
    GameCore::Definition::StrategyCollection m_StrategyDefinitions;  // 0x2760
    GameCore::Definition::Strategy_PriorityCollection m_Strategy_PriorityDefinitions;  // 0x2790
    GameCore::Definition::Strategy_YieldPriorityCollection m_Strategy_YieldPriorityDefinitions;  // 0x27a8
    GameCore::Definition::StrategyConditionCollection m_StrategyConditionDefinitions;  // 0x27c0
    GameCore::Definition::TargetTypeCollection m_TargetTypeDefinitions;  // 0x27d8
    GameCore::Definition::TechnologyCollection m_TechnologyDefinitions;  // 0x2808
    GameCore::Definition::Technology_XP2Collection m_Technology_XP2Definitions;  // 0x2838
    GameCore::Definition::TechnologyPrereqCollection m_TechnologyPrereqDefinitions;  // 0x2868
    GameCore::Definition::TechnologyRandomCostCollection m_TechnologyRandomCostDefinitions;  // 0x2880
    GameCore::Definition::TerrainCollection m_TerrainDefinitions;  // 0x2898
    GameCore::Definition::Terrain_YieldChangeCollection m_Terrain_YieldChangeDefinitions;  // 0x28c8
    GameCore::Definition::TerrainClassCollection m_TerrainClassDefinitions;  // 0x28e0
    GameCore::Definition::TraitCollection m_TraitDefinitions;  // 0x2910
    GameCore::Definition::TraitModifierCollection m_TraitModifierDefinitions;  // 0x2940
    GameCore::Definition::TriggeredBehaviorTreeCollection m_TriggeredBehaviorTreeDefinitions;  // 0x2958
    GameCore::Definition::TurnPhaseCollection m_TurnPhaseDefinitions;  // 0x2988
    GameCore::Definition::TurnSegmentCollection m_TurnSegmentDefinitions;  // 0x29a0
    GameCore::Definition::TurnTimerCollection m_TurnTimerDefinitions;  // 0x29d0
    GameCore::Definition::TypeCollection m_TypeDefinitions;  // 0x2a00
    GameCore::Definition::UnitCollection m_UnitDefinitions;  // 0x2a30
    GameCore::Definition::Unit_BuildingPrereqCollection m_Unit_BuildingPrereqDefinitions;  // 0x2a60
    GameCore::Definition::Unit_MODECollection m_Unit_MODEDefinitions;  // 0x2a78
    GameCore::Definition::Unit_RebellionTagCollection m_Unit_RebellionTagDefinitions;  // 0x2aa8
    GameCore::Definition::Unit_RockbandResult_XP2Collection m_Unit_RockbandResult_XP2Definitions;  // 0x2ac0
    GameCore::Definition::Unit_XP2Collection m_Unit_XP2Definitions;  // 0x2af0
    GameCore::Definition::UnitAbilityCollection m_UnitAbilityDefinitions;  // 0x2b20
    GameCore::Definition::UnitAbilityModifierCollection m_UnitAbilityModifierDefinitions;  // 0x2b50
    GameCore::Definition::UnitAiInfoCollection m_UnitAiInfoDefinitions;  // 0x2b68
    GameCore::Definition::UnitAiTypeCollection m_UnitAiTypeDefinitions;  // 0x2b80
    GameCore::Definition::UnitCaptureCollection m_UnitCaptureDefinitions;  // 0x2bb0
    GameCore::Definition::UnitCommandCollection m_UnitCommandDefinitions;  // 0x2bc8
    GameCore::Definition::UnitOperationCollection m_UnitOperationDefinitions;  // 0x2bf8
    GameCore::Definition::UnitOperation_XP2Collection m_UnitOperation_XP2Definitions;  // 0x2c28
    GameCore::Definition::UnitPromotionCollection m_UnitPromotionDefinitions;  // 0x2c58
    GameCore::Definition::UnitPromotionClassCollection m_UnitPromotionClassDefinitions;  // 0x2c88
    GameCore::Definition::UnitPromotionPrereqCollection m_UnitPromotionPrereqDefinitions;  // 0x2cb8
    GameCore::Definition::UnitReplaceCollection m_UnitReplaceDefinitions;  // 0x2cd0
    GameCore::Definition::UnitRetreat_XP1Collection m_UnitRetreat_XP1Definitions;  // 0x2d00
    GameCore::Definition::UnitUpgradeCollection m_UnitUpgradeDefinitions;  // 0x2d18
    GameCore::Definition::VictoryCollection m_VictoryDefinitions;  // 0x2d30
    GameCore::Definition::VisibilityCollection m_VisibilityDefinitions;  // 0x2d60
    GameCore::Definition::Visibility_XP2Collection m_Visibility_XP2Definitions;  // 0x2d90
    GameCore::Definition::VotingBlockerCollection m_VotingBlockerDefinitions;  // 0x2dc0
    GameCore::Definition::WarCollection m_WarDefinitions;  // 0x2df0
    GameCore::Definition::WMDCollection m_WMDDefinitions;  // 0x2e20
    GameCore::Definition::YieldCollection m_YieldDefinitions;  // 0x2e50
};

} // namespace GameCore::Definition
