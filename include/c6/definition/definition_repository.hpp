#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Repository
namespace GameCore::Definition {
class Repository {
public:
    // XP2 declaration 0x220a250
    Repository();
    // XP2 declaration 0x220b180
    ~Repository();
    // XP2 declaration 0x220c0b0
    void Initialize(Database::IDatabaseConnection1 * db);
    // XP2 declaration 0x2212110
    const GameCore::Definition::Adjacency_YieldChangeCollection & GetAdjacency_YieldChangeDefinitions() const;
    // XP2 declaration 0x2212120
    const GameCore::Definition::Adjacent_AppealYieldChangeCollection & GetAdjacent_AppealYieldChangeDefinitions() const;
    // XP2 declaration 0x2212130
    const GameCore::Definition::AgendaCollection & GetAgendaDefinitions() const;
    // XP2 declaration 0x2212140
    const GameCore::Definition::AgendaPreferredLeaderCollection & GetAgendaPreferredLeaderDefinitions() const;
    // XP2 declaration 0x2212150
    const GameCore::Definition::AgendaTagCollection & GetAgendaTagDefinitions() const;
    // XP2 declaration 0x2212160
    const GameCore::Definition::AgendaTraitCollection & GetAgendaTraitDefinitions() const;
    // XP2 declaration 0x2212170
    const GameCore::Definition::AiBuildSpecializationCollection & GetAiBuildSpecializationDefinitions() const;
    // XP2 declaration 0x2212180
    const GameCore::Definition::AiEventCollection & GetAiEventDefinitions() const;
    // XP2 declaration 0x2212190
    const GameCore::Definition::AiListCollection & GetAiListDefinitions() const;
    // XP2 declaration 0x22121a0
    const GameCore::Definition::AiOperationTypeCollection & GetAiOperationTypeDefinitions() const;
    // XP2 declaration 0x22121b0
    const GameCore::Definition::AiScoutUseCollection & GetAiScoutUseDefinitions() const;
    // XP2 declaration 0x22121c0
    const GameCore::Definition::AllianceCollection & GetAllianceDefinitions() const;
    // XP2 declaration 0x22121d0
    const GameCore::Definition::AllianceEffectCollection & GetAllianceEffectDefinitions() const;
    // XP2 declaration 0x22121e0
    const GameCore::Definition::AllowedMoveCollection & GetAllowedMoveDefinitions() const;
    // XP2 declaration 0x22121f0
    const GameCore::Definition::AppealHousingChangeCollection & GetAppealHousingChangeDefinitions() const;
    // XP2 declaration 0x2212200
    const GameCore::Definition::BarbarianAttackForceCollection & GetBarbarianAttackForceDefinitions() const;
    // XP2 declaration 0x2212210
    const GameCore::Definition::BarbarianTribeCollection & GetBarbarianTribeDefinitions() const;
    // XP2 declaration 0x2212220
    const GameCore::Definition::BarbarianTribe_ExtraUnitCollection & GetBarbarianTribe_ExtraUnitDefinitions() const;
    // XP2 declaration 0x2212230
    const GameCore::Definition::BarbarianTribe_MapConditionCollection & GetBarbarianTribe_MapConditionDefinitions() const;
    // XP2 declaration 0x2212240
    const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & GetBarbarianTribe_MapConditionSetDefinitions() const;
    // XP2 declaration 0x2212250
    const GameCore::Definition::BarbarianTribe_UnitConditionCollection & GetBarbarianTribe_UnitConditionDefinitions() const;
    // XP2 declaration 0x2212260
    const GameCore::Definition::BarbarianTribeForceCollection & GetBarbarianTribeForceDefinitions() const;
    // XP2 declaration 0x2212270
    const GameCore::Definition::BarbarianTribeNameCollection & GetBarbarianTribeNameDefinitions() const;
    // XP2 declaration 0x2212280
    const GameCore::Definition::BehaviorTreeCollection & GetBehaviorTreeDefinitions() const;
    // XP2 declaration 0x2212290
    const GameCore::Definition::BeliefCollection & GetBeliefDefinitions() const;
    // XP2 declaration 0x22122a0
    const GameCore::Definition::BeliefClassCollection & GetBeliefClassDefinitions() const;
    // XP2 declaration 0x22122b0
    const GameCore::Definition::BonusMinorStartingUnitCollection & GetBonusMinorStartingUnitDefinitions() const;
    // XP2 declaration 0x22122c0
    const GameCore::Definition::BoostCollection & GetBoostDefinitions() const;
    // XP2 declaration 0x22122d0
    const GameCore::Definition::BoostHandlerCollection & GetBoostHandlerDefinitions() const;
    // XP2 declaration 0x22122e0
    const GameCore::Definition::BoostNameCollection & GetBoostNameDefinitions() const;
    // XP2 declaration 0x22122f0
    const GameCore::Definition::BuildingCollection & GetBuildingDefinitions() const;
    // XP2 declaration 0x2212300
    const GameCore::Definition::Building_BuildChargeProductionCollection & GetBuilding_BuildChargeProductionDefinitions() const;
    // XP2 declaration 0x2212310
    const GameCore::Definition::Building_CitizenYieldChangeCollection & GetBuilding_CitizenYieldChangeDefinitions() const;
    // XP2 declaration 0x2212320
    const GameCore::Definition::Building_GreatPersonPointCollection & GetBuilding_GreatPersonPointDefinitions() const;
    // XP2 declaration 0x2212330
    const GameCore::Definition::Building_GreatWorkCollection & GetBuilding_GreatWorkDefinitions() const;
    // XP2 declaration 0x2212340
    const GameCore::Definition::Building_ResourceCostCollection & GetBuilding_ResourceCostDefinitions() const;
    // XP2 declaration 0x2212350
    const GameCore::Definition::Building_TourismBomb_XP2Collection & GetBuilding_TourismBomb_XP2Definitions() const;
    // XP2 declaration 0x2212360
    const GameCore::Definition::Building_XP2Collection & GetBuilding_XP2Definitions() const;
    // XP2 declaration 0x2212370
    const GameCore::Definition::Building_YieldChangeCollection & GetBuilding_YieldChangeDefinitions() const;
    // XP2 declaration 0x2212380
    const GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & GetBuilding_YieldChangeBonusWithPowerDefinitions() const;
    // XP2 declaration 0x2212390
    const GameCore::Definition::Building_YieldDistrictCopyCollection & GetBuilding_YieldDistrictCopyDefinitions() const;
    // XP2 declaration 0x22123a0
    const GameCore::Definition::Building_YieldPerEraCollection & GetBuilding_YieldPerEraDefinitions() const;
    // XP2 declaration 0x22123b0
    const GameCore::Definition::BuildingConditionCollection & GetBuildingConditionDefinitions() const;
    // XP2 declaration 0x22123c0
    const GameCore::Definition::BuildingPrereqCollection & GetBuildingPrereqDefinitions() const;
    // XP2 declaration 0x22123d0
    const GameCore::Definition::BuildingReplaceCollection & GetBuildingReplaceDefinitions() const;
    // XP2 declaration 0x22123e0
    const GameCore::Definition::CalendarCollection & GetCalendarDefinitions() const;
    // XP2 declaration 0x22123f0
    const GameCore::Definition::CityEventCollection & GetCityEventDefinitions() const;
    // XP2 declaration 0x2212400
    const GameCore::Definition::CityNameCollection & GetCityNameDefinitions() const;
    // XP2 declaration 0x2212410
    const GameCore::Definition::CivicCollection & GetCivicDefinitions() const;
    // XP2 declaration 0x2212420
    const GameCore::Definition::Civic_XP2Collection & GetCivic_XP2Definitions() const;
    // XP2 declaration 0x2212430
    const GameCore::Definition::CivicPrereqCollection & GetCivicPrereqDefinitions() const;
    // XP2 declaration 0x2212440
    const GameCore::Definition::CivicRandomCostCollection & GetCivicRandomCostDefinitions() const;
    // XP2 declaration 0x2212450
    const GameCore::Definition::CivilizationCollection & GetCivilizationDefinitions() const;
    // XP2 declaration 0x2212460
    const GameCore::Definition::CivilizationCitizenNameCollection & GetCivilizationCitizenNameDefinitions() const;
    // XP2 declaration 0x2212470
    const GameCore::Definition::CivilizationLeaderCollection & GetCivilizationLeaderDefinitions() const;
    // XP2 declaration 0x2212480
    const GameCore::Definition::CivilizationLevelCollection & GetCivilizationLevelDefinitions() const;
    // XP2 declaration 0x2212490
    const GameCore::Definition::CivilizationTraitCollection & GetCivilizationTraitDefinitions() const;
    // XP2 declaration 0x22124a0
    const GameCore::Definition::CoastalLowlandCollection & GetCoastalLowlandDefinitions() const;
    // XP2 declaration 0x22124b0
    const GameCore::Definition::CommemorationModifiersCollection & GetCommemorationModifiersDefinitions() const;
    // XP2 declaration 0x22124c0
    const GameCore::Definition::CommemorationTypeCollection & GetCommemorationTypeDefinitions() const;
    // XP2 declaration 0x22124d0
    const GameCore::Definition::ComplimentModifiersCollection & GetComplimentModifiersDefinitions() const;
    // XP2 declaration 0x22124e0
    const GameCore::Definition::CongressAiChangeCollection & GetCongressAiChangeDefinitions() const;
    // XP2 declaration 0x22124f0
    const GameCore::Definition::ContinentCollection & GetContinentDefinitions() const;
    // XP2 declaration 0x2212500
    const GameCore::Definition::CorporationNameCollection & GetCorporationNameDefinitions() const;
    // XP2 declaration 0x2212510
    const GameCore::Definition::DealItemCollection & GetDealItemDefinitions() const;
    // XP2 declaration 0x2212520
    const GameCore::Definition::DefeatCollection & GetDefeatDefinitions() const;
    // XP2 declaration 0x2212530
    const GameCore::Definition::DeforestationEffectCollection & GetDeforestationEffectDefinitions() const;
    // XP2 declaration 0x2212540
    const GameCore::Definition::DeforestationLevelCollection & GetDeforestationLevelDefinitions() const;
    // XP2 declaration 0x2212550
    const GameCore::Definition::DifficultyCollection & GetDifficultyDefinitions() const;
    // XP2 declaration 0x2212560
    const GameCore::Definition::DiplomaticActionCollection & GetDiplomaticActionDefinitions() const;
    // XP2 declaration 0x2212570
    const GameCore::Definition::DiplomaticAction_XP1Collection & GetDiplomaticAction_XP1Definitions() const;
    // XP2 declaration 0x2212580
    const GameCore::Definition::DiplomaticAction_XP2Collection & GetDiplomaticAction_XP2Definitions() const;
    // XP2 declaration 0x2212590
    const GameCore::Definition::DiplomaticStartStateCollection & GetDiplomaticStartStateDefinitions() const;
    // XP2 declaration 0x22125a0
    const GameCore::Definition::DiplomaticStateCollection & GetDiplomaticStateDefinitions() const;
    // XP2 declaration 0x22125b0
    const GameCore::Definition::DiplomaticStateActionCollection & GetDiplomaticStateActionDefinitions() const;
    // XP2 declaration 0x22125c0
    const GameCore::Definition::DiplomaticStateTransitionCollection & GetDiplomaticStateTransitionDefinitions() const;
    // XP2 declaration 0x22125d0
    const GameCore::Definition::DiplomaticTriggerCollection & GetDiplomaticTriggerDefinitions() const;
    // XP2 declaration 0x22125e0
    const GameCore::Definition::DiplomaticTriggeredTransitionCollection & GetDiplomaticTriggeredTransitionDefinitions() const;
    // XP2 declaration 0x22125f0
    const GameCore::Definition::DiplomaticTriggers_RequiredStateCollection & GetDiplomaticTriggers_RequiredStateDefinitions() const;
    // XP2 declaration 0x2212600
    const GameCore::Definition::DiplomaticVisibilitySourceCollection & GetDiplomaticVisibilitySourceDefinitions() const;
    // XP2 declaration 0x2212610
    const GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & GetDiplomaticVisibilitySource_XP1Definitions() const;
    // XP2 declaration 0x2212620
    const GameCore::Definition::DiscussionCollection & GetDiscussionDefinitions() const;
    // XP2 declaration 0x2212630
    const GameCore::Definition::DistrictCollection & GetDistrictDefinitions() const;
    // XP2 declaration 0x2212640
    const GameCore::Definition::District_AdjacencyCollection & GetDistrict_AdjacencyDefinitions() const;
    // XP2 declaration 0x2212650
    const GameCore::Definition::District_BuildChargeProductionCollection & GetDistrict_BuildChargeProductionDefinitions() const;
    // XP2 declaration 0x2212660
    const GameCore::Definition::District_CitizenGreatPersonPointCollection & GetDistrict_CitizenGreatPersonPointDefinitions() const;
    // XP2 declaration 0x2212670
    const GameCore::Definition::District_CitizenYieldChangeCollection & GetDistrict_CitizenYieldChangeDefinitions() const;
    // XP2 declaration 0x2212680
    const GameCore::Definition::District_GreatPersonPointCollection & GetDistrict_GreatPersonPointDefinitions() const;
    // XP2 declaration 0x2212690
    const GameCore::Definition::District_TradeRouteYieldCollection & GetDistrict_TradeRouteYieldDefinitions() const;
    // XP2 declaration 0x22126a0
    const GameCore::Definition::District_XP2Collection & GetDistrict_XP2Definitions() const;
    // XP2 declaration 0x22126b0
    const GameCore::Definition::DistrictReplaceCollection & GetDistrictReplaceDefinitions() const;
    // XP2 declaration 0x22126c0
    const GameCore::Definition::EmergencyAllianceCollection & GetEmergencyAllianceDefinitions() const;
    // XP2 declaration 0x22126d0
    const GameCore::Definition::EmergencyAlliance_XP2Collection & GetEmergencyAlliance_XP2Definitions() const;
    // XP2 declaration 0x22126e0
    const GameCore::Definition::EmergencyBuffCollection & GetEmergencyBuffDefinitions() const;
    // XP2 declaration 0x22126f0
    const GameCore::Definition::EmergencyGoalTextCollection & GetEmergencyGoalTextDefinitions() const;
    // XP2 declaration 0x2212700
    const GameCore::Definition::EmergencyRewardCollection & GetEmergencyRewardDefinitions() const;
    // XP2 declaration 0x2212710
    const GameCore::Definition::EmergencyScoreSourceCollection & GetEmergencyScoreSourceDefinitions() const;
    // XP2 declaration 0x2212720
    const GameCore::Definition::EmergencyTextCollection & GetEmergencyTextDefinitions() const;
    // XP2 declaration 0x2212730
    const GameCore::Definition::EraCollection & GetEraDefinitions() const;
    // XP2 declaration 0x2212740
    const GameCore::Definition::Era_XP1Collection & GetEra_XP1Definitions() const;
    // XP2 declaration 0x2212750
    const GameCore::Definition::Era_XP2Collection & GetEra_XP2Definitions() const;
    // XP2 declaration 0x2212760
    const GameCore::Definition::ExcludedAdjacencyCollection & GetExcludedAdjacencyDefinitions() const;
    // XP2 declaration 0x2212770
    const GameCore::Definition::ExcludedDistrictCollection & GetExcludedDistrictDefinitions() const;
    // XP2 declaration 0x2212780
    const GameCore::Definition::ExcludedGreatPersonClassCollection & GetExcludedGreatPersonClassDefinitions() const;
    // XP2 declaration 0x2212790
    const GameCore::Definition::ExclusiveAgendaCollection & GetExclusiveAgendaDefinitions() const;
    // XP2 declaration 0x22127a0
    const GameCore::Definition::FavoredReligionCollection & GetFavoredReligionDefinitions() const;
    // XP2 declaration 0x22127b0
    const GameCore::Definition::FeatureCollection & GetFeatureDefinitions() const;
    // XP2 declaration 0x22127c0
    const GameCore::Definition::Feature_AdjacentYieldCollection & GetFeature_AdjacentYieldDefinitions() const;
    // XP2 declaration 0x22127d0
    const GameCore::Definition::Feature_FloodplainCollection & GetFeature_FloodplainDefinitions() const;
    // XP2 declaration 0x22127e0
    const GameCore::Definition::Feature_RemoveCollection & GetFeature_RemoveDefinitions() const;
    // XP2 declaration 0x22127f0
    const GameCore::Definition::Feature_UnitMovementCollection & GetFeature_UnitMovementDefinitions() const;
    // XP2 declaration 0x2212800
    const GameCore::Definition::Feature_XP2Collection & GetFeature_XP2Definitions() const;
    // XP2 declaration 0x2212810
    const GameCore::Definition::Feature_YieldChangeCollection & GetFeature_YieldChangeDefinitions() const;
    // XP2 declaration 0x2212820
    const GameCore::Definition::FlavorCollection & GetFlavorDefinitions() const;
    // XP2 declaration 0x2212830
    const GameCore::Definition::GameSpeedCollection & GetGameSpeedDefinitions() const;
    // XP2 declaration 0x2212840
    const GameCore::Definition::GameSpeed_DurationCollection & GetGameSpeed_DurationDefinitions() const;
    // XP2 declaration 0x2212850
    const GameCore::Definition::GameSpeed_ScalingCollection & GetGameSpeed_ScalingDefinitions() const;
    // XP2 declaration 0x2212860
    const GameCore::Definition::GameSpeed_TurnCollection & GetGameSpeed_TurnDefinitions() const;
    // XP2 declaration 0x2212870
    const GameCore::Definition::GoodyHutCollection & GetGoodyHutDefinitions() const;
    // XP2 declaration 0x2212880
    const GameCore::Definition::GoodyHutSubTypeCollection & GetGoodyHutSubTypeDefinitions() const;
    // XP2 declaration 0x2212890
    const GameCore::Definition::GoodyHutSubType_XP2Collection & GetGoodyHutSubType_XP2Definitions() const;
    // XP2 declaration 0x22128a0
    const GameCore::Definition::GossipCollection & GetGossipDefinitions() const;
    // XP2 declaration 0x22128b0
    const GameCore::Definition::GovernmentCollection & GetGovernmentDefinitions() const;
    // XP2 declaration 0x22128c0
    const GameCore::Definition::Government_SlotCountCollection & GetGovernment_SlotCountDefinitions() const;
    // XP2 declaration 0x22128d0
    const GameCore::Definition::Government_XP2Collection & GetGovernment_XP2Definitions() const;
    // XP2 declaration 0x22128e0
    const GameCore::Definition::GovernmentBonusNameCollection & GetGovernmentBonusNameDefinitions() const;
    // XP2 declaration 0x22128f0
    const GameCore::Definition::GovernmentSlotCollection & GetGovernmentSlotDefinitions() const;
    // XP2 declaration 0x2212900
    const GameCore::Definition::GovernmentTierCollection & GetGovernmentTierDefinitions() const;
    // XP2 declaration 0x2212910
    const GameCore::Definition::GovernorCollection & GetGovernorDefinitions() const;
    // XP2 declaration 0x2212920
    const GameCore::Definition::Governor_XP2Collection & GetGovernor_XP2Definitions() const;
    // XP2 declaration 0x2212930
    const GameCore::Definition::GovernorCannotAssignCollection & GetGovernorCannotAssignDefinitions() const;
    // XP2 declaration 0x2212940
    const GameCore::Definition::GovernorModifiersCollection & GetGovernorModifiersDefinitions() const;
    // XP2 declaration 0x2212950
    const GameCore::Definition::GovernorPromotionCollection & GetGovernorPromotionDefinitions() const;
    // XP2 declaration 0x2212960
    const GameCore::Definition::GovernorPromotionConditionCollection & GetGovernorPromotionConditionDefinitions() const;
    // XP2 declaration 0x2212970
    const GameCore::Definition::GovernorPromotionModifierCollection & GetGovernorPromotionModifierDefinitions() const;
    // XP2 declaration 0x2212980
    const GameCore::Definition::GovernorPromotionPrereqCollection & GetGovernorPromotionPrereqDefinitions() const;
    // XP2 declaration 0x2212990
    const GameCore::Definition::GovernorPromotionSetCollection & GetGovernorPromotionSetDefinitions() const;
    // XP2 declaration 0x22129a0
    const GameCore::Definition::GovernorReplaceCollection & GetGovernorReplaceDefinitions() const;
    // XP2 declaration 0x22129b0
    const GameCore::Definition::GreatPersonClassCollection & GetGreatPersonClassDefinitions() const;
    // XP2 declaration 0x22129c0
    const GameCore::Definition::GreatPersonIndividualCollection & GetGreatPersonIndividualDefinitions() const;
    // XP2 declaration 0x22129d0
    const GameCore::Definition::GreatWorkCollection & GetGreatWorkDefinitions() const;
    // XP2 declaration 0x22129e0
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & GetGreatWork_ImprovementTypeDefinitions() const;
    // XP2 declaration 0x22129f0
    const GameCore::Definition::GreatWork_MODECollection & GetGreatWork_MODEDefinitions() const;
    // XP2 declaration 0x2212a00
    const GameCore::Definition::GreatWork_ValidSubTypeCollection & GetGreatWork_ValidSubTypeDefinitions() const;
    // XP2 declaration 0x2212a10
    const GameCore::Definition::GreatWork_YieldChangeCollection & GetGreatWork_YieldChangeDefinitions() const;
    // XP2 declaration 0x2212a20
    const GameCore::Definition::GreatWorkModifierCollection & GetGreatWorkModifierDefinitions() const;
    // XP2 declaration 0x2212a30
    const GameCore::Definition::GreatWorkObjectTypeCollection & GetGreatWorkObjectTypeDefinitions() const;
    // XP2 declaration 0x2212a40
    const GameCore::Definition::GreatWorkSlotTypeCollection & GetGreatWorkSlotTypeDefinitions() const;
    // XP2 declaration 0x2212a50
    const GameCore::Definition::HappinessCollection & GetHappinessDefinitions() const;
    // XP2 declaration 0x2212a60
    const GameCore::Definition::Happiness_XP1Collection & GetHappiness_XP1Definitions() const;
    // XP2 declaration 0x2212a70
    const GameCore::Definition::HeroClassCollection & GetHeroClassDefinitions() const;
    // XP2 declaration 0x2212a80
    const GameCore::Definition::HeroClassProgressionCollection & GetHeroClassProgressionDefinitions() const;
    // XP2 declaration 0x2212a90
    const GameCore::Definition::HeroClassUnitCommandCollection & GetHeroClassUnitCommandDefinitions() const;
    // XP2 declaration 0x2212aa0
    const GameCore::Definition::ImprovementCollection & GetImprovementDefinitions() const;
    // XP2 declaration 0x2212ab0
    const GameCore::Definition::Improvement_AdjacencyCollection & GetImprovement_AdjacencyDefinitions() const;
    // XP2 declaration 0x2212ac0
    const GameCore::Definition::Improvement_BonusYieldChangeCollection & GetImprovement_BonusYieldChangeDefinitions() const;
    // XP2 declaration 0x2212ad0
    const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & GetImprovement_InvalidAdjacentFeatureDefinitions() const;
    // XP2 declaration 0x2212ae0
    const GameCore::Definition::Improvement_MODECollection & GetImprovement_MODEDefinitions() const;
    // XP2 declaration 0x2212af0
    const GameCore::Definition::Improvement_TourismCollection & GetImprovement_TourismDefinitions() const;
    // XP2 declaration 0x2212b00
    const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & GetImprovement_ValidAdjacentResourceDefinitions() const;
    // XP2 declaration 0x2212b10
    const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & GetImprovement_ValidAdjacentTerrainDefinitions() const;
    // XP2 declaration 0x2212b20
    const GameCore::Definition::Improvement_ValidBuildUnitCollection & GetImprovement_ValidBuildUnitDefinitions() const;
    // XP2 declaration 0x2212b30
    const GameCore::Definition::Improvement_ValidFeatureCollection & GetImprovement_ValidFeatureDefinitions() const;
    // XP2 declaration 0x2212b40
    const GameCore::Definition::Improvement_ValidResourceCollection & GetImprovement_ValidResourceDefinitions() const;
    // XP2 declaration 0x2212b50
    const GameCore::Definition::Improvement_ValidTerrainCollection & GetImprovement_ValidTerrainDefinitions() const;
    // XP2 declaration 0x2212b60
    const GameCore::Definition::Improvement_XP2Collection & GetImprovement_XP2Definitions() const;
    // XP2 declaration 0x2212b70
    const GameCore::Definition::Improvement_YieldChangeCollection & GetImprovement_YieldChangeDefinitions() const;
    // XP2 declaration 0x2212b80
    const GameCore::Definition::Improvement_YieldsOutsideTerritoryCollection & GetImprovement_YieldsOutsideTerritoryDefinitions() const;
    // XP2 declaration 0x2212b90
    const GameCore::Definition::KindCollection & GetKindDefinitions() const;
    // XP2 declaration 0x2212ba0
    const GameCore::Definition::LeaderCollection & GetLeaderDefinitions() const;
    // XP2 declaration 0x2212bb0
    const GameCore::Definition::Leader_XP2Collection & GetLeader_XP2Definitions() const;
    // XP2 declaration 0x2212bc0
    const GameCore::Definition::LeaderTraitCollection & GetLeaderTraitDefinitions() const;
    // XP2 declaration 0x2212bd0
    const GameCore::Definition::LoyaltyLevelCollection & GetLoyaltyLevelDefinitions() const;
    // XP2 declaration 0x2212be0
    const GameCore::Definition::MajorStartingUnitCollection & GetMajorStartingUnitDefinitions() const;
    // XP2 declaration 0x2212bf0
    const GameCore::Definition::MapCollection & GetMapDefinitions() const;
    // XP2 declaration 0x2212c00
    const GameCore::Definition::Map_GreatPersonClassCollection & GetMap_GreatPersonClassDefinitions() const;
    // XP2 declaration 0x2212c10
    const GameCore::Definition::Map_XP2Collection & GetMap_XP2Definitions() const;
    // XP2 declaration 0x2212c20
    const GameCore::Definition::MapTemperatureCollection & GetMapTemperatureDefinitions() const;
    // XP2 declaration 0x2212c30
    const GameCore::Definition::MinorCivBonusCollection & GetMinorCivBonusDefinitions() const;
    // XP2 declaration 0x2212c40
    const GameCore::Definition::MomentCollection & GetMomentDefinitions() const;
    // XP2 declaration 0x2212c50
    const GameCore::Definition::MomentDataTypeCollection & GetMomentDataTypeDefinitions() const;
    // XP2 declaration 0x2212c60
    const GameCore::Definition::MomentIllustrationCollection & GetMomentIllustrationDefinitions() const;
    // XP2 declaration 0x2212c70
    const GameCore::Definition::MomentIllustrationTypeCollection & GetMomentIllustrationTypeDefinitions() const;
    // XP2 declaration 0x2212c80
    const GameCore::Definition::MonthCollection & GetMonthDefinitions() const;
    // XP2 declaration 0x2212c90
    const GameCore::Definition::MutuallyExclusiveBuildingCollection & GetMutuallyExclusiveBuildingDefinitions() const;
    // XP2 declaration 0x2212ca0
    const GameCore::Definition::MutuallyExclusiveDistrictCollection & GetMutuallyExclusiveDistrictDefinitions() const;
    // XP2 declaration 0x2212cb0
    const GameCore::Definition::NamedDesertCollection & GetNamedDesertDefinitions() const;
    // XP2 declaration 0x2212cc0
    const GameCore::Definition::NamedDesertCivilizationCollection & GetNamedDesertCivilizationDefinitions() const;
    // XP2 declaration 0x2212cd0
    const GameCore::Definition::NamedLakeCollection & GetNamedLakeDefinitions() const;
    // XP2 declaration 0x2212ce0
    const GameCore::Definition::NamedLakeCivilizationCollection & GetNamedLakeCivilizationDefinitions() const;
    // XP2 declaration 0x2212cf0
    const GameCore::Definition::NamedMountainCollection & GetNamedMountainDefinitions() const;
    // XP2 declaration 0x2212d00
    const GameCore::Definition::NamedMountainCivilizationCollection & GetNamedMountainCivilizationDefinitions() const;
    // XP2 declaration 0x2212d10
    const GameCore::Definition::NamedOceanCollection & GetNamedOceanDefinitions() const;
    // XP2 declaration 0x2212d20
    const GameCore::Definition::NamedOceanCivilizationCollection & GetNamedOceanCivilizationDefinitions() const;
    // XP2 declaration 0x2212d30
    const GameCore::Definition::NamedRiverCollection & GetNamedRiverDefinitions() const;
    // XP2 declaration 0x2212d40
    const GameCore::Definition::NamedRiverCivilizationCollection & GetNamedRiverCivilizationDefinitions() const;
    // XP2 declaration 0x2212d50
    const GameCore::Definition::NamedSeaCollection & GetNamedSeaDefinitions() const;
    // XP2 declaration 0x2212d60
    const GameCore::Definition::NamedSeaCivilizationCollection & GetNamedSeaCivilizationDefinitions() const;
    // XP2 declaration 0x2212d70
    const GameCore::Definition::NamedVolcanoCollection & GetNamedVolcanoDefinitions() const;
    // XP2 declaration 0x2212d80
    const GameCore::Definition::NamedVolcanoCivilizationCollection & GetNamedVolcanoCivilizationDefinitions() const;
    // XP2 declaration 0x2212d90
    const GameCore::Definition::NodeDefinitionCollection & GetNodeDefinitionDefinitions() const;
    // XP2 declaration 0x2212da0
    const GameCore::Definition::NotificationCollection & GetNotificationDefinitions() const;
    // XP2 declaration 0x2212db0
    const GameCore::Definition::ObsoletePolicyCollection & GetObsoletePolicyDefinitions() const;
    // XP2 declaration 0x2212dc0
    const GameCore::Definition::PlotEvalConditionCollection & GetPlotEvalConditionDefinitions() const;
    // XP2 declaration 0x2212dd0
    const GameCore::Definition::PolicyCollection & GetPolicyDefinitions() const;
    // XP2 declaration 0x2212de0
    const GameCore::Definition::Policy_GovernmentExclusive_XP2Collection & GetPolicy_GovernmentExclusive_XP2Definitions() const;
    // XP2 declaration 0x2212df0
    const GameCore::Definition::Policy_XP1Collection & GetPolicy_XP1Definitions() const;
    // XP2 declaration 0x2212e00
    const GameCore::Definition::PolicyModifierCollection & GetPolicyModifierDefinitions() const;
    // XP2 declaration 0x2212e10
    const GameCore::Definition::PrevailingWindCollection & GetPrevailingWindDefinitions() const;
    // XP2 declaration 0x2212e20
    const GameCore::Definition::ProjectCollection & GetProjectDefinitions() const;
    // XP2 declaration 0x2212e30
    const GameCore::Definition::Project_BuildingCostCollection & GetProject_BuildingCostDefinitions() const;
    // XP2 declaration 0x2212e40
    const GameCore::Definition::Project_GreatPersonPointCollection & GetProject_GreatPersonPointDefinitions() const;
    // XP2 declaration 0x2212e50
    const GameCore::Definition::Project_MODECollection & GetProject_MODEDefinitions() const;
    // XP2 declaration 0x2212e60
    const GameCore::Definition::Project_ResourceCostCollection & GetProject_ResourceCostDefinitions() const;
    // XP2 declaration 0x2212e70
    const GameCore::Definition::Project_XP1Collection & GetProject_XP1Definitions() const;
    // XP2 declaration 0x2212e80
    const GameCore::Definition::Project_XP2Collection & GetProject_XP2Definitions() const;
    // XP2 declaration 0x2212e90
    const GameCore::Definition::Project_YieldConversionCollection & GetProject_YieldConversionDefinitions() const;
    // XP2 declaration 0x2212ea0
    const GameCore::Definition::ProjectPrereqCollection & GetProjectPrereqDefinitions() const;
    // XP2 declaration 0x2212eb0
    const GameCore::Definition::ProposalBlockerCollection & GetProposalBlockerDefinitions() const;
    // XP2 declaration 0x2212ec0
    const GameCore::Definition::ProposalTypeCollection & GetProposalTypeDefinitions() const;
    // XP2 declaration 0x2212ed0
    const GameCore::Definition::PseudoYieldCollection & GetPseudoYieldDefinitions() const;
    // XP2 declaration 0x2212ee0
    const GameCore::Definition::QuestCollection & GetQuestDefinitions() const;
    // XP2 declaration 0x2212ef0
    const GameCore::Definition::RandomAgendaCollection & GetRandomAgendaDefinitions() const;
    // XP2 declaration 0x2212f00
    const GameCore::Definition::RandomAgenda_XP2Collection & GetRandomAgenda_XP2Definitions() const;
    // XP2 declaration 0x2212f10
    const GameCore::Definition::RandomAgendaCivicTagCollection & GetRandomAgendaCivicTagDefinitions() const;
    // XP2 declaration 0x2212f20
    const GameCore::Definition::RandomAgendaEraTagCollection & GetRandomAgendaEraTagDefinitions() const;
    // XP2 declaration 0x2212f30
    const GameCore::Definition::RandomAgendaForCivicCollection & GetRandomAgendaForCivicDefinitions() const;
    // XP2 declaration 0x2212f40
    const GameCore::Definition::RandomAgendaInEraCollection & GetRandomAgendaInEraDefinitions() const;
    // XP2 declaration 0x2212f50
    const GameCore::Definition::RandomEventCollection & GetRandomEventDefinitions() const;
    // XP2 declaration 0x2212f60
    const GameCore::Definition::RandomEvent_DamageCollection & GetRandomEvent_DamageDefinitions() const;
    // XP2 declaration 0x2212f70
    const GameCore::Definition::RandomEvent_DamagedUnitCollection & GetRandomEvent_DamagedUnitDefinitions() const;
    // XP2 declaration 0x2212f80
    const GameCore::Definition::RandomEvent_FeatureCollection & GetRandomEvent_FeatureDefinitions() const;
    // XP2 declaration 0x2212f90
    const GameCore::Definition::RandomEvent_FrequencyCollection & GetRandomEvent_FrequencyDefinitions() const;
    // XP2 declaration 0x2212fa0
    const GameCore::Definition::RandomEvent_ImprovementPlacementCollection & GetRandomEvent_ImprovementPlacementDefinitions() const;
    // XP2 declaration 0x2212fb0
    const GameCore::Definition::RandomEvent_NotificationCollection & GetRandomEvent_NotificationDefinitions() const;
    // XP2 declaration 0x2212fc0
    const GameCore::Definition::RandomEvent_PillagedBuildingCollection & GetRandomEvent_PillagedBuildingDefinitions() const;
    // XP2 declaration 0x2212fd0
    const GameCore::Definition::RandomEvent_PillagedDistrictCollection & GetRandomEvent_PillagedDistrictDefinitions() const;
    // XP2 declaration 0x2212fe0
    const GameCore::Definition::RandomEvent_PillagedImprovementCollection & GetRandomEvent_PillagedImprovementDefinitions() const;
    // XP2 declaration 0x2212ff0
    const GameCore::Definition::RandomEvent_TerrainCollection & GetRandomEvent_TerrainDefinitions() const;
    // XP2 declaration 0x2213000
    const GameCore::Definition::RandomEvent_YieldCollection & GetRandomEvent_YieldDefinitions() const;
    // XP2 declaration 0x2213010
    const GameCore::Definition::RealismSettingCollection & GetRealismSettingDefinitions() const;
    // XP2 declaration 0x2213020
    const GameCore::Definition::ReligionCollection & GetReligionDefinitions() const;
    // XP2 declaration 0x2213030
    const GameCore::Definition::ResolutionCollection & GetResolutionDefinitions() const;
    // XP2 declaration 0x2213040
    const GameCore::Definition::ResolutionEffectCollection & GetResolutionEffectDefinitions() const;
    // XP2 declaration 0x2213050
    const GameCore::Definition::ResourceCollection & GetResourceDefinitions() const;
    // XP2 declaration 0x2213060
    const GameCore::Definition::Resource_ConditionCollection & GetResource_ConditionDefinitions() const;
    // XP2 declaration 0x2213070
    const GameCore::Definition::Resource_ConsumptionCollection & GetResource_ConsumptionDefinitions() const;
    // XP2 declaration 0x2213080
    const GameCore::Definition::Resource_DistributionCollection & GetResource_DistributionDefinitions() const;
    // XP2 declaration 0x2213090
    const GameCore::Definition::Resource_HarvestCollection & GetResource_HarvestDefinitions() const;
    // XP2 declaration 0x22130a0
    const GameCore::Definition::Resource_SeaLuxuryCollection & GetResource_SeaLuxuryDefinitions() const;
    // XP2 declaration 0x22130b0
    const GameCore::Definition::Resource_SeaStrategicCollection & GetResource_SeaStrategicDefinitions() const;
    // XP2 declaration 0x22130c0
    const GameCore::Definition::Resource_TradeRouteYieldCollection & GetResource_TradeRouteYieldDefinitions() const;
    // XP2 declaration 0x22130d0
    const GameCore::Definition::Resource_ValidFeatureCollection & GetResource_ValidFeatureDefinitions() const;
    // XP2 declaration 0x22130e0
    const GameCore::Definition::Resource_YieldChangeCollection & GetResource_YieldChangeDefinitions() const;
    // XP2 declaration 0x22130f0
    const GameCore::Definition::ResourceCorporationCollection & GetResourceCorporationDefinitions() const;
    // XP2 declaration 0x2213100
    const GameCore::Definition::ResourceIndustryCollection & GetResourceIndustryDefinitions() const;
    // XP2 declaration 0x2213110
    const GameCore::Definition::RouteCollection & GetRouteDefinitions() const;
    // XP2 declaration 0x2213120
    const GameCore::Definition::Route_ResourceCostCollection & GetRoute_ResourceCostDefinitions() const;
    // XP2 declaration 0x2213130
    const GameCore::Definition::Route_ValidBuildUnitCollection & GetRoute_ValidBuildUnitDefinitions() const;
    // XP2 declaration 0x2213140
    const GameCore::Definition::Route_XP2Collection & GetRoute_XP2Definitions() const;
    // XP2 declaration 0x2213150
    const GameCore::Definition::SavingTypeCollection & GetSavingTypeDefinitions() const;
    // XP2 declaration 0x2213160
    const GameCore::Definition::ScenarioSpecificCommandCollection & GetScenarioSpecificCommandDefinitions() const;
    // XP2 declaration 0x2213170
    const GameCore::Definition::ScoringCategoryCollection & GetScoringCategoryDefinitions() const;
    // XP2 declaration 0x2213180
    const GameCore::Definition::ScoringLineItemCollection & GetScoringLineItemDefinitions() const;
    // XP2 declaration 0x2213190
    const GameCore::Definition::SeasonCollection & GetSeasonDefinitions() const;
    // XP2 declaration 0x22131a0
    const GameCore::Definition::SecretSocietyCollection & GetSecretSocietyDefinitions() const;
    // XP2 declaration 0x22131b0
    const GameCore::Definition::SettlementPreferenceCollection & GetSettlementPreferenceDefinitions() const;
    // XP2 declaration 0x22131c0
    const GameCore::Definition::StartBiasFeatureCollection & GetStartBiasFeatureDefinitions() const;
    // XP2 declaration 0x22131d0
    const GameCore::Definition::StartBiasResourceCollection & GetStartBiasResourceDefinitions() const;
    // XP2 declaration 0x22131e0
    const GameCore::Definition::StartBiasRiverCollection & GetStartBiasRiverDefinitions() const;
    // XP2 declaration 0x22131f0
    const GameCore::Definition::StartBiasTerrainCollection & GetStartBiasTerrainDefinitions() const;
    // XP2 declaration 0x2213200
    const GameCore::Definition::StartEraCollection & GetStartEraDefinitions() const;
    // XP2 declaration 0x2213210
    const GameCore::Definition::StartEra_XP2Collection & GetStartEra_XP2Definitions() const;
    // XP2 declaration 0x2213220
    const GameCore::Definition::StartingBoostedCivicCollection & GetStartingBoostedCivicDefinitions() const;
    // XP2 declaration 0x2213230
    const GameCore::Definition::StartingBoostedTechnologyCollection & GetStartingBoostedTechnologyDefinitions() const;
    // XP2 declaration 0x2213240
    const GameCore::Definition::StartingBuildingCollection & GetStartingBuildingDefinitions() const;
    // XP2 declaration 0x2213250
    const GameCore::Definition::StartingCivicCollection & GetStartingCivicDefinitions() const;
    // XP2 declaration 0x2213260
    const GameCore::Definition::StartingGovernmentCollection & GetStartingGovernmentDefinitions() const;
    // XP2 declaration 0x2213270
    const GameCore::Definition::StrategyCollection & GetStrategyDefinitions() const;
    // XP2 declaration 0x2213280
    const GameCore::Definition::Strategy_PriorityCollection & GetStrategy_PriorityDefinitions() const;
    // XP2 declaration 0x2213290
    const GameCore::Definition::Strategy_YieldPriorityCollection & GetStrategy_YieldPriorityDefinitions() const;
    // XP2 declaration 0x22132a0
    const GameCore::Definition::StrategyConditionCollection & GetStrategyConditionDefinitions() const;
    // XP2 declaration 0x22132b0
    const GameCore::Definition::TargetTypeCollection & GetTargetTypeDefinitions() const;
    // XP2 declaration 0x22132c0
    const GameCore::Definition::TechnologyCollection & GetTechnologyDefinitions() const;
    // XP2 declaration 0x22132d0
    const GameCore::Definition::Technology_XP2Collection & GetTechnology_XP2Definitions() const;
    // XP2 declaration 0x22132e0
    const GameCore::Definition::TechnologyPrereqCollection & GetTechnologyPrereqDefinitions() const;
    // XP2 declaration 0x22132f0
    const GameCore::Definition::TechnologyRandomCostCollection & GetTechnologyRandomCostDefinitions() const;
    // XP2 declaration 0x2213300
    const GameCore::Definition::TerrainCollection & GetTerrainDefinitions() const;
    // XP2 declaration 0x2213310
    const GameCore::Definition::Terrain_YieldChangeCollection & GetTerrain_YieldChangeDefinitions() const;
    // XP2 declaration 0x2213320
    const GameCore::Definition::TerrainClassCollection & GetTerrainClassDefinitions() const;
    // XP2 declaration 0x2213330
    const GameCore::Definition::TraitCollection & GetTraitDefinitions() const;
    // XP2 declaration 0x2213340
    const GameCore::Definition::TraitModifierCollection & GetTraitModifierDefinitions() const;
    // XP2 declaration 0x2213350
    const GameCore::Definition::TriggeredBehaviorTreeCollection & GetTriggeredBehaviorTreeDefinitions() const;
    // XP2 declaration 0x2213360
    const GameCore::Definition::TurnPhaseCollection & GetTurnPhaseDefinitions() const;
    // XP2 declaration 0x2213370
    const GameCore::Definition::TurnSegmentCollection & GetTurnSegmentDefinitions() const;
    // XP2 declaration 0x2213380
    const GameCore::Definition::TurnTimerCollection & GetTurnTimerDefinitions() const;
    // XP2 declaration 0x2213390
    const GameCore::Definition::TypeCollection & GetTypeDefinitions() const;
    // XP2 declaration 0x22133a0
    const GameCore::Definition::UnitCollection & GetUnitDefinitions() const;
    // XP2 declaration 0x22133b0
    const GameCore::Definition::Unit_BuildingPrereqCollection & GetUnit_BuildingPrereqDefinitions() const;
    // XP2 declaration 0x22133c0
    const GameCore::Definition::Unit_MODECollection & GetUnit_MODEDefinitions() const;
    // XP2 declaration 0x22133d0
    const GameCore::Definition::Unit_RebellionTagCollection & GetUnit_RebellionTagDefinitions() const;
    // XP2 declaration 0x22133e0
    const GameCore::Definition::Unit_RockbandResult_XP2Collection & GetUnit_RockbandResult_XP2Definitions() const;
    // XP2 declaration 0x22133f0
    const GameCore::Definition::Unit_XP2Collection & GetUnit_XP2Definitions() const;
    // XP2 declaration 0x2213400
    const GameCore::Definition::UnitAbilityCollection & GetUnitAbilityDefinitions() const;
    // XP2 declaration 0x2213410
    const GameCore::Definition::UnitAbilityModifierCollection & GetUnitAbilityModifierDefinitions() const;
    // XP2 declaration 0x2213420
    const GameCore::Definition::UnitAiInfoCollection & GetUnitAiInfoDefinitions() const;
    // XP2 declaration 0x2213430
    const GameCore::Definition::UnitAiTypeCollection & GetUnitAiTypeDefinitions() const;
    // XP2 declaration 0x2213440
    const GameCore::Definition::UnitCaptureCollection & GetUnitCaptureDefinitions() const;
    // XP2 declaration 0x2213450
    const GameCore::Definition::UnitCommandCollection & GetUnitCommandDefinitions() const;
    // XP2 declaration 0x2213460
    const GameCore::Definition::UnitOperationCollection & GetUnitOperationDefinitions() const;
    // XP2 declaration 0x2213470
    const GameCore::Definition::UnitOperation_XP2Collection & GetUnitOperation_XP2Definitions() const;
    // XP2 declaration 0x2213480
    const GameCore::Definition::UnitPromotionCollection & GetUnitPromotionDefinitions() const;
    // XP2 declaration 0x2213490
    const GameCore::Definition::UnitPromotionClassCollection & GetUnitPromotionClassDefinitions() const;
    // XP2 declaration 0x22134a0
    const GameCore::Definition::UnitPromotionPrereqCollection & GetUnitPromotionPrereqDefinitions() const;
    // XP2 declaration 0x22134b0
    const GameCore::Definition::UnitReplaceCollection & GetUnitReplaceDefinitions() const;
    // XP2 declaration 0x22134c0
    const GameCore::Definition::UnitRetreat_XP1Collection & GetUnitRetreat_XP1Definitions() const;
    // XP2 declaration 0x22134d0
    const GameCore::Definition::UnitUpgradeCollection & GetUnitUpgradeDefinitions() const;
    // XP2 declaration 0x22134e0
    const GameCore::Definition::VictoryCollection & GetVictoryDefinitions() const;
    // XP2 declaration 0x22134f0
    const GameCore::Definition::VisibilityCollection & GetVisibilityDefinitions() const;
    // XP2 declaration 0x2213500
    const GameCore::Definition::Visibility_XP2Collection & GetVisibility_XP2Definitions() const;
    // XP2 declaration 0x2213510
    const GameCore::Definition::VotingBlockerCollection & GetVotingBlockerDefinitions() const;
    // XP2 declaration 0x2213520
    const GameCore::Definition::WarCollection & GetWarDefinitions() const;
    // XP2 declaration 0x2213530
    const GameCore::Definition::WMDCollection & GetWMDDefinitions() const;
    // XP2 declaration 0x2213540
    const GameCore::Definition::YieldCollection & GetYieldDefinitions() const;
private:
    GameCore::Definition::Adjacency_YieldChangeCollection m_Adjacency_YieldChangeDefinitions;  // offset 0x0
    GameCore::Definition::Adjacent_AppealYieldChangeCollection m_Adjacent_AppealYieldChangeDefinitions;  // offset 0x18
    GameCore::Definition::AgendaCollection m_AgendaDefinitions;  // offset 0x30
    GameCore::Definition::AgendaPreferredLeaderCollection m_AgendaPreferredLeaderDefinitions;  // offset 0x60
    GameCore::Definition::AgendaTagCollection m_AgendaTagDefinitions;  // offset 0x78
    GameCore::Definition::AgendaTraitCollection m_AgendaTraitDefinitions;  // offset 0xa8
    GameCore::Definition::AiBuildSpecializationCollection m_AiBuildSpecializationDefinitions;  // offset 0xc0
    GameCore::Definition::AiEventCollection m_AiEventDefinitions;  // offset 0xd8
    GameCore::Definition::AiListCollection m_AiListDefinitions;  // offset 0x108
    GameCore::Definition::AiOperationTypeCollection m_AiOperationTypeDefinitions;  // offset 0x120
    GameCore::Definition::AiScoutUseCollection m_AiScoutUseDefinitions;  // offset 0x150
    GameCore::Definition::AllianceCollection m_AllianceDefinitions;  // offset 0x180
    GameCore::Definition::AllianceEffectCollection m_AllianceEffectDefinitions;  // offset 0x1b0
    GameCore::Definition::AllowedMoveCollection m_AllowedMoveDefinitions;  // offset 0x1c8
    GameCore::Definition::AppealHousingChangeCollection m_AppealHousingChangeDefinitions;  // offset 0x1f8
    GameCore::Definition::BarbarianAttackForceCollection m_BarbarianAttackForceDefinitions;  // offset 0x210
    GameCore::Definition::BarbarianTribeCollection m_BarbarianTribeDefinitions;  // offset 0x240
    GameCore::Definition::BarbarianTribe_ExtraUnitCollection m_BarbarianTribe_ExtraUnitDefinitions;  // offset 0x270
    GameCore::Definition::BarbarianTribe_MapConditionCollection m_BarbarianTribe_MapConditionDefinitions;  // offset 0x288
    GameCore::Definition::BarbarianTribe_MapConditionSetCollection m_BarbarianTribe_MapConditionSetDefinitions;  // offset 0x2a0
    GameCore::Definition::BarbarianTribe_UnitConditionCollection m_BarbarianTribe_UnitConditionDefinitions;  // offset 0x2d0
    GameCore::Definition::BarbarianTribeForceCollection m_BarbarianTribeForceDefinitions;  // offset 0x2e8
    GameCore::Definition::BarbarianTribeNameCollection m_BarbarianTribeNameDefinitions;  // offset 0x300
    GameCore::Definition::BehaviorTreeCollection m_BehaviorTreeDefinitions;  // offset 0x330
    GameCore::Definition::BeliefCollection m_BeliefDefinitions;  // offset 0x348
    GameCore::Definition::BeliefClassCollection m_BeliefClassDefinitions;  // offset 0x378
    GameCore::Definition::BonusMinorStartingUnitCollection m_BonusMinorStartingUnitDefinitions;  // offset 0x3a8
    GameCore::Definition::BoostCollection m_BoostDefinitions;  // offset 0x3c0
    GameCore::Definition::BoostHandlerCollection m_BoostHandlerDefinitions;  // offset 0x3d8
    GameCore::Definition::BoostNameCollection m_BoostNameDefinitions;  // offset 0x3f0
    GameCore::Definition::BuildingCollection m_BuildingDefinitions;  // offset 0x420
    GameCore::Definition::Building_BuildChargeProductionCollection m_Building_BuildChargeProductionDefinitions;  // offset 0x450
    GameCore::Definition::Building_CitizenYieldChangeCollection m_Building_CitizenYieldChangeDefinitions;  // offset 0x468
    GameCore::Definition::Building_GreatPersonPointCollection m_Building_GreatPersonPointDefinitions;  // offset 0x480
    GameCore::Definition::Building_GreatWorkCollection m_Building_GreatWorkDefinitions;  // offset 0x498
    GameCore::Definition::Building_ResourceCostCollection m_Building_ResourceCostDefinitions;  // offset 0x4b0
    GameCore::Definition::Building_TourismBomb_XP2Collection m_Building_TourismBomb_XP2Definitions;  // offset 0x4c8
    GameCore::Definition::Building_XP2Collection m_Building_XP2Definitions;  // offset 0x4f8
    GameCore::Definition::Building_YieldChangeCollection m_Building_YieldChangeDefinitions;  // offset 0x528
    GameCore::Definition::Building_YieldChangeBonusWithPowerCollection m_Building_YieldChangeBonusWithPowerDefinitions;  // offset 0x540
    GameCore::Definition::Building_YieldDistrictCopyCollection m_Building_YieldDistrictCopyDefinitions;  // offset 0x558
    GameCore::Definition::Building_YieldPerEraCollection m_Building_YieldPerEraDefinitions;  // offset 0x570
    GameCore::Definition::BuildingConditionCollection m_BuildingConditionDefinitions;  // offset 0x588
    GameCore::Definition::BuildingPrereqCollection m_BuildingPrereqDefinitions;  // offset 0x5b8
    GameCore::Definition::BuildingReplaceCollection m_BuildingReplaceDefinitions;  // offset 0x5d0
    GameCore::Definition::CalendarCollection m_CalendarDefinitions;  // offset 0x5e8
    GameCore::Definition::CityEventCollection m_CityEventDefinitions;  // offset 0x618
    GameCore::Definition::CityNameCollection m_CityNameDefinitions;  // offset 0x648
    GameCore::Definition::CivicCollection m_CivicDefinitions;  // offset 0x660
    GameCore::Definition::Civic_XP2Collection m_Civic_XP2Definitions;  // offset 0x690
    GameCore::Definition::CivicPrereqCollection m_CivicPrereqDefinitions;  // offset 0x6c0
    GameCore::Definition::CivicRandomCostCollection m_CivicRandomCostDefinitions;  // offset 0x6d8
    GameCore::Definition::CivilizationCollection m_CivilizationDefinitions;  // offset 0x6f0
    GameCore::Definition::CivilizationCitizenNameCollection m_CivilizationCitizenNameDefinitions;  // offset 0x720
    GameCore::Definition::CivilizationLeaderCollection m_CivilizationLeaderDefinitions;  // offset 0x738
    GameCore::Definition::CivilizationLevelCollection m_CivilizationLevelDefinitions;  // offset 0x750
    GameCore::Definition::CivilizationTraitCollection m_CivilizationTraitDefinitions;  // offset 0x780
    GameCore::Definition::CoastalLowlandCollection m_CoastalLowlandDefinitions;  // offset 0x798
    GameCore::Definition::CommemorationModifiersCollection m_CommemorationModifiersDefinitions;  // offset 0x7c8
    GameCore::Definition::CommemorationTypeCollection m_CommemorationTypeDefinitions;  // offset 0x7e0
    GameCore::Definition::ComplimentModifiersCollection m_ComplimentModifiersDefinitions;  // offset 0x810
    GameCore::Definition::CongressAiChangeCollection m_CongressAiChangeDefinitions;  // offset 0x828
    GameCore::Definition::ContinentCollection m_ContinentDefinitions;  // offset 0x840
    GameCore::Definition::CorporationNameCollection m_CorporationNameDefinitions;  // offset 0x870
    GameCore::Definition::DealItemCollection m_DealItemDefinitions;  // offset 0x888
    GameCore::Definition::DefeatCollection m_DefeatDefinitions;  // offset 0x8b8
    GameCore::Definition::DeforestationEffectCollection m_DeforestationEffectDefinitions;  // offset 0x8e8
    GameCore::Definition::DeforestationLevelCollection m_DeforestationLevelDefinitions;  // offset 0x918
    GameCore::Definition::DifficultyCollection m_DifficultyDefinitions;  // offset 0x948
    GameCore::Definition::DiplomaticActionCollection m_DiplomaticActionDefinitions;  // offset 0x978
    GameCore::Definition::DiplomaticAction_XP1Collection m_DiplomaticAction_XP1Definitions;  // offset 0x9a8
    GameCore::Definition::DiplomaticAction_XP2Collection m_DiplomaticAction_XP2Definitions;  // offset 0x9d8
    GameCore::Definition::DiplomaticStartStateCollection m_DiplomaticStartStateDefinitions;  // offset 0xa08
    GameCore::Definition::DiplomaticStateCollection m_DiplomaticStateDefinitions;  // offset 0xa20
    GameCore::Definition::DiplomaticStateActionCollection m_DiplomaticStateActionDefinitions;  // offset 0xa50
    GameCore::Definition::DiplomaticStateTransitionCollection m_DiplomaticStateTransitionDefinitions;  // offset 0xa68
    GameCore::Definition::DiplomaticTriggerCollection m_DiplomaticTriggerDefinitions;  // offset 0xa80
    GameCore::Definition::DiplomaticTriggeredTransitionCollection m_DiplomaticTriggeredTransitionDefinitions;  // offset 0xab0
    GameCore::Definition::DiplomaticTriggers_RequiredStateCollection m_DiplomaticTriggers_RequiredStateDefinitions;  // offset 0xac8
    GameCore::Definition::DiplomaticVisibilitySourceCollection m_DiplomaticVisibilitySourceDefinitions;  // offset 0xae0
    GameCore::Definition::DiplomaticVisibilitySource_XP1Collection m_DiplomaticVisibilitySource_XP1Definitions;  // offset 0xb10
    GameCore::Definition::DiscussionCollection m_DiscussionDefinitions;  // offset 0xb40
    GameCore::Definition::DistrictCollection m_DistrictDefinitions;  // offset 0xb70
    GameCore::Definition::District_AdjacencyCollection m_District_AdjacencyDefinitions;  // offset 0xba0
    GameCore::Definition::District_BuildChargeProductionCollection m_District_BuildChargeProductionDefinitions;  // offset 0xbb8
    GameCore::Definition::District_CitizenGreatPersonPointCollection m_District_CitizenGreatPersonPointDefinitions;  // offset 0xbd0
    GameCore::Definition::District_CitizenYieldChangeCollection m_District_CitizenYieldChangeDefinitions;  // offset 0xbe8
    GameCore::Definition::District_GreatPersonPointCollection m_District_GreatPersonPointDefinitions;  // offset 0xc00
    GameCore::Definition::District_TradeRouteYieldCollection m_District_TradeRouteYieldDefinitions;  // offset 0xc18
    GameCore::Definition::District_XP2Collection m_District_XP2Definitions;  // offset 0xc30
    GameCore::Definition::DistrictReplaceCollection m_DistrictReplaceDefinitions;  // offset 0xc60
    GameCore::Definition::EmergencyAllianceCollection m_EmergencyAllianceDefinitions;  // offset 0xc90
    GameCore::Definition::EmergencyAlliance_XP2Collection m_EmergencyAlliance_XP2Definitions;  // offset 0xcc0
    GameCore::Definition::EmergencyBuffCollection m_EmergencyBuffDefinitions;  // offset 0xcf0
    GameCore::Definition::EmergencyGoalTextCollection m_EmergencyGoalTextDefinitions;  // offset 0xd08
    GameCore::Definition::EmergencyRewardCollection m_EmergencyRewardDefinitions;  // offset 0xd38
    GameCore::Definition::EmergencyScoreSourceCollection m_EmergencyScoreSourceDefinitions;  // offset 0xd50
    GameCore::Definition::EmergencyTextCollection m_EmergencyTextDefinitions;  // offset 0xd80
    GameCore::Definition::EraCollection m_EraDefinitions;  // offset 0xdb0
    GameCore::Definition::Era_XP1Collection m_Era_XP1Definitions;  // offset 0xde0
    GameCore::Definition::Era_XP2Collection m_Era_XP2Definitions;  // offset 0xe10
    GameCore::Definition::ExcludedAdjacencyCollection m_ExcludedAdjacencyDefinitions;  // offset 0xe40
    GameCore::Definition::ExcludedDistrictCollection m_ExcludedDistrictDefinitions;  // offset 0xe58
    GameCore::Definition::ExcludedGreatPersonClassCollection m_ExcludedGreatPersonClassDefinitions;  // offset 0xe70
    GameCore::Definition::ExclusiveAgendaCollection m_ExclusiveAgendaDefinitions;  // offset 0xe88
    GameCore::Definition::FavoredReligionCollection m_FavoredReligionDefinitions;  // offset 0xea0
    GameCore::Definition::FeatureCollection m_FeatureDefinitions;  // offset 0xeb8
    GameCore::Definition::Feature_AdjacentYieldCollection m_Feature_AdjacentYieldDefinitions;  // offset 0xee8
    GameCore::Definition::Feature_FloodplainCollection m_Feature_FloodplainDefinitions;  // offset 0xf00
    GameCore::Definition::Feature_RemoveCollection m_Feature_RemoveDefinitions;  // offset 0xf30
    GameCore::Definition::Feature_UnitMovementCollection m_Feature_UnitMovementDefinitions;  // offset 0xf48
    GameCore::Definition::Feature_XP2Collection m_Feature_XP2Definitions;  // offset 0xf78
    GameCore::Definition::Feature_YieldChangeCollection m_Feature_YieldChangeDefinitions;  // offset 0xfa8
    GameCore::Definition::FlavorCollection m_FlavorDefinitions;  // offset 0xfc0
    GameCore::Definition::GameSpeedCollection m_GameSpeedDefinitions;  // offset 0xff0
    GameCore::Definition::GameSpeed_DurationCollection m_GameSpeed_DurationDefinitions;  // offset 0x1020
    GameCore::Definition::GameSpeed_ScalingCollection m_GameSpeed_ScalingDefinitions;  // offset 0x1038
    GameCore::Definition::GameSpeed_TurnCollection m_GameSpeed_TurnDefinitions;  // offset 0x1068
    GameCore::Definition::GoodyHutCollection m_GoodyHutDefinitions;  // offset 0x1080
    GameCore::Definition::GoodyHutSubTypeCollection m_GoodyHutSubTypeDefinitions;  // offset 0x10b0
    GameCore::Definition::GoodyHutSubType_XP2Collection m_GoodyHutSubType_XP2Definitions;  // offset 0x10e0
    GameCore::Definition::GossipCollection m_GossipDefinitions;  // offset 0x1110
    GameCore::Definition::GovernmentCollection m_GovernmentDefinitions;  // offset 0x1140
    GameCore::Definition::Government_SlotCountCollection m_Government_SlotCountDefinitions;  // offset 0x1170
    GameCore::Definition::Government_XP2Collection m_Government_XP2Definitions;  // offset 0x1188
    GameCore::Definition::GovernmentBonusNameCollection m_GovernmentBonusNameDefinitions;  // offset 0x11b8
    GameCore::Definition::GovernmentSlotCollection m_GovernmentSlotDefinitions;  // offset 0x11e8
    GameCore::Definition::GovernmentTierCollection m_GovernmentTierDefinitions;  // offset 0x1218
    GameCore::Definition::GovernorCollection m_GovernorDefinitions;  // offset 0x1248
    GameCore::Definition::Governor_XP2Collection m_Governor_XP2Definitions;  // offset 0x1278
    GameCore::Definition::GovernorCannotAssignCollection m_GovernorCannotAssignDefinitions;  // offset 0x12a8
    GameCore::Definition::GovernorModifiersCollection m_GovernorModifiersDefinitions;  // offset 0x12d8
    GameCore::Definition::GovernorPromotionCollection m_GovernorPromotionDefinitions;  // offset 0x12f0
    GameCore::Definition::GovernorPromotionConditionCollection m_GovernorPromotionConditionDefinitions;  // offset 0x1320
    GameCore::Definition::GovernorPromotionModifierCollection m_GovernorPromotionModifierDefinitions;  // offset 0x1350
    GameCore::Definition::GovernorPromotionPrereqCollection m_GovernorPromotionPrereqDefinitions;  // offset 0x1368
    GameCore::Definition::GovernorPromotionSetCollection m_GovernorPromotionSetDefinitions;  // offset 0x1380
    GameCore::Definition::GovernorReplaceCollection m_GovernorReplaceDefinitions;  // offset 0x1398
    GameCore::Definition::GreatPersonClassCollection m_GreatPersonClassDefinitions;  // offset 0x13b0
    GameCore::Definition::GreatPersonIndividualCollection m_GreatPersonIndividualDefinitions;  // offset 0x13e0
    GameCore::Definition::GreatWorkCollection m_GreatWorkDefinitions;  // offset 0x1410
    GameCore::Definition::GreatWork_ImprovementTypeCollection m_GreatWork_ImprovementTypeDefinitions;  // offset 0x1440
    GameCore::Definition::GreatWork_MODECollection m_GreatWork_MODEDefinitions;  // offset 0x1470
    GameCore::Definition::GreatWork_ValidSubTypeCollection m_GreatWork_ValidSubTypeDefinitions;  // offset 0x14a0
    GameCore::Definition::GreatWork_YieldChangeCollection m_GreatWork_YieldChangeDefinitions;  // offset 0x14b8
    GameCore::Definition::GreatWorkModifierCollection m_GreatWorkModifierDefinitions;  // offset 0x14d0
    GameCore::Definition::GreatWorkObjectTypeCollection m_GreatWorkObjectTypeDefinitions;  // offset 0x14e8
    GameCore::Definition::GreatWorkSlotTypeCollection m_GreatWorkSlotTypeDefinitions;  // offset 0x1518
    GameCore::Definition::HappinessCollection m_HappinessDefinitions;  // offset 0x1548
    GameCore::Definition::Happiness_XP1Collection m_Happiness_XP1Definitions;  // offset 0x1578
    GameCore::Definition::HeroClassCollection m_HeroClassDefinitions;  // offset 0x15a8
    GameCore::Definition::HeroClassProgressionCollection m_HeroClassProgressionDefinitions;  // offset 0x15d8
    GameCore::Definition::HeroClassUnitCommandCollection m_HeroClassUnitCommandDefinitions;  // offset 0x15f0
    GameCore::Definition::ImprovementCollection m_ImprovementDefinitions;  // offset 0x1608
    GameCore::Definition::Improvement_AdjacencyCollection m_Improvement_AdjacencyDefinitions;  // offset 0x1638
    GameCore::Definition::Improvement_BonusYieldChangeCollection m_Improvement_BonusYieldChangeDefinitions;  // offset 0x1650
    GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection m_Improvement_InvalidAdjacentFeatureDefinitions;  // offset 0x1668
    GameCore::Definition::Improvement_MODECollection m_Improvement_MODEDefinitions;  // offset 0x1680
    GameCore::Definition::Improvement_TourismCollection m_Improvement_TourismDefinitions;  // offset 0x16b0
    GameCore::Definition::Improvement_ValidAdjacentResourceCollection m_Improvement_ValidAdjacentResourceDefinitions;  // offset 0x16e0
    GameCore::Definition::Improvement_ValidAdjacentTerrainCollection m_Improvement_ValidAdjacentTerrainDefinitions;  // offset 0x16f8
    GameCore::Definition::Improvement_ValidBuildUnitCollection m_Improvement_ValidBuildUnitDefinitions;  // offset 0x1710
    GameCore::Definition::Improvement_ValidFeatureCollection m_Improvement_ValidFeatureDefinitions;  // offset 0x1728
    GameCore::Definition::Improvement_ValidResourceCollection m_Improvement_ValidResourceDefinitions;  // offset 0x1740
    GameCore::Definition::Improvement_ValidTerrainCollection m_Improvement_ValidTerrainDefinitions;  // offset 0x1758
    GameCore::Definition::Improvement_XP2Collection m_Improvement_XP2Definitions;  // offset 0x1770
    GameCore::Definition::Improvement_YieldChangeCollection m_Improvement_YieldChangeDefinitions;  // offset 0x17a0
    GameCore::Definition::Improvement_YieldsOutsideTerritoryCollection m_Improvement_YieldsOutsideTerritoryDefinitions;  // offset 0x17b8
    GameCore::Definition::KindCollection m_KindDefinitions;  // offset 0x17e8
    GameCore::Definition::LeaderCollection m_LeaderDefinitions;  // offset 0x1800
    GameCore::Definition::Leader_XP2Collection m_Leader_XP2Definitions;  // offset 0x1830
    GameCore::Definition::LeaderTraitCollection m_LeaderTraitDefinitions;  // offset 0x1860
    GameCore::Definition::LoyaltyLevelCollection m_LoyaltyLevelDefinitions;  // offset 0x1878
    GameCore::Definition::MajorStartingUnitCollection m_MajorStartingUnitDefinitions;  // offset 0x18a8
    GameCore::Definition::MapCollection m_MapDefinitions;  // offset 0x18c0
    GameCore::Definition::Map_GreatPersonClassCollection m_Map_GreatPersonClassDefinitions;  // offset 0x18f0
    GameCore::Definition::Map_XP2Collection m_Map_XP2Definitions;  // offset 0x1908
    GameCore::Definition::MapTemperatureCollection m_MapTemperatureDefinitions;  // offset 0x1938
    GameCore::Definition::MinorCivBonusCollection m_MinorCivBonusDefinitions;  // offset 0x1968
    GameCore::Definition::MomentCollection m_MomentDefinitions;  // offset 0x1998
    GameCore::Definition::MomentDataTypeCollection m_MomentDataTypeDefinitions;  // offset 0x19c8
    GameCore::Definition::MomentIllustrationCollection m_MomentIllustrationDefinitions;  // offset 0x19f8
    GameCore::Definition::MomentIllustrationTypeCollection m_MomentIllustrationTypeDefinitions;  // offset 0x1a10
    GameCore::Definition::MonthCollection m_MonthDefinitions;  // offset 0x1a40
    GameCore::Definition::MutuallyExclusiveBuildingCollection m_MutuallyExclusiveBuildingDefinitions;  // offset 0x1a70
    GameCore::Definition::MutuallyExclusiveDistrictCollection m_MutuallyExclusiveDistrictDefinitions;  // offset 0x1a88
    GameCore::Definition::NamedDesertCollection m_NamedDesertDefinitions;  // offset 0x1aa0
    GameCore::Definition::NamedDesertCivilizationCollection m_NamedDesertCivilizationDefinitions;  // offset 0x1ad0
    GameCore::Definition::NamedLakeCollection m_NamedLakeDefinitions;  // offset 0x1ae8
    GameCore::Definition::NamedLakeCivilizationCollection m_NamedLakeCivilizationDefinitions;  // offset 0x1b18
    GameCore::Definition::NamedMountainCollection m_NamedMountainDefinitions;  // offset 0x1b30
    GameCore::Definition::NamedMountainCivilizationCollection m_NamedMountainCivilizationDefinitions;  // offset 0x1b60
    GameCore::Definition::NamedOceanCollection m_NamedOceanDefinitions;  // offset 0x1b78
    GameCore::Definition::NamedOceanCivilizationCollection m_NamedOceanCivilizationDefinitions;  // offset 0x1ba8
    GameCore::Definition::NamedRiverCollection m_NamedRiverDefinitions;  // offset 0x1bc0
    GameCore::Definition::NamedRiverCivilizationCollection m_NamedRiverCivilizationDefinitions;  // offset 0x1bf0
    GameCore::Definition::NamedSeaCollection m_NamedSeaDefinitions;  // offset 0x1c08
    GameCore::Definition::NamedSeaCivilizationCollection m_NamedSeaCivilizationDefinitions;  // offset 0x1c38
    GameCore::Definition::NamedVolcanoCollection m_NamedVolcanoDefinitions;  // offset 0x1c50
    GameCore::Definition::NamedVolcanoCivilizationCollection m_NamedVolcanoCivilizationDefinitions;  // offset 0x1c80
    GameCore::Definition::NodeDefinitionCollection m_NodeDefinitionDefinitions;  // offset 0x1c98
    GameCore::Definition::NotificationCollection m_NotificationDefinitions;  // offset 0x1cc8
    GameCore::Definition::ObsoletePolicyCollection m_ObsoletePolicyDefinitions;  // offset 0x1cf8
    GameCore::Definition::PlotEvalConditionCollection m_PlotEvalConditionDefinitions;  // offset 0x1d10
    GameCore::Definition::PolicyCollection m_PolicyDefinitions;  // offset 0x1d40
    GameCore::Definition::Policy_GovernmentExclusive_XP2Collection m_Policy_GovernmentExclusive_XP2Definitions;  // offset 0x1d70
    GameCore::Definition::Policy_XP1Collection m_Policy_XP1Definitions;  // offset 0x1d88
    GameCore::Definition::PolicyModifierCollection m_PolicyModifierDefinitions;  // offset 0x1db8
    GameCore::Definition::PrevailingWindCollection m_PrevailingWindDefinitions;  // offset 0x1dd0
    GameCore::Definition::ProjectCollection m_ProjectDefinitions;  // offset 0x1de8
    GameCore::Definition::Project_BuildingCostCollection m_Project_BuildingCostDefinitions;  // offset 0x1e18
    GameCore::Definition::Project_GreatPersonPointCollection m_Project_GreatPersonPointDefinitions;  // offset 0x1e30
    GameCore::Definition::Project_MODECollection m_Project_MODEDefinitions;  // offset 0x1e48
    GameCore::Definition::Project_ResourceCostCollection m_Project_ResourceCostDefinitions;  // offset 0x1e78
    GameCore::Definition::Project_XP1Collection m_Project_XP1Definitions;  // offset 0x1e90
    GameCore::Definition::Project_XP2Collection m_Project_XP2Definitions;  // offset 0x1ec0
    GameCore::Definition::Project_YieldConversionCollection m_Project_YieldConversionDefinitions;  // offset 0x1ef0
    GameCore::Definition::ProjectPrereqCollection m_ProjectPrereqDefinitions;  // offset 0x1f08
    GameCore::Definition::ProposalBlockerCollection m_ProposalBlockerDefinitions;  // offset 0x1f20
    GameCore::Definition::ProposalTypeCollection m_ProposalTypeDefinitions;  // offset 0x1f50
    GameCore::Definition::PseudoYieldCollection m_PseudoYieldDefinitions;  // offset 0x1f80
    GameCore::Definition::QuestCollection m_QuestDefinitions;  // offset 0x1fb0
    GameCore::Definition::RandomAgendaCollection m_RandomAgendaDefinitions;  // offset 0x1fe0
    GameCore::Definition::RandomAgenda_XP2Collection m_RandomAgenda_XP2Definitions;  // offset 0x2010
    GameCore::Definition::RandomAgendaCivicTagCollection m_RandomAgendaCivicTagDefinitions;  // offset 0x2040
    GameCore::Definition::RandomAgendaEraTagCollection m_RandomAgendaEraTagDefinitions;  // offset 0x2058
    GameCore::Definition::RandomAgendaForCivicCollection m_RandomAgendaForCivicDefinitions;  // offset 0x2070
    GameCore::Definition::RandomAgendaInEraCollection m_RandomAgendaInEraDefinitions;  // offset 0x20a0
    GameCore::Definition::RandomEventCollection m_RandomEventDefinitions;  // offset 0x20d0
    GameCore::Definition::RandomEvent_DamageCollection m_RandomEvent_DamageDefinitions;  // offset 0x2100
    GameCore::Definition::RandomEvent_DamagedUnitCollection m_RandomEvent_DamagedUnitDefinitions;  // offset 0x2118
    GameCore::Definition::RandomEvent_FeatureCollection m_RandomEvent_FeatureDefinitions;  // offset 0x2130
    GameCore::Definition::RandomEvent_FrequencyCollection m_RandomEvent_FrequencyDefinitions;  // offset 0x2148
    GameCore::Definition::RandomEvent_ImprovementPlacementCollection m_RandomEvent_ImprovementPlacementDefinitions;  // offset 0x2160
    GameCore::Definition::RandomEvent_NotificationCollection m_RandomEvent_NotificationDefinitions;  // offset 0x2178
    GameCore::Definition::RandomEvent_PillagedBuildingCollection m_RandomEvent_PillagedBuildingDefinitions;  // offset 0x2190
    GameCore::Definition::RandomEvent_PillagedDistrictCollection m_RandomEvent_PillagedDistrictDefinitions;  // offset 0x21a8
    GameCore::Definition::RandomEvent_PillagedImprovementCollection m_RandomEvent_PillagedImprovementDefinitions;  // offset 0x21c0
    GameCore::Definition::RandomEvent_TerrainCollection m_RandomEvent_TerrainDefinitions;  // offset 0x21d8
    GameCore::Definition::RandomEvent_YieldCollection m_RandomEvent_YieldDefinitions;  // offset 0x21f0
    GameCore::Definition::RealismSettingCollection m_RealismSettingDefinitions;  // offset 0x2208
    GameCore::Definition::ReligionCollection m_ReligionDefinitions;  // offset 0x2238
    GameCore::Definition::ResolutionCollection m_ResolutionDefinitions;  // offset 0x2268
    GameCore::Definition::ResolutionEffectCollection m_ResolutionEffectDefinitions;  // offset 0x2298
    GameCore::Definition::ResourceCollection m_ResourceDefinitions;  // offset 0x22b0
    GameCore::Definition::Resource_ConditionCollection m_Resource_ConditionDefinitions;  // offset 0x22e0
    GameCore::Definition::Resource_ConsumptionCollection m_Resource_ConsumptionDefinitions;  // offset 0x2310
    GameCore::Definition::Resource_DistributionCollection m_Resource_DistributionDefinitions;  // offset 0x2340
    GameCore::Definition::Resource_HarvestCollection m_Resource_HarvestDefinitions;  // offset 0x2358
    GameCore::Definition::Resource_SeaLuxuryCollection m_Resource_SeaLuxuryDefinitions;  // offset 0x2370
    GameCore::Definition::Resource_SeaStrategicCollection m_Resource_SeaStrategicDefinitions;  // offset 0x2388
    GameCore::Definition::Resource_TradeRouteYieldCollection m_Resource_TradeRouteYieldDefinitions;  // offset 0x23a0
    GameCore::Definition::Resource_ValidFeatureCollection m_Resource_ValidFeatureDefinitions;  // offset 0x23b8
    GameCore::Definition::Resource_YieldChangeCollection m_Resource_YieldChangeDefinitions;  // offset 0x23d0
    GameCore::Definition::ResourceCorporationCollection m_ResourceCorporationDefinitions;  // offset 0x23e8
    GameCore::Definition::ResourceIndustryCollection m_ResourceIndustryDefinitions;  // offset 0x2418
    GameCore::Definition::RouteCollection m_RouteDefinitions;  // offset 0x2448
    GameCore::Definition::Route_ResourceCostCollection m_Route_ResourceCostDefinitions;  // offset 0x2478
    GameCore::Definition::Route_ValidBuildUnitCollection m_Route_ValidBuildUnitDefinitions;  // offset 0x2490
    GameCore::Definition::Route_XP2Collection m_Route_XP2Definitions;  // offset 0x24a8
    GameCore::Definition::SavingTypeCollection m_SavingTypeDefinitions;  // offset 0x24d8
    GameCore::Definition::ScenarioSpecificCommandCollection m_ScenarioSpecificCommandDefinitions;  // offset 0x2508
    GameCore::Definition::ScoringCategoryCollection m_ScoringCategoryDefinitions;  // offset 0x2520
    GameCore::Definition::ScoringLineItemCollection m_ScoringLineItemDefinitions;  // offset 0x2550
    GameCore::Definition::SeasonCollection m_SeasonDefinitions;  // offset 0x2580
    GameCore::Definition::SecretSocietyCollection m_SecretSocietyDefinitions;  // offset 0x25b0
    GameCore::Definition::SettlementPreferenceCollection m_SettlementPreferenceDefinitions;  // offset 0x25e0
    GameCore::Definition::StartBiasFeatureCollection m_StartBiasFeatureDefinitions;  // offset 0x2610
    GameCore::Definition::StartBiasResourceCollection m_StartBiasResourceDefinitions;  // offset 0x2628
    GameCore::Definition::StartBiasRiverCollection m_StartBiasRiverDefinitions;  // offset 0x2640
    GameCore::Definition::StartBiasTerrainCollection m_StartBiasTerrainDefinitions;  // offset 0x2670
    GameCore::Definition::StartEraCollection m_StartEraDefinitions;  // offset 0x2688
    GameCore::Definition::StartEra_XP2Collection m_StartEra_XP2Definitions;  // offset 0x26b8
    GameCore::Definition::StartingBoostedCivicCollection m_StartingBoostedCivicDefinitions;  // offset 0x26e8
    GameCore::Definition::StartingBoostedTechnologyCollection m_StartingBoostedTechnologyDefinitions;  // offset 0x2700
    GameCore::Definition::StartingBuildingCollection m_StartingBuildingDefinitions;  // offset 0x2718
    GameCore::Definition::StartingCivicCollection m_StartingCivicDefinitions;  // offset 0x2730
    GameCore::Definition::StartingGovernmentCollection m_StartingGovernmentDefinitions;  // offset 0x2748
    GameCore::Definition::StrategyCollection m_StrategyDefinitions;  // offset 0x2760
    GameCore::Definition::Strategy_PriorityCollection m_Strategy_PriorityDefinitions;  // offset 0x2790
    GameCore::Definition::Strategy_YieldPriorityCollection m_Strategy_YieldPriorityDefinitions;  // offset 0x27a8
    GameCore::Definition::StrategyConditionCollection m_StrategyConditionDefinitions;  // offset 0x27c0
    GameCore::Definition::TargetTypeCollection m_TargetTypeDefinitions;  // offset 0x27d8
    GameCore::Definition::TechnologyCollection m_TechnologyDefinitions;  // offset 0x2808
    GameCore::Definition::Technology_XP2Collection m_Technology_XP2Definitions;  // offset 0x2838
    GameCore::Definition::TechnologyPrereqCollection m_TechnologyPrereqDefinitions;  // offset 0x2868
    GameCore::Definition::TechnologyRandomCostCollection m_TechnologyRandomCostDefinitions;  // offset 0x2880
    GameCore::Definition::TerrainCollection m_TerrainDefinitions;  // offset 0x2898
    GameCore::Definition::Terrain_YieldChangeCollection m_Terrain_YieldChangeDefinitions;  // offset 0x28c8
    GameCore::Definition::TerrainClassCollection m_TerrainClassDefinitions;  // offset 0x28e0
    GameCore::Definition::TraitCollection m_TraitDefinitions;  // offset 0x2910
    GameCore::Definition::TraitModifierCollection m_TraitModifierDefinitions;  // offset 0x2940
    GameCore::Definition::TriggeredBehaviorTreeCollection m_TriggeredBehaviorTreeDefinitions;  // offset 0x2958
    GameCore::Definition::TurnPhaseCollection m_TurnPhaseDefinitions;  // offset 0x2988
    GameCore::Definition::TurnSegmentCollection m_TurnSegmentDefinitions;  // offset 0x29a0
    GameCore::Definition::TurnTimerCollection m_TurnTimerDefinitions;  // offset 0x29d0
    GameCore::Definition::TypeCollection m_TypeDefinitions;  // offset 0x2a00
    GameCore::Definition::UnitCollection m_UnitDefinitions;  // offset 0x2a30
    GameCore::Definition::Unit_BuildingPrereqCollection m_Unit_BuildingPrereqDefinitions;  // offset 0x2a60
    GameCore::Definition::Unit_MODECollection m_Unit_MODEDefinitions;  // offset 0x2a78
    GameCore::Definition::Unit_RebellionTagCollection m_Unit_RebellionTagDefinitions;  // offset 0x2aa8
    GameCore::Definition::Unit_RockbandResult_XP2Collection m_Unit_RockbandResult_XP2Definitions;  // offset 0x2ac0
    GameCore::Definition::Unit_XP2Collection m_Unit_XP2Definitions;  // offset 0x2af0
    GameCore::Definition::UnitAbilityCollection m_UnitAbilityDefinitions;  // offset 0x2b20
    GameCore::Definition::UnitAbilityModifierCollection m_UnitAbilityModifierDefinitions;  // offset 0x2b50
    GameCore::Definition::UnitAiInfoCollection m_UnitAiInfoDefinitions;  // offset 0x2b68
    GameCore::Definition::UnitAiTypeCollection m_UnitAiTypeDefinitions;  // offset 0x2b80
    GameCore::Definition::UnitCaptureCollection m_UnitCaptureDefinitions;  // offset 0x2bb0
    GameCore::Definition::UnitCommandCollection m_UnitCommandDefinitions;  // offset 0x2bc8
    GameCore::Definition::UnitOperationCollection m_UnitOperationDefinitions;  // offset 0x2bf8
    GameCore::Definition::UnitOperation_XP2Collection m_UnitOperation_XP2Definitions;  // offset 0x2c28
    GameCore::Definition::UnitPromotionCollection m_UnitPromotionDefinitions;  // offset 0x2c58
    GameCore::Definition::UnitPromotionClassCollection m_UnitPromotionClassDefinitions;  // offset 0x2c88
    GameCore::Definition::UnitPromotionPrereqCollection m_UnitPromotionPrereqDefinitions;  // offset 0x2cb8
    GameCore::Definition::UnitReplaceCollection m_UnitReplaceDefinitions;  // offset 0x2cd0
    GameCore::Definition::UnitRetreat_XP1Collection m_UnitRetreat_XP1Definitions;  // offset 0x2d00
    GameCore::Definition::UnitUpgradeCollection m_UnitUpgradeDefinitions;  // offset 0x2d18
    GameCore::Definition::VictoryCollection m_VictoryDefinitions;  // offset 0x2d30
    GameCore::Definition::VisibilityCollection m_VisibilityDefinitions;  // offset 0x2d60
    GameCore::Definition::Visibility_XP2Collection m_Visibility_XP2Definitions;  // offset 0x2d90
    GameCore::Definition::VotingBlockerCollection m_VotingBlockerDefinitions;  // offset 0x2dc0
    GameCore::Definition::WarCollection m_WarDefinitions;  // offset 0x2df0
    GameCore::Definition::WMDCollection m_WMDDefinitions;  // offset 0x2e20
    GameCore::Definition::YieldCollection m_YieldDefinitions;  // offset 0x2e50
};
}
#endif // XP2 scaffold
