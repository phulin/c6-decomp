#include "GameCore/Definition/AgendaTrait.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/Type.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/adjacency_yield_change.hpp"
#include "GameCore/Definition/adjacent_appeal_yield_change.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definition/agenda_preferred_leader.hpp"
#include "GameCore/Definition/agenda_tag.hpp"
#include "GameCore/Definition/ai_operation_type.hpp"
#include "GameCore/Definition/ai_scout_use.hpp"
#include "GameCore/Definition/alliance.hpp"
#include "GameCore/Definition/appeal_housing_change.hpp"
#include "GameCore/Definition/barbarian_tribe.hpp"
#include "GameCore/Definition/barbarian_tribe_extra_unit.hpp"
#include "GameCore/Definition/barbarian_tribe_name.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/belief_class.hpp"
#include "GameCore/Definition/bonus_minor_starting_unit.hpp"
#include "GameCore/Definition/boost_name.hpp"
#include "GameCore/Definition/building.hpp"
#include "GameCore/Definition/building_build_charge_production.hpp"
#include "GameCore/Definition/building_citizen_yield_change.hpp"
#include "GameCore/Definition/building_condition.hpp"
#include "GameCore/Definition/building_great_person_point.hpp"
#include "GameCore/Definition/building_great_work.hpp"
#include "GameCore/Definition/building_replace.hpp"
#include "GameCore/Definition/building_resource_cost.hpp"
#include "GameCore/Definition/building_tourism_bomb_xp2.hpp"
#include "GameCore/Definition/building_yield_change.hpp"
#include "GameCore/Definition/building_yield_change_bonus_with_power.hpp"
#include "GameCore/Definition/building_yield_district_copy.hpp"
#include "GameCore/Definition/building_yield_per_era.hpp"
#include "GameCore/Definition/civic_prereq.hpp"
#include "GameCore/Definition/civic_random_cost.hpp"
#include "GameCore/Definition/civic_xp2.hpp"
#include "GameCore/Definition/civilization.hpp"
#include "GameCore/Definition/civilization_citizen_name.hpp"
#include "GameCore/Definition/civilization_level.hpp"
#include "GameCore/Definition/coastal_lowland.hpp"
#include "GameCore/Definition/commemoration_type.hpp"
#include "GameCore/Definition/continent.hpp"
#include "GameCore/Definition/deal_item.hpp"
#include "GameCore/Definition/defeat.hpp"
#include "GameCore/Definition/deforestation_effect.hpp"
#include "GameCore/Definition/deforestation_level.hpp"
#include "GameCore/Definition/difficulty.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"
#include "GameCore/Definition/diplomatic_action_xp1.hpp"
#include "GameCore/Definition/diplomatic_action_xp2.hpp"
#include "GameCore/Definition/diplomatic_state.hpp"
#include "GameCore/Definition/diplomatic_state_action.hpp"
#include "GameCore/Definition/diplomatic_state_transition.hpp"
#include "GameCore/Definition/diplomatic_visibility_source.hpp"
#include "GameCore/Definition/diplomatic_visibility_source_xp1.hpp"
#include "GameCore/Definition/discussion.hpp"
#include "GameCore/Definition/district.hpp"
#include "GameCore/Definition/district_build_charge_production.hpp"
#include "GameCore/Definition/district_citizen_great_person_point.hpp"
#include "GameCore/Definition/district_citizen_yield_change.hpp"
#include "GameCore/Definition/district_great_person_point.hpp"
#include "GameCore/Definition/district_replace.hpp"
#include "GameCore/Definition/district_trade_route_yield.hpp"
#include "GameCore/Definition/district_xp2.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"
#include "GameCore/Definition/emergency_alliance_xp2.hpp"
#include "GameCore/Definition/emergency_buff.hpp"
#include "GameCore/Definition/emergency_reward.hpp"
#include "GameCore/Definition/emergency_score_source.hpp"
#include "GameCore/Definition/era.hpp"
#include "GameCore/Definition/era_xp1.hpp"
#include "GameCore/Definition/era_xp2.hpp"
#include "GameCore/Definition/excluded_adjacency.hpp"
#include "GameCore/Definition/excluded_district.hpp"
#include "GameCore/Definition/excluded_great_person_class.hpp"
#include "GameCore/Definition/feature_adjacent_yield.hpp"
#include "GameCore/Definition/feature_floodplain.hpp"
#include "GameCore/Definition/feature_remove.hpp"
#include "GameCore/Definition/feature_xp2.hpp"
#include "GameCore/Definition/feature_yield_change.hpp"
#include "GameCore/Definition/game_speed_duration.hpp"
#include "GameCore/Definition/game_speed_scaling.hpp"
#include "GameCore/Definition/game_speed_turn.hpp"
#include "GameCore/Definition/goody_hut.hpp"
#include "GameCore/Definition/goody_hut_sub_type.hpp"
#include "GameCore/Definition/goody_hut_sub_type_xp2.hpp"
#include "GameCore/Definition/government_bonus_name.hpp"
#include "GameCore/Definition/government_slot.hpp"
#include "GameCore/Definition/government_slot_count.hpp"
#include "GameCore/Definition/government_tier.hpp"
#include "GameCore/Definition/government_xp2.hpp"
#include "GameCore/Definition/governor_promotion.hpp"
#include "GameCore/Definition/governor_promotion_condition.hpp"
#include "GameCore/Definition/governor_promotion_modifier.hpp"
#include "GameCore/Definition/governor_replace.hpp"
#include "GameCore/Definition/governor_xp2.hpp"
#include "GameCore/Definition/great_person_class.hpp"
#include "GameCore/Definition/great_person_individual.hpp"
#include "GameCore/Definition/great_work.hpp"
#include "GameCore/Definition/great_work_mode.hpp"
#include "GameCore/Definition/great_work_object_type.hpp"
#include "GameCore/Definition/great_work_slot_type.hpp"
#include "GameCore/Definition/great_work_valid_sub_type.hpp"
#include "GameCore/Definition/great_work_yield_change.hpp"
#include "GameCore/Definition/happiness.hpp"
#include "GameCore/Definition/happiness_xp1.hpp"
#include "GameCore/Definition/improvement.hpp"
#include "GameCore/Definition/improvement_adjacency.hpp"
#include "GameCore/Definition/improvement_bonus_yield_change.hpp"
#include "GameCore/Definition/improvement_invalid_adjacent_feature.hpp"
#include "GameCore/Definition/improvement_mode.hpp"
#include "GameCore/Definition/improvement_tourism.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_resource.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_terrain.hpp"
#include "GameCore/Definition/improvement_valid_build_unit.hpp"
#include "GameCore/Definition/improvement_valid_feature.hpp"
#include "GameCore/Definition/improvement_valid_resource.hpp"
#include "GameCore/Definition/improvement_valid_terrain.hpp"
#include "GameCore/Definition/improvement_yield_change.hpp"
#include "GameCore/Definition/improvement_yields_outside_territory.hpp"
#include "GameCore/Definition/leader.hpp"
#include "GameCore/Definition/leader_xp2.hpp"
#include "GameCore/Definition/loyalty_level.hpp"
#include "GameCore/Definition/major_starting_unit.hpp"
#include "GameCore/Definition/map.hpp"
#include "GameCore/Definition/map_great_person_class.hpp"
#include "GameCore/Definition/map_xp2.hpp"
#include "GameCore/Definition/minor_civ_bonus.hpp"
#include "GameCore/Definition/moment.hpp"
#include "GameCore/Definition/month.hpp"
#include "GameCore/Definition/mutually_exclusive_building.hpp"
#include "GameCore/Definition/mutually_exclusive_district.hpp"
#include "GameCore/Definition/named_desert.hpp"
#include "GameCore/Definition/named_desert_civilization.hpp"
#include "GameCore/Definition/named_lake.hpp"
#include "GameCore/Definition/named_lake_civilization.hpp"
#include "GameCore/Definition/named_mountain.hpp"
#include "GameCore/Definition/named_mountain_civilization.hpp"
#include "GameCore/Definition/named_ocean.hpp"
#include "GameCore/Definition/named_ocean_civilization.hpp"
#include "GameCore/Definition/named_river.hpp"
#include "GameCore/Definition/named_river_civilization.hpp"
#include "GameCore/Definition/named_sea.hpp"
#include "GameCore/Definition/named_sea_civilization.hpp"
#include "GameCore/Definition/named_volcano.hpp"
#include "GameCore/Definition/named_volcano_civilization.hpp"
#include "GameCore/Definition/notification.hpp"
#include "GameCore/Definition/obsolete_policy.hpp"
#include "GameCore/Definition/policy.hpp"
#include "GameCore/Definition/policy_government_exclusive_xp2.hpp"
#include "GameCore/Definition/policy_xp1.hpp"
#include "GameCore/Definition/prevailing_wind.hpp"
#include "GameCore/Definition/project_building_cost.hpp"
#include "GameCore/Definition/project_great_person_point.hpp"
#include "GameCore/Definition/project_mode.hpp"
#include "GameCore/Definition/project_prereq.hpp"
#include "GameCore/Definition/project_resource_cost.hpp"
#include "GameCore/Definition/project_xp1.hpp"
#include "GameCore/Definition/project_xp2.hpp"
#include "GameCore/Definition/project_yield_conversion.hpp"
#include "GameCore/Definition/pseudo_yield.hpp"
#include "GameCore/Definition/quest.hpp"
#include "GameCore/Definition/random_agenda.hpp"
#include "GameCore/Definition/random_agenda_for_civic.hpp"
#include "GameCore/Definition/random_agenda_in_era.hpp"
#include "GameCore/Definition/random_agenda_xp2.hpp"
#include "GameCore/Definition/random_event.hpp"
#include "GameCore/Definition/random_event_damage.hpp"
#include "GameCore/Definition/random_event_damaged_unit.hpp"
#include "GameCore/Definition/random_event_feature.hpp"
#include "GameCore/Definition/random_event_frequency.hpp"
#include "GameCore/Definition/random_event_improvement_placement.hpp"
#include "GameCore/Definition/random_event_notification.hpp"
#include "GameCore/Definition/random_event_pillaged_building.hpp"
#include "GameCore/Definition/random_event_pillaged_district.hpp"
#include "GameCore/Definition/random_event_pillaged_improvement.hpp"
#include "GameCore/Definition/random_event_terrain.hpp"
#include "GameCore/Definition/random_event_yield.hpp"
#include "GameCore/Definition/realism_setting.hpp"
#include "GameCore/Definition/religion.hpp"
#include "GameCore/Definition/resolution_effect.hpp"
#include "GameCore/Definition/resource_condition.hpp"
#include "GameCore/Definition/resource_harvest.hpp"
#include "GameCore/Definition/resource_industry.hpp"
#include "GameCore/Definition/resource_yield_change.hpp"
#include "GameCore/Definition/route_valid_build_unit.hpp"
#include "GameCore/Definition/scoring_category.hpp"
#include "GameCore/Definition/season.hpp"
#include "GameCore/Definition/start_era_xp2.hpp"
#include "GameCore/Definition/starting_boosted_civic.hpp"
#include "GameCore/Definition/starting_boosted_technology.hpp"
#include "GameCore/Definition/starting_building.hpp"
#include "GameCore/Definition/starting_civic.hpp"
#include "GameCore/Definition/starting_government.hpp"
#include "GameCore/Definition/target_type.hpp"
#include "GameCore/Definition/technology_prereq.hpp"
#include "GameCore/Definition/technology_random_cost.hpp"
#include "GameCore/Definition/technology_xp2.hpp"
#include "GameCore/Definition/terrain_class.hpp"
#include "GameCore/Definition/terrain_yield_change.hpp"
#include "GameCore/Definition/trait.hpp"
#include "GameCore/Definition/unit.hpp"
#include "GameCore/Definition/unit_ability.hpp"
#include "GameCore/Definition/unit_building_prereq.hpp"
#include "GameCore/Definition/unit_capture.hpp"
#include "GameCore/Definition/unit_command.hpp"
#include "GameCore/Definition/unit_mode.hpp"
#include "GameCore/Definition/unit_operation_xp2.hpp"
#include "GameCore/Definition/unit_promotion.hpp"
#include "GameCore/Definition/unit_promotion_class.hpp"
#include "GameCore/Definition/unit_promotion_prereq.hpp"
#include "GameCore/Definition/unit_rebellion_tag.hpp"
#include "GameCore/Definition/unit_replace.hpp"
#include "GameCore/Definition/unit_retreat_xp1.hpp"
#include "GameCore/Definition/unit_rockband_result_xp2.hpp"
#include "GameCore/Definition/unit_upgrade.hpp"
#include "GameCore/Definition/unit_xp2.hpp"
#include "GameCore/Definition/victory.hpp"
#include "GameCore/Definition/visibility.hpp"
#include "GameCore/Definition/war.hpp"
#include "GameCore/Definition/yield.hpp"

#include <memory>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace GameCore::Definition;

template<class Row>
void check_row() {
    static_assert(std::has_virtual_destructor_v<Row>);
    Row local;
    if (local.FindProperty(42)) throw std::runtime_error("bound stack row properties");
    std::unique_ptr<IProperties> heap = std::make_unique<Row>();
    if (heap->FindProperty(42) || dynamic_cast<Row*>(heap.get()) == nullptr)
        throw std::runtime_error("invalid heap row");
    heap.reset();
}
}

int main() {
    check_row<Adjacency_YieldChange>();
    check_row<Adjacent_AppealYieldChange>();
    check_row<Agenda>();
    check_row<AgendaPreferredLeader>();
    check_row<AgendaTag>();
    check_row<AiOperationType>();
    check_row<AiScoutUse>();
    check_row<Alliance>();
    check_row<AppealHousingChange>();
    check_row<BarbarianTribe>();
    check_row<BarbarianTribeName>();
    check_row<BarbarianTribe_ExtraUnit>();
    check_row<Belief>();
    check_row<BonusMinorStartingUnit>();
    check_row<BoostName>();
    check_row<Building>();
    check_row<BuildingCondition>();
    check_row<BuildingReplace>();
    check_row<Building_BuildChargeProduction>();
    check_row<Building_CitizenYieldChange>();
    check_row<Building_GreatPersonPoint>();
    check_row<Building_GreatWork>();
    check_row<Building_ResourceCost>();
    check_row<Building_TourismBomb_XP2>();
    check_row<Building_YieldChange>();
    check_row<Building_YieldChangeBonusWithPower>();
    check_row<Building_YieldDistrictCopy>();
    check_row<Building_YieldPerEra>();
    check_row<CivicPrereq>();
    check_row<CivicRandomCost>();
    check_row<Civic_XP2>();
    check_row<Civilization>();
    check_row<CivilizationCitizenName>();
    check_row<CivilizationLevel>();
    check_row<CoastalLowland>();
    check_row<CommemorationType>();
    check_row<Continent>();
    check_row<DealItem>();
    check_row<Defeat>();
    check_row<DeforestationEffect>();
    check_row<DeforestationLevel>();
    check_row<Difficulty>();
    check_row<DiplomaticAction>();
    check_row<DiplomaticAction_XP1>();
    check_row<DiplomaticAction_XP2>();
    check_row<DiplomaticState>();
    check_row<DiplomaticStateAction>();
    check_row<DiplomaticVisibilitySource>();
    check_row<DiplomaticVisibilitySource_XP1>();
    check_row<Discussion>();
    check_row<District>();
    check_row<DistrictReplace>();
    check_row<District_BuildChargeProduction>();
    check_row<District_CitizenGreatPersonPoint>();
    check_row<District_CitizenYieldChange>();
    check_row<District_GreatPersonPoint>();
    check_row<District_TradeRouteYield>();
    check_row<District_XP2>();
    check_row<EmergencyAlliance>();
    check_row<EmergencyAlliance_XP2>();
    check_row<EmergencyBuff>();
    check_row<EmergencyReward>();
    check_row<EmergencyScoreSource>();
    check_row<Era>();
    check_row<Era_XP1>();
    check_row<Era_XP2>();
    check_row<ExcludedAdjacency>();
    check_row<ExcludedDistrict>();
    check_row<ExcludedGreatPersonClass>();
    check_row<Feature_AdjacentYield>();
    check_row<Feature_Floodplain>();
    check_row<Feature_Remove>();
    check_row<Feature_XP2>();
    check_row<Feature_YieldChange>();
    check_row<GameSpeed_Duration>();
    check_row<GameSpeed_Scaling>();
    check_row<GameSpeed_Turn>();
    check_row<GoodyHut>();
    check_row<GoodyHutSubType>();
    check_row<GoodyHutSubType_XP2>();
    check_row<GovernmentBonusName>();
    check_row<GovernmentSlot>();
    check_row<GovernmentTier>();
    check_row<Government_SlotCount>();
    check_row<Government_XP2>();
    check_row<GovernorPromotion>();
    check_row<GovernorPromotionCondition>();
    check_row<GovernorPromotionModifier>();
    check_row<GovernorReplace>();
    check_row<Governor_XP2>();
    check_row<GreatPersonClass>();
    check_row<GreatPersonIndividual>();
    check_row<GreatWork>();
    check_row<GreatWorkObjectType>();
    check_row<GreatWorkSlotType>();
    check_row<GreatWork_MODE>();
    check_row<GreatWork_ValidSubType>();
    check_row<GreatWork_YieldChange>();
    check_row<Happiness>();
    check_row<Happiness_XP1>();
    check_row<Improvement>();
    check_row<Improvement_Adjacency>();
    check_row<Improvement_BonusYieldChange>();
    check_row<Improvement_InvalidAdjacentFeature>();
    check_row<Improvement_MODE>();
    check_row<Improvement_Tourism>();
    check_row<Improvement_ValidAdjacentResource>();
    check_row<Improvement_ValidAdjacentTerrain>();
    check_row<Improvement_ValidBuildUnit>();
    check_row<Improvement_ValidFeature>();
    check_row<Improvement_ValidResource>();
    check_row<Improvement_ValidTerrain>();
    check_row<Improvement_YieldChange>();
    check_row<Improvement_YieldsOutsideTerritory>();
    check_row<Leader>();
    check_row<Leader_XP2>();
    check_row<LoyaltyLevel>();
    check_row<MajorStartingUnit>();
    check_row<Map>();
    check_row<Map_GreatPersonClass>();
    check_row<Map_XP2>();
    check_row<MinorCivBonus>();
    check_row<Moment>();
    check_row<MutuallyExclusiveBuilding>();
    check_row<MutuallyExclusiveDistrict>();
    check_row<NamedDesert>();
    check_row<NamedDesertCivilization>();
    check_row<NamedLake>();
    check_row<NamedLakeCivilization>();
    check_row<NamedMountain>();
    check_row<NamedMountainCivilization>();
    check_row<NamedOcean>();
    check_row<NamedOceanCivilization>();
    check_row<NamedRiver>();
    check_row<NamedRiverCivilization>();
    check_row<NamedSea>();
    check_row<NamedSeaCivilization>();
    check_row<NamedVolcano>();
    check_row<NamedVolcanoCivilization>();
    check_row<Notification>();
    check_row<ObsoletePolicy>();
    check_row<Policy>();
    check_row<Policy_GovernmentExclusive_XP2>();
    check_row<Policy_XP1>();
    check_row<PrevailingWind>();
    check_row<ProjectPrereq>();
    check_row<Project_BuildingCost>();
    check_row<Project_GreatPersonPoint>();
    check_row<Project_MODE>();
    check_row<Project_ResourceCost>();
    check_row<Project_XP1>();
    check_row<Project_XP2>();
    check_row<Project_YieldConversion>();
    check_row<PseudoYield>();
    check_row<Quest>();
    check_row<RandomAgenda>();
    check_row<RandomAgendaForCivic>();
    check_row<RandomAgendaInEra>();
    check_row<RandomAgenda_XP2>();
    check_row<RandomEvent>();
    check_row<RandomEvent_Damage>();
    check_row<RandomEvent_DamagedUnit>();
    check_row<RandomEvent_Feature>();
    check_row<RandomEvent_Frequency>();
    check_row<RandomEvent_ImprovementPlacement>();
    check_row<RandomEvent_Notification>();
    check_row<RandomEvent_PillagedBuilding>();
    check_row<RandomEvent_PillagedDistrict>();
    check_row<RandomEvent_PillagedImprovement>();
    check_row<RandomEvent_Terrain>();
    check_row<RandomEvent_Yield>();
    check_row<RealismSetting>();
    check_row<Religion>();
    check_row<ResolutionEffect>();
    check_row<ResourceIndustry>();
    check_row<Resource_Condition>();
    check_row<Resource_Harvest>();
    check_row<Resource_YieldChange>();
    check_row<Route_ValidBuildUnit>();
    check_row<ScoringCategory>();
    check_row<StartEra_XP2>();
    check_row<StartingBoostedCivic>();
    check_row<StartingBoostedTechnology>();
    check_row<StartingBuilding>();
    check_row<StartingCivic>();
    check_row<StartingGovernment>();
    check_row<TargetType>();
    check_row<TechnologyPrereq>();
    check_row<TechnologyRandomCost>();
    check_row<Technology_XP2>();
    check_row<TerrainClass>();
    check_row<Terrain_YieldChange>();
    check_row<Trait>();
    check_row<Unit>();
    check_row<UnitAbility>();
    check_row<UnitCapture>();
    check_row<UnitCommand>();
    check_row<UnitOperation_XP2>();
    check_row<UnitPromotion>();
    check_row<UnitPromotionClass>();
    check_row<UnitPromotionPrereq>();
    check_row<UnitReplace>();
    check_row<UnitRetreat_XP1>();
    check_row<UnitUpgrade>();
    check_row<Unit_BuildingPrereq>();
    check_row<Unit_MODE>();
    check_row<Unit_RebellionTag>();
    check_row<Unit_RockbandResult_XP2>();
    check_row<Unit_XP2>();
    check_row<Victory>();
    check_row<Visibility>();
    check_row<War>();
    check_row<Yield>();
    check_row<AgendaTrait>();
    check_row<AiBuildSpecialization>();
    check_row<AiEvent>();
    check_row<AiList>();
    check_row<AllianceEffect>();
    check_row<AllowedMove>();
    check_row<BarbarianAttackForce>();
    check_row<BarbarianTribeForce>();
    check_row<BarbarianTribe_MapCondition>();
    check_row<BarbarianTribe_MapConditionSet>();
    check_row<BarbarianTribe_UnitCondition>();
    check_row<BehaviorTree>();
    check_row<BeliefClass>();
    check_row<BoostHandler>();
    check_row<BuildingPrereq>();
    check_row<Calendar>();
    check_row<CityEvent>();
    check_row<CityName>();
    check_row<CivilizationLeader>();
    check_row<CivilizationTrait>();
    check_row<CommemorationModifiers>();
    check_row<ComplimentModifiers>();
    check_row<CongressAiChange>();
    check_row<CorporationName>();
    check_row<DiplomaticStartState>();
    check_row<DiplomaticStateTransition>();
    check_row<DiplomaticTrigger>();
    check_row<DiplomaticTriggeredTransition>();
    check_row<DiplomaticTriggers_RequiredState>();
    check_row<EmergencyGoalText>();
    check_row<EmergencyText>();
    check_row<ExclusiveAgenda>();
    check_row<FavoredReligion>();
    check_row<Feature_UnitMovement>();
    check_row<Flavor>();
    check_row<Gossip>();
    check_row<GovernorModifiers>();
    check_row<GovernorPromotionPrereq>();
    check_row<GovernorPromotionSet>();
    check_row<GreatWorkModifier>();
    check_row<GreatWork_ImprovementType>();
    check_row<HeroClass>();
    check_row<HeroClassProgression>();
    check_row<HeroClassUnitCommand>();
    check_row<Kind>();
    check_row<LeaderTrait>();
    check_row<MapTemperature>();
    check_row<MomentDataType>();
    check_row<MomentIllustration>();
    check_row<MomentIllustrationType>();
    check_row<Month>();
    check_row<NodeDefinition>();
    check_row<PlotEvalCondition>();
    check_row<PolicyModifier>();
    check_row<ProposalBlocker>();
    check_row<ProposalType>();
    check_row<RandomAgendaCivicTag>();
    check_row<RandomAgendaEraTag>();
    check_row<ResourceCorporation>();
    check_row<Resource_Distribution>();
    check_row<Resource_SeaLuxury>();
    check_row<Resource_SeaStrategic>();
    check_row<Resource_TradeRouteYield>();
    check_row<SavingType>();
    check_row<ScenarioSpecificCommand>();
    check_row<Season>();
    check_row<SecretSociety>();
    check_row<SettlementPreference>();
    check_row<StartBiasFeature>();
    check_row<StartBiasResource>();
    check_row<StartBiasRiver>();
    check_row<StartBiasTerrain>();
    check_row<Strategy>();
    check_row<StrategyCondition>();
    check_row<Strategy_Priority>();
    check_row<Strategy_YieldPriority>();
    check_row<TraitModifier>();
    check_row<TriggeredBehaviorTree>();
    check_row<TurnTimer>();
    check_row<Type>();
    check_row<UnitAbilityModifier>();
    check_row<UnitAiInfo>();
    check_row<UnitAiType>();
    check_row<Visibility_XP2>();
    check_row<VotingBlocker>();
    check_row<WMD>();
}
