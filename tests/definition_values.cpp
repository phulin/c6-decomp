#include "c6/builder_operations.hpp"
#include "c6/civics.hpp"
#include "c6/definition/definition_adjacency_yield_change.hpp"
#include "c6/definition/definition_adjacent_appeal_yield_change.hpp"
#include "c6/definition/definition_agenda.hpp"
#include "c6/definition/definition_agenda_preferred_leader.hpp"
#include "c6/definition/definition_agenda_tag.hpp"
#include "c6/definition/definition_ai_operation_type.hpp"
#include "c6/definition/definition_ai_scout_use.hpp"
#include "c6/definition/definition_alliance.hpp"
#include "c6/definition/definition_appeal_housing_change.hpp"
#include "c6/definition/definition_barbarian_tribe.hpp"
#include "c6/definition/definition_barbarian_tribe_extra_unit.hpp"
#include "c6/definition/definition_barbarian_tribe_name.hpp"
#include "c6/definition/definition_belief.hpp"
#include "c6/definition/definition_bonus_minor_starting_unit.hpp"
#include "c6/definition/definition_boost_name.hpp"
#include "c6/definition/definition_building.hpp"
#include "c6/definition/definition_building_build_charge_production.hpp"
#include "c6/definition/definition_building_citizen_yield_change.hpp"
#include "c6/definition/definition_building_condition.hpp"
#include "c6/definition/definition_building_great_person_point.hpp"
#include "c6/definition/definition_building_great_work.hpp"
#include "c6/definition/definition_building_replace.hpp"
#include "c6/definition/definition_building_resource_cost.hpp"
#include "c6/definition/definition_building_tourism_bomb_xp2.hpp"
#include "c6/definition/definition_building_yield_change.hpp"
#include "c6/definition/definition_building_yield_change_bonus_with_power.hpp"
#include "c6/definition/definition_building_yield_district_copy.hpp"
#include "c6/definition/definition_building_yield_per_era.hpp"
#include "c6/definition/definition_civic_prereq.hpp"
#include "c6/definition/definition_civic_random_cost.hpp"
#include "c6/definition/definition_civic_xp2.hpp"
#include "c6/definition/definition_civilization.hpp"
#include "c6/definition/definition_civilization_citizen_name.hpp"
#include "c6/definition/definition_civilization_level.hpp"
#include "c6/definition/definition_coastal_lowland.hpp"
#include "c6/definition/definition_commemoration_type.hpp"
#include "c6/definition/definition_continent.hpp"
#include "c6/definition/definition_deal_item.hpp"
#include "c6/definition/definition_defeat.hpp"
#include "c6/definition/definition_deforestation_effect.hpp"
#include "c6/definition/definition_deforestation_level.hpp"
#include "c6/definition/definition_difficulty.hpp"
#include "c6/definition/definition_diplomatic_action.hpp"
#include "c6/definition/definition_diplomatic_action_xp1.hpp"
#include "c6/definition/definition_diplomatic_action_xp2.hpp"
#include "c6/definition/definition_diplomatic_state.hpp"
#include "c6/definition/definition_diplomatic_state_action.hpp"
#include "c6/definition/definition_diplomatic_visibility_source.hpp"
#include "c6/definition/definition_diplomatic_visibility_source_xp1.hpp"
#include "c6/definition/definition_discussion.hpp"
#include "c6/definition/definition_district.hpp"
#include "c6/definition/definition_district_adjacency.hpp"
#include "c6/definition/definition_district_build_charge_production.hpp"
#include "c6/definition/definition_district_citizen_great_person_point.hpp"
#include "c6/definition/definition_district_citizen_yield_change.hpp"
#include "c6/definition/definition_district_great_person_point.hpp"
#include "c6/definition/definition_district_replace.hpp"
#include "c6/definition/definition_district_trade_route_yield.hpp"
#include "c6/definition/definition_district_xp2.hpp"
#include "c6/definition/definition_emergency_alliance.hpp"
#include "c6/definition/definition_emergency_alliance_xp2.hpp"
#include "c6/definition/definition_emergency_buff.hpp"
#include "c6/definition/definition_emergency_reward.hpp"
#include "c6/definition/definition_emergency_score_source.hpp"
#include "c6/definition/definition_era.hpp"
#include "c6/definition/definition_era_xp1.hpp"
#include "c6/definition/definition_era_xp2.hpp"
#include "c6/definition/definition_excluded_adjacency.hpp"
#include "c6/definition/definition_excluded_district.hpp"
#include "c6/definition/definition_excluded_great_person_class.hpp"
#include "c6/definition/definition_feature_adjacent_yield.hpp"
#include "c6/definition/definition_feature_floodplain.hpp"
#include "c6/definition/definition_feature_remove.hpp"
#include "c6/definition/definition_feature_xp2.hpp"
#include "c6/definition/definition_feature_yield_change.hpp"
#include "c6/definition/definition_game_speed_duration.hpp"
#include "c6/definition/definition_game_speed_scaling.hpp"
#include "c6/definition/definition_game_speed_turn.hpp"
#include "c6/definition/definition_goody_hut.hpp"
#include "c6/definition/definition_goody_hut_sub_type.hpp"
#include "c6/definition/definition_goody_hut_sub_type_xp2.hpp"
#include "c6/definition/definition_government_bonus_name.hpp"
#include "c6/definition/definition_government_slot.hpp"
#include "c6/definition/definition_government_slot_count.hpp"
#include "c6/definition/definition_government_tier.hpp"
#include "c6/definition/definition_government_xp2.hpp"
#include "c6/definition/definition_governor_promotion.hpp"
#include "c6/definition/definition_governor_promotion_condition.hpp"
#include "c6/definition/definition_governor_promotion_modifier.hpp"
#include "c6/definition/definition_governor_replace.hpp"
#include "c6/definition/definition_governor_xp2.hpp"
#include "c6/definition/definition_great_person_class.hpp"
#include "c6/definition/definition_great_person_individual.hpp"
#include "c6/definition/definition_great_work.hpp"
#include "c6/definition/definition_great_work_mode.hpp"
#include "c6/definition/definition_great_work_object_type.hpp"
#include "c6/definition/definition_great_work_slot_type.hpp"
#include "c6/definition/definition_great_work_valid_sub_type.hpp"
#include "c6/definition/definition_great_work_yield_change.hpp"
#include "c6/definition/definition_happiness.hpp"
#include "c6/definition/definition_happiness_xp1.hpp"
#include "c6/definition/definition_improvement.hpp"
#include "c6/definition/definition_improvement_adjacency.hpp"
#include "c6/definition/definition_improvement_bonus_yield_change.hpp"
#include "c6/definition/definition_improvement_invalid_adjacent_feature.hpp"
#include "c6/definition/definition_improvement_mode.hpp"
#include "c6/definition/definition_improvement_tourism.hpp"
#include "c6/definition/definition_improvement_valid_adjacent_resource.hpp"
#include "c6/definition/definition_improvement_valid_adjacent_terrain.hpp"
#include "c6/definition/definition_improvement_valid_build_unit.hpp"
#include "c6/definition/definition_improvement_valid_feature.hpp"
#include "c6/definition/definition_improvement_valid_resource.hpp"
#include "c6/definition/definition_improvement_valid_terrain.hpp"
#include "c6/definition/definition_improvement_yield_change.hpp"
#include "c6/definition/definition_improvement_yields_outside_territory.hpp"
#include "c6/definition/definition_leader.hpp"
#include "c6/definition/definition_leader_xp2.hpp"
#include "c6/definition/definition_loyalty_level.hpp"
#include "c6/definition/definition_major_starting_unit.hpp"
#include "c6/definition/definition_map.hpp"
#include "c6/definition/definition_map_great_person_class.hpp"
#include "c6/definition/definition_map_xp2.hpp"
#include "c6/definition/definition_minor_civ_bonus.hpp"
#include "c6/definition/definition_moment.hpp"
#include "c6/definition/definition_mutually_exclusive_building.hpp"
#include "c6/definition/definition_mutually_exclusive_district.hpp"
#include "c6/definition/definition_named_desert.hpp"
#include "c6/definition/definition_named_desert_civilization.hpp"
#include "c6/definition/definition_named_lake.hpp"
#include "c6/definition/definition_named_lake_civilization.hpp"
#include "c6/definition/definition_named_mountain.hpp"
#include "c6/definition/definition_named_mountain_civilization.hpp"
#include "c6/definition/definition_named_ocean.hpp"
#include "c6/definition/definition_named_ocean_civilization.hpp"
#include "c6/definition/definition_named_river.hpp"
#include "c6/definition/definition_named_river_civilization.hpp"
#include "c6/definition/definition_named_sea.hpp"
#include "c6/definition/definition_named_sea_civilization.hpp"
#include "c6/definition/definition_named_volcano.hpp"
#include "c6/definition/definition_named_volcano_civilization.hpp"
#include "c6/definition/definition_notification.hpp"
#include "c6/definition/definition_obsolete_policy.hpp"
#include "c6/definition/definition_policy.hpp"
#include "c6/definition/definition_policy_government_exclusive_xp2.hpp"
#include "c6/definition/definition_policy_xp1.hpp"
#include "c6/definition/definition_prevailing_wind.hpp"
#include "c6/definition/definition_project_building_cost.hpp"
#include "c6/definition/definition_project_great_person_point.hpp"
#include "c6/definition/definition_project_mode.hpp"
#include "c6/definition/definition_project_prereq.hpp"
#include "c6/definition/definition_project_resource_cost.hpp"
#include "c6/definition/definition_project_xp1.hpp"
#include "c6/definition/definition_project_xp2.hpp"
#include "c6/definition/definition_project_yield_conversion.hpp"
#include "c6/definition/definition_pseudo_yield.hpp"
#include "c6/definition/definition_quest.hpp"
#include "c6/definition/definition_random_agenda.hpp"
#include "c6/definition/definition_random_agenda_for_civic.hpp"
#include "c6/definition/definition_random_agenda_in_era.hpp"
#include "c6/definition/definition_random_agenda_xp2.hpp"
#include "c6/definition/definition_random_event.hpp"
#include "c6/definition/definition_random_event_damage.hpp"
#include "c6/definition/definition_random_event_damaged_unit.hpp"
#include "c6/definition/definition_random_event_feature.hpp"
#include "c6/definition/definition_random_event_frequency.hpp"
#include "c6/definition/definition_random_event_improvement_placement.hpp"
#include "c6/definition/definition_random_event_notification.hpp"
#include "c6/definition/definition_random_event_pillaged_building.hpp"
#include "c6/definition/definition_random_event_pillaged_district.hpp"
#include "c6/definition/definition_random_event_pillaged_improvement.hpp"
#include "c6/definition/definition_random_event_terrain.hpp"
#include "c6/definition/definition_random_event_yield.hpp"
#include "c6/definition/definition_realism_setting.hpp"
#include "c6/definition/definition_religion.hpp"
#include "c6/definition/definition_resolution_effect.hpp"
#include "c6/definition/definition_resource_condition.hpp"
#include "c6/definition/definition_resource_harvest.hpp"
#include "c6/definition/definition_resource_industry.hpp"
#include "c6/definition/definition_resource_yield_change.hpp"
#include "c6/definition/definition_route_valid_build_unit.hpp"
#include "c6/definition/definition_scoring_category.hpp"
#include "c6/definition/definition_start_era_xp2.hpp"
#include "c6/definition/definition_starting_boosted_civic.hpp"
#include "c6/definition/definition_starting_boosted_technology.hpp"
#include "c6/definition/definition_starting_building.hpp"
#include "c6/definition/definition_starting_civic.hpp"
#include "c6/definition/definition_starting_government.hpp"
#include "c6/definition/definition_target_type.hpp"
#include "c6/definition/definition_technology_prereq.hpp"
#include "c6/definition/definition_technology_random_cost.hpp"
#include "c6/definition/definition_technology_xp2.hpp"
#include "c6/definition/definition_terrain_class.hpp"
#include "c6/definition/definition_terrain_yield_change.hpp"
#include "c6/definition/definition_trait.hpp"
#include "c6/definition/definition_unit.hpp"
#include "c6/definition/definition_unit_ability.hpp"
#include "c6/definition/definition_unit_building_prereq.hpp"
#include "c6/definition/definition_unit_capture.hpp"
#include "c6/definition/definition_unit_command.hpp"
#include "c6/definition/definition_unit_mode.hpp"
#include "c6/definition/definition_unit_operation_xp2.hpp"
#include "c6/definition/definition_unit_promotion.hpp"
#include "c6/definition/definition_unit_promotion_class.hpp"
#include "c6/definition/definition_unit_promotion_prereq.hpp"
#include "c6/definition/definition_unit_rebellion_tag.hpp"
#include "c6/definition/definition_unit_replace.hpp"
#include "c6/definition/definition_unit_retreat_xp1.hpp"
#include "c6/definition/definition_unit_rockband_result_xp2.hpp"
#include "c6/definition/definition_unit_upgrade.hpp"
#include "c6/definition/definition_unit_xp2.hpp"
#include "c6/definition/definition_victory.hpp"
#include "c6/definition/definition_visibility.hpp"
#include "c6/definition/definition_war.hpp"
#include "c6/definition/definition_yield.hpp"
#include "c6/governors.hpp"
#include "c6/growth.hpp"
#include "c6/influence.hpp"
#include "c6/plot_yield.hpp"
#include "c6/research.hpp"
#include "c6/team_victory.hpp"

#include <stdexcept>

namespace {
template<class Row, class Get>
void check_flag(bool Row::*field, Get get, const char* rva) {
    Row row;
    for (bool value : {true, false}) {
        row.*field = value;
        if ((row.*get)() != value) throw std::runtime_error(rva);
    }
}

template<class Row, class Get>
void check_floating(float Row::*field, Get get, const char* rva) {
    Row row;
    for (float value : {1.25f, -23.5f}) {
        row.*field = value;
        if ((row.*get)() != value) throw std::runtime_error(rva);
    }
}

template<class Row, class Get>
void check_optional_int(std::optional<std::int32_t> Row::*field, Get get, const char* rva) {
    Row row;
    if ((row.*get)()) throw std::runtime_error(rva);
    row.*field = -73;
    auto copy = (row.*get)();
    row.*field = 0;
    if (copy != -73 || (row.*get)() != 0) throw std::runtime_error(rva);
}

template<class Row, class Get>
void check_string(std::string Row::*field, Get get, const char* rva) {
    Row row;
    row.*field = "TECH_WRITING";
    if ((row.*get)() != (row.*field).c_str()) throw std::runtime_error(rva);
}

template<class Row, class Get>
void check_optional_string(std::optional<std::string> Row::*field, Get get, const char* rva) {
    Row row;
    if ((row.*get)()) throw std::runtime_error(rva);
    for (auto text : {"", "DISTRICT_CAMPUS"}) {
        row.*field = text;
        if ((row.*get)() != (row.*field)->c_str()) throw std::runtime_error(rva);
    }
}

template<class Row, class Target, class Get>
void check_pointer(const Target* Row::*field, Get get, const char* rva) {
    Row row;
    if ((row.*get)()) throw std::runtime_error(rva);
    Target target{};
    row.*field = &target;
    if ((row.*get)() != row.*field) throw std::runtime_error(rva);
}

template<class Row, class Collection, class Get>
void check_collection(Collection Row::*field, Get get, const char* rva) {
    Row row;
    (row.*field).m_Items.push_back(nullptr);
    if (&(row.*get)() != &(row.*field) || (row.*get)().m_Items.size() != 1) throw std::runtime_error(rva);
}
}

int main() {
    using namespace GameCore::Definition;
    check_string(&Adjacency_YieldChange::m_AdjacentResourceClass, &Adjacency_YieldChange::GetAdjacentResourceClass, "0x2a41360");
    check_pointer(&Adjacency_YieldChange::m_DistrictReference, &Adjacency_YieldChange::GetDistrictReference, "0x2a41400");
    check_pointer(&Adjacency_YieldChange::m_FeatureReference, &Adjacency_YieldChange::GetFeatureReference, "0x2a413d0");
    check_string(&Adjacency_YieldChange::m_ID, &Adjacency_YieldChange::GetID, "0x2a414a0");
    check_pointer(&Adjacency_YieldChange::m_ImprovementReference, &Adjacency_YieldChange::GetImprovementReference, "0x2a413e0");
    check_pointer(&Adjacency_YieldChange::m_ObsoleteCivicReference, &Adjacency_YieldChange::GetObsoleteCivicReference, "0x2a41440");
    check_pointer(&Adjacency_YieldChange::m_ObsoleteTechReference, &Adjacency_YieldChange::GetObsoleteTechReference, "0x2a41460");
    check_pointer(&Adjacency_YieldChange::m_PrereqCivicReference, &Adjacency_YieldChange::GetPrereqCivicReference, "0x2a41430");
    check_pointer(&Adjacency_YieldChange::m_PrereqTechReference, &Adjacency_YieldChange::GetPrereqTechReference, "0x2a41450");
    check_pointer(&Adjacency_YieldChange::m_TerrainReference, &Adjacency_YieldChange::GetTerrainReference, "0x2a413f0");
    check_pointer(&Adjacency_YieldChange::m_YieldTypeReference, &Adjacency_YieldChange::GetYieldTypeReference, "0x21d5e00");
    check_flag(&Adjacency_YieldChange::m_AdjacentNaturalWonder, &Adjacency_YieldChange::IsAdjacentNaturalWonder, "0x2a413c0");
    check_flag(&Adjacency_YieldChange::m_AdjacentResource, &Adjacency_YieldChange::IsAdjacentResource, "0x2a41350");
    check_flag(&Adjacency_YieldChange::m_AdjacentRiver, &Adjacency_YieldChange::IsAdjacentRiver, "0x2a41330");
    check_flag(&Adjacency_YieldChange::m_AdjacentSeaResource, &Adjacency_YieldChange::IsAdjacentSeaResource, "0x2a41340");
    check_flag(&Adjacency_YieldChange::m_AdjacentWonder, &Adjacency_YieldChange::IsAdjacentWonder, "0x2a41370");
    check_flag(&Adjacency_YieldChange::m_OtherDistrictAdjacent, &Adjacency_YieldChange::IsOtherDistrictAdjacent, "0x2a41380");
    check_flag(&Adjacency_YieldChange::m_Self, &Adjacency_YieldChange::IsSelf, "0x2a41320");
    check_pointer(&Adjacent_AppealYieldChange::m_YieldReference, &Adjacent_AppealYieldChange::GetYieldReference, "0x2bf6b10");
    check_flag(&Adjacent_AppealYieldChange::m_Unimproved, &Adjacent_AppealYieldChange::IsUnimproved, "0x2bf6b20");
    check_string(&Agenda::m_AgendaType, &Agenda::GetAgendaType, "0x1fce7f0");
    check_collection(&Agenda::m_FirstExclusions, &Agenda::GetFirstExclusions, "0x2b35380");
    check_collection(&Agenda::m_RandomAgendaCollection, &Agenda::GetRandomAgendaCollection, "0x29fbb30");
    check_collection(&Agenda::m_SecondExclusions, &Agenda::GetSecondExclusions, "0x2b35390");
    check_pointer(&AgendaPreferredLeader::m_RandomAgendaReference, &AgendaPreferredLeader::GetRandomAgendaReference, "0x29fbc70");
    check_collection(&AgendaTag::m_RandomAgendaCollection, &AgendaTag::GetRandomAgendaCollection, "0x29fbb00");
    check_collection(&Alliance::m_ActionCollection, &Alliance::GetActionCollection, "0x206de60");
    check_optional_string(&Alliance::m_AllianceType, &Alliance::GetAllianceType, "0x2104270");
    check_string(&BarbarianTribe::m_DefenderTag, &BarbarianTribe::GetDefenderTag, "0x263d460");
    check_string(&BarbarianTribe::m_MeleeTag, &BarbarianTribe::GetMeleeTag, "0x263d430");
    check_string(&BarbarianTribe::m_RangedTag, &BarbarianTribe::GetRangedTag, "0x263d440");
    check_pointer(&BarbarianTribe::m_RequiredResourceReference, &BarbarianTribe::GetRequiredResourceReference, "0x2832cc0");
    check_string(&BarbarianTribe::m_ScoutTag, &BarbarianTribe::GetScoutTag, "0x263d450");
    check_string(&BarbarianTribe::m_SiegeTag, &BarbarianTribe::GetSiegeTag, "0x263d470");
    check_optional_string(&BarbarianTribe::m_SupportTag, &BarbarianTribe::GetSupportTag, "0x263d480");
    check_collection(&BarbarianTribe::m_TribeNames, &BarbarianTribe::GetTribeNames, "0x2832fc0");
    check_flag(&BarbarianTribe::m_IsCoastal, &BarbarianTribe::IsIsCoastal, "0x263cfa0");
    check_optional_int(&BarbarianTribeName::m_NumMilitary, &BarbarianTribeName::GetNumMilitary, "0x28293f0");
    check_optional_int(&BarbarianTribeName::m_NumScouts, &BarbarianTribeName::GetNumScouts, "0x28293d0");
    check_optional_int(&BarbarianTribeName::m_PercentRangedUnits, &BarbarianTribeName::GetPercentRangedUnits, "0x2829430");
    check_optional_int(&BarbarianTribeName::m_RaidingBoldness, &BarbarianTribeName::GetRaidingBoldness, "0x28295e0");
    check_string(&BarbarianTribeName::m_TribeDisplayName, &BarbarianTribeName::GetTribeDisplayName, "0x263da70");
    check_pointer(&BarbarianTribeName::m_TribeTypeReference, &BarbarianTribeName::GetTribeTypeReference, "0x26b3290");
    check_optional_int(&BarbarianTribeName::m_TurnsToWarriorSpawn, &BarbarianTribeName::GetTurnsToWarriorSpawn, "0x2829410");
    check_string(&BarbarianTribe_ExtraUnit::m_UnitType, &BarbarianTribe_ExtraUnit::GetUnitType, "0x28298d0");
    check_string(&Belief::m_BeliefType, &Belief::GetBeliefType, "0x2179690");
    check_string(&Belief::m_Name, &Belief::GetName, "0x242fbe0");
    check_string(&Belief::m_BeliefType, &Belief::GetTypeName, "0x231aea0");
    check_floating(&BonusMinorStartingUnit::m_DifficultyDelta, &BonusMinorStartingUnit::GetDifficultyDelta, "0x2b2c420");
    check_pointer(&BonusMinorStartingUnit::m_DifficultyReference, &BonusMinorStartingUnit::GetDifficultyReference, "0x2b2c410");
    check_pointer(&BonusMinorStartingUnit::m_UnitReference, &BonusMinorStartingUnit::GetUnitReference, "0x2b2c3f0");
    check_flag(&BonusMinorStartingUnit::m_OnDistrictCreated, &BonusMinorStartingUnit::IsOnDistrictCreated, "0x2b2c430");
    check_pointer(&Building::m_AdjacentDistrictReference, &Building::GetAdjacentDistrictReference, "0x1fe2ae0");
    check_pointer(&Building::m_AdjacentImprovementReference, &Building::GetAdjacentImprovementReference, "0x2a3e3c0");
    check_pointer(&Building::m_AdjacentResourceReference, &Building::GetAdjacentResourceReference, "0x2a3e400");
    check_string(&Building::m_BuildingType, &Building::GetBuildingType, "0x1fe4af0");
    check_optional_int(&Building::m_CitizenSlots, &Building::GetCitizenSlots, "0x2871030");
    check_collection(&Building::m_CitizenYieldChangesReference, &Building::GetCitizenYieldChangesReference, "0x2bf6960");
    check_optional_string(&Building::m_CityAdjacentTerrain, &Building::GetCityAdjacentTerrain, "0x285fbb0");
    check_pointer(&Building::m_CityAdjacentTerrainReference, &Building::GetCityAdjacentTerrainReference, "0x285fbe0");
    check_optional_string(&Building::m_GovernmentTierRequirement, &Building::GetGovernmentTierRequirement, "0x285fc20");
    check_collection(&Building::m_GreatWorkCollection, &Building::GetGreatWorkCollection, "0x2059730");
    check_collection(&Building::m_MutuallyExclusiveBuildingReference, &Building::GetMutuallyExclusiveBuildingReference, "0x1fe52f0");
    check_string(&Building::m_Name, &Building::GetName, "0x21e3a90");
    check_string(&Building::m_ObsoleteEra, &Building::GetObsoleteEra, "0x2b2c500");
    check_optional_int(&Building::m_OuterDefenseHitPoints, &Building::GetOuterDefenseHitPoints, "0x21d52c0");
    check_collection(&Building::m_PrereqBuildingCollection, &Building::GetPrereqBuildingCollection, "0x1fe2ab0");
    check_optional_string(&Building::m_PrereqCivic, &Building::GetPrereqCivic, "0x2423c50");
    check_pointer(&Building::m_PrereqCivicReference, &Building::GetPrereqCivicReference, "0x1fe26f0");
    check_optional_string(&Building::m_PrereqDistrict, &Building::GetPrereqDistrict, "0x241fe60");
    check_pointer(&Building::m_PrereqDistrictReference, &Building::GetPrereqDistrictReference, "0x1fe2aa0");
    check_optional_string(&Building::m_PrereqTech, &Building::GetPrereqTech, "0x2423c80");
    check_pointer(&Building::m_PrereqTechReference, &Building::GetPrereqTechReference, "0x1fe26e0");
    check_collection(&Building::m_ReplacedByCollection, &Building::GetReplacedByCollection, "0x26ac1b0");
    check_collection(&Building::m_ReplacesCollection, &Building::GetReplacesCollection, "0x26ac1f0");
    check_collection(&Building::m_RequiredFeatures, &Building::GetRequiredFeatures, "0x2a3e3d0");
    check_pointer(&Building::m_TraitReference, &Building::GetTraitReference, "0x29ef7a0");
    check_string(&Building::m_BuildingType, &Building::GetTypeName, "0x20e2be0");
    check_collection(&Building::m_ValidFeatures, &Building::GetValidFeatures, "0x21d54b0");
    check_collection(&Building::m_ValidTerrains, &Building::GetValidTerrains, "0x2a3e3e0");
    check_collection(&Building::m_YieldChanges, &Building::GetYieldChanges, "0x20dd980");
    check_collection(&Building::m_YieldDistrictCopyReference, &Building::GetYieldDistrictCopyReference, "0x2869a40");
    check_flag(&Building::m_AdjacentToMountain, &Building::IsAdjacentToMountain, "0x2a3e3a0");
    check_flag(&Building::m_AllowsHolyCity, &Building::IsAllowsHolyCity, "0x28c52f0");
    check_flag(&Building::m_Capital, &Building::IsCapital, "0x285fb70");
    check_flag(&Building::m_EnabledByReligion, &Building::IsEnabledByReligion, "0x21e3a80");
    check_flag(&Building::m_InternalOnly, &Building::IsInternalOnly, "0x285fb60");
    check_flag(&Building::m_IsWonder, &Building::IsIsWonder, "0x1fe2990");
    check_flag(&Building::m_MustBeAdjacentLand, &Building::IsMustBeAdjacentLand, "0x2a3e380");
    check_flag(&Building::m_MustBeLake, &Building::IsMustBeLake, "0x2a3e370");
    check_flag(&Building::m_MustNotBeLake, &Building::IsMustNotBeLake, "0x2a3e390");
    check_flag(&Building::m_RequiresAdjacentRiver, &Building::IsRequiresAdjacentRiver, "0x285fba0");
    check_flag(&Building::m_RequiresPlacement, &Building::IsRequiresPlacement, "0x1fe29a0");
    check_flag(&Building::m_RequiresReligion, &Building::IsRequiresReligion, "0x285fc10");
    check_flag(&Building::m_RequiresRiver, &Building::IsRequiresRiver, "0x2a3e330");
    check_flag(&BuildingCondition::m_UnlocksFromEffect, &BuildingCondition::IsUnlocksFromEffect, "0x2a5d250");
    check_pointer(&BuildingReplace::m_BaseBuildingReference, &BuildingReplace::GetBaseBuildingReference, "0x26ac200");
    check_pointer(&BuildingReplace::m_ReplacementBuildingReference, &BuildingReplace::GetReplacementBuildingReference, "0x26ac1e0");
    check_string(&Building_BuildChargeProduction::m_BuildingType, &Building_BuildChargeProduction::GetBuildingType, "0x2d7ef20");
    check_string(&Building_BuildChargeProduction::m_UnitType, &Building_BuildChargeProduction::GetUnitType, "0x2d7ef30");
    check_pointer(&Building_GreatPersonPoint::m_BuildingReference, &Building_GreatPersonPoint::GetBuildingReference, "0x2b146a0");
    check_pointer(&Building_GreatPersonPoint::m_GreatPersonClassReference, &Building_GreatPersonPoint::GetGreatPersonClassReference, "0x21d52a0");
    check_flag(&Building_GreatWork::m_ThemingSameEras, &Building_GreatWork::IsThemingSameEras, "0x2059010");
    check_flag(&Building_GreatWork::m_ThemingSameObjectType, &Building_GreatWork::IsThemingSameObjectType, "0x2869cd0");
    check_flag(&Building_GreatWork::m_ThemingUniqueCivs, &Building_GreatWork::IsThemingUniqueCivs, "0x2869cc0");
    check_flag(&Building_GreatWork::m_ThemingUniquePerson, &Building_GreatWork::IsThemingUniquePerson, "0x2059000");
    check_pointer(&Building_ResourceCost::m_BuildingReference, &Building_ResourceCost::GetBuildingReference, "0x2705cd0");
    check_pointer(&Building_ResourceCost::m_ResourceReference, &Building_ResourceCost::GetResourceReference, "0x2705ce0");
    check_pointer(&Building_YieldChange::m_YieldReference, &Building_YieldChange::GetYieldReference, "0x20dd9b0");
    check_pointer(&Building_YieldChangeBonusWithPower::m_YieldReference, &Building_YieldChangeBonusWithPower::GetYieldReference, "0x289c320");
    check_pointer(&Building_YieldDistrictCopy::m_NewYieldTypeReference, &Building_YieldDistrictCopy::GetNewYieldTypeReference, "0x2869a80");
    check_pointer(&Building_YieldDistrictCopy::m_OldYieldTypeReference, &Building_YieldDistrictCopy::GetOldYieldTypeReference, "0x2869a70");
    check_pointer(&CivicPrereq::m_PrereqCivicReference, &CivicPrereq::GetPrereqCivicReference, "0x2520100");
    check_pointer(&CivicRandomCost::m_CivicReference, &CivicRandomCost::GetCivicReference, "0x297acc0");
    check_flag(&Civic_XP2::m_HiddenUntilPrereqComplete, &Civic_XP2::IsHiddenUntilPrereqComplete, "0x2a81130");
    check_flag(&Civic_XP2::m_RandomPrereqs, &Civic_XP2::IsRandomPrereqs, "0x297af70");
    check_string(&Civilization::m_Adjective, &Civilization::GetAdjective, "0x28e8a60");
    check_collection(&Civilization::m_CitizenNameCollection, &Civilization::GetCitizenNameCollection, "0x29b3640");
    check_string(&Civilization::m_CivilizationType, &Civilization::GetCivilizationType, "0x1fce2b0");
    check_optional_string(&Civilization::m_Description, &Civilization::GetDescription, "0x28e8a20");
    check_string(&Civilization::m_Name, &Civilization::GetName, "0x264cfe0");
    check_string(&Civilization::m_StartingCivilizationLevelType, &Civilization::GetStartingCivilizationLevelType, "0x28e8a50");
    check_collection(&Civilization::m_TraitCollection, &Civilization::GetTraitCollection, "0x2425a00");
    check_string(&Civilization::m_CivilizationType, &Civilization::GetTypeName, "0x231b360");
    check_string(&CivilizationCitizenName::m_CitizenName, &CivilizationCitizenName::GetCitizenName, "0x29b3710");
    check_flag(&CivilizationCitizenName::m_Female, &CivilizationCitizenName::IsFemale, "0x2b557c0");
    check_flag(&CivilizationCitizenName::m_Modern, &CivilizationCitizenName::IsModern, "0x2b557d0");
    check_flag(&CivilizationLevel::m_CanAnnexTilesWithGold, &CivilizationLevel::IsCanAnnexTilesWithGold, "0x28897f0");
    check_flag(&CivilizationLevel::m_CanAnnexTilesWithReceivedInfluence, &CivilizationLevel::IsCanAnnexTilesWithReceivedInfluence, "0x2883140");
    check_flag(&CivilizationLevel::m_CanEarnGreatPeople, &CivilizationLevel::IsCanEarnGreatPeople, "0x2b144e0");
    check_flag(&CivilizationLevel::m_CanFoundCities, &CivilizationLevel::IsCanFoundCities, "0x2bab5f0");
    check_flag(&CivilizationLevel::m_CanGiveInfluence, &CivilizationLevel::IsCanGiveInfluence, "0x2b25850");
    check_flag(&CivilizationLevel::m_CanReceiveInfluence, &CivilizationLevel::IsCanReceiveInfluence, "0x2b259a0");
    check_flag(&CivilizationLevel::m_IgnoresUnitStrategicResourceRequirements, &CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements, "0x2bcd3b0");
    check_string(&CoastalLowland::m_Name, &CoastalLowland::GetName, "0x295e9f0");
    check_string(&CommemorationType::m_CommemorationType, &CommemorationType::GetCommemorationType, "0x2104300");
    check_pointer(&CommemorationType::m_MaximumGameEraReference, &CommemorationType::GetMaximumGameEraReference, "0x299de90");
    check_pointer(&CommemorationType::m_MinimumGameEraReference, &CommemorationType::GetMinimumGameEraReference, "0x299de80");
    check_string(&Continent::m_ContinentType, &Continent::GetContinentType, "0x2907580");
    check_optional_string(&Continent::m_Description, &Continent::GetDescription, "0x295bd20");
    check_flag(&DealItem::m_AllowDurationTrade, &DealItem::IsAllowDurationTrade, "0x2c70eb0");
    check_string(&Defeat::m_RequirementSetId, &Defeat::GetRequirementSetId, "0x2a34a10");
    check_string(&Defeat::m_DefeatType, &Defeat::GetTypeName, "0x231b690");
    check_flag(&Defeat::m_EnabledByDefault, &Defeat::IsEnabledByDefault, "0x2a349e0");
    check_flag(&Defeat::m_Global, &Defeat::IsGlobal, "0x2a34a00");
    check_floating(&DeforestationEffect::m_MaxAverageDeforestation, &DeforestationEffect::GetMaxAverageDeforestation, "0x29743d0");
    check_string(&Difficulty::m_DifficultyType, &Difficulty::GetTypeName, "0x231b7b0");
    check_optional_string(&DiplomaticAction::m_InitiatorObsoleteCivic, &DiplomaticAction::GetInitiatorObsoleteCivic, "0x2ab6ee0");
    check_optional_string(&DiplomaticAction::m_InitiatorPrereqCivic, &DiplomaticAction::GetInitiatorPrereqCivic, "0x2ab6e80");
    check_optional_string(&DiplomaticAction::m_Name, &DiplomaticAction::GetName, "0x295c650");
    check_optional_string(&DiplomaticAction::m_TargetPrereqCivic, &DiplomaticAction::GetTargetPrereqCivic, "0x2ab6eb0");
    check_optional_string(&DiplomaticAction::m_TargetPrereqTech, &DiplomaticAction::GetTargetPrereqTech, "0x2ab6f40");
    check_string(&DiplomaticAction::m_DiplomaticActionType, &DiplomaticAction::GetTypeName, "0x231b7f0");
    check_flag(&DiplomaticAction::m_NoCurrentDOF, &DiplomaticAction::IsNoCurrentDOF, "0x2ab6fb0");
    check_flag(&DiplomaticAction::m_NoCurrentDefensivePact, &DiplomaticAction::IsNoCurrentDefensivePact, "0x2ab6fd0");
    check_flag(&DiplomaticAction::m_NoCurrentDelegation, &DiplomaticAction::IsNoCurrentDelegation, "0x2ab6f70");
    check_flag(&DiplomaticAction::m_NoCurrentDenunciation, &DiplomaticAction::IsNoCurrentDenunciation, "0x2ab6fa0");
    check_flag(&DiplomaticAction::m_NoCurrentEmbassy, &DiplomaticAction::IsNoCurrentEmbassy, "0x2ab6f80");
    check_flag(&DiplomaticAction::m_NoCurrentOpenBorders, &DiplomaticAction::IsNoCurrentOpenBorders, "0x2ab6f90");
    check_flag(&DiplomaticAction::m_NoCurrentResearchAgreement, &DiplomaticAction::IsNoCurrentResearchAgreement, "0x2ab6fc0");
    check_flag(&DiplomaticAction::m_RequiresAdjacentEmpires, &DiplomaticAction::IsRequiresAdjacentEmpires, "0x2ab7090");
    check_flag(&DiplomaticAction::m_RequiresAlliance, &DiplomaticAction::IsRequiresAlliance, "0x2ab6fe0");
    check_flag(&DiplomaticAction::m_RequiresConvertedCity, &DiplomaticAction::IsRequiresConvertedCity, "0x2ab7050");
    check_flag(&DiplomaticAction::m_RequiresOccupiedCity, &DiplomaticAction::IsRequiresOccupiedCity, "0x2ab7060");
    check_flag(&DiplomaticAction::m_RequiresOccupiedFriendlyCity, &DiplomaticAction::IsRequiresOccupiedFriendlyCity, "0x2ab7070");
    check_flag(&DiplomaticAction::m_RequiresTeamMembership, &DiplomaticAction::IsRequiresTeamMembership, "0x2ab7030");
    check_flag(&DiplomaticAction::m_RequiresWarOnAlliedCityState, &DiplomaticAction::IsRequiresWarOnAlliedCityState, "0x2ab7080");
    check_pointer(&DiplomaticAction_XP1::m_AllianceReference, &DiplomaticAction_XP1::GetAllianceReference, "0x208ed20");
    check_optional_string(&DiplomaticAction_XP1::m_AllianceType, &DiplomaticAction_XP1::GetAllianceType, "0x2ab7000");
    check_pointer(&DiplomaticAction_XP1::m_RequiresGoldenAgeCommemorationTypeReference, &DiplomaticAction_XP1::GetRequiresGoldenAgeCommemorationTypeReference, "0x2ab6da0");
    check_flag(&DiplomaticAction_XP1::m_RequiresAllianceSoonToEnd, &DiplomaticAction_XP1::IsRequiresAllianceSoonToEnd, "0x2ab6ff0");
    check_optional_string(&DiplomaticAction_XP2::m_RequiredPromise, &DiplomaticAction_XP2::GetRequiredPromise, "0x2ab70a0");
    check_collection(&DiplomaticState::m_ValidActions, &DiplomaticState::GetValidActions, "0x208c4a0");
    check_pointer(&DiplomaticStateAction::m_DiplomaticActionReference, &DiplomaticStateAction::GetDiplomaticActionReference, "0x208c4d0");
    check_flag(&DiplomaticStateAction::m_TeamOnly, &DiplomaticStateAction::IsTeamOnly, "0x2ab7040");
    check_pointer(&DiplomaticVisibilitySource::m_GreatPersonIndividualReference, &DiplomaticVisibilitySource::GetGreatPersonIndividualReference, "0x2ab76c0");
    check_pointer(&DiplomaticVisibilitySource::m_PrereqTechReference, &DiplomaticVisibilitySource::GetPrereqTechReference, "0x29b34b0");
    check_pointer(&DiplomaticVisibilitySource::m_TraitReference, &DiplomaticVisibilitySource::GetTraitReference, "0x29b34c0");
    check_string(&DiplomaticVisibilitySource::m_VisibilitySourceType, &DiplomaticVisibilitySource::GetTypeName, "0x231b9a0");
    check_flag(&DiplomaticVisibilitySource::m_Ally, &DiplomaticVisibilitySource::IsAlly, "0x2ab76a0");
    check_flag(&DiplomaticVisibilitySource::m_Delegate, &DiplomaticVisibilitySource::IsDelegate, "0x2ab7690");
    check_flag(&DiplomaticVisibilitySource::m_Spy, &DiplomaticVisibilitySource::IsSpy, "0x29b34a0");
    check_flag(&DiplomaticVisibilitySource::m_Trader, &DiplomaticVisibilitySource::IsTrader, "0x2ab7680");
    check_pointer(&DiplomaticVisibilitySource_XP1::m_TradePostTraitReference, &DiplomaticVisibilitySource_XP1::GetTradePostTraitReference, "0x21b6f90");
    check_optional_string(&Discussion::m_EmergencyType, &Discussion::GetEmergencyType, "0x2c4f9a0");
    check_collection(&District::m_AdjacencyAppealYieldChanges, &District::GetAdjacencyAppealYieldChanges, "0x2bf6ae0");
    check_collection(&District::m_AdjacencyYieldChanges, &District::GetAdjacencyYieldChanges, "0x21d57f0");
    check_collection(&District::m_AppealHousingChangeReference, &District::GetAppealHousingChangeReference, "0x288c6d0");
    check_collection(&District::m_BuildingCollectionReference, &District::GetBuildingCollectionReference, "0x20dd970");
    check_optional_int(&District::m_CitizenSlots, &District::GetCitizenSlots, "0x2870fa0");
    check_collection(&District::m_CitizenYieldChangesReference, &District::GetCitizenYieldChangesReference, "0x2bf6910");
    check_string(&District::m_DistrictType, &District::GetDistrictType, "0x200dcb0");
    check_collection(&District::m_ExclusionReference, &District::GetExclusionReference, "0x2ae47f0");
    check_optional_int(&District::m_HitPoints, &District::GetHitPoints, "0x1fe4c70");
    check_floating(&District::m_MaxPerPlayer, &District::GetMaxPerPlayer, "0x285fd10");
    check_string(&District::m_MilitaryDomain, &District::GetMilitaryDomain, "0x21d58f0");
    check_collection(&District::m_MutuallyExclusiveDistrictReference, &District::GetMutuallyExclusiveDistrictReference, "0x285fca0");
    check_pointer(&District::m_PrereqCivicReference, &District::GetPrereqCivicReference, "0x1fe2570");
    check_optional_string(&District::m_PrereqTech, &District::GetPrereqTech, "0x2b8e800");
    check_pointer(&District::m_PrereqTechReference, &District::GetPrereqTechReference, "0x1fe2550");
    check_collection(&District::m_ReplacedByCollection, &District::GetReplacedByCollection, "0x20f3280");
    check_collection(&District::m_ReplacesCollection, &District::GetReplacesCollection, "0x20dd920");
    check_collection(&District::m_RequiredFeatures, &District::GetRequiredFeatures, "0x21d5a90");
    check_pointer(&District::m_TraitReference, &District::GetTraitReference, "0x20a0ff0");
    check_string(&District::m_DistrictType, &District::GetTypeName, "0x20e2c10");
    check_collection(&District::m_ValidTerrains, &District::GetValidTerrains, "0x2a3e2a0");
    check_flag(&District::m_AllowsHolyCity, &District::IsAllowsHolyCity, "0x2883220");
    check_flag(&District::m_Aqueduct, &District::IsAqueduct, "0x21d58d0");
    check_flag(&District::m_CaptureRemovesBuildings, &District::IsCaptureRemovesBuildings, "0x28e1180");
    check_flag(&District::m_CaptureRemovesCityDefenses, &District::IsCaptureRemovesCityDefenses, "0x28e11a0");
    check_flag(&District::m_CaptureRemovesDistrict, &District::IsCaptureRemovesDistrict, "0x28bcf20");
    check_flag(&District::m_CityCenter, &District::IsCityCenter, "0x20a1000");
    check_flag(&District::m_Coast, &District::IsCoast, "0x21d5710");
    check_flag(&District::m_FreeEmbark, &District::IsFreeEmbark, "0x2beefb0");
    check_flag(&District::m_InternalOnly, &District::IsInternalOnly, "0x1fe2500");
    check_flag(&District::m_NoAdjacentCity, &District::IsNoAdjacentCity, "0x26ad830");
    check_flag(&District::m_OnePerCity, &District::IsOnePerCity, "0x1fe24f0");
    check_flag(&District::m_RequiresPlacement, &District::IsRequiresPlacement, "0x28601b0");
    check_flag(&District::m_RequiresPopulation, &District::IsRequiresPopulation, "0x1fe2af0");
    check_flag(&District::m_TradeEmbark, &District::IsTradeEmbark, "0x2c10d70");
    check_pointer(&DistrictReplace::m_BaseDistrictReference, &DistrictReplace::GetBaseDistrictReference, "0x20dd960");
    check_pointer(&DistrictReplace::m_ReplacementDistrictReference, &DistrictReplace::GetReplacementDistrictReference, "0x20f32b0");
    check_string(&DistrictReplace::m_ReplacesDistrictType, &DistrictReplace::GetReplacesDistrictType, "0x2baaff0");
    check_pointer(&District_Adjacency::m_YieldChangeReference, &District_Adjacency::GetYieldChangeReference, "0x21d5820");
    check_string(&District_BuildChargeProduction::m_DistrictType, &District_BuildChargeProduction::GetDistrictType, "0x2d93720");
    check_string(&District_BuildChargeProduction::m_UnitType, &District_BuildChargeProduction::GetUnitType, "0x2d93730");
    check_pointer(&District_CitizenGreatPersonPoint::m_DistrictReference, &District_CitizenGreatPersonPoint::GetDistrictReference, "0x2b14650");
    check_pointer(&District_CitizenGreatPersonPoint::m_GreatPersonClassReference, &District_CitizenGreatPersonPoint::GetGreatPersonClassReference, "0x2b14660");
    check_pointer(&District_GreatPersonPoint::m_DistrictReference, &District_GreatPersonPoint::GetDistrictReference, "0x2b14600");
    check_pointer(&District_GreatPersonPoint::m_GreatPersonClassReference, &District_GreatPersonPoint::GetGreatPersonClassReference, "0x21d5950");
    check_pointer(&District_TradeRouteYield::m_DistrictReference, &District_TradeRouteYield::GetDistrictReference, "0x2c0d6d0");
    check_floating(&District_TradeRouteYield::m_YieldChangeAsDomesticDestination, &District_TradeRouteYield::GetYieldChangeAsDomesticDestination, "0x2c0d6f0");
    check_floating(&District_TradeRouteYield::m_YieldChangeAsInternationalDestination, &District_TradeRouteYield::GetYieldChangeAsInternationalDestination, "0x2c0d700");
    check_floating(&District_TradeRouteYield::m_YieldChangeAsOrigin, &District_TradeRouteYield::GetYieldChangeAsOrigin, "0x2c0d6e0");
    check_pointer(&District_TradeRouteYield::m_YieldReference, &District_TradeRouteYield::GetYieldReference, "0x2c0d6c0");
    check_flag(&District_XP2::m_Canal, &District_XP2::IsCanal, "0x21d5a40");
    check_flag(&District_XP2::m_OnePerRiver, &District_XP2::IsOnePerRiver, "0x285fe60");
    check_flag(&District_XP2::m_PreventsDrought, &District_XP2::IsPreventsDrought, "0x288c600");
    check_flag(&District_XP2::m_PreventsFloods, &District_XP2::IsPreventsFloods, "0x21d5720");
    check_collection(&EmergencyAlliance::m_Effects, &EmergencyAlliance::GetEffects, "0x272e8e0");
    check_string(&EmergencyAlliance::m_EmergencyType, &EmergencyAlliance::GetEmergencyType, "0x2938bf0");
    check_optional_string(&EmergencyAlliance::m_MemberRequirementSet, &EmergencyAlliance::GetMemberRequirementSet, "0x2938eb0");
    check_string(&EmergencyAlliance::m_Name, &EmergencyAlliance::GetName, "0x272ea20");
    check_collection(&EmergencyAlliance::m_Rewards, &EmergencyAlliance::GetRewards, "0x272e950");
    check_optional_string(&EmergencyAlliance::m_TargetRequirementSet, &EmergencyAlliance::GetTargetRequirementSet, "0x2938d50");
    check_string(&EmergencyAlliance::m_EmergencyType, &EmergencyAlliance::GetTypeName, "0x231bbb0");
    check_flag(&EmergencyAlliance::m_KillFriendship, &EmergencyAlliance::IsKillFriendship, "0x2938f40");
    check_flag(&EmergencyAlliance::m_OpenBorders, &EmergencyAlliance::IsOpenBorders, "0x2938f50");
    check_flag(&EmergencyAlliance::m_RemovesWarState, &EmergencyAlliance::IsRemovesWarState, "0x2938f30");
    check_flag(&EmergencyAlliance::m_ShareVis, &EmergencyAlliance::IsShareVis, "0x2938f60");
    check_flag(&EmergencyAlliance::m_WarOnTarget, &EmergencyAlliance::IsWarOnTarget, "0x206dd40");
    check_flag(&EmergencyAlliance_XP2::m_Hostile, &EmergencyAlliance_XP2::IsHostile, "0x21d5ad0");
    check_flag(&EmergencyAlliance_XP2::m_NoCongress, &EmergencyAlliance_XP2::IsNoCongress, "0x2938be0");
    check_string(&EmergencyBuff::m_ModifierID, &EmergencyBuff::GetModifierID, "0x2939100");
    check_string(&EmergencyReward::m_ModifierID, &EmergencyReward::GetModifierID, "0x2939120");
    check_flag(&EmergencyReward::m_OnSuccess, &EmergencyReward::IsOnSuccess, "0x272e9b0");
    check_optional_string(&EmergencyScoreSource::m_FromBuilding, &EmergencyScoreSource::GetFromBuilding, "0x29389d0");
    check_optional_string(&EmergencyScoreSource::m_FromDistrict, &EmergencyScoreSource::GetFromDistrict, "0x2938a00");
    check_optional_string(&EmergencyScoreSource::m_FromGreatPerson, &EmergencyScoreSource::GetFromGreatPerson, "0x2938960");
    check_flag(&EmergencyScoreSource::m_FromAtWar, &EmergencyScoreSource::IsFromAtWar, "0x2938a40");
    check_flag(&EmergencyScoreSource::m_FromBadCO2Footprint, &EmergencyScoreSource::IsFromBadCO2Footprint, "0x2938a50");
    check_flag(&EmergencyScoreSource::m_FromCO2Footprint, &EmergencyScoreSource::IsFromCO2Footprint, "0x2938950");
    check_flag(&EmergencyScoreSource::m_FromFavor, &EmergencyScoreSource::IsFromFavor, "0x2938940");
    check_flag(&EmergencyScoreSource::m_FromGold, &EmergencyScoreSource::IsFromGold, "0x206de10");
    check_flag(&EmergencyScoreSource::m_FromSacrificedUnitStrength, &EmergencyScoreSource::IsFromSacrificedUnitStrength, "0x2938a60");
    check_flag(&EmergencyScoreSource::m_KilledEnemyUnit, &EmergencyScoreSource::IsKilledEnemyUnit, "0x2938910");
    check_flag(&EmergencyScoreSource::m_MilitaryInEnemyTerritory, &EmergencyScoreSource::IsMilitaryInEnemyTerritory, "0x29388f0");
    check_flag(&EmergencyScoreSource::m_ReligionAttackedEnemy, &EmergencyScoreSource::IsReligionAttackedEnemy, "0x2938930");
    check_flag(&EmergencyScoreSource::m_ReligiousInEnemyTerritory, &EmergencyScoreSource::IsReligiousInEnemyTerritory, "0x2938a30");
    check_flag(&EmergencyScoreSource::m_ReligiousUnitsInEnemyTerritory, &EmergencyScoreSource::IsReligiousUnitsInEnemyTerritory, "0x2938900");
    check_collection(&Era::m_BonusMinorStartingUnitCollection, &Era::GetBonusMinorStartingUnitCollection, "0x2b2c3c0");
    check_collection(&Era::m_CivicCollectionReference, &Era::GetCivicCollectionReference, "0x20e0130");
    check_collection(&Era::m_MajorStartingUnitCollection, &Era::GetMajorStartingUnitCollection, "0x2b2c2e0");
    check_string(&Era::m_Name, &Era::GetName, "0x278e9d0");
    check_collection(&Era::m_StartingBuildingCollection, &Era::GetStartingBuildingCollection, "0x2b2c640");
    check_collection(&Era::m_StartingCivicBoostedCollection, &Era::GetStartingCivicBoostedCollection, "0x2b2c510");
    check_collection(&Era::m_StartingCivicCollection, &Era::GetStartingCivicCollection, "0x2b2c4c0");
    check_collection(&Era::m_StartingGovernmentCollection, &Era::GetStartingGovernmentCollection, "0x2b2c470");
    check_collection(&Era::m_StartingTechnologyBoostedCollection, &Era::GetStartingTechnologyBoostedCollection, "0x2b2c550");
    check_collection(&Era::m_TechCollectionReference, &Era::GetTechCollectionReference, "0x20dfcd0");
    check_string(&Era::m_EraType, &Era::GetTypeName, "0x20e2c20");
    check_optional_int(&Era_XP1::m_GameEraMaximumTurns, &Era_XP1::GetGameEraMaximumTurns, "0x299de10");
    check_optional_int(&Era_XP1::m_GameEraMinimumTurns, &Era_XP1::GetGameEraMinimumTurns, "0x299ddf0");
    check_optional_int(&Era_XP2::m_EraScoreThresholdShift, &Era_XP2::GetEraScoreThresholdShift, "0x299e430");
    check_optional_int(&Era_XP2::m_TradeRouteMinimumEndTurnChange, &Era_XP2::GetTradeRouteMinimumEndTurnChange, "0x2c0d800");
    check_pointer(&ExcludedAdjacency::m_TraitReference, &ExcludedAdjacency::GetTraitReference, "0x2a414b0");
    check_string(&ExcludedAdjacency::m_YieldChangeId, &ExcludedAdjacency::GetYieldChangeId, "0x2a41490");
    check_pointer(&ExcludedDistrict::m_TraitReference, &ExcludedDistrict::GetTraitReference, "0x2ae4820");
    check_pointer(&ExcludedGreatPersonClass::m_TraitReference, &ExcludedGreatPersonClass::GetTraitReference, "0x29d3cf0");
    check_pointer(&Feature_AdjacentYield::m_YieldReference, &Feature_AdjacentYield::GetYieldReference, "0x2bf6ac0");
    check_pointer(&Feature_Remove::m_YieldReference, &Feature_Remove::GetYieldReference, "0x21d67b0");
    check_flag(&Feature_XP2::m_Eruptable, &Feature_XP2::IsEruptable, "0x2dd94b0");
    check_flag(&Feature_XP2::m_ValidDistrictPlacement, &Feature_XP2::IsValidDistrictPlacement, "0x21d5aa0");
    check_flag(&Feature_XP2::m_ValidForReplacement, &Feature_XP2::IsValidForReplacement, "0x2974e10");
    check_flag(&Feature_XP2::m_ValidWonderPlacement, &Feature_XP2::IsValidWonderPlacement, "0x21d5550");
    check_flag(&Feature_XP2::m_Volcano, &Feature_XP2::IsVolcano, "0x2dd9880");
    check_collection(&GameSpeed_Scaling::m_GameSpeedDurationCollection, &GameSpeed_Scaling::GetGameSpeedDurationCollection, "0x2be59d0");
    check_pointer(&GoodyHut::m_ImprovementReference, &GoodyHut::GetImprovementReference, "0x2b07a10");
    check_collection(&GoodyHut::m_SubTypeGoodyHutCollection, &GoodyHut::GetSubTypeGoodyHutCollection, "0x2b07a30");
    check_flag(&GoodyHut::m_ShowMoment, &GoodyHut::IsShowMoment, "0x29eb690");
    check_string(&GoodyHutSubType::m_GoodyHut, &GoodyHutSubType::GetGoodyHut, "0x29eb680");
    check_string(&GoodyHutSubType::m_SubTypeGoodyHut, &GoodyHutSubType::GetSubTypeGoodyHut, "0x242f9a0");
    check_flag(&GoodyHutSubType::m_Experience, &GoodyHutSubType::IsExperience, "0x2b07ba0");
    check_flag(&GoodyHutSubType::m_MinOneCity, &GoodyHutSubType::IsMinOneCity, "0x2b07b80");
    check_flag(&GoodyHutSubType::m_Relic, &GoodyHutSubType::IsRelic, "0x2b07bc0");
    check_flag(&GoodyHutSubType::m_RequiresUnit, &GoodyHutSubType::IsRequiresUnit, "0x2b07c80");
    check_flag(&GoodyHutSubType::m_Trader, &GoodyHutSubType::IsTrader, "0x2b07bd0");
    check_flag(&GoodyHutSubType::m_UpgradeUnit, &GoodyHutSubType::IsUpgradeUnit, "0x2b07b90");
    check_flag(&GoodyHutSubType_XP2::m_CityState, &GoodyHutSubType_XP2::IsCityState, "0x2b07c60");
    check_flag(&GoodyHutSubType_XP2::m_StrategicResources, &GoodyHutSubType_XP2::IsStrategicResources, "0x2b07c70");
    check_string(&GovernmentSlot::m_GovernmentSlotType, &GovernmentSlot::GetTypeName, "0x20e2de0");
    check_flag(&GovernmentSlot::m_AllowsAnyPolicy, &GovernmentSlot::IsAllowsAnyPolicy, "0x203b490");
    check_collection(&GovernmentTier::m_GovernmentsOfTier, &GovernmentTier::GetGovernmentsOfTier, "0x2a81540");
    check_pointer(&Government_SlotCount::m_SlotReference, &Government_SlotCount::GetSlotReference, "0x21d5bb0");
    check_collection(&GovernorPromotion::m_GovernorCollection, &GovernorPromotion::GetGovernorCollection, "0x21d5cd0");
    check_collection(&GovernorPromotion::m_PrereqGovernorPromotions, &GovernorPromotion::GetPrereqGovernorPromotions, "0x2b0d910");
    check_string(&GovernorPromotion::m_GovernorPromotionType, &GovernorPromotion::GetTypeName, "0x231c600");
    check_flag(&GovernorPromotion::m_BaseAbility, &GovernorPromotion::IsBaseAbility, "0x2b0d850");
    check_pointer(&GovernorPromotionCondition::m_EarliestGameEraReference, &GovernorPromotionCondition::GetEarliestGameEraReference, "0x2b0d950");
    check_pointer(&GovernorPromotionModifier::m_GovernorPromotionReference, &GovernorPromotionModifier::GetGovernorPromotionReference, "0x242fa80");
    check_string(&GovernorPromotionModifier::m_ModifierId, &GovernorPromotionModifier::GetModifierId, "0x242fa90");
    check_pointer(&GovernorReplace::m_BaseGovernorReference, &GovernorReplace::GetBaseGovernorReference, "0x2b0d5b0");
    check_flag(&Governor_XP2::m_AssignToMajor, &Governor_XP2::IsAssignToMajor, "0x2b0d840");
    check_pointer(&GreatPersonClass::m_DistrictReference, &GreatPersonClass::GetDistrictReference, "0x29d4110");
    check_collection(&GreatPersonClass::m_ExclusionReference, &GreatPersonClass::GetExclusionReference, "0x29d3cc0");
    check_string(&GreatPersonClass::m_GreatPersonClassType, &GreatPersonClass::GetGreatPersonClassType, "0x26d76d0");
    check_optional_int(&GreatPersonClass::m_MaxPlayerInstances, &GreatPersonClass::GetMaxPlayerInstances, "0x2127c60");
    check_string(&GreatPersonClass::m_Name, &GreatPersonClass::GetName, "0x28e11b0");
    check_pointer(&GreatPersonClass::m_PseudoYieldReference, &GreatPersonClass::GetPseudoYieldReference, "0x20ddcd0");
    check_string(&GreatPersonClass::m_GreatPersonClassType, &GreatPersonClass::GetTypeName, "0x20e2c60");
    check_pointer(&GreatPersonClass::m_UnitReference, &GreatPersonClass::GetUnitReference, "0x29d3d30");
    check_flag(&GreatPersonClass::m_AvailableInTimeline, &GreatPersonClass::IsAvailableInTimeline, "0x27581d0");
    check_flag(&GreatPersonClass::m_GenerateDuplicateIndividuals, &GreatPersonClass::IsGenerateDuplicateIndividuals, "0x29d41b0");
    check_optional_string(&GreatPersonIndividual::m_ActionEffectTextOverride, &GreatPersonIndividual::GetActionEffectTextOverride, "0x29d4080");
    check_optional_string(&GreatPersonIndividual::m_ActionNameTextOverride, &GreatPersonIndividual::GetActionNameTextOverride, "0x29d3d40");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresCityGreatWorkObjectType, &GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectType, "0x29d3e20");
    check_pointer(&GreatPersonIndividual::m_ActionRequiresCityGreatWorkObjectTypeReference, &GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectTypeReference, "0x29d3e50");
    check_pointer(&GreatPersonIndividual::m_ActionRequiresCompletedDistrictReference, &GreatPersonIndividual::GetActionRequiresCompletedDistrictReference, "0x242fa10");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresCompletedDistrictType, &GreatPersonIndividual::GetActionRequiresCompletedDistrictType, "0x29d3e80");
    check_optional_int(&GreatPersonIndividual::m_ActionRequiresEnemyMilitaryUnitWithinXTiles, &GreatPersonIndividual::GetActionRequiresEnemyMilitaryUnitWithinXTiles, "0x2c1bb00");
    check_optional_int(&GreatPersonIndividual::m_ActionRequiresGoldCost, &GreatPersonIndividual::GetActionRequiresGoldCost, "0x29d4060");
    check_optional_int(&GreatPersonIndividual::m_ActionRequiresLandMilitaryUnitWithinXTiles, &GreatPersonIndividual::GetActionRequiresLandMilitaryUnitWithinXTiles, "0x29d3f70");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresMilitaryUnitDomain, &GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain, "0x242fa20");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresMissingBuildingType, &GreatPersonIndividual::GetActionRequiresMissingBuildingType, "0x29d4020");
    check_pointer(&GreatPersonIndividual::m_ActionRequiresMissingBuildingTypeReference, &GreatPersonIndividual::GetActionRequiresMissingBuildingTypeReference, "0x29d4050");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresNearbyUnitWithTagA, &GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagA, "0x29d3fa0");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresNearbyUnitWithTagB, &GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagB, "0x29d3fd0");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresOnOrAdjacentFeatureType, &GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureType, "0x29d3ee0");
    check_pointer(&GreatPersonIndividual::m_ActionRequiresOnOrAdjacentFeatureTypeReference, &GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureTypeReference, "0x29d3f10");
    check_optional_string(&GreatPersonIndividual::m_ActionRequiresUnitMilitaryFormation, &GreatPersonIndividual::GetActionRequiresUnitMilitaryFormation, "0x29d3f30");
    check_pointer(&GreatPersonIndividual::m_EraReference, &GreatPersonIndividual::GetEraReference, "0x29d41a0");
    check_pointer(&GreatPersonIndividual::m_GreatPersonClassReference, &GreatPersonIndividual::GetGreatPersonClassReference, "0x29d3c90");
    check_string(&GreatPersonIndividual::m_GreatPersonIndividualType, &GreatPersonIndividual::GetGreatPersonIndividualType, "0x242fa00");
    check_collection(&GreatPersonIndividual::m_GreatWorkCollection, &GreatPersonIndividual::GetGreatWorkCollection, "0x203b8b0");
    check_string(&GreatPersonIndividual::m_Name, &GreatPersonIndividual::GetName, "0x295c6a0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresAdjacentBarbarianUnit, &GreatPersonIndividual::IsActionRequiresAdjacentBarbarianUnit, "0x29d3df0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresAdjacentMountain, &GreatPersonIndividual::IsActionRequiresAdjacentMountain, "0x29d3e00");
    check_flag(&GreatPersonIndividual::m_ActionRequiresAdjacentOwnedTile, &GreatPersonIndividual::IsActionRequiresAdjacentOwnedTile, "0x29d3e10");
    check_flag(&GreatPersonIndividual::m_ActionRequiresCityStateTerritory, &GreatPersonIndividual::IsActionRequiresCityStateTerritory, "0x29d3dd0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresEnemyTerritory, &GreatPersonIndividual::IsActionRequiresEnemyTerritory, "0x29d3db0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresIncompleteSpaceRaceProject, &GreatPersonIndividual::IsActionRequiresIncompleteSpaceRaceProject, "0x29d3eb0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresIncompleteWonder, &GreatPersonIndividual::IsActionRequiresIncompleteWonder, "0x29d3ec0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresNoMilitaryUnit, &GreatPersonIndividual::IsActionRequiresNoMilitaryUnit, "0x29d3ed0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresNonHostileTerritory, &GreatPersonIndividual::IsActionRequiresNonHostileTerritory, "0x29d3dc0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresOnOrAdjacentNaturalWonder, &GreatPersonIndividual::IsActionRequiresOnOrAdjacentNaturalWonder, "0x29d3f20");
    check_flag(&GreatPersonIndividual::m_ActionRequiresOwnedTile, &GreatPersonIndividual::IsActionRequiresOwnedTile, "0x29d3da0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresPlayerRelicSlot, &GreatPersonIndividual::IsActionRequiresPlayerRelicSlot, "0x29d4010");
    check_flag(&GreatPersonIndividual::m_ActionRequiresSuzerainTerritory, &GreatPersonIndividual::IsActionRequiresSuzerainTerritory, "0x29d3de0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresUnitCanGainExperience, &GreatPersonIndividual::IsActionRequiresUnitCanGainExperience, "0x2c1baf0");
    check_flag(&GreatPersonIndividual::m_ActionRequiresUnownedTile, &GreatPersonIndividual::IsActionRequiresUnownedTile, "0x29d3d90");
    check_flag(&GreatPersonIndividual::m_ActionRequiresVisibleLuxury, &GreatPersonIndividual::IsActionRequiresVisibleLuxury, "0x29d4000");
    check_pointer(&GreatWork::m_EraReference, &GreatWork::GetEraReference, "0x2059230");
    check_optional_string(&GreatWork::m_GreatPersonIndividualType, &GreatWork::GetGreatPersonIndividualType, "0x2869c90");
    check_pointer(&GreatWork::m_GreatWorkObjectReference, &GreatWork::GetGreatWorkObjectReference, "0x203b8f0");
    check_string(&GreatWork::m_GreatWorkObjectType, &GreatWork::GetGreatWorkObjectType, "0x2869ba0");
    check_string(&GreatWork::m_Name, &GreatWork::GetName, "0x264ce80");
    check_string(&GreatWork::m_GreatWorkType, &GreatWork::GetTypeName, "0x231c770");
    check_collection(&GreatWork::m_YieldChanges, &GreatWork::GetYieldChanges, "0x20592c0");
    check_collection(&GreatWorkObjectType::m_BuildingCollection, &GreatWorkObjectType::GetBuildingCollection, "0x2b627e0");
    check_string(&GreatWorkObjectType::m_GreatWorkObjectType, &GreatWorkObjectType::GetGreatWorkObjectType, "0x2c603d0");
    check_string(&GreatWorkObjectType::m_IconString, &GreatWorkObjectType::GetIconString, "0x29d3e70");
    check_string(&GreatWorkObjectType::m_Name, &GreatWorkObjectType::GetName, "0x29d3e60");
    check_string(&GreatWorkObjectType::m_GreatWorkObjectType, &GreatWorkObjectType::GetTypeName, "0x20e2c40");
    check_pointer(&GreatWork_YieldChange::m_YieldReference, &GreatWork_YieldChange::GetYieldReference, "0x2059300");
    check_optional_int(&Happiness::m_MaximumAmenityScore, &Happiness::GetMaximumAmenityScore, "0x284bf80");
    check_optional_int(&Happiness::m_MinimumAmenityScore, &Happiness::GetMinimumAmenityScore, "0x2be5890");
    check_string(&Happiness::m_HappinessType, &Happiness::GetTypeName, "0x231c970");
    check_collection(&Improvement::m_AdjacencyYieldChanges, &Improvement::GetAdjacencyYieldChanges, "0x21d5dc0");
    check_collection(&Improvement::m_BonusYieldChanges, &Improvement::GetBonusYieldChanges, "0x2a414c0");
    check_string(&Improvement::m_ImprovementType, &Improvement::GetImprovementType, "0x20f3fc0");
    check_collection(&Improvement::m_InvalidAdjacentFeature, &Improvement::GetInvalidAdjacentFeature, "0x2a3e0a0");
    check_optional_int(&Improvement::m_MinimumAppeal, &Improvement::GetMinimumAppeal, "0x2a3e020");
    check_string(&Improvement::m_Name, &Improvement::GetName, "0x242fe60");
    check_optional_string(&Improvement::m_PrereqCivic, &Improvement::GetPrereqCivic, "0x2a81220");
    check_pointer(&Improvement::m_PrereqCivicReference, &Improvement::GetPrereqCivicReference, "0x1fe2630");
    check_optional_string(&Improvement::m_PrereqTech, &Improvement::GetPrereqTech, "0x26d1580");
    check_pointer(&Improvement::m_PrereqTechReference, &Improvement::GetPrereqTechReference, "0x1fe2620");
    check_pointer(&Improvement::m_TraitReference, &Improvement::GetTraitReference, "0x29f24d0");
    check_string(&Improvement::m_ImprovementType, &Improvement::GetTypeName, "0x20e2c30");
    check_collection(&Improvement::m_ValidAdjacentResources, &Improvement::GetValidAdjacentResources, "0x2a3e1c0");
    check_collection(&Improvement::m_ValidAdjacentTerrains, &Improvement::GetValidAdjacentTerrains, "0x2a3e080");
    check_collection(&Improvement::m_ValidBuildUnits, &Improvement::GetValidBuildUnits, "0x21d5ea0");
    check_collection(&Improvement::m_ValidFeatures, &Improvement::GetValidFeatures, "0x21d5fa0");
    check_collection(&Improvement::m_ValidResources, &Improvement::GetValidResources, "0x21d5f40");
    check_collection(&Improvement::m_ValidTerrains, &Improvement::GetValidTerrains, "0x2a3e0d0");
    check_collection(&Improvement::m_YieldChanges, &Improvement::GetYieldChanges, "0x21d5d70");
    check_pointer(&Improvement::m_YieldFromAppealReference, &Improvement::GetYieldFromAppealReference, "0x21d5e10");
    check_flag(&Improvement::m_AdjacentToLand, &Improvement::IsAdjacentToLand, "0x2a3e070");
    check_flag(&Improvement::m_BuildInLine, &Improvement::IsBuildInLine, "0x2a3dff0");
    check_flag(&Improvement::m_BuildOnFrontier, &Improvement::IsBuildOnFrontier, "0x2a3dfe0");
    check_flag(&Improvement::m_Buildable, &Improvement::IsBuildable, "0x2a3e110");
    check_flag(&Improvement::m_CanBuildOutsideTerritory, &Improvement::IsCanBuildOutsideTerritory, "0x26d4490");
    check_flag(&Improvement::m_Capturable, &Improvement::IsCapturable, "0x2882f10");
    check_flag(&Improvement::m_Coast, &Improvement::IsCoast, "0x2a3e040");
    check_flag(&Improvement::m_EnforceTerrain, &Improvement::IsEnforceTerrain, "0x2a3e0c0");
    check_flag(&Improvement::m_GoodyNotify, &Improvement::IsGoodyNotify, "0x2bcae50");
    check_flag(&Improvement::m_NoAdjacentSpecialtyDistrict, &Improvement::IsNoAdjacentSpecialtyDistrict, "0x2a3e050");
    check_flag(&Improvement::m_OnePerCity, &Improvement::IsOnePerCity, "0x2882f00");
    check_flag(&Improvement::m_OnlyOpenBorders, &Improvement::IsOnlyOpenBorders, "0x2a3dfd0");
    check_flag(&Improvement::m_RequiresAdjacentBonusOrLuxury, &Improvement::IsRequiresAdjacentBonusOrLuxury, "0x2a3e1f0");
    check_flag(&Improvement::m_RequiresAdjacentLuxury, &Improvement::IsRequiresAdjacentLuxury, "0x2a3e200");
    check_flag(&Improvement::m_SameAdjacentValid, &Improvement::IsSameAdjacentValid, "0x2a3dfc0");
    check_flag(&Improvement::m_Workable, &Improvement::IsWorkable, "0x2870f90");
    check_string(&Improvement_Adjacency::m_YieldChangeId, &Improvement_Adjacency::GetYieldChangeId, "0x2a41300");
    check_pointer(&Improvement_Adjacency::m_YieldChangeReference, &Improvement_Adjacency::GetYieldChangeReference, "0x21d5df0");
    check_pointer(&Improvement_BonusYieldChange::m_PrereqCivicReference, &Improvement_BonusYieldChange::GetPrereqCivicReference, "0x2a41520");
    check_pointer(&Improvement_BonusYieldChange::m_PrereqTechReference, &Improvement_BonusYieldChange::GetPrereqTechReference, "0x2a41500");
    check_pointer(&Improvement_BonusYieldChange::m_YieldReference, &Improvement_BonusYieldChange::GetYieldReference, "0x2a414f0");
    check_pointer(&Improvement_InvalidAdjacentFeature::m_FeatureReference, &Improvement_InvalidAdjacentFeature::GetFeatureReference, "0x2a3e4a0");
    check_flag(&Improvement_MODE::m_Industry, &Improvement_MODE::IsIndustry, "0x264caa0");
    check_pointer(&Improvement_Tourism::m_PrereqCivicReference, &Improvement_Tourism::GetPrereqCivicReference, "0x28831d0");
    check_pointer(&Improvement_Tourism::m_PrereqTechReference, &Improvement_Tourism::GetPrereqTechReference, "0x28831e0");
    check_pointer(&Improvement_ValidAdjacentTerrain::m_TerrainReference, &Improvement_ValidAdjacentTerrain::GetTerrainReference, "0x2a3e460");
    check_pointer(&Improvement_ValidBuildUnit::m_UnitReference, &Improvement_ValidBuildUnit::GetUnitReference, "0x21d6910");
    check_flag(&Improvement_ValidBuildUnit::m_ConsumesCharge, &Improvement_ValidBuildUnit::IsConsumesCharge, "0x21d5ed0");
    check_flag(&Improvement_ValidBuildUnit::m_ValidRepairOnly, &Improvement_ValidBuildUnit::IsValidRepairOnly, "0x2daa6f0");
    check_string(&Improvement_ValidFeature::m_FeatureType, &Improvement_ValidFeature::GetFeatureType, "0x2a3e500");
    check_string(&Improvement_ValidFeature::m_ImprovementType, &Improvement_ValidFeature::GetImprovementType, "0x2a3e510");
    check_optional_string(&Improvement_ValidFeature::m_PrereqCivic, &Improvement_ValidFeature::GetPrereqCivic, "0x2a3e540");
    check_pointer(&Improvement_ValidFeature::m_PrereqCivicReference, &Improvement_ValidFeature::GetPrereqCivicReference, "0x2a3e520");
    check_optional_string(&Improvement_ValidFeature::m_PrereqTech, &Improvement_ValidFeature::GetPrereqTech, "0x2a3e570");
    check_pointer(&Improvement_ValidFeature::m_PrereqTechReference, &Improvement_ValidFeature::GetPrereqTechReference, "0x2a3e530");
    check_pointer(&Improvement_ValidResource::m_ImprovementReference, &Improvement_ValidResource::GetImprovementReference, "0x2194ca0");
    check_pointer(&Improvement_ValidResource::m_ResourceReference, &Improvement_ValidResource::GetResourceReference, "0x21d5f50");
    check_flag(&Improvement_ValidResource::m_MustRemoveFeature, &Improvement_ValidResource::IsMustRemoveFeature, "0x21d5f60");
    check_string(&Improvement_ValidTerrain::m_ImprovementType, &Improvement_ValidTerrain::GetImprovementType, "0x2a3e190");
    check_optional_string(&Improvement_ValidTerrain::m_PrereqCivic, &Improvement_ValidTerrain::GetPrereqCivic, "0x2a3e210");
    check_pointer(&Improvement_ValidTerrain::m_PrereqCivicReference, &Improvement_ValidTerrain::GetPrereqCivicReference, "0x2a3e1a0");
    check_optional_string(&Improvement_ValidTerrain::m_PrereqTech, &Improvement_ValidTerrain::GetPrereqTech, "0x2a3e240");
    check_pointer(&Improvement_ValidTerrain::m_PrereqTechReference, &Improvement_ValidTerrain::GetPrereqTechReference, "0x2a3e1b0");
    check_string(&Improvement_ValidTerrain::m_TerrainType, &Improvement_ValidTerrain::GetTerrainType, "0x2a3e180");
    check_pointer(&Improvement_YieldChange::m_YieldReference, &Improvement_YieldChange::GetYieldReference, "0x21d5db0");
    check_collection(&Leader::m_CivilizationCollection, &Leader::GetCivilizationCollection, "0x21043a0");
    check_pointer(&Leader::m_InheritLeaderReference, &Leader::GetInheritLeaderReference, "0x214f690");
    check_string(&Leader::m_LeaderType, &Leader::GetLeaderType, "0x1fcc310");
    check_string(&Leader::m_Name, &Leader::GetName, "0x2792a40");
    check_collection(&Leader::m_PreferredAgendaCollection, &Leader::GetPreferredAgendaCollection, "0x29fbc40");
    check_string(&Leader::m_Sex, &Leader::GetSex, "0x242a3d0");
    check_collection(&Leader::m_TraitCollection, &Leader::GetTraitCollection, "0x2425a40");
    check_string(&Leader::m_LeaderType, &Leader::GetTypeName, "0x231ccc0");
    check_optional_string(&Leader_XP2::m_MinorCivBonusType, &Leader_XP2::GetMinorCivBonusType, "0x2b35350");
    check_floating(&LoyaltyLevel::m_GrowthChange, &LoyaltyLevel::GetGrowthChange, "0x288c5b0");
    check_string(&LoyaltyLevel::m_Name, &LoyaltyLevel::GetName, "0x289c240");
    check_floating(&LoyaltyLevel::m_YieldChange, &LoyaltyLevel::GetYieldChange, "0x289c230");
    check_floating(&MajorStartingUnit::m_DifficultyDelta, &MajorStartingUnit::GetDifficultyDelta, "0x2b2c350");
    check_pointer(&MajorStartingUnit::m_DifficultyReference, &MajorStartingUnit::GetDifficultyReference, "0x2b2c340");
    check_pointer(&MajorStartingUnit::m_UnitReference, &MajorStartingUnit::GetUnitReference, "0x2b2c320");
    check_flag(&MajorStartingUnit::m_AiOnly, &MajorStartingUnit::IsAiOnly, "0x2b2c310");
    check_flag(&MajorStartingUnit::m_NotStartTile, &MajorStartingUnit::IsNotStartTile, "0x2b2c380");
    check_flag(&MajorStartingUnit::m_OnDistrictCreated, &MajorStartingUnit::IsOnDistrictCreated, "0x2b2c360");
    check_pointer(&Map_GreatPersonClass::m_GreatPersonClassReference, &Map_GreatPersonClass::GetGreatPersonClassReference, "0x29d4170");
    check_optional_int(&Map_GreatPersonClass::m_MaxWorldInstances, &Map_GreatPersonClass::GetMaxWorldInstances, "0x29d4150");
    check_string(&MinorCivBonus::m_MinorCivBonusType, &MinorCivBonus::GetMinorCivBonusType, "0x2c606f0");
    check_string(&MinorCivBonus::m_MinorCivBonusType, &MinorCivBonus::GetTypeName, "0x231cf30");
    check_string(&Moment::m_Description, &Moment::GetDescription, "0x29e12f0");
    check_optional_int(&Moment::m_EraScore, &Moment::GetEraScore, "0x29db630");
    check_optional_string(&Moment::m_InstanceDescription, &Moment::GetInstanceDescription, "0x29e12c0");
    check_pointer(&Moment::m_MaximumGameEraReference, &Moment::GetMaximumGameEraReference, "0x29db680");
    check_pointer(&Moment::m_MinimumGameEraReference, &Moment::GetMinimumGameEraReference, "0x29db670");
    check_string(&Moment::m_Name, &Moment::GetName, "0x295bea0");
    check_pointer(&Moment::m_ObsoleteEraReference, &Moment::GetObsoleteEraReference, "0x29db690");
    check_optional_int(&Moment::m_RepeatTurnCooldown, &Moment::GetRepeatTurnCooldown, "0x29db6a0");
    check_pointer(&MutuallyExclusiveBuilding::m_MutuallyExclusiveBuildingReference, &MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference, "0x1fe5320");
    check_pointer(&MutuallyExclusiveDistrict::m_MutuallyExclusiveDistrictReference, &MutuallyExclusiveDistrict::GetMutuallyExclusiveDistrictReference, "0x285fcd0");
    check_collection(&NamedDesert::m_DesertCivilizations, &NamedDesert::GetDesertCivilizations, "0x2df2b00");
    check_string(&NamedDesert::m_Name, &NamedDesert::GetName, "0x295da60");
    check_string(&NamedDesertCivilization::m_CivilizationType, &NamedDesertCivilization::GetCivilizationType, "0x2df2a70");
    check_pointer(&NamedDesertCivilization::m_NamedDesertReference, &NamedDesertCivilization::GetNamedDesertReference, "0x2df2a80");
    check_collection(&NamedLake::m_LakeCivilizations, &NamedLake::GetLakeCivilizations, "0x2df2d70");
    check_string(&NamedLake::m_Name, &NamedLake::GetName, "0x2df2900");
    check_string(&NamedLakeCivilization::m_CivilizationType, &NamedLakeCivilization::GetCivilizationType, "0x2df2cd0");
    check_pointer(&NamedLakeCivilization::m_NamedLakeReference, &NamedLakeCivilization::GetNamedLakeReference, "0x2df2ce0");
    check_collection(&NamedMountain::m_MountainCivilizations, &NamedMountain::GetMountainCivilizations, "0x2df2c30");
    check_string(&NamedMountain::m_Name, &NamedMountain::GetName, "0x295dc80");
    check_string(&NamedMountainCivilization::m_CivilizationType, &NamedMountainCivilization::GetCivilizationType, "0x2df2ba0");
    check_pointer(&NamedMountainCivilization::m_NamedMountainReference, &NamedMountainCivilization::GetNamedMountainReference, "0x2df2bb0");
    check_string(&NamedOcean::m_Name, &NamedOcean::GetName, "0x2df2a30");
    check_collection(&NamedOcean::m_OceanCivilizations, &NamedOcean::GetOceanCivilizations, "0x2df2eb0");
    check_string(&NamedOceanCivilization::m_CivilizationType, &NamedOceanCivilization::GetCivilizationType, "0x2df2e10");
    check_pointer(&NamedOceanCivilization::m_NamedOceanReference, &NamedOceanCivilization::GetNamedOceanReference, "0x2df2e20");
    check_string(&NamedRiver::m_Name, &NamedRiver::GetName, "0x295dea0");
    check_collection(&NamedRiver::m_RiverCivilizations, &NamedRiver::GetRiverCivilizations, "0x2dea2f0");
    check_string(&NamedRiverCivilization::m_CivilizationType, &NamedRiverCivilization::GetCivilizationType, "0x2dea240");
    check_pointer(&NamedRiverCivilization::m_NamedRiverReference, &NamedRiverCivilization::GetNamedRiverReference, "0x2dea250");
    check_string(&NamedSea::m_Name, &NamedSea::GetName, "0x2df29a0");
    check_collection(&NamedSea::m_SeaCivilizations, &NamedSea::GetSeaCivilizations, "0x2df2ff0");
    check_string(&NamedSeaCivilization::m_CivilizationType, &NamedSeaCivilization::GetCivilizationType, "0x2df2f50");
    check_pointer(&NamedSeaCivilization::m_NamedSeaReference, &NamedSeaCivilization::GetNamedSeaReference, "0x2df2f60");
    check_string(&NamedVolcano::m_Name, &NamedVolcano::GetName, "0x295dee0");
    check_collection(&NamedVolcano::m_VolcanoCivilizations, &NamedVolcano::GetVolcanoCivilizations, "0x2dd96e0");
    check_string(&NamedVolcanoCivilization::m_CivilizationType, &NamedVolcanoCivilization::GetCivilizationType, "0x2dd9650");
    check_pointer(&NamedVolcanoCivilization::m_NamedVolcanoReference, &NamedVolcanoCivilization::GetNamedVolcanoReference, "0x2dd9660");
    check_optional_string(&Notification::m_GroupType, &Notification::GetGroupType, "0x2d2e7a0");
    check_optional_string(&Notification::m_Message, &Notification::GetMessageA, "0x2d2e810");
    check_optional_string(&Notification::m_SeverityType, &Notification::GetSeverityType, "0x2d2e760");
    check_flag(&Notification::m_AutoActivate, &Notification::IsAutoActivate, "0x2d2e7e0");
    check_flag(&Notification::m_AutoNotify, &Notification::IsAutoNotify, "0x2d2fad0");
    check_flag(&Notification::m_ExpiresEndOfNextTurn, &Notification::IsExpiresEndOfNextTurn, "0x2d2e800");
    check_flag(&Notification::m_ExpiresEndOfTurn, &Notification::IsExpiresEndOfTurn, "0x2d2e7f0");
    check_flag(&Notification::m_ShowIconSinglePlayer, &Notification::IsShowIconSinglePlayer, "0x2d2e8b0");
    check_optional_string(&ObsoletePolicy::m_ObsoletePolicy, &ObsoletePolicy::GetObsoletePolicy, "0x2a80fd0");
    check_pointer(&ObsoletePolicy::m_ObsoletePolicyReference, &ObsoletePolicy::GetObsoletePolicyReference, "0x2a81000");
    check_pointer(&ObsoletePolicy::m_PolicyReference, &ObsoletePolicy::GetPolicyReference, "0x2a80fc0");
    check_optional_string(&ObsoletePolicy::m_RequiresAvailableGreatPersonClass, &ObsoletePolicy::GetRequiresAvailableGreatPersonClass, "0x2a81010");
    check_pointer(&ObsoletePolicy::m_RequiresAvailableGreatPersonClassReference, &ObsoletePolicy::GetRequiresAvailableGreatPersonClassReference, "0x2a81040");
    check_string(&Policy::m_PolicyType, &Policy::GetPolicyType, "0x203b140");
    check_pointer(&Policy::m_PrereqCivicReference, &Policy::GetPrereqCivicReference, "0x20368f0");
    check_pointer(&Policy::m_PrereqTechReference, &Policy::GetPrereqTechReference, "0x26ae220");
    check_pointer(&Policy::m_SlotReference, &Policy::GetSlotReference, "0x2036800");
    check_string(&Policy::m_PolicyType, &Policy::GetTypeName, "0x231d480");
    check_flag(&Policy::m_ExplicitUnlock, &Policy::IsExplicitUnlock, "0x2a80e50");
    check_optional_string(&Policy_GovernmentExclusive_XP2::m_GovernmentType, &Policy_GovernmentExclusive_XP2::GetGovernmentType, "0x2a80f40");
    check_optional_string(&Policy_GovernmentExclusive_XP2::m_PolicyType, &Policy_GovernmentExclusive_XP2::GetPolicyType, "0x2a80f10");
    check_optional_string(&Policy_XP1::m_MaximumGameEra, &Policy_XP1::GetMaximumGameEra, "0x2a80eb0");
    check_pointer(&Policy_XP1::m_MaximumGameEraReference, &Policy_XP1::GetMaximumGameEraReference, "0x20368e0");
    check_optional_string(&Policy_XP1::m_MinimumGameEra, &Policy_XP1::GetMinimumGameEra, "0x2a80e80");
    check_pointer(&Policy_XP1::m_MinimumGameEraReference, &Policy_XP1::GetMinimumGameEraReference, "0x20368c0");
    check_flag(&Policy_XP1::m_RequiresDarkAge, &Policy_XP1::IsRequiresDarkAge, "0x20368a0");
    check_flag(&Policy_XP1::m_RequiresGoldenAge, &Policy_XP1::IsRequiresGoldenAge, "0x20368b0");
    check_string(&PrevailingWind::m_DirectionType, &PrevailingWind::GetDirectionType, "0x2974800");
    check_pointer(&ProjectPrereq::m_PrereqProjectReference, &ProjectPrereq::GetPrereqProjectReference, "0x1fe2920");
    check_pointer(&Project_BuildingCost::m_ConsumedBuildingReference, &Project_BuildingCost::GetConsumedBuildingReference, "0x21d6200");
    check_pointer(&Project_GreatPersonPoint::m_GreatPersonClassReference, &Project_GreatPersonPoint::GetGreatPersonClassReference, "0x21d60b0");
    check_pointer(&Project_ResourceCost::m_ProjectReference, &Project_ResourceCost::GetProjectReference, "0x285f690");
    check_pointer(&Project_ResourceCost::m_ResourceReference, &Project_ResourceCost::GetResourceReference, "0x285f6a0");
    check_floating(&Project_XP1::m_IdentityPerCitizenChange, &Project_XP1::GetIdentityPerCitizenChange, "0x21d6180");
    check_flag(&Project_XP1::m_UnlocksFromEffect, &Project_XP1::IsUnlocksFromEffect, "0x285fd30");
    check_pointer(&Project_XP2::m_CreateBuildingReference, &Project_XP2::GetCreateBuildingReference, "0x21d61c0");
    check_optional_int(&Project_XP2::m_MaxSimultaneousInstances, &Project_XP2::GetMaxSimultaneousInstances, "0x285fd40");
    check_pointer(&Project_XP2::m_RequiredBuildingReference, &Project_XP2::GetRequiredBuildingReference, "0x285fda0");
    check_flag(&Project_XP2::m_UnlocksFromEffect, &Project_XP2::IsUnlocksFromEffect, "0x1fe2860");
    check_pointer(&Project_YieldConversion::m_YieldReference, &Project_YieldConversion::GetYieldReference, "0x285f780");
    check_optional_string(&Quest::m_InstanceName, &Quest::GetInstanceName, "0x2c97070");
    check_optional_string(&Quest::m_InstanceReward, &Quest::GetInstanceReward, "0x2c95780");
    check_string(&Quest::m_Name, &Quest::GetName, "0x2c95760");
    check_string(&Quest::m_Reward, &Quest::GetReward, "0x2c957b0");
    check_pointer(&RandomAgenda::m_AgendaReference, &RandomAgenda::GetAgendaReference, "0x29fbc80");
    check_collection(&RandomAgendaForCivic::m_AgendaTagCollection, &RandomAgendaForCivic::GetAgendaTagCollection, "0x2b02780");
    check_pointer(&RandomAgendaForCivic::m_CivicReference, &RandomAgendaForCivic::GetCivicReference, "0x2b02760");
    check_pointer(&RandomAgendaForCivic::m_VisibilityReference, &RandomAgendaForCivic::GetVisibilityReference, "0x2b02790");
    check_collection(&RandomAgendaInEra::m_AgendaTagCollection, &RandomAgendaInEra::GetAgendaTagCollection, "0x29fba30");
    check_pointer(&RandomAgendaInEra::m_EraReference, &RandomAgendaInEra::GetEraReference, "0x29fba10");
    check_pointer(&RandomAgendaInEra::m_VisibilityReference, &RandomAgendaInEra::GetVisibilityReference, "0x29fba40");
    check_flag(&RandomAgenda_XP2::m_RequiresReligion, &RandomAgenda_XP2::IsRequiresReligion, "0x29fbbf0");
    check_collection(&RandomEvent::m_DamageCollection, &RandomEvent::GetDamageCollection, "0x2974a00");
    check_collection(&RandomEvent::m_FrequencyCollection, &RandomEvent::GetFrequencyCollection, "0x29aab70");
    check_optional_string(&RandomEvent::m_LongDescription, &RandomEvent::GetLongDescription, "0x2df21d0");
    check_string(&RandomEvent::m_Name, &RandomEvent::GetName, "0x295d840");
    check_pointer(&RandomEvent::m_NaturalWonderReference, &RandomEvent::GetNaturalWonderReference, "0x2a134e0");
    check_collection(&RandomEvent::m_PillagedImprovementCollection, &RandomEvent::GetPillagedImprovementCollection, "0x2974080");
    check_string(&RandomEvent::m_RandomEventType, &RandomEvent::GetRandomEventType, "0x2907850");
    check_collection(&RandomEvent::m_TerrainCollection, &RandomEvent::GetTerrainCollection, "0x2974960");
    check_string(&RandomEvent::m_RandomEventType, &RandomEvent::GetTypeName, "0x231da10");
    check_collection(&RandomEvent::m_YieldCollection, &RandomEvent::GetYieldCollection, "0x2974ad0");
    check_flag(&RandomEvent::m_AvoidTerritory, &RandomEvent::IsAvoidTerritory, "0x2974e60");
    check_flag(&RandomEvent::m_Global, &RandomEvent::IsGlobal, "0x2974670");
    check_flag(&RandomEvent::m_HaltsFloodFertility, &RandomEvent::IsHaltsFloodFertility, "0x29745a0");
    check_flag(&RandomEvent::m_HaltsStormFertility, &RandomEvent::IsHaltsStormFertility, "0x29745b0");
    check_flag(&RandomEvent::m_TargetCities, &RandomEvent::IsTargetCities, "0x2974e70");
    check_flag(&RandomEvent::m_UnitTriggered, &RandomEvent::IsUnitTriggered, "0x2a134f0");
    check_optional_int(&RandomEvent_Damage::m_CoastalLowlandPercentage, &RandomEvent_Damage::GetCoastalLowlandPercentage, "0x2974a80");
    check_optional_int(&RandomEvent_Damage::m_MaxTurn, &RandomEvent_Damage::GetMaxTurn, "0x2974a50");
    check_optional_int(&RandomEvent_Damage::m_MinTurn, &RandomEvent_Damage::GetMinTurn, "0x2974a30");
    check_pointer(&RandomEvent_Damage::m_RandomEventReference, &RandomEvent_Damage::GetRandomEventReference, "0x2a13490");
    check_floating(&RandomEvent_Frequency::m_OccurrencesPerGame, &RandomEvent_Frequency::GetOccurrencesPerGame, "0x29aabb0");
    check_optional_int(&RandomEvent_Notification::m_CompilationRadius, &RandomEvent_Notification::GetCompilationRadius, "0x2974d10");
    check_optional_int(&RandomEvent_Notification::m_MaxTurn, &RandomEvent_Notification::GetMaxTurn, "0x2974cb0");
    check_optional_int(&RandomEvent_Notification::m_MinTurn, &RandomEvent_Notification::GetMinTurn, "0x2974c90");
    check_string(&RandomEvent_Notification::m_Summary, &RandomEvent_Notification::GetSummary, "0x2974fa0");
    check_string(&RandomEvent_Notification::m_Title, &RandomEvent_Notification::GetTitle, "0x2974f90");
    check_string(&RandomEvent_PillagedImprovement::m_ImprovementType, &RandomEvent_PillagedImprovement::GetImprovementType, "0x29740b0");
    check_optional_int(&RandomEvent_Yield::m_Turn, &RandomEvent_Yield::GetTurn, "0x2974dd0");
    check_flag(&RandomEvent_Yield::m_ReplaceFeature, &RandomEvent_Yield::IsReplaceFeature, "0x2974df0");
    check_flag(&RealismSetting::m_ExtraRange, &RealismSetting::IsExtraRange, "0x2dd94c0");
    check_string(&Religion::m_Name, &Religion::GetName, "0x27673d0");
    check_string(&Religion::m_ReligionType, &Religion::GetReligionType, "0x29074a0");
    check_string(&Religion::m_ReligionType, &Religion::GetTypeName, "0x231dcc0");
    check_flag(&Religion::m_RequiresCustomName, &Religion::IsRequiresCustomName, "0x217a4e0");
    check_string(&ResolutionEffect::m_ModifierId, &ResolutionEffect::GetModifierId, "0x2907880");
    check_optional_string(&ResourceIndustry::m_ResourceEffectTExt, &ResourceIndustry::GetResourceEffectTExt, "0x2d987a0");
    check_flag(&Resource_Condition::m_UnlocksFromEffect, &Resource_Condition::IsUnlocksFromEffect, "0x2b74850");
    check_pointer(&Resource_Harvest::m_PrereqTechReference, &Resource_Harvest::GetPrereqTechReference, "0x26d1530");
    check_pointer(&Resource_YieldChange::m_YieldReference, &Resource_YieldChange::GetYieldReference, "0x21d6860");
    check_pointer(&Route_ValidBuildUnit::m_RouteReference, &Route_ValidBuildUnit::GetRouteReference, "0x2d992c0");
    check_pointer(&Route_ValidBuildUnit::m_UnitReference, &Route_ValidBuildUnit::GetUnitReference, "0x2d992b0");
    check_string(&ScoringCategory::m_CategoryType, &ScoringCategory::GetCategoryType, "0x2b7c560");
    check_floating(&ScoringCategory::m_Multiplier, &ScoringCategory::GetMultiplier, "0x2b7c580");
    check_collection(&ScoringCategory::m_ScoringLineItemCollection, &ScoringCategory::GetScoringLineItemCollection, "0x2b7c590");
    check_pointer(&StartingBoostedCivic::m_CivicReference, &StartingBoostedCivic::GetCivicReference, "0x2b2c540");
    check_pointer(&StartingBoostedTechnology::m_TechnologyReference, &StartingBoostedTechnology::GetTechnologyReference, "0x2b2c580");
    check_pointer(&StartingBuilding::m_BuildingReference, &StartingBuilding::GetBuildingReference, "0x2b2c670");
    check_pointer(&StartingBuilding::m_DifficultyReference, &StartingBuilding::GetDifficultyReference, "0x2b2c690");
    check_pointer(&StartingBuilding::m_DistrictReference, &StartingBuilding::GetDistrictReference, "0x2b2c680");
    check_flag(&StartingBuilding::m_MinorOnly, &StartingBuilding::IsMinorOnly, "0x2b2c6a0");
    check_pointer(&StartingCivic::m_CivicReference, &StartingCivic::GetCivicReference, "0x2b2c4f0");
    check_pointer(&StartingGovernment::m_GovernmentReference, &StartingGovernment::GetGovernmentReference, "0x2b2c4a0");
    check_flag(&StartingGovernment::m_Change, &StartingGovernment::IsChange, "0x2b2c4b0");
    check_pointer(&TechnologyPrereq::m_PrereqTechReference, &TechnologyPrereq::GetPrereqTechReference, "0x252ad50");
    check_pointer(&TechnologyRandomCost::m_TechnologyReference, &TechnologyRandomCost::GetTechnologyReference, "0x2a2e550");
    check_flag(&Technology_XP2::m_HiddenUntilPrereqComplete, &Technology_XP2::IsHiddenUntilPrereqComplete, "0x2b8e690");
    check_flag(&Technology_XP2::m_RandomPrereqs, &Technology_XP2::IsRandomPrereqs, "0x2a2e730");
    check_string(&TerrainClass::m_TerrainClassType, &TerrainClass::GetTypeName, "0x231ea30");
    check_optional_string(&Trait::m_Name, &Trait::GetName, "0x29d3d00");
    check_collection(&Unit::m_CaptureCollection, &Unit::GetCaptureCollection, "0x21d65b0");
    check_string(&Unit::m_Domain, &Unit::GetDomain, "0x1fcd140");
    check_string(&Unit::m_FormationClass, &Unit::GetFormationClass, "0x241ff50");
    check_pointer(&Unit::m_MandatoryObsoleteCivicReference, &Unit::GetMandatoryObsoleteCivicReference, "0x2bf54b0");
    check_pointer(&Unit::m_MandatoryObsoleteTechReference, &Unit::GetMandatoryObsoleteTechReference, "0x2bf54a0");
    check_string(&Unit::m_Name, &Unit::GetName, "0x21e3aa0");
    check_pointer(&Unit::m_ObsoleteCivicReference, &Unit::GetObsoleteCivicReference, "0x2bf54d0");
    check_pointer(&Unit::m_ObsoleteTechReference, &Unit::GetObsoleteTechReference, "0x2bf54c0");
    check_collection(&Unit::m_PrereqBuildingCollection, &Unit::GetPrereqBuildingCollection, "0x1fe26a0");
    check_optional_string(&Unit::m_PrereqCivic, &Unit::GetPrereqCivic, "0x2a811f0");
    check_pointer(&Unit::m_PrereqCivicReference, &Unit::GetPrereqCivicReference, "0x1fe2690");
    check_pointer(&Unit::m_PrereqDistrictReference, &Unit::GetPrereqDistrictReference, "0x21d63c0");
    check_optional_int(&Unit::m_PrereqPopulation, &Unit::GetPrereqPopulation, "0x285fa90");
    check_optional_string(&Unit::m_PrereqTech, &Unit::GetPrereqTech, "0x2b8e7d0");
    check_pointer(&Unit::m_PrereqTechReference, &Unit::GetPrereqTechReference, "0x1fe2680");
    check_pointer(&Unit::m_PromotionClassReference, &Unit::GetPromotionClassReference, "0x20a1110");
    check_collection(&Unit::m_ReplacedByCollection, &Unit::GetReplacedByCollection, "0x26aeb50");
    check_collection(&Unit::m_ReplacesCollection, &Unit::GetReplacesCollection, "0x294d1e0");
    check_optional_string(&Unit::m_StrategicResource, &Unit::GetStrategicResource, "0x285f7f0");
    check_pointer(&Unit::m_StrategicResourceReference, &Unit::GetStrategicResourceReference, "0x21c11a0");
    check_pointer(&Unit::m_TraitReference, &Unit::GetTraitReference, "0x21c1190");
    check_string(&Unit::m_UnitType, &Unit::GetTypeName, "0x20e2c00");
    check_string(&Unit::m_UnitType, &Unit::GetUnitType, "0x1fe4b00");
    check_collection(&Unit::m_UpgradeUnitCollection, &Unit::GetUpgradeUnitCollection, "0x285fa20");
    check_flag(&Unit::m_CanCapture, &Unit::IsCanCapture, "0x293eb10");
    check_flag(&Unit::m_CanEarnExperience, &Unit::IsCanEarnExperience, "0x2c19270");
    check_flag(&Unit::m_CanRetreatWhenCaptured, &Unit::IsCanRetreatWhenCaptured, "0x28e1420");
    check_flag(&Unit::m_CanTargetAir, &Unit::IsCanTargetAir, "0x2be2470");
    check_flag(&Unit::m_CanTrain, &Unit::IsCanTrain, "0x2bab5e0");
    check_flag(&Unit::m_EnabledByReligion, &Unit::IsEnabledByReligion, "0x285fa40");
    check_flag(&Unit::m_ExtractsArtifacts, &Unit::IsExtractsArtifacts, "0x206dff0");
    check_flag(&Unit::m_FoundCity, &Unit::IsFoundCity, "0x1fe5270");
    check_flag(&Unit::m_MustPurchase, &Unit::IsMustPurchase, "0x1fe2730");
    check_flag(&Unit::m_RequiresInquisition, &Unit::IsRequiresInquisition, "0x21d6400");
    check_flag(&Unit::m_Stackable, &Unit::IsStackable, "0x2889800");
    check_flag(&Unit::m_TeamVisibility, &Unit::IsTeamVisibility, "0x27f5320");
    check_flag(&Unit::m_TrackReligion, &Unit::IsTrackReligion, "0x2889820");
    check_flag(&Unit::m_UseMaxMeleeTrainedStrength, &Unit::IsUseMaxMeleeTrainedStrength, "0x21a3b60");
    check_flag(&Unit::m_ZoneOfControl, &Unit::IsZoneOfControl, "0x21c1180");
    check_string(&UnitAbility::m_UnitAbilityType, &UnitAbility::GetTypeName, "0x20e3330");
    check_string(&UnitAbility::m_UnitAbilityType, &UnitAbility::GetUnitAbilityType, "0x242f970");
    check_flag(&UnitAbility::m_Inactive, &UnitAbility::IsInactive, "0x2c2c5e0");
    check_flag(&UnitAbility::m_Permanent, &UnitAbility::IsPermanent, "0x2d81980");
    check_pointer(&UnitCapture::m_BecomeUnitReference, &UnitCapture::GetBecomeUnitReference, "0x21d65e0");
    check_optional_string(&UnitCommand::m_Help, &UnitCommand::GetHelp, "0x2d7e910");
    check_pointer(&UnitCommand::m_PrereqCivicReference, &UnitCommand::GetPrereqCivicReference, "0x2baa450");
    check_pointer(&UnitCommand::m_PrereqTechReference, &UnitCommand::GetPrereqTechReference, "0x2baa460");
    check_flag(&UnitCommand::m_HoldCycling, &UnitCommand::IsHoldCycling, "0x2d8bed0");
    check_flag(&UnitOperation_XP2::m_IsDisabled, &UnitOperation_XP2::IsIsDisabled, "0x2c2c270");
    check_collection(&UnitPromotion::m_PrereqUnitPromotionCollection, &UnitPromotion::GetPrereqUnitPromotionCollection, "0x2c190b0");
    check_optional_string(&UnitPromotion::m_PromotionClass, &UnitPromotion::GetPromotionClass, "0x2baa490");
    check_string(&UnitPromotion::m_UnitPromotionType, &UnitPromotion::GetTypeName, "0x231f0f0");
    check_string(&UnitPromotion::m_UnitPromotionType, &UnitPromotion::GetUnitPromotionType, "0x20b44d0");
    check_string(&UnitPromotionClass::m_PromotionClassType, &UnitPromotionClass::GetPromotionClassType, "0x2c5fc20");
    check_string(&UnitPromotionClass::m_PromotionClassType, &UnitPromotionClass::GetTypeName, "0x20e3200");
    check_pointer(&UnitPromotionPrereq::m_PrereqUnitPromotionReference, &UnitPromotionPrereq::GetPrereqUnitPromotionReference, "0x2c190e0");
    check_pointer(&UnitReplace::m_BaseUnitReference, &UnitReplace::GetBaseUnitReference, "0x294d1f0");
    check_pointer(&UnitReplace::m_ReplacementUnitReference, &UnitReplace::GetReplacementUnitReference, "0x26aeb80");
    check_optional_string(&UnitRetreat_XP1::m_BuildingType, &UnitRetreat_XP1::GetBuildingType, "0x28e1360");
    check_optional_string(&UnitRetreat_XP1::m_ImprovementType, &UnitRetreat_XP1::GetImprovementType, "0x28e13c0");
    check_pointer(&UnitUpgrade::m_UpgradeUnitReference, &UnitUpgrade::GetUpgradeUnitReference, "0x285fa30");
    check_pointer(&Unit_BuildingPrereq::m_PrereqBuildingReference, &Unit_BuildingPrereq::GetPrereqBuildingReference, "0x2869280");
    check_optional_string(&Unit_RebellionTag::m_ForbiddenTag, &Unit_RebellionTag::GetForbiddenTag, "0x2879380");
    check_string(&Unit_RebellionTag::m_Tag, &Unit_RebellionTag::GetTag, "0x2879370");
    check_flag(&Unit_RockbandResult_XP2::m_Dies, &Unit_RockbandResult_XP2::IsDies, "0x2bf3d40");
    check_flag(&Unit_RockbandResult_XP2::m_ExtraPromotion, &Unit_RockbandResult_XP2::IsExtraPromotion, "0x2bf3c90");
    check_flag(&Unit_RockbandResult_XP2::m_GainsLevel, &Unit_RockbandResult_XP2::IsGainsLevel, "0x2bf3ca0");
    check_optional_string(&Unit_XP2::m_ResourceMaintenanceType, &Unit_XP2::GetResourceMaintenanceType, "0x2bab2a0");
    check_pointer(&Unit_XP2::m_ResourceReference, &Unit_XP2::GetResourceReference, "0x21c11b0");
    check_flag(&Unit_XP2::m_CanEarnExperience, &Unit_XP2::IsCanEarnExperience, "0x2c19260");
    check_flag(&Unit_XP2::m_CanFormMilitaryFormation, &Unit_XP2::IsCanFormMilitaryFormation, "0x285fab0");
    check_flag(&Unit_XP2::m_MajorCivOnly, &Unit_XP2::IsMajorCivOnly, "0x2832740");
    check_flag(&Unit_XP2::m_TourismBombPossible, &Unit_XP2::IsTourismBombPossible, "0x21d64c0");
    check_string(&Victory::m_RequirementSetId, &Victory::GetRequirementSetId, "0x2a34a80");
    check_string(&Victory::m_VictoryType, &Victory::GetTypeName, "0x231f290");
    check_flag(&Victory::m_EnabledByDefault, &Victory::IsEnabledByDefault, "0x2a349f0");
    check_flag(&Victory::m_RequiresMultipleTeams, &Victory::IsRequiresMultipleTeams, "0x2a34ad0");
    check_string(&Yield::m_IconString, &Yield::GetIconString, "0x2bcd380");
    check_string(&Yield::m_Name, &Yield::GetName, "0x21e3ab0");
    check_string(&Yield::m_YieldType, &Yield::GetTypeName, "0x20e2bf0");
    check_string(&Yield::m_YieldType, &Yield::GetYieldType, "0x1fe47c0");
}
