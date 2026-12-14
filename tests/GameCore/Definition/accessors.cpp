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
#include "c6/builder/builder_operations.hpp"
#include "c6/civics/civics.hpp"
#include "c6/congress/congress.hpp"
#include "c6/governors/governors.hpp"
#include "c6/growth.hpp"
#include "c6/influence/influence.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/plot_yield/plot_yield.hpp"
#include "c6/policies/policies.hpp"
#include "c6/research/research.hpp"
#include "c6/victory/team_victory.hpp"

#include <limits>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace GameCore::Definition;

template<class T, class Check>
void exercise(Check check) {
    if constexpr (std::is_pointer_v<T>) {
        std::remove_const_t<std::remove_pointer_t<T>> first{}, second{};
        check(&first);
        check(&second);
        check(nullptr);
    } else if constexpr (std::is_arithmetic_v<T>) {
        check(std::numeric_limits<T>::max());
        check(T{});
        check(std::numeric_limits<T>::lowest());
        check(T{1});
    } else {
        using Value = typename T::value_type;
        check(T{});
        check(T{std::numeric_limits<Value>::max()});
        check(T{Value{}});
        check(T{});
    }
}

template<class Row, class T>
void check_get(T Row::*field, T (Row::*get)() const, const char* rva) {
    Row row;
    exercise<T>([&](T value) {
        row.*field = value;
        if ((row.*get)() != value) throw std::runtime_error(rva);
    });
}

template<class Row, class T, class Arg>
void check_set(T Row::*field, void (Row::*set)(Arg), const char* rva) {
    Row row;
    exercise<T>([&](T value) {
        (row.*set)(value);
        if (row.*field != value) throw std::runtime_error(rva);
    });
}

template<class Row, class Arg, class T>
void check_pair(void (Row::*set)(Arg), T (Row::*get)() const, const char* read, const char* write) {
    Row row;
    exercise<T>([&](T value) {
        (row.*set)(value);
        if ((row.*get)() != value) throw std::runtime_error(std::string(write) + " / " + read);
    });
}

template<class T>
using Items = DefinitionReferenceCollection<T>;

template<class Row, class T>
void check_get(Items<T> Row::*field, const Items<T>& (Row::*get)() const, const char* rva) {
    Row row;
    T item{};
    (row.*field).push_back(&item);
    if (&(row.*get)() != &(row.*field) || (row.*get)().At(0) != &item) throw std::runtime_error(rva);
}

template<class Row, class T>
void check_set(Items<T> Row::*field, void (Row::*set)(Items<T>&&), const char* rva) {
    Row row;
    T item{};
    Items<T> input;
    input.push_back(&item);
    (row.*field).push_back(nullptr);
    (row.*set)(std::move(input));
    if (input.GetCount() || (row.*field).GetCount() != 1 || (row.*field).At(0) != &item)
        throw std::runtime_error(rva);
    (row.*set)(Items<T>{});
    if ((row.*field).GetCount()) throw std::runtime_error(rva);
}

template<class Row, class T>
void check_pair(void (Row::*set)(Items<T>&&), const Items<T>& (Row::*get)() const,
                const char* read, const char* write) {
    Row row;
    T item{};
    Items<T> input;
    input.push_back(&item);
    (row.*set)(std::move(input));
    if (input.GetCount() || (row.*get)().At(0) != &item) throw std::runtime_error(std::string(write) + " / " + read);
}
} // namespace

int main() {
    check_set(&Adjacency_YieldChange::m_CollectionIndex, &Adjacency_YieldChange::SetCollectionIndex, "0x22a6810");
    check_set(&Adjacency_YieldChange::m_AdjacentNaturalWonder, &Adjacency_YieldChange::SetIsAdjacentNaturalWonder, "0x221fbb0");
    check_set(&Adjacency_YieldChange::m_AdjacentResource, &Adjacency_YieldChange::SetIsAdjacentResource, "0x221fbd0");
    check_set(&Adjacency_YieldChange::m_AdjacentRiver, &Adjacency_YieldChange::SetIsAdjacentRiver, "0x221fbf0");
    check_set(&Adjacency_YieldChange::m_AdjacentSeaResource, &Adjacency_YieldChange::SetIsAdjacentSeaResource, "0x221fc10");
    check_set(&Adjacency_YieldChange::m_AdjacentWonder, &Adjacency_YieldChange::SetIsAdjacentWonder, "0x221fc30");
    check_set(&Adjacency_YieldChange::m_OtherDistrictAdjacent, &Adjacency_YieldChange::SetIsOtherDistrictAdjacent, "0x221fc50");
    check_set(&Adjacency_YieldChange::m_Self, &Adjacency_YieldChange::SetIsSelf, "0x221fc70");
    check_set(&Adjacency_YieldChange::m_TilesRequired, &Adjacency_YieldChange::SetTilesRequired, "0x221fc90");
    check_set(&Adjacency_YieldChange::m_YieldChange, &Adjacency_YieldChange::SetYieldChange, "0x221fca0");
    check_set(&Adjacency_YieldChange::m_FeatureReference, &Adjacency_YieldChange::SetFeatureReference, "0x2281ff0");
    check_set(&Adjacency_YieldChange::m_ImprovementReference, &Adjacency_YieldChange::SetImprovementReference, "0x2282080");
    check_set(&Adjacency_YieldChange::m_ObsoleteCivicReference, &Adjacency_YieldChange::SetObsoleteCivicReference, "0x22820b0");
    check_set(&Adjacency_YieldChange::m_ObsoleteTechReference, &Adjacency_YieldChange::SetObsoleteTechReference, "0x22820e0");
    check_set(&Adjacency_YieldChange::m_PrereqCivicReference, &Adjacency_YieldChange::SetPrereqCivicReference, "0x2282110");
    check_set(&Adjacency_YieldChange::m_PrereqTechReference, &Adjacency_YieldChange::SetPrereqTechReference, "0x2282140");
    check_set(&Adjacency_YieldChange::m_TerrainReference, &Adjacency_YieldChange::SetTerrainReference, "0x22821d0");
    check_set(&Adjacency_YieldChange::m_YieldTypeReference, &Adjacency_YieldChange::SetYieldTypeReference, "0x2282200");
    check_get(&Adjacent_AppealYieldChange::m_DatabaseRowId, &Adjacent_AppealYieldChange::GetDatabaseRowId, "0x2282240");
    check_set(&Adjacent_AppealYieldChange::m_DatabaseRowId, &Adjacent_AppealYieldChange::SetDatabaseRowId, "0x2220640");
    check_set(&Adjacent_AppealYieldChange::m_CollectionIndex, &Adjacent_AppealYieldChange::SetCollectionIndex, "0x22a6b10");
    check_set(&Adjacent_AppealYieldChange::m_MaximumValue, &Adjacent_AppealYieldChange::SetMaximumValue, "0x2220650");
    check_set(&Adjacent_AppealYieldChange::m_MinimumValue, &Adjacent_AppealYieldChange::SetMinimumValue, "0x2220660");
    check_set(&Adjacent_AppealYieldChange::m_Unimproved, &Adjacent_AppealYieldChange::SetIsUnimproved, "0x2220670");
    check_set(&Adjacent_AppealYieldChange::m_YieldChange, &Adjacent_AppealYieldChange::SetYieldChange, "0x2220680");
    check_set(&Adjacent_AppealYieldChange::m_YieldReference, &Adjacent_AppealYieldChange::SetYieldReference, "0x2282260");
    check_set(&Agenda::m_CollectionIndex, &Agenda::SetCollectionIndex, "0x22a6e30");
    check_set(&Agenda::m_RandomAgendaCollection, &Agenda::SetRandomAgendaCollection, "0x2282890");
    check_set(&Agenda::m_SecondExclusions, &Agenda::SetSecondExclusions, "0x2282950");
    check_get(&Agenda::m_TraitCollection, &Agenda::GetTraitCollection, "0x2915650");
    check_set(&Agenda::m_TraitCollection, &Agenda::SetTraitCollection, "0x2282c40");
    check_get(&AgendaPreferredLeader::m_DatabaseRowId, &AgendaPreferredLeader::GetDatabaseRowId, "0x2282d10");
    check_set(&AgendaPreferredLeader::m_DatabaseRowId, &AgendaPreferredLeader::SetDatabaseRowId, "0x2220d80");
    check_set(&AgendaPreferredLeader::m_CollectionIndex, &AgendaPreferredLeader::SetCollectionIndex, "0x22a7620");
    check_set(&AgendaPreferredLeader::m_PercentageChance, &AgendaPreferredLeader::SetPercentageChance, "0x2220d90");
    check_set(&AgendaPreferredLeader::m_LeaderReference, &AgendaPreferredLeader::SetLeaderReference, "0x2282d90");
    check_set(&AgendaPreferredLeader::m_RandomAgendaReference, &AgendaPreferredLeader::SetRandomAgendaReference, "0x2282dc0");
    check_get(&AgendaTag::m_DatabaseRowId, &AgendaTag::GetDatabaseRowId, "0x2282e00");
    check_set(&AgendaTag::m_DatabaseRowId, &AgendaTag::SetDatabaseRowId, "0x2220ff0");
    check_set(&AgendaTag::m_CollectionIndex, &AgendaTag::SetCollectionIndex, "0x22a7940");
    check_get(&AgendaTag::m_AgendaTagTypeHash, &AgendaTag::GetTypeHash, "0x22a7e70");
    check_set(&AgendaTag::m_RandomAgendaCollection, &AgendaTag::SetRandomAgendaCollection, "0x2282e20");
    check_pair(&AiBuildSpecialization::SetDatabaseRowId, &AiBuildSpecialization::GetDatabaseRowId, "0x210ad60", "0x2221220");
    check_pair(&AiBuildSpecialization::SetCollectionIndex, &AiBuildSpecialization::GetCollectionIndex, "0x210ad50", "0x22a8450");
    check_pair(&AiEvent::SetDatabaseRowId, &AiEvent::GetDatabaseRowId, "0x23236f0", "0x22214c0");
    check_pair(&AiEvent::SetCollectionIndex, &AiEvent::GetCollectionIndex, "0x2112150", "0x22a8760");
    check_pair(&AiList::SetDatabaseRowId, &AiList::GetDatabaseRowId, "0x2282ee0", "0x22215a0");
    check_get(&AiOperationType::m_DatabaseRowId, &AiOperationType::GetDatabaseRowId, "0x21143b0");
    check_set(&AiOperationType::m_DatabaseRowId, &AiOperationType::SetDatabaseRowId, "0x22217f0");
    check_set(&AiOperationType::m_CollectionIndex, &AiOperationType::SetCollectionIndex, "0x22a9280");
    check_get(&AiOperationType::m_Value, &AiOperationType::GetValue, "0x206ddd0");
    check_set(&AiOperationType::m_Value, &AiOperationType::SetValue, "0x2221800");
    check_get(&AiScoutUse::m_DatabaseRowId, &AiScoutUse::GetDatabaseRowId, "0x210f9c0");
    check_set(&AiScoutUse::m_DatabaseRowId, &AiScoutUse::SetDatabaseRowId, "0x2221850");
    check_set(&AiScoutUse::m_CollectionIndex, &AiScoutUse::SetCollectionIndex, "0x22a9a90");
    check_get(&Alliance::m_DatabaseRowId, &Alliance::GetDatabaseRowId, "0x2112910");
    check_set(&Alliance::m_DatabaseRowId, &Alliance::SetDatabaseRowId, "0x22218f0");
    check_set(&Alliance::m_CollectionIndex, &Alliance::SetCollectionIndex, "0x22aa2a0");
    check_get(&Alliance::m_AllianceTypeHash, &Alliance::GetAllianceTypeHash, "0x208ebd0");
    check_set(&Alliance::m_ActionCollection, &Alliance::SetActionCollection, "0x2283240");
    check_pair(&AllowedMove::SetDatabaseRowId, &AllowedMove::GetDatabaseRowId, "0x2113cf0", "0x2221af0");
    check_pair(&AllowedMove::SetCollectionIndex, &AllowedMove::GetCollectionIndex, "0x2113ce0", "0x22aadb0");
    check_get(&AppealHousingChange::m_DatabaseRowId, &AppealHousingChange::GetDatabaseRowId, "0x228d990");
    check_set(&AppealHousingChange::m_DatabaseRowId, &AppealHousingChange::SetDatabaseRowId, "0x2221b90");
    check_set(&AppealHousingChange::m_CollectionIndex, &AppealHousingChange::SetCollectionIndex, "0x22ab5a0");
    check_set(&AppealHousingChange::m_AppealChange, &AppealHousingChange::SetAppealChange, "0x2221ba0");
    check_set(&AppealHousingChange::m_MinimumValue, &AppealHousingChange::SetMinimumValue, "0x2221bb0");
    check_pair(&BarbarianAttackForce::SetDatabaseRowId, &BarbarianAttackForce::GetDatabaseRowId, "0x2283310", "0x2221cc0");
    check_pair(&BarbarianAttackForce::SetNumMeleeUnits, &BarbarianAttackForce::GetNumMeleeUnits, "0x28297d0", "0x2221cd0");
    check_pair(&BarbarianAttackForce::SetNumRangeUnits, &BarbarianAttackForce::GetNumRangeUnits, "0x28297e0", "0x2221ce0");
    check_pair(&BarbarianAttackForce::SetNumSiegeUnits, &BarbarianAttackForce::GetNumSiegeUnits, "0x28297f0", "0x2221cf0");
    check_pair(&BarbarianAttackForce::SetNumSupportUnits, &BarbarianAttackForce::GetNumSupportUnits, "0x2829800", "0x2221d00");
    check_pair(&BarbarianAttackForce::SetIsRaidingForce, &BarbarianAttackForce::IsRaidingForce, "0x2829980", "0x2221d10");
    check_pair(&BarbarianAttackForce::SetSpawnRate, &BarbarianAttackForce::GetSpawnRate, "0x26b35e0", "0x2221d30");
    check_pair(&BarbarianAttackForce::SetMaxDifficultyReference, &BarbarianAttackForce::GetMaxDifficultyReference, "0x28299a0", "0x2283330");
    check_pair(&BarbarianAttackForce::SetMinDifficultyReference, &BarbarianAttackForce::GetMinDifficultyReference, "0x2829990", "0x2283360");
    check_get(&BarbarianTribe::m_DatabaseRowId, &BarbarianTribe::GetDatabaseRowId, "0x22833a0");
    check_set(&BarbarianTribe::m_DatabaseRowId, &BarbarianTribe::SetDatabaseRowId, "0x2222100");
    check_set(&BarbarianTribe::m_CollectionIndex, &BarbarianTribe::SetCollectionIndex, "0x22ac0f0");
    check_get(&BarbarianTribe::m_TribeTypeHash, &BarbarianTribe::GetTypeHash, "0x22ac620");
    check_set(&BarbarianTribe::m_CityAttackBoldness, &BarbarianTribe::SetCityAttackBoldness, "0x2222110");
    check_set(&BarbarianTribe::m_IsCoastal, &BarbarianTribe::SetIsIsCoastal, "0x2222120");
    check_set(&BarbarianTribe::m_PercentRangedUnits, &BarbarianTribe::SetPercentRangedUnits, "0x2222140");
    check_set(&BarbarianTribe::m_RaidingBoldness, &BarbarianTribe::SetRaidingBoldness, "0x2222150");
    check_set(&BarbarianTribe::m_ResourceRange, &BarbarianTribe::SetResourceRange, "0x2222160");
    check_set(&BarbarianTribe::m_TurnsToWarriorSpawn, &BarbarianTribe::SetTurnsToWarriorSpawn, "0x2222170");
    check_get(&BarbarianTribe::m_AttackCollection, &BarbarianTribe::GetAttackCollection, "0x28299b0");
    check_set(&BarbarianTribe::m_AttackCollection, &BarbarianTribe::SetAttackCollection, "0x2283670");
    check_set(&BarbarianTribe::m_RequiredResourceReference, &BarbarianTribe::SetRequiredResourceReference, "0x2283790");
    check_set(&BarbarianTribe::m_TribeNames, &BarbarianTribe::SetTribeNames, "0x2283a80");
    check_get(&BarbarianTribeName::m_DatabaseRowId, &BarbarianTribeName::GetDatabaseRowId, "0x2283840");
    check_set(&BarbarianTribeName::m_DatabaseRowId, &BarbarianTribeName::SetDatabaseRowId, "0x2222660");
    check_set(&BarbarianTribeName::m_CollectionIndex, &BarbarianTribeName::SetCollectionIndex, "0x22add50");
    check_get(&BarbarianTribeName::m_TribeNameTypeHash, &BarbarianTribeName::GetTypeHash, "0x22ae280");
    check_set(&BarbarianTribeName::m_NumMilitary, &BarbarianTribeName::SetNumMilitary, "0x2222670");
    check_set(&BarbarianTribeName::m_NumScouts, &BarbarianTribeName::SetNumScouts, "0x22226a0");
    check_set(&BarbarianTribeName::m_PercentRangedUnits, &BarbarianTribeName::SetPercentRangedUnits, "0x22226b0");
    check_set(&BarbarianTribeName::m_RaidingBoldness, &BarbarianTribeName::SetRaidingBoldness, "0x22226c0");
    check_set(&BarbarianTribeName::m_TurnsToWarriorSpawn, &BarbarianTribeName::SetTurnsToWarriorSpawn, "0x22226d0");
    check_get(&BarbarianTribeName::m_AttackCollection, &BarbarianTribeName::GetAttackCollection, "0x2829950");
    check_set(&BarbarianTribeName::m_AttackCollection, &BarbarianTribeName::SetAttackCollection, "0x2283b60");
    check_set(&BarbarianTribeName::m_TribeTypeReference, &BarbarianTribeName::SetTribeTypeReference, "0x2283be0");
    check_set(&BarbarianTribe_ExtraUnit::m_DatabaseRowId, &BarbarianTribe_ExtraUnit::SetDatabaseRowId, "0x2222970");
    check_set(&BarbarianTribe_ExtraUnit::m_CollectionIndex, &BarbarianTribe_ExtraUnit::SetCollectionIndex, "0x22ac900");
    check_set(&BarbarianTribe_ExtraUnit::m_Number, &BarbarianTribe_ExtraUnit::SetNumber, "0x2222980");
    check_pair(&BarbarianTribe_MapCondition::SetDatabaseRowId, &BarbarianTribe_MapCondition::GetDatabaseRowId, "0x2283c20", "0x2222a20");
    check_pair(&BarbarianTribe_MapCondition::SetIsInvert, &BarbarianTribe_MapCondition::IsInvert, "0x263d040", "0x2222a30");
    check_pair(&BarbarianTribe_MapCondition::SetRange, &BarbarianTribe_MapCondition::GetRange, "0x263d030", "0x2222a40");
    check_pair(&BarbarianTribe_MapConditionSet::SetDatabaseRowId, &BarbarianTribe_MapConditionSet::GetDatabaseRowId, "0x2283c90", "0x2222bd0");
    check_pair(&BarbarianTribe_MapConditionSet::SetPriority, &BarbarianTribe_MapConditionSet::GetPriority, "0x263cfe0", "0x2222be0");
    check_pair(&BarbarianTribe_UnitCondition::SetMaxPerTribe, &BarbarianTribe_UnitCondition::GetMaxPerTribe, "0x263d610", "0x2222d80");
    check_pair(&BehaviorTree::SetDatabaseRowId, &BehaviorTree::GetDatabaseRowId, "0x2283d30", "0x2222de0");
    check_pair(&BehaviorTree::SetCollectionIndex, &BehaviorTree::GetCollectionIndex, "0x26e22a0", "0x22ae560");
    check_get(&Belief::m_DatabaseRowId, &Belief::GetDatabaseRowId, "0x2284080");
    check_set(&Belief::m_DatabaseRowId, &Belief::SetDatabaseRowId, "0x2222fb0");
    check_set(&Belief::m_CollectionIndex, &Belief::SetCollectionIndex, "0x22ae880");
    check_get(&Belief::m_BeliefClassTypeReference, &Belief::GetBeliefClassTypeReference, "0x2179670");
    check_set(&Belief::m_BeliefClassTypeReference, &Belief::SetBeliefClassTypeReference, "0x2284100");
    check_pair(&BeliefClass::SetDatabaseRowId, &BeliefClass::GetDatabaseRowId, "0x22840f0", "0x2223120");
    check_pair(&BeliefClass::SetCollectionIndex, &BeliefClass::GetCollectionIndex, "0x2179680", "0x22af090");
    check_pair(&BeliefClass::SetMaxInReligion, &BeliefClass::GetMaxInReligion, "0x2a17d70", "0x2223140");
    check_get(&BonusMinorStartingUnit::m_DatabaseRowId, &BonusMinorStartingUnit::GetDatabaseRowId, "0x2284140");
    check_set(&BonusMinorStartingUnit::m_DatabaseRowId, &BonusMinorStartingUnit::SetDatabaseRowId, "0x22231e0");
    check_set(&BonusMinorStartingUnit::m_CollectionIndex, &BonusMinorStartingUnit::SetCollectionIndex, "0x22af8a0");
    check_set(&BonusMinorStartingUnit::m_DifficultyDelta, &BonusMinorStartingUnit::SetDifficultyDelta, "0x22231f0");
    check_set(&BonusMinorStartingUnit::m_OnDistrictCreated, &BonusMinorStartingUnit::SetIsOnDistrictCreated, "0x2223200");
    check_set(&BonusMinorStartingUnit::m_Quantity, &BonusMinorStartingUnit::SetQuantity, "0x2223210");
    check_set(&BonusMinorStartingUnit::m_DifficultyReference, &BonusMinorStartingUnit::SetDifficultyReference, "0x2284160");
    check_set(&BonusMinorStartingUnit::m_EraReference, &BonusMinorStartingUnit::SetEraReference, "0x22841f0");
    check_set(&BonusMinorStartingUnit::m_UnitReference, &BonusMinorStartingUnit::SetUnitReference, "0x2284220");
    check_pair(&BoostHandler::SetDatabaseRowId, &BoostHandler::GetDatabaseRowId, "0x21136b0", "0x22244d0");
    check_pair(&BoostHandler::SetBoostTypeReference, &BoostHandler::GetBoostTypeReference, "0x21136a0", "0x22845a0");
    check_get(&BoostName::m_DatabaseRowId, &BoostName::GetDatabaseRowId, "0x2284330");
    check_set(&BoostName::m_DatabaseRowId, &BoostName::SetDatabaseRowId, "0x2224620");
    check_set(&BoostName::m_CollectionIndex, &BoostName::SetCollectionIndex, "0x22b01c0");
    check_get(&BoostName::m_BoostTypeHash, &BoostName::GetTypeHash, "0x22b06e0");
    check_set(&BoostName::m_BoostValue, &BoostName::SetBoostValue, "0x2224630");
    check_get(&Building::m_DatabaseRowId, &Building::GetDatabaseRowId, "0x2112770");
    check_set(&Building::m_DatabaseRowId, &Building::SetDatabaseRowId, "0x2224980");
    check_set(&Building::m_CollectionIndex, &Building::SetCollectionIndex, "0x22b09e0");
    check_set(&Building::m_AdjacentCapital, &Building::SetIsAdjacentCapital, "0x2224990");
    check_set(&Building::m_AdjacentToMountain, &Building::SetIsAdjacentToMountain, "0x22249b0");
    check_set(&Building::m_AllowsHolyCity, &Building::SetIsAllowsHolyCity, "0x22249d0");
    check_set(&Building::m_Capital, &Building::SetIsCapital, "0x22249f0");
    check_set(&Building::m_CitizenSlots, &Building::SetCitizenSlots, "0x2224a10");
    check_set(&Building::m_Coast, &Building::SetIsCoast, "0x2224a20");
    check_set(&Building::m_Cost, &Building::SetCost, "0x2224a50");
    check_set(&Building::m_DefenseModifier, &Building::SetDefenseModifier, "0x2224a60");
    check_set(&Building::m_EnabledByReligion, &Building::SetIsEnabledByReligion, "0x2224a70");
    check_set(&Building::m_Entertainment, &Building::SetEntertainment, "0x2224a90");
    check_set(&Building::m_GrantFortification, &Building::SetGrantFortification, "0x2224aa0");
    check_set(&Building::m_Housing, &Building::SetHousing, "0x2224ab0");
    check_set(&Building::m_InternalOnly, &Building::SetIsInternalOnly, "0x2224ac0");
    check_set(&Building::m_IsWonder, &Building::SetIsIsWonder, "0x2224ae0");
    check_set(&Building::m_Maintenance, &Building::SetMaintenance, "0x2224b00");
    check_set(&Building::m_MaxPlayerInstances, &Building::SetMaxPlayerInstances, "0x2224b10");
    check_set(&Building::m_MaxWorldInstances, &Building::SetMaxWorldInstances, "0x2224b20");
    check_set(&Building::m_MustBeAdjacentLand, &Building::SetIsMustBeAdjacentLand, "0x2224b30");
    check_set(&Building::m_MustBeLake, &Building::SetIsMustBeLake, "0x2224b50");
    check_set(&Building::m_MustNotBeLake, &Building::SetIsMustNotBeLake, "0x2224b70");
    check_get(&Building::m_MustPurchase, &Building::IsMustPurchase, "0x1fe51c0");
    check_set(&Building::m_MustPurchase, &Building::SetIsMustPurchase, "0x2224b90");
    check_set(&Building::m_OuterDefenseHitPoints, &Building::SetOuterDefenseHitPoints, "0x2224bb0");
    check_set(&Building::m_OuterDefenseStrength, &Building::SetOuterDefenseStrength, "0x2224bc0");
    check_get(&Building::m_PurchaseYieldHash, &Building::GetPurchaseYieldHash, "0x200dd40");
    check_set(&Building::m_RegionalRange, &Building::SetRegionalRange, "0x2224bd0");
    check_set(&Building::m_RequiresAdjacentRiver, &Building::SetIsRequiresAdjacentRiver, "0x2224be0");
    check_set(&Building::m_RequiresPlacement, &Building::SetIsRequiresPlacement, "0x2224c00");
    check_set(&Building::m_RequiresReligion, &Building::SetIsRequiresReligion, "0x2224c20");
    check_set(&Building::m_RequiresRiver, &Building::SetIsRequiresRiver, "0x2224c40");
    check_set(&Building::m_UnlocksGovernmentPolicy, &Building::SetIsUnlocksGovernmentPolicy, "0x2224c60");
    check_set(&Building::m_AdjacentDistrictReference, &Building::SetAdjacentDistrictReference, "0x22845f0");
    check_set(&Building::m_AdjacentImprovementReference, &Building::SetAdjacentImprovementReference, "0x2284620");
    check_set(&Building::m_AdjacentResourceReference, &Building::SetAdjacentResourceReference, "0x2284650");
    check_set(&Building::m_CitizenYieldChangesReference, &Building::SetCitizenYieldChangesReference, "0x2284940");
    check_set(&Building::m_CityAdjacentTerrainReference, &Building::SetCityAdjacentTerrainReference, "0x2284a00");
    check_get(&Building::m_DependentBuildingCollection, &Building::GetDependentBuildingCollection, "0x1fe5340");
    check_set(&Building::m_DependentBuildingCollection, &Building::SetDependentBuildingCollection, "0x2284c90");
    check_get(&Building::m_GreatPersonPointsReference, &Building::GetGreatPersonPointsReference, "0x21d5270");
    check_set(&Building::m_GreatPersonPointsReference, &Building::SetGreatPersonPointsReference, "0x2285010");
    check_set(&Building::m_GreatWorkCollection, &Building::SetGreatWorkCollection, "0x2285390");
    check_set(&Building::m_MutuallyExclusiveBuildingReference, &Building::SetMutuallyExclusiveBuildingReference, "0x2285710");
    check_set(&Building::m_PrereqBuildingCollection, &Building::SetPrereqBuildingCollection, "0x22857d0");
    check_set(&Building::m_PrereqCivicReference, &Building::SetPrereqCivicReference, "0x2285800");
    check_set(&Building::m_PrereqDistrictReference, &Building::SetPrereqDistrictReference, "0x2285830");
    check_set(&Building::m_PrereqTechReference, &Building::SetPrereqTechReference, "0x2285860");
    check_get(&Building::m_PurchaseYieldReference, &Building::GetPurchaseYieldReference, "0x1fe51d0");
    check_set(&Building::m_PurchaseYieldReference, &Building::SetPurchaseYieldReference, "0x2285890");
    check_set(&Building::m_ReplacedByCollection, &Building::SetReplacedByCollection, "0x2285b80");
    check_set(&Building::m_ReplacesCollection, &Building::SetReplacesCollection, "0x2285c40");
    check_set(&Building::m_RequiredFeatures, &Building::SetRequiredFeatures, "0x2285ed0");
    check_set(&Building::m_StartingBuildingCollection, &Building::SetStartingBuildingCollection, "0x2286250");
    check_set(&Building::m_TraitReference, &Building::SetTraitReference, "0x2286310");
    check_get(&Building::m_UnitsPermittedCollection, &Building::GetUnitsPermittedCollection, "0x21d5450");
    check_set(&Building::m_UnitsPermittedCollection, &Building::SetUnitsPermittedCollection, "0x22865a0");
    check_set(&Building::m_ValidFeatures, &Building::SetValidFeatures, "0x2286660");
    check_set(&Building::m_ValidTerrains, &Building::SetValidTerrains, "0x22868f0");
    check_set(&Building::m_YieldChanges, &Building::SetYieldChanges, "0x2286c70");
    check_set(&Building::m_YieldDistrictCopyReference, &Building::SetYieldDistrictCopyReference, "0x2286ff0");
    check_set(&Building::m_YieldsPerEra, &Building::SetYieldsPerEra, "0x2287370");
    check_get(&BuildingCondition::m_DatabaseRowId, &BuildingCondition::GetDatabaseRowId, "0x2287440");
    check_set(&BuildingCondition::m_DatabaseRowId, &BuildingCondition::SetDatabaseRowId, "0x22268b0");
    check_set(&BuildingCondition::m_CollectionIndex, &BuildingCondition::SetCollectionIndex, "0x22b3d40");
    check_get(&BuildingCondition::m_BuildingTypeHash, &BuildingCondition::GetTypeHash, "0x22b4270");
    check_set(&BuildingCondition::m_UnlocksFromEffect, &BuildingCondition::SetIsUnlocksFromEffect, "0x22268c0");
    check_set(&BuildingCondition::m_BuildingReference, &BuildingCondition::SetBuildingReference, "0x2287460");
    check_pair(&BuildingPrereq::SetDatabaseRowId, &BuildingPrereq::GetDatabaseRowId, "0x22874a0", "0x2226a30");
    check_get(&BuildingReplace::m_DatabaseRowId, &BuildingReplace::GetDatabaseRowId, "0x2285940");
    check_set(&BuildingReplace::m_DatabaseRowId, &BuildingReplace::SetDatabaseRowId, "0x2226ca0");
    check_set(&BuildingReplace::m_CollectionIndex, &BuildingReplace::SetCollectionIndex, "0x22b4850");
    check_set(&BuildingReplace::m_BaseBuildingReference, &BuildingReplace::SetBaseBuildingReference, "0x2287540");
    check_set(&BuildingReplace::m_ReplacementBuildingReference, &BuildingReplace::SetReplacementBuildingReference, "0x2287570");
    check_set(&Building_BuildChargeProduction::m_DatabaseRowId, &Building_BuildChargeProduction::SetDatabaseRowId, "0x2226f10");
    check_set(&Building_BuildChargeProduction::m_CollectionIndex, &Building_BuildChargeProduction::SetCollectionIndex, "0x22b11d0");
    check_set(&Building_BuildChargeProduction::m_PercentProductionPerCharge, &Building_BuildChargeProduction::SetPercentProductionPerCharge, "0x2226f20");
    check_get(&Building_CitizenYieldChange::m_DatabaseRowId, &Building_CitizenYieldChange::GetDatabaseRowId, "0x2284700");
    check_set(&Building_CitizenYieldChange::m_DatabaseRowId, &Building_CitizenYieldChange::SetDatabaseRowId, "0x2226f90");
    check_set(&Building_CitizenYieldChange::m_CollectionIndex, &Building_CitizenYieldChange::SetCollectionIndex, "0x22b14d0");
    check_set(&Building_CitizenYieldChange::m_YieldChange, &Building_CitizenYieldChange::SetYieldChange, "0x2226fa0");
    check_set(&Building_CitizenYieldChange::m_YieldReference, &Building_CitizenYieldChange::SetYieldReference, "0x22875c0");
    check_get(&Building_GreatPersonPoint::m_DatabaseRowId, &Building_GreatPersonPoint::GetDatabaseRowId, "0x2284dd0");
    check_set(&Building_GreatPersonPoint::m_DatabaseRowId, &Building_GreatPersonPoint::SetDatabaseRowId, "0x2227110");
    check_set(&Building_GreatPersonPoint::m_CollectionIndex, &Building_GreatPersonPoint::SetCollectionIndex, "0x22b17d0");
    check_set(&Building_GreatPersonPoint::m_PointsPerTurn, &Building_GreatPersonPoint::SetPointsPerTurn, "0x2227120");
    check_set(&Building_GreatPersonPoint::m_BuildingReference, &Building_GreatPersonPoint::SetBuildingReference, "0x2287610");
    check_set(&Building_GreatPersonPoint::m_GreatPersonClassReference, &Building_GreatPersonPoint::SetGreatPersonClassReference, "0x22876a0");
    check_get(&Building_GreatWork::m_DatabaseRowId, &Building_GreatWork::GetDatabaseRowId, "0x2285150");
    check_set(&Building_GreatWork::m_DatabaseRowId, &Building_GreatWork::SetDatabaseRowId, "0x22273c0");
    check_set(&Building_GreatWork::m_CollectionIndex, &Building_GreatWork::SetCollectionIndex, "0x22b1ad0");
    check_set(&Building_GreatWork::m_NonUniquePersonTourism, &Building_GreatWork::SetNonUniquePersonTourism, "0x22273d0");
    check_set(&Building_GreatWork::m_NonUniquePersonYield, &Building_GreatWork::SetNonUniquePersonYield, "0x22273e0");
    check_set(&Building_GreatWork::m_NumSlots, &Building_GreatWork::SetNumSlots, "0x22273f0");
    check_set(&Building_GreatWork::m_ThemingSameEras, &Building_GreatWork::SetIsThemingSameEras, "0x2227400");
    check_set(&Building_GreatWork::m_ThemingSameObjectType, &Building_GreatWork::SetIsThemingSameObjectType, "0x2227410");
    check_set(&Building_GreatWork::m_ThemingTourismMultiplier, &Building_GreatWork::SetThemingTourismMultiplier, "0x2227420");
    check_set(&Building_GreatWork::m_ThemingUniqueCivs, &Building_GreatWork::SetIsThemingUniqueCivs, "0x2227430");
    check_set(&Building_GreatWork::m_ThemingUniquePerson, &Building_GreatWork::SetIsThemingUniquePerson, "0x2227440");
    check_set(&Building_GreatWork::m_ThemingYieldMultiplier, &Building_GreatWork::SetThemingYieldMultiplier, "0x2227450");
    check_get(&Building_GreatWork::m_ValidObjectTypes, &Building_GreatWork::GetValidObjectTypes, "0x21d5300");
    check_set(&Building_GreatWork::m_ValidObjectTypes, &Building_GreatWork::SetValidObjectTypes, "0x22879b0");
    check_get(&Building_ResourceCost::m_DatabaseRowId, &Building_ResourceCost::GetDatabaseRowId, "0x2287a80");
    check_set(&Building_ResourceCost::m_DatabaseRowId, &Building_ResourceCost::SetDatabaseRowId, "0x22275f0");
    check_set(&Building_ResourceCost::m_CollectionIndex, &Building_ResourceCost::SetCollectionIndex, "0x22b1dd0");
    check_set(&Building_ResourceCost::m_PerTurnMaintenanceCost, &Building_ResourceCost::SetPerTurnMaintenanceCost, "0x2227600");
    check_set(&Building_ResourceCost::m_StartProductionCost, &Building_ResourceCost::SetStartProductionCost, "0x2227610");
    check_set(&Building_ResourceCost::m_BuildingReference, &Building_ResourceCost::SetBuildingReference, "0x2287aa0");
    check_set(&Building_ResourceCost::m_ResourceReference, &Building_ResourceCost::SetResourceReference, "0x2287ad0");
    check_get(&Building_TourismBomb_XP2::m_DatabaseRowId, &Building_TourismBomb_XP2::GetDatabaseRowId, "0x2287b10");
    check_set(&Building_TourismBomb_XP2::m_DatabaseRowId, &Building_TourismBomb_XP2::SetDatabaseRowId, "0x2227860");
    check_set(&Building_TourismBomb_XP2::m_CollectionIndex, &Building_TourismBomb_XP2::SetCollectionIndex, "0x22b20f0");
    check_set(&Building_TourismBomb_XP2::m_TourismBombValue, &Building_TourismBomb_XP2::SetTourismBombValue, "0x2227870");
    check_set(&Building_TourismBomb_XP2::m_BuildingReference, &Building_TourismBomb_XP2::SetBuildingReference, "0x2287b30");
    check_get(&Building_YieldChange::m_DatabaseRowId, &Building_YieldChange::GetDatabaseRowId, "0x2286a30");
    check_set(&Building_YieldChange::m_DatabaseRowId, &Building_YieldChange::SetDatabaseRowId, "0x2227d00");
    check_set(&Building_YieldChange::m_CollectionIndex, &Building_YieldChange::SetCollectionIndex, "0x22b3120");
    check_set(&Building_YieldChange::m_YieldChange, &Building_YieldChange::SetYieldChange, "0x2227d10");
    check_set(&Building_YieldChange::m_YieldReference, &Building_YieldChange::SetYieldReference, "0x2287c10");
    check_get(&Building_YieldChangeBonusWithPower::m_DatabaseRowId, &Building_YieldChangeBonusWithPower::GetDatabaseRowId, "0x2287c50");
    check_set(&Building_YieldChangeBonusWithPower::m_DatabaseRowId, &Building_YieldChangeBonusWithPower::SetDatabaseRowId, "0x2227e80");
    check_set(&Building_YieldChangeBonusWithPower::m_CollectionIndex, &Building_YieldChangeBonusWithPower::SetCollectionIndex, "0x22b3420");
    check_set(&Building_YieldChangeBonusWithPower::m_YieldChange, &Building_YieldChangeBonusWithPower::SetYieldChange, "0x2227e90");
    check_set(&Building_YieldChangeBonusWithPower::m_YieldReference, &Building_YieldChangeBonusWithPower::SetYieldReference, "0x2287c70");
    check_get(&Building_YieldDistrictCopy::m_DatabaseRowId, &Building_YieldDistrictCopy::GetDatabaseRowId, "0x2286db0");
    check_set(&Building_YieldDistrictCopy::m_DatabaseRowId, &Building_YieldDistrictCopy::SetDatabaseRowId, "0x2228020");
    check_set(&Building_YieldDistrictCopy::m_CollectionIndex, &Building_YieldDistrictCopy::SetCollectionIndex, "0x22b3720");
    check_set(&Building_YieldDistrictCopy::m_BuildingReference, &Building_YieldDistrictCopy::SetBuildingReference, "0x2287cc0");
    check_set(&Building_YieldDistrictCopy::m_NewYieldTypeReference, &Building_YieldDistrictCopy::SetNewYieldTypeReference, "0x2287cf0");
    check_set(&Building_YieldDistrictCopy::m_OldYieldTypeReference, &Building_YieldDistrictCopy::SetOldYieldTypeReference, "0x2287d20");
    check_get(&Building_YieldPerEra::m_DatabaseRowId, &Building_YieldPerEra::GetDatabaseRowId, "0x2287130");
    check_set(&Building_YieldPerEra::m_DatabaseRowId, &Building_YieldPerEra::SetDatabaseRowId, "0x2228390");
    check_set(&Building_YieldPerEra::m_CollectionIndex, &Building_YieldPerEra::SetCollectionIndex, "0x22b3a20");
    check_set(&Building_YieldPerEra::m_YieldChange, &Building_YieldPerEra::SetYieldChange, "0x22283a0");
    check_pair(&CityEvent::SetDatabaseRowId, &CityEvent::GetDatabaseRowId, "0x210e160", "0x2228460");
    check_pair(&CityEvent::SetCollectionIndex, &CityEvent::GetCollectionIndex, "0x210e150", "0x22b53a0");
    check_pair(&CityName::SetDatabaseRowId, &CityName::GetDatabaseRowId, "0x2289b20", "0x2228510");
    check_get(&CivicPrereq::m_DatabaseRowId, &CivicPrereq::GetDatabaseRowId, "0x2288f60");
    check_set(&CivicPrereq::m_CollectionIndex, &CivicPrereq::SetCollectionIndex, "0x22b6ee0");
    check_set(&CivicPrereq::m_CivicReference, &CivicPrereq::SetCivicReference, "0x2289630");
    check_set(&CivicPrereq::m_PrereqCivicReference, &CivicPrereq::SetPrereqCivicReference, "0x2289660");
    check_get(&CivicRandomCost::m_DatabaseRowId, &CivicRandomCost::GetDatabaseRowId, "0x22896a0");
    check_set(&CivicRandomCost::m_CollectionIndex, &CivicRandomCost::SetCollectionIndex, "0x22b71e0");
    check_set(&CivicRandomCost::m_CivicReference, &CivicRandomCost::SetCivicReference, "0x22896c0");
    check_set(&Civic_XP2::m_CollectionIndex, &Civic_XP2::SetCollectionIndex, "0x22b66d0");
    check_get(&Civilization::m_DatabaseRowId, &Civilization::GetDatabaseRowId, "0x2289700");
    check_set(&Civilization::m_DatabaseRowId, &Civilization::SetDatabaseRowId, "0x2229a80");
    check_set(&Civilization::m_CollectionIndex, &Civilization::SetCollectionIndex, "0x22b7500");
    check_set(&Civilization::m_RandomCityNameDepth, &Civilization::SetRandomCityNameDepth, "0x2229a90");
    check_set(&Civilization::m_CitizenNameCollection, &Civilization::SetCitizenNameCollection, "0x22899e0");
    check_set(&Civilization::m_CityNameCollection, &Civilization::SetCityNameCollection, "0x2289d60");
    check_get(&Civilization::m_ReligionCollection, &Civilization::GetReligionCollection, "0x217a4a0");
    check_set(&Civilization::m_ReligionCollection, &Civilization::SetReligionCollection, "0x228a0e0");
    check_set(&Civilization::m_StartBiasFeatureCollection, &Civilization::SetStartBiasFeatureCollection, "0x228a460");
    check_set(&Civilization::m_StartBiasResourceCollection, &Civilization::SetStartBiasResourceCollection, "0x228a7e0");
    check_set(&Civilization::m_StartBiasRiverCollection, &Civilization::SetStartBiasRiverCollection, "0x228ab60");
    check_set(&Civilization::m_StartBiasTerrainCollection, &Civilization::SetStartBiasTerrainCollection, "0x228aee0");
    check_set(&Civilization::m_TraitCollection, &Civilization::SetTraitCollection, "0x228afa0");
    check_get(&CivilizationCitizenName::m_DatabaseRowId, &CivilizationCitizenName::GetDatabaseRowId, "0x22897a0");
    check_set(&CivilizationCitizenName::m_DatabaseRowId, &CivilizationCitizenName::SetDatabaseRowId, "0x222a480");
    check_set(&CivilizationCitizenName::m_CollectionIndex, &CivilizationCitizenName::SetCollectionIndex, "0x22b7d00");
    check_set(&CivilizationCitizenName::m_Female, &CivilizationCitizenName::SetIsFemale, "0x222a490");
    check_set(&CivilizationCitizenName::m_Modern, &CivilizationCitizenName::SetIsModern, "0x222a4a0");
    check_get(&CivilizationLevel::m_DatabaseRowId, &CivilizationLevel::GetDatabaseRowId, "0x228afe0");
    check_set(&CivilizationLevel::m_DatabaseRowId, &CivilizationLevel::SetDatabaseRowId, "0x222a590");
    check_get(&CivilizationLevel::m_CollectionIndex, &CivilizationLevel::GetCollectionIndex, "0x295ba50");
    check_set(&CivilizationLevel::m_CollectionIndex, &CivilizationLevel::SetCollectionIndex, "0x22b8320");
    check_set(&CivilizationLevel::m_CanAnnexTilesWithCulture, &CivilizationLevel::SetIsCanAnnexTilesWithCulture, "0x222a5a0");
    check_set(&CivilizationLevel::m_CanAnnexTilesWithGold, &CivilizationLevel::SetIsCanAnnexTilesWithGold, "0x222a5b0");
    check_set(&CivilizationLevel::m_CanAnnexTilesWithReceivedInfluence, &CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence, "0x222a5d0");
    check_get(&CivilizationLevel::m_CanBuildWonders, &CivilizationLevel::IsCanBuildWonders, "0x1fe2310");
    check_set(&CivilizationLevel::m_CanBuildWonders, &CivilizationLevel::SetIsCanBuildWonders, "0x222a5f0");
    check_set(&CivilizationLevel::m_CanEarnGreatPeople, &CivilizationLevel::SetIsCanEarnGreatPeople, "0x222a610");
    check_set(&CivilizationLevel::m_CanFoundCities, &CivilizationLevel::SetIsCanFoundCities, "0x222a630");
    check_set(&CivilizationLevel::m_CanGiveInfluence, &CivilizationLevel::SetIsCanGiveInfluence, "0x222a650");
    check_set(&CivilizationLevel::m_CanReceiveInfluence, &CivilizationLevel::SetIsCanReceiveInfluence, "0x222a670");
    check_get(&CivilizationLevel::m_CivilizationLevelTypeHash, &CivilizationLevel::GetCivilizationLevelTypeHash, "0x2097220");
    check_set(&CivilizationLevel::m_IgnoresUnitStrategicResourceRequirements, &CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements, "0x222a690");
    check_set(&CivilizationLevel::m_StartingTilesForCity, &CivilizationLevel::SetStartingTilesForCity, "0x222a6b0");
    check_get(&CivilizationLevel::m_DiplomaticStartCollection, &CivilizationLevel::GetDiplomaticStartCollection, "0x2096e30");
    check_set(&CivilizationLevel::m_DiplomaticStartCollection, &CivilizationLevel::SetDiplomaticStartCollection, "0x228b2c0");
    check_set(&CoastalLowland::m_DatabaseRowId, &CoastalLowland::SetDatabaseRowId, "0x222a910");
    check_set(&CoastalLowland::m_CollectionIndex, &CoastalLowland::SetCollectionIndex, "0x22b8e40");
    check_pair(&CommemorationModifiers::SetDatabaseRowId, &CommemorationModifiers::GetDatabaseRowId, "0x228b420", "0x222a980");
    check_get(&CommemorationType::m_DatabaseRowId, &CommemorationType::GetDatabaseRowId, "0x2112860");
    check_set(&CommemorationType::m_DatabaseRowId, &CommemorationType::SetDatabaseRowId, "0x222aaa0");
    check_set(&CommemorationType::m_CollectionIndex, &CommemorationType::SetCollectionIndex, "0x22b9970");
    check_set(&CommemorationType::m_CommemorationCollection, &CommemorationType::SetCommemorationCollection, "0x228b660");
    check_set(&CommemorationType::m_ComplimentCollection, &CommemorationType::SetComplimentCollection, "0x228b9e0");
    check_set(&CommemorationType::m_MaximumGameEraReference, &CommemorationType::SetMaximumGameEraReference, "0x228baa0");
    check_set(&CommemorationType::m_MinimumGameEraReference, &CommemorationType::SetMinimumGameEraReference, "0x228bad0");
    check_pair(&ComplimentModifiers::SetDatabaseRowId, &ComplimentModifiers::GetDatabaseRowId, "0x228b7a0", "0x222af70");
    check_pair(&CongressAiChange::SetDatabaseRowId, &CongressAiChange::GetDatabaseRowId, "0x228bb10", "0x222b010");
    check_pair(&CongressAiChange::SetValue, &CongressAiChange::GetValue, "0x203bbe0", "0x222b020");
    check_pair(&CongressAiChange::SetPseudoYieldReference, &CongressAiChange::GetPseudoYieldReference, "0x203bbd0", "0x228bb60");
    check_set(&Continent::m_DatabaseRowId, &Continent::SetDatabaseRowId, "0x222b490");
    check_set(&Continent::m_CollectionIndex, &Continent::SetCollectionIndex, "0x22ba790");
    check_set(&DealItem::m_DatabaseRowId, &DealItem::SetDatabaseRowId, "0x222b5a0");
    check_set(&DealItem::m_CollectionIndex, &DealItem::SetCollectionIndex, "0x22bb2c0");
    check_set(&DealItem::m_AllowDurationTrade, &DealItem::SetIsAllowDurationTrade, "0x222b5b0");
    check_set(&Defeat::m_DatabaseRowId, &Defeat::SetDatabaseRowId, "0x222b660");
    check_set(&Defeat::m_CollectionIndex, &Defeat::SetCollectionIndex, "0x22bbaf0");
    check_set(&Defeat::m_EnabledByDefault, &Defeat::SetIsEnabledByDefault, "0x222b670");
    check_set(&Defeat::m_Global, &Defeat::SetIsGlobal, "0x222b680");
    check_set(&Defeat::m_OneMoreTurn, &Defeat::SetIsOneMoreTurn, "0x222b690");
    check_set(&DeforestationEffect::m_DatabaseRowId, &DeforestationEffect::SetDatabaseRowId, "0x222b700");
    check_get(&DeforestationEffect::m_CollectionIndex, &DeforestationEffect::GetCollectionIndex, "0x295e640");
    check_set(&DeforestationEffect::m_CollectionIndex, &DeforestationEffect::SetCollectionIndex, "0x22bc320");
    check_get(&DeforestationEffect::m_DeforestationEffectTypeHash, &DeforestationEffect::GetTypeHash, "0x22bc850");
    check_set(&DeforestationEffect::m_CO2PercentModifier, &DeforestationEffect::SetCO2PercentModifier, "0x222b710");
    check_set(&DeforestationEffect::m_MaxAverageDeforestation, &DeforestationEffect::SetMaxAverageDeforestation, "0x222b720");
    check_set(&DeforestationLevel::m_DatabaseRowId, &DeforestationLevel::SetDatabaseRowId, "0x222b7b0");
    check_set(&DeforestationLevel::m_CollectionIndex, &DeforestationLevel::SetCollectionIndex, "0x22bcb50");
    check_get(&DeforestationLevel::m_DeforestationTypeHash, &DeforestationLevel::GetTypeHash, "0x22bd080");
    check_set(&DeforestationLevel::m_DeforestationPointsPerTurn, &DeforestationLevel::SetDeforestationPointsPerTurn, "0x222b7c0");
    check_set(&DeforestationLevel::m_MaxDeforestationPercent, &DeforestationLevel::SetMaxDeforestationPercent, "0x222b7d0");
    check_get(&Difficulty::m_DatabaseRowId, &Difficulty::GetDatabaseRowId, "0x2282f50");
    check_set(&Difficulty::m_DatabaseRowId, &Difficulty::SetDatabaseRowId, "0x222b840");
    check_set(&Difficulty::m_CollectionIndex, &Difficulty::SetCollectionIndex, "0x22bd380");
    check_get(&DiplomaticAction::m_DatabaseRowId, &DiplomaticAction::GetDatabaseRowId, "0x2112ec0");
    check_set(&DiplomaticAction::m_DatabaseRowId, &DiplomaticAction::SetDatabaseRowId, "0x222b9d0");
    check_set(&DiplomaticAction::m_CollectionIndex, &DiplomaticAction::SetCollectionIndex, "0x22bdb90");
    check_set(&DiplomaticAction::m_Agreement, &DiplomaticAction::SetIsAgreement, "0x222b9e0");
    check_set(&DiplomaticAction::m_CaptureWarmongerPercent, &DiplomaticAction::SetCaptureWarmongerPercent, "0x222ba00");
    check_set(&DiplomaticAction::m_Cost, &DiplomaticAction::SetCost, "0x222ba10");
    check_set(&DiplomaticAction::m_DenouncementTurnsRequired, &DiplomaticAction::SetDenouncementTurnsRequired, "0x222ba20");
    check_set(&DiplomaticAction::m_Duration, &DiplomaticAction::SetDuration, "0x222ba30");
    check_set(&DiplomaticAction::m_NoCurrentDefensivePact, &DiplomaticAction::SetIsNoCurrentDefensivePact, "0x222ba40");
    check_set(&DiplomaticAction::m_NoCurrentDelegation, &DiplomaticAction::SetIsNoCurrentDelegation, "0x222ba60");
    check_set(&DiplomaticAction::m_NoCurrentDenunciation, &DiplomaticAction::SetIsNoCurrentDenunciation, "0x222ba80");
    check_set(&DiplomaticAction::m_NoCurrentDOF, &DiplomaticAction::SetIsNoCurrentDOF, "0x222baa0");
    check_set(&DiplomaticAction::m_NoCurrentEmbassy, &DiplomaticAction::SetIsNoCurrentEmbassy, "0x222bac0");
    check_set(&DiplomaticAction::m_NoCurrentOpenBorders, &DiplomaticAction::SetIsNoCurrentOpenBorders, "0x222bae0");
    check_set(&DiplomaticAction::m_NoCurrentResearchAgreement, &DiplomaticAction::SetIsNoCurrentResearchAgreement, "0x222bb00");
    check_set(&DiplomaticAction::m_RazeWarmongerPercent, &DiplomaticAction::SetRazeWarmongerPercent, "0x222bb20");
    check_set(&DiplomaticAction::m_RequiresAdjacentEmpires, &DiplomaticAction::SetIsRequiresAdjacentEmpires, "0x222bb30");
    check_set(&DiplomaticAction::m_RequiresAlliance, &DiplomaticAction::SetIsRequiresAlliance, "0x222bb50");
    check_set(&DiplomaticAction::m_RequiresArchaeologyIntrusion, &DiplomaticAction::SetIsRequiresArchaeologyIntrusion, "0x222bb70");
    check_set(&DiplomaticAction::m_RequiresCapitalPath, &DiplomaticAction::SetIsRequiresCapitalPath, "0x222bb90");
    check_set(&DiplomaticAction::m_RequiresConvertedCity, &DiplomaticAction::SetIsRequiresConvertedCity, "0x222bbb0");
    check_set(&DiplomaticAction::m_RequiresEspionageIntrusion, &DiplomaticAction::SetIsRequiresEspionageIntrusion, "0x222bbd0");
    check_set(&DiplomaticAction::m_RequiresLeadXEras, &DiplomaticAction::SetRequiresLeadXEras, "0x222bbf0");
    check_set(&DiplomaticAction::m_RequiresOccupiedCity, &DiplomaticAction::SetIsRequiresOccupiedCity, "0x222bc00");
    check_set(&DiplomaticAction::m_RequiresOccupiedFriendlyCity, &DiplomaticAction::SetIsRequiresOccupiedFriendlyCity, "0x222bc20");
    check_set(&DiplomaticAction::m_RequiresTeamMembership, &DiplomaticAction::SetIsRequiresTeamMembership, "0x222bc40");
    check_set(&DiplomaticAction::m_RequiresWarOnAlliedCityState, &DiplomaticAction::SetIsRequiresWarOnAlliedCityState, "0x222bc60");
    check_set(&DiplomaticAction::m_WarmongerPercent, &DiplomaticAction::SetWarmongerPercent, "0x222bc80");
    check_set(&DiplomaticAction::m_InitiatorObsoleteCivicReference, &DiplomaticAction::SetInitiatorObsoleteCivicReference, "0x228bc10");
    check_set(&DiplomaticAction::m_InitiatorPrereqCivicReference, &DiplomaticAction::SetInitiatorPrereqCivicReference, "0x228bc40");
    check_set(&DiplomaticAction::m_InitiatorPrereqTechReference, &DiplomaticAction::SetInitiatorPrereqTechReference, "0x228bc70");
    check_set(&DiplomaticAction::m_TargetPrereqCivicReference, &DiplomaticAction::SetTargetPrereqCivicReference, "0x228bca0");
    check_set(&DiplomaticAction::m_TargetPrereqTechReference, &DiplomaticAction::SetTargetPrereqTechReference, "0x228bcd0");
    check_get(&DiplomaticAction::m_ValidStates, &DiplomaticAction::GetValidStates, "0x2096f30");
    check_set(&DiplomaticAction::m_ValidStates, &DiplomaticAction::SetValidStates, "0x228bfc0");
    check_get(&DiplomaticAction_XP1::m_DatabaseRowId, &DiplomaticAction_XP1::GetDatabaseRowId, "0x228c090");
    check_set(&DiplomaticAction_XP1::m_DatabaseRowId, &DiplomaticAction_XP1::SetDatabaseRowId, "0x222c340");
    check_set(&DiplomaticAction_XP1::m_CollectionIndex, &DiplomaticAction_XP1::SetCollectionIndex, "0x22be3a0");
    check_set(&DiplomaticAction_XP1::m_RequiresAllianceSoonToEnd, &DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd, "0x222c350");
    check_set(&DiplomaticAction_XP1::m_RequiresBrokenPromise, &DiplomaticAction_XP1::SetIsRequiresBrokenPromise, "0x222c360");
    check_set(&DiplomaticAction_XP1::m_RequiresDifferentLateGovernment, &DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment, "0x222c370");
    check_set(&DiplomaticAction_XP1::m_AllianceReference, &DiplomaticAction_XP1::SetAllianceReference, "0x228c0b0");
    check_set(&DiplomaticAction_XP1::m_RequiresGoldenAgeCommemorationTypeReference, &DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference, "0x228c0e0");
    check_set(&DiplomaticAction_XP2::m_DatabaseRowId, &DiplomaticAction_XP2::SetDatabaseRowId, "0x222c600");
    check_set(&DiplomaticAction_XP2::m_CollectionIndex, &DiplomaticAction_XP2::SetCollectionIndex, "0x22bebc0");
    check_set(&DiplomaticAction_XP2::m_FavorCost, &DiplomaticAction_XP2::SetFavorCost, "0x222c610");
    check_set(&DiplomaticAction_XP2::m_GrievanceCost, &DiplomaticAction_XP2::SetGrievanceCost, "0x222c620");
    check_set(&DiplomaticAction_XP2::m_GrievancesForRefusal, &DiplomaticAction_XP2::SetGrievancesForRefusal, "0x222c630");
    check_set(&DiplomaticAction_XP2::m_GrievancesPerIncursion, &DiplomaticAction_XP2::SetGrievancesPerIncursion, "0x222c640");
    check_pair(&DiplomaticStartState::SetDatabaseRowId, &DiplomaticStartState::GetDatabaseRowId, "0x228b080", "0x222c6d0");
    check_pair(&DiplomaticStartState::SetDiplomaticStateReference, &DiplomaticStartState::GetDiplomaticStateReference, "0x2096e70", "0x228c130");
    check_pair(&DiplomaticStartState::SetOpponentCivLevelReference, &DiplomaticStartState::GetOpponentCivLevelReference, "0x2096e60", "0x228c1b0");
    check_get(&DiplomaticState::m_DatabaseRowId, &DiplomaticState::GetDatabaseRowId, "0x228bd80");
    check_set(&DiplomaticState::m_DatabaseRowId, &DiplomaticState::SetDatabaseRowId, "0x222ca60");
    check_get(&DiplomaticState::m_CollectionIndex, &DiplomaticState::GetCollectionIndex, "0x2096ab0");
    check_set(&DiplomaticState::m_CollectionIndex, &DiplomaticState::SetCollectionIndex, "0x22bf6f0");
    check_get(&DiplomaticState::m_StateTypeHash, &DiplomaticState::GetTypeHash, "0x2097f50");
    check_get(&DiplomaticState::m_DiplomaticYieldBonus, &DiplomaticState::GetDiplomaticYieldBonus, "0x2096fe0");
    check_set(&DiplomaticState::m_DiplomaticYieldBonus, &DiplomaticState::SetDiplomaticYieldBonus, "0x222ca70");
    check_set(&DiplomaticState::m_RelationshipLevel, &DiplomaticState::SetRelationshipLevel, "0x222ca80");
    check_get(&DiplomaticState::m_TransitionActionCollection, &DiplomaticState::GetTransitionActionCollection, "0x2096c70");
    check_set(&DiplomaticState::m_TransitionActionCollection, &DiplomaticState::SetTransitionActionCollection, "0x228c4f0");
    check_get(&DiplomaticState::m_TransitionsOut, &DiplomaticState::GetTransitionsOut, "0x2097080");
    check_set(&DiplomaticState::m_TransitionsOut, &DiplomaticState::SetTransitionsOut, "0x228c870");
    check_set(&DiplomaticState::m_ValidActions, &DiplomaticState::SetValidActions, "0x228c930");
    check_get(&DiplomaticStateAction::m_DatabaseRowId, &DiplomaticStateAction::GetDatabaseRowId, "0x228c2b0");
    check_set(&DiplomaticStateAction::m_DatabaseRowId, &DiplomaticStateAction::SetDatabaseRowId, "0x222ce60");
    check_set(&DiplomaticStateAction::m_CollectionIndex, &DiplomaticStateAction::SetCollectionIndex, "0x22bfee0");
    check_get(&DiplomaticStateAction::m_AiAllowed, &DiplomaticStateAction::IsAiAllowed, "0x2096bd0");
    check_set(&DiplomaticStateAction::m_AiAllowed, &DiplomaticStateAction::SetIsAiAllowed, "0x222ce70");
    check_get(&DiplomaticStateAction::m_Cost, &DiplomaticStateAction::GetCost, "0x208c4e0");
    check_set(&DiplomaticStateAction::m_Cost, &DiplomaticStateAction::SetCost, "0x222ce80");
    check_set(&DiplomaticStateAction::m_DiplomaticActionType, &DiplomaticStateAction::SetDiplomaticActionType, "0x222ce90");
    check_set(&DiplomaticStateAction::m_StateType, &DiplomaticStateAction::SetStateType, "0x222cea0");
    check_set(&DiplomaticStateAction::m_TeamOnly, &DiplomaticStateAction::SetIsTeamOnly, "0x222ceb0");
    check_get(&DiplomaticStateAction::m_Worth, &DiplomaticStateAction::GetWorth, "0x208c500");
    check_set(&DiplomaticStateAction::m_Worth, &DiplomaticStateAction::SetWorth, "0x222cec0");
    check_set(&DiplomaticStateAction::m_DiplomaticActionReference, &DiplomaticStateAction::SetDiplomaticActionReference, "0x228c980");
    check_get(&DiplomaticStateAction::m_TransitionStateReference, &DiplomaticStateAction::GetTransitionStateReference, "0x2096be0");
    check_set(&DiplomaticStateAction::m_TransitionStateReference, &DiplomaticStateAction::SetTransitionStateReference, "0x228c9b0");
    check_pair(&DiplomaticStateTransition::SetDatabaseRowId, &DiplomaticStateTransition::GetDatabaseRowId, "0x228c630", "0x222d190");
    check_pair(&DiplomaticStateTransition::SetCollectionIndex, &DiplomaticStateTransition::GetCollectionIndex, "0x20971e0", "0x22c01e0");
    check_pair(&DiplomaticStateTransition::SetAllowTransitionMax, &DiplomaticStateTransition::GetAllowTransitionMax, "0x2096b00", "0x222d1a0");
    check_pair(&DiplomaticStateTransition::SetAllowTransitionMin, &DiplomaticStateTransition::GetAllowTransitionMin, "0x2096b20", "0x222d1b0");
    check_pair(&DiplomaticStateTransition::SetRequireTransitionMax, &DiplomaticStateTransition::GetRequireTransitionMax, "0x2096ac0", "0x222d1c0");
    check_pair(&DiplomaticStateTransition::SetRequireTransitionMin, &DiplomaticStateTransition::GetRequireTransitionMin, "0x2096ae0", "0x222d1d0");
    check_pair(&DiplomaticStateTransition::SetThrottleTurns, &DiplomaticStateTransition::GetThrottleTurns, "0x2096b40", "0x222d1e0");
    check_pair(&DiplomaticStateTransition::SetTransitionStateReference, &DiplomaticStateTransition::GetTransitionStateReference, "0x2096aa0", "0x228ca30");
    check_pair(&DiplomaticTrigger::SetDatabaseRowId, &DiplomaticTrigger::GetDatabaseRowId, "0x228ca70", "0x222d440");
    check_pair(&DiplomaticTrigger::SetCollectionIndex, &DiplomaticTrigger::GetCollectionIndex, "0x2096d50", "0x22c04f0");
    check_pair(&DiplomaticTrigger::SetRequiredStateCollection, &DiplomaticTrigger::GetRequiredStateCollection, "0x2097240", "0x228ca90");
    check_pair(&DiplomaticTriggeredTransition::SetDatabaseRowId, &DiplomaticTriggeredTransition::GetDatabaseRowId, "0x228cad0", "0x222d610");
    check_pair(&DiplomaticTriggeredTransition::SetCivLevelReference, &DiplomaticTriggeredTransition::GetCivLevelReference, "0x2097210", "0x228caf0");
    check_pair(&DiplomaticTriggeredTransition::SetOpponentCivLevelReference, &DiplomaticTriggeredTransition::GetOpponentCivLevelReference, "0x2097230", "0x228cb20");
    check_pair(&DiplomaticTriggeredTransition::SetTransitionStateReference, &DiplomaticTriggeredTransition::GetTransitionStateReference, "0x2096d30", "0x228cb50");
    check_pair(&DiplomaticTriggeredTransition::SetTriggerReference, &DiplomaticTriggeredTransition::GetTriggerReference, "0x2096d40", "0x228cbd0");
    check_pair(&DiplomaticTriggers_RequiredState::SetDatabaseRowId, &DiplomaticTriggers_RequiredState::GetDatabaseRowId, "0x228cc10", "0x222da80");
    check_get(&DiplomaticVisibilitySource::m_DatabaseRowId, &DiplomaticVisibilitySource::GetDatabaseRowId, "0x228cc70");
    check_set(&DiplomaticVisibilitySource::m_DatabaseRowId, &DiplomaticVisibilitySource::SetDatabaseRowId, "0x222dc90");
    check_set(&DiplomaticVisibilitySource::m_CollectionIndex, &DiplomaticVisibilitySource::SetCollectionIndex, "0x22c1310");
    check_set(&DiplomaticVisibilitySource::m_Ally, &DiplomaticVisibilitySource::SetIsAlly, "0x222dca0");
    check_set(&DiplomaticVisibilitySource::m_Delegate, &DiplomaticVisibilitySource::SetIsDelegate, "0x222dcb0");
    check_get(&DiplomaticVisibilitySource::m_FromCitizen, &DiplomaticVisibilitySource::IsFromCitizen, "0x29b36d0");
    check_set(&DiplomaticVisibilitySource::m_FromCitizen, &DiplomaticVisibilitySource::SetIsFromCitizen, "0x222dcc0");
    check_set(&DiplomaticVisibilitySource::m_LevelRequired, &DiplomaticVisibilitySource::SetLevelRequired, "0x222dcd0");
    check_set(&DiplomaticVisibilitySource::m_Spy, &DiplomaticVisibilitySource::SetIsSpy, "0x222dce0");
    check_set(&DiplomaticVisibilitySource::m_Trader, &DiplomaticVisibilitySource::SetIsTrader, "0x222dcf0");
    check_set(&DiplomaticVisibilitySource::m_GreatPersonIndividualReference, &DiplomaticVisibilitySource::SetGreatPersonIndividualReference, "0x228ccf0");
    check_set(&DiplomaticVisibilitySource::m_PrereqTechReference, &DiplomaticVisibilitySource::SetPrereqTechReference, "0x228cd20");
    check_set(&DiplomaticVisibilitySource::m_TraitReference, &DiplomaticVisibilitySource::SetTraitReference, "0x228cd50");
    check_get(&DiplomaticVisibilitySource_XP1::m_DatabaseRowId, &DiplomaticVisibilitySource_XP1::GetDatabaseRowId, "0x228cd90");
    check_set(&DiplomaticVisibilitySource_XP1::m_DatabaseRowId, &DiplomaticVisibilitySource_XP1::SetDatabaseRowId, "0x222e060");
    check_set(&DiplomaticVisibilitySource_XP1::m_CollectionIndex, &DiplomaticVisibilitySource_XP1::SetCollectionIndex, "0x22c1b30");
    check_set(&DiplomaticVisibilitySource_XP1::m_TradePostTraitReference, &DiplomaticVisibilitySource_XP1::SetTradePostTraitReference, "0x228cdb0");
    check_get(&Discussion::m_DatabaseRowId, &Discussion::GetDatabaseRowId, "0x210e4b0");
    check_set(&Discussion::m_DatabaseRowId, &Discussion::SetDatabaseRowId, "0x222e230");
    check_set(&Discussion::m_CollectionIndex, &Discussion::SetCollectionIndex, "0x22c2350");
    check_get(&Discussion::m_ProposalTypeHash, &Discussion::GetProposalTypeHash, "0x27ba890");
    check_get(&Discussion::m_AiChangeCollectionReference, &Discussion::GetAiChangeCollectionReference, "0x203bba0");
    check_set(&Discussion::m_AiChangeCollectionReference, &Discussion::SetAiChangeCollectionReference, "0x228d0b0");
    check_get(&Discussion::m_EmergencyReference, &Discussion::GetEmergencyReference, "0x2038dd0");
    check_set(&Discussion::m_EmergencyReference, &Discussion::SetEmergencyReference, "0x228d1d0");
    check_set(&District::m_CollectionIndex, &District::SetCollectionIndex, "0x22c2b60");
    check_set(&District::m_AdjacentToLand, &District::SetIsAdjacentToLand, "0x222e6d0");
    check_set(&District::m_AirSlots, &District::SetAirSlots, "0x222e6f0");
    check_set(&District::m_AllowsHolyCity, &District::SetIsAllowsHolyCity, "0x222e700");
    check_set(&District::m_Appeal, &District::SetAppeal, "0x222e720");
    check_set(&District::m_Aqueduct, &District::SetIsAqueduct, "0x222e730");
    check_set(&District::m_CanAttack, &District::SetIsCanAttack, "0x222e750");
    check_set(&District::m_CaptureRemovesBuildings, &District::SetIsCaptureRemovesBuildings, "0x222e770");
    check_set(&District::m_CaptureRemovesCityDefenses, &District::SetIsCaptureRemovesCityDefenses, "0x222e790");
    check_set(&District::m_CaptureRemovesDistrict, &District::SetIsCaptureRemovesDistrict, "0x222e7b0");
    check_set(&District::m_CitizenSlots, &District::SetCitizenSlots, "0x222e7d0");
    check_set(&District::m_CityCenter, &District::SetIsCityCenter, "0x222e7e0");
    check_set(&District::m_CityStrengthModifier, &District::SetCityStrengthModifier, "0x222e800");
    check_set(&District::m_Coast, &District::SetIsCoast, "0x222e810");
    check_set(&District::m_Cost, &District::SetCost, "0x222e830");
    check_set(&District::m_CostProgressionParam1, &District::SetCostProgressionParam1, "0x222e840");
    check_set(&District::m_Entertainment, &District::SetEntertainment, "0x222e850");
    check_set(&District::m_FreeEmbark, &District::SetIsFreeEmbark, "0x222e860");
    check_set(&District::m_HitPoints, &District::SetHitPoints, "0x222e880");
    check_set(&District::m_Housing, &District::SetHousing, "0x222e890");
    check_set(&District::m_InternalOnly, &District::SetIsInternalOnly, "0x222e8a0");
    check_set(&District::m_Maintenance, &District::SetMaintenance, "0x222e8c0");
    check_set(&District::m_MaxPerPlayer, &District::SetMaxPerPlayer, "0x222e8d0");
    check_set(&District::m_NoAdjacentCity, &District::SetIsNoAdjacentCity, "0x222e8e0");
    check_set(&District::m_OnePerCity, &District::SetIsOnePerCity, "0x222e900");
    check_set(&District::m_PlunderAmount, &District::SetPlunderAmount, "0x222e920");
    check_set(&District::m_RequiresPlacement, &District::SetIsRequiresPlacement, "0x222e930");
    check_set(&District::m_RequiresPopulation, &District::SetIsRequiresPopulation, "0x222e950");
    check_set(&District::m_TradeEmbark, &District::SetIsTradeEmbark, "0x222e970");
    check_set(&District::m_TravelTime, &District::SetTravelTime, "0x222e990");
    check_get(&District::m_ZOC, &District::IsZOC, "0x26f91a0");
    check_set(&District::m_ZOC, &District::SetIsZOC, "0x222e9a0");
    check_set(&District::m_AdjacencyAppealYieldChanges, &District::SetAdjacencyAppealYieldChanges, "0x228d4d0");
    check_set(&District::m_AppealHousingChangeReference, &District::SetAppealHousingChangeReference, "0x228dbd0");
    check_set(&District::m_BuildingCollectionReference, &District::SetBuildingCollectionReference, "0x228dc90");
    check_set(&District::m_CitizenGreatPersonPointsReference, &District::SetCitizenGreatPersonPointsReference, "0x228df80");
    check_set(&District::m_CitizenYieldChangesReference, &District::SetCitizenYieldChangesReference, "0x228e300");
    check_set(&District::m_ExclusionReference, &District::SetExclusionReference, "0x228e680");
    check_get(&District::m_GreatPersonPointsReference, &District::GetGreatPersonPointsReference, "0x21d5920");
    check_set(&District::m_GreatPersonPointsReference, &District::SetGreatPersonPointsReference, "0x228ea00");
    check_set(&District::m_MutuallyExclusiveDistrictReference, &District::SetMutuallyExclusiveDistrictReference, "0x228ed80");
    check_set(&District::m_PrereqCivicReference, &District::SetPrereqCivicReference, "0x228ee40");
    check_set(&District::m_PrereqTechReference, &District::SetPrereqTechReference, "0x228ee70");
    check_get(&District::m_ProjectCollection, &District::GetProjectCollection, "0x21d5a50");
    check_set(&District::m_ProjectCollection, &District::SetProjectCollection, "0x228f100");
    check_set(&District::m_ReplacedByCollection, &District::SetReplacedByCollection, "0x228f480");
    check_set(&District::m_ReplacesCollection, &District::SetReplacesCollection, "0x228f540");
    check_set(&District::m_RequiredFeatures, &District::SetRequiredFeatures, "0x228f570");
    check_set(&District::m_StartingBuildingCollection, &District::SetStartingBuildingCollection, "0x228f5a0");
    check_set(&District::m_TradeRouteYieldChanges, &District::SetTradeRouteYieldChanges, "0x228f890");
    check_set(&District::m_TraitReference, &District::SetTraitReference, "0x228f950");
    check_set(&District::m_ValidTerrains, &District::SetValidTerrains, "0x228f980");
    check_get(&DistrictReplace::m_DatabaseRowId, &DistrictReplace::GetDatabaseRowId, "0x228f240");
    check_set(&DistrictReplace::m_DatabaseRowId, &DistrictReplace::SetDatabaseRowId, "0x2230010");
    check_set(&DistrictReplace::m_CollectionIndex, &DistrictReplace::SetCollectionIndex, "0x22c4d90");
    check_set(&DistrictReplace::m_BaseDistrictReference, &DistrictReplace::SetBaseDistrictReference, "0x228f9d0");
    check_set(&DistrictReplace::m_ReplacementDistrictReference, &DistrictReplace::SetReplacementDistrictReference, "0x228fa00");
    check_set(&District_BuildChargeProduction::m_DatabaseRowId, &District_BuildChargeProduction::SetDatabaseRowId, "0x22303f0");
    check_set(&District_BuildChargeProduction::m_CollectionIndex, &District_BuildChargeProduction::SetCollectionIndex, "0x22c3650");
    check_set(&District_BuildChargeProduction::m_PercentProductionPerCharge, &District_BuildChargeProduction::SetPercentProductionPerCharge, "0x2230400");
    check_get(&District_CitizenGreatPersonPoint::m_DatabaseRowId, &District_CitizenGreatPersonPoint::GetDatabaseRowId, "0x228dd40");
    check_set(&District_CitizenGreatPersonPoint::m_DatabaseRowId, &District_CitizenGreatPersonPoint::SetDatabaseRowId, "0x2230470");
    check_set(&District_CitizenGreatPersonPoint::m_CollectionIndex, &District_CitizenGreatPersonPoint::SetCollectionIndex, "0x22c3950");
    check_set(&District_CitizenGreatPersonPoint::m_PointsPerTurn, &District_CitizenGreatPersonPoint::SetPointsPerTurn, "0x2230480");
    check_set(&District_CitizenGreatPersonPoint::m_DistrictReference, &District_CitizenGreatPersonPoint::SetDistrictReference, "0x228faf0");
    check_set(&District_CitizenGreatPersonPoint::m_GreatPersonClassReference, &District_CitizenGreatPersonPoint::SetGreatPersonClassReference, "0x228fb20");
    check_get(&District_CitizenYieldChange::m_DatabaseRowId, &District_CitizenYieldChange::GetDatabaseRowId, "0x228e0c0");
    check_set(&District_CitizenYieldChange::m_DatabaseRowId, &District_CitizenYieldChange::SetDatabaseRowId, "0x22306f0");
    check_set(&District_CitizenYieldChange::m_CollectionIndex, &District_CitizenYieldChange::SetCollectionIndex, "0x22c3c50");
    check_set(&District_CitizenYieldChange::m_YieldChange, &District_CitizenYieldChange::SetYieldChange, "0x2230700");
    check_set(&District_CitizenYieldChange::m_DistrictReference, &District_CitizenYieldChange::SetDistrictReference, "0x228fb70");
    check_set(&District_CitizenYieldChange::m_YieldReference, &District_CitizenYieldChange::SetYieldReference, "0x228fba0");
    check_get(&District_GreatPersonPoint::m_DatabaseRowId, &District_GreatPersonPoint::GetDatabaseRowId, "0x228e7c0");
    check_set(&District_GreatPersonPoint::m_DatabaseRowId, &District_GreatPersonPoint::SetDatabaseRowId, "0x2230970");
    check_set(&District_GreatPersonPoint::m_CollectionIndex, &District_GreatPersonPoint::SetCollectionIndex, "0x22c3f50");
    check_set(&District_GreatPersonPoint::m_PointsPerTurn, &District_GreatPersonPoint::SetPointsPerTurn, "0x2230980");
    check_set(&District_GreatPersonPoint::m_DistrictReference, &District_GreatPersonPoint::SetDistrictReference, "0x228fbf0");
    check_set(&District_GreatPersonPoint::m_GreatPersonClassReference, &District_GreatPersonPoint::SetGreatPersonClassReference, "0x228fc20");
    check_get(&District_TradeRouteYield::m_DatabaseRowId, &District_TradeRouteYield::GetDatabaseRowId, "0x228f650");
    check_set(&District_TradeRouteYield::m_DatabaseRowId, &District_TradeRouteYield::SetDatabaseRowId, "0x2230bf0");
    check_set(&District_TradeRouteYield::m_CollectionIndex, &District_TradeRouteYield::SetCollectionIndex, "0x22c4250");
    check_set(&District_TradeRouteYield::m_YieldChangeAsDomesticDestination, &District_TradeRouteYield::SetYieldChangeAsDomesticDestination, "0x2230c00");
    check_set(&District_TradeRouteYield::m_YieldChangeAsInternationalDestination, &District_TradeRouteYield::SetYieldChangeAsInternationalDestination, "0x2230c10");
    check_set(&District_TradeRouteYield::m_YieldChangeAsOrigin, &District_TradeRouteYield::SetYieldChangeAsOrigin, "0x2230c20");
    check_set(&District_TradeRouteYield::m_DistrictReference, &District_TradeRouteYield::SetDistrictReference, "0x228fc70");
    check_set(&District_TradeRouteYield::m_YieldReference, &District_TradeRouteYield::SetYieldReference, "0x228fca0");
    check_set(&District_XP2::m_DatabaseRowId, &District_XP2::SetDatabaseRowId, "0x2230e70");
    check_set(&District_XP2::m_CollectionIndex, &District_XP2::SetCollectionIndex, "0x22c4570");
    check_set(&District_XP2::m_AttackRange, &District_XP2::SetAttackRange, "0x2230e80");
    check_set(&District_XP2::m_Canal, &District_XP2::SetIsCanal, "0x2230e90");
    check_set(&District_XP2::m_OnePerRiver, &District_XP2::SetIsOnePerRiver, "0x2230ea0");
    check_set(&District_XP2::m_PreventsDrought, &District_XP2::SetIsPreventsDrought, "0x2230eb0");
    check_set(&District_XP2::m_PreventsFloods, &District_XP2::SetIsPreventsFloods, "0x2230ec0");
    check_get(&EmergencyAlliance::m_DatabaseRowId, &EmergencyAlliance::GetDatabaseRowId, "0x228d1c0");
    check_set(&EmergencyAlliance::m_DatabaseRowId, &EmergencyAlliance::SetDatabaseRowId, "0x2231000");
    check_set(&EmergencyAlliance::m_CollectionIndex, &EmergencyAlliance::SetCollectionIndex, "0x22c55c0");
    check_set(&EmergencyAlliance::m_Duration, &EmergencyAlliance::SetDuration, "0x2231010");
    check_set(&EmergencyAlliance::m_InformTarget, &EmergencyAlliance::SetIsInformTarget, "0x2231020");
    check_set(&EmergencyAlliance::m_KillFriendship, &EmergencyAlliance::SetIsKillFriendship, "0x2231040");
    check_set(&EmergencyAlliance::m_LockoutTime, &EmergencyAlliance::SetLockoutTime, "0x2231060");
    check_set(&EmergencyAlliance::m_OpenBorders, &EmergencyAlliance::SetIsOpenBorders, "0x2231070");
    check_set(&EmergencyAlliance::m_RemovesWarState, &EmergencyAlliance::SetIsRemovesWarState, "0x2231090");
    check_set(&EmergencyAlliance::m_ShareVis, &EmergencyAlliance::SetIsShareVis, "0x22310b0");
    check_set(&EmergencyAlliance::m_WarOnTarget, &EmergencyAlliance::SetIsWarOnTarget, "0x22310d0");
    check_set(&EmergencyAlliance::m_Effects, &EmergencyAlliance::SetEffects, "0x228ffb0");
    check_get(&EmergencyAlliance::m_EmergencyTextBlock, &EmergencyAlliance::GetEmergencyTextBlock, "0x272ea30");
    check_set(&EmergencyAlliance::m_EmergencyTextBlock, &EmergencyAlliance::SetEmergencyTextBlock, "0x22900d0");
    check_get(&EmergencyAlliance::m_GoalTextBlock, &EmergencyAlliance::GetGoalTextBlock, "0x272eaa0");
    check_set(&EmergencyAlliance::m_GoalTextBlock, &EmergencyAlliance::SetGoalTextBlock, "0x2290160");
    check_set(&EmergencyAlliance::m_Rewards, &EmergencyAlliance::SetRewards, "0x2290450");
    check_get(&EmergencyAlliance_XP2::m_DatabaseRowId, &EmergencyAlliance_XP2::GetDatabaseRowId, "0x2290520");
    check_set(&EmergencyAlliance_XP2::m_DatabaseRowId, &EmergencyAlliance_XP2::SetDatabaseRowId, "0x22315e0");
    check_set(&EmergencyAlliance_XP2::m_CollectionIndex, &EmergencyAlliance_XP2::SetCollectionIndex, "0x22c5de0");
    check_set(&EmergencyAlliance_XP2::m_Hostile, &EmergencyAlliance_XP2::SetIsHostile, "0x22315f0");
    check_set(&EmergencyAlliance_XP2::m_NoCongress, &EmergencyAlliance_XP2::SetIsNoCongress, "0x2231600");
    check_set(&EmergencyAlliance_XP2::m_NoTarget, &EmergencyAlliance_XP2::SetIsNoTarget, "0x2231610");
    check_get(&EmergencyAlliance_XP2::m_DiscussionCollectionReference, &EmergencyAlliance_XP2::GetDiscussionCollectionReference, "0x203bb70");
    check_set(&EmergencyAlliance_XP2::m_DiscussionCollectionReference, &EmergencyAlliance_XP2::SetDiscussionCollectionReference, "0x22907a0");
    check_set(&EmergencyAlliance_XP2::m_EmergencyReference, &EmergencyAlliance_XP2::SetEmergencyReference, "0x2290860");
    check_get(&EmergencyAlliance_XP2::m_ScoreSources, &EmergencyAlliance_XP2::GetScoreSources, "0x206dde0");
    check_set(&EmergencyAlliance_XP2::m_ScoreSources, &EmergencyAlliance_XP2::SetScoreSources, "0x2290b50");
    check_get(&EmergencyBuff::m_DatabaseRowId, &EmergencyBuff::GetDatabaseRowId, "0x228fd70");
    check_set(&EmergencyBuff::m_DatabaseRowId, &EmergencyBuff::SetDatabaseRowId, "0x2231a00");
    check_set(&EmergencyBuff::m_CollectionIndex, &EmergencyBuff::SetCollectionIndex, "0x22c65e0");
    check_set(&EmergencyBuff::m_EmergencyRef, &EmergencyBuff::SetEmergencyRef, "0x2290c30");
    check_pair(&EmergencyGoalText::SetDatabaseRowId, &EmergencyGoalText::GetDatabaseRowId, "0x2290150", "0x2231c10");
    check_get(&EmergencyReward::m_DatabaseRowId, &EmergencyReward::GetDatabaseRowId, "0x2290210");
    check_set(&EmergencyReward::m_DatabaseRowId, &EmergencyReward::SetDatabaseRowId, "0x2231ca0");
    check_set(&EmergencyReward::m_CollectionIndex, &EmergencyReward::SetCollectionIndex, "0x22c7110");
    check_get(&EmergencyReward::m_BottomTier, &EmergencyReward::IsBottomTier, "0x272e9d0");
    check_set(&EmergencyReward::m_BottomTier, &EmergencyReward::SetIsBottomTier, "0x2231cb0");
    check_get(&EmergencyReward::m_FirstPlace, &EmergencyReward::IsFirstPlace, "0x272e9c0");
    check_set(&EmergencyReward::m_FirstPlace, &EmergencyReward::SetIsFirstPlace, "0x2231cc0");
    check_set(&EmergencyReward::m_OnSuccess, &EmergencyReward::SetIsOnSuccess, "0x2231cd0");
    check_get(&EmergencyReward::m_TopTier, &EmergencyReward::IsTopTier, "0x272e9e0");
    check_set(&EmergencyReward::m_TopTier, &EmergencyReward::SetIsTopTier, "0x2231ce0");
    check_get(&EmergencyScoreSource::m_DatabaseRowId, &EmergencyScoreSource::GetDatabaseRowId, "0x2290910");
    check_set(&EmergencyScoreSource::m_DatabaseRowId, &EmergencyScoreSource::SetDatabaseRowId, "0x2231df0");
    check_set(&EmergencyScoreSource::m_CollectionIndex, &EmergencyScoreSource::SetCollectionIndex, "0x22c7430");
    check_get(&EmergencyScoreSource::m_ScoreSourceTypeHash, &EmergencyScoreSource::GetTypeHash, "0x22c7960");
    check_set(&EmergencyScoreSource::m_AttackedEnemyCity, &EmergencyScoreSource::SetIsAttackedEnemyCity, "0x2231e00");
    check_set(&EmergencyScoreSource::m_FromAtWar, &EmergencyScoreSource::SetIsFromAtWar, "0x2231e20");
    check_set(&EmergencyScoreSource::m_FromBadCO2Footprint, &EmergencyScoreSource::SetIsFromBadCO2Footprint, "0x2231e40");
    check_set(&EmergencyScoreSource::m_FromCO2Footprint, &EmergencyScoreSource::SetIsFromCO2Footprint, "0x2231e60");
    check_set(&EmergencyScoreSource::m_FromFavor, &EmergencyScoreSource::SetIsFromFavor, "0x2231e80");
    check_set(&EmergencyScoreSource::m_FromGold, &EmergencyScoreSource::SetIsFromGold, "0x2231ea0");
    check_set(&EmergencyScoreSource::m_FromSacrificedUnitStrength, &EmergencyScoreSource::SetIsFromSacrificedUnitStrength, "0x2231ec0");
    check_set(&EmergencyScoreSource::m_KilledEnemyUnit, &EmergencyScoreSource::SetIsKilledEnemyUnit, "0x2231ee0");
    check_set(&EmergencyScoreSource::m_MilitaryInEnemyTerritory, &EmergencyScoreSource::SetIsMilitaryInEnemyTerritory, "0x2231f00");
    check_set(&EmergencyScoreSource::m_ReligionAttackedEnemy, &EmergencyScoreSource::SetIsReligionAttackedEnemy, "0x2231f20");
    check_set(&EmergencyScoreSource::m_ReligiousInEnemyTerritory, &EmergencyScoreSource::SetIsReligiousInEnemyTerritory, "0x2231f40");
    check_set(&EmergencyScoreSource::m_ReligiousUnitsInEnemyTerritory, &EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory, "0x2231f60");
    check_set(&EmergencyScoreSource::m_ScoreAmount, &EmergencyScoreSource::SetScoreAmount, "0x2231f80");
    check_set(&EmergencyScoreSource::m_SpreadReligion, &EmergencyScoreSource::SetIsSpreadReligion, "0x2231f90");
    check_pair(&EmergencyText::SetDatabaseRowId, &EmergencyText::GetDatabaseRowId, "0x22900c0", "0x22320b0");
    check_get(&Era::m_DatabaseRowId, &Era::GetDatabaseRowId, "0x22841e0");
    check_set(&Era::m_DatabaseRowId, &Era::SetDatabaseRowId, "0x2232220");
    check_set(&Era::m_CollectionIndex, &Era::SetCollectionIndex, "0x22c8490");
    check_set(&Era::m_ChronologyIndex, &Era::SetChronologyIndex, "0x2232230");
    check_set(&Era::m_EmbarkedUnitStrength, &Era::SetEmbarkedUnitStrength, "0x2232240");
    check_set(&Era::m_EraCivicBackgroundTextureOffsetX, &Era::SetEraCivicBackgroundTextureOffsetX, "0x2232250");
    check_set(&Era::m_EraTechBackgroundTextureOffsetX, &Era::SetEraTechBackgroundTextureOffsetX, "0x2232260");
    check_set(&Era::m_GreatPersonBaseCost, &Era::SetGreatPersonBaseCost, "0x2232270");
    check_set(&Era::m_TechTreeLayoutMethod, &Era::SetTechTreeLayoutMethod, "0x2232280");
    check_set(&Era::m_WarmongerPoints, &Era::SetWarmongerPoints, "0x2232290");
    check_set(&Era::m_BonusMinorStartingUnitCollection, &Era::SetBonusMinorStartingUnitCollection, "0x2290f30");
    check_set(&Era::m_CivicCollectionReference, &Era::SetCivicCollectionReference, "0x2291250");
    check_set(&Era::m_MajorStartingUnitCollection, &Era::SetMajorStartingUnitCollection, "0x22915d0");
    check_set(&Era::m_StartingBuildingCollection, &Era::SetStartingBuildingCollection, "0x2291690");
    check_set(&Era::m_StartingCivicBoostedCollection, &Era::SetStartingCivicBoostedCollection, "0x2291980");
    check_set(&Era::m_StartingCivicCollection, &Era::SetStartingCivicCollection, "0x2291a40");
    check_set(&Era::m_StartingEraCollection, &Era::SetStartingEraCollection, "0x2291d30");
    check_set(&Era::m_StartingGovernmentCollection, &Era::SetStartingGovernmentCollection, "0x22920b0");
    check_set(&Era::m_StartingTechnologyBoostedCollection, &Era::SetStartingTechnologyBoostedCollection, "0x2292430");
    check_set(&Era::m_TechCollectionReference, &Era::SetTechCollectionReference, "0x2292750");
    check_set(&Era_XP1::m_DatabaseRowId, &Era_XP1::SetDatabaseRowId, "0x2232ed0");
    check_set(&Era_XP1::m_CollectionIndex, &Era_XP1::SetCollectionIndex, "0x22c8ca0");
    check_set(&Era_XP1::m_GameEraMaximumTurns, &Era_XP1::SetGameEraMaximumTurns, "0x2232ee0");
    check_set(&Era_XP1::m_GameEraMinimumTurns, &Era_XP1::SetGameEraMinimumTurns, "0x2232ef0");
    check_set(&Era_XP1::m_LiberatedEnvoys, &Era_XP1::SetLiberatedEnvoys, "0x2232f00");
    check_set(&Era_XP2::m_DatabaseRowId, &Era_XP2::SetDatabaseRowId, "0x2232f60");
    check_set(&Era_XP2::m_CollectionIndex, &Era_XP2::SetCollectionIndex, "0x22c94d0");
    check_set(&Era_XP2::m_EraScoreThresholdShift, &Era_XP2::SetEraScoreThresholdShift, "0x2232f70");
    check_set(&Era_XP2::m_GrievanceDecayRate, &Era_XP2::SetGrievanceDecayRate, "0x2232f80");
    check_set(&Era_XP2::m_TensionDecayRate, &Era_XP2::SetTensionDecayRate, "0x2232f90");
    check_set(&Era_XP2::m_TradeRouteMinimumEndTurnChange, &Era_XP2::SetTradeRouteMinimumEndTurnChange, "0x2232fa0");
    check_get(&ExcludedAdjacency::m_DatabaseRowId, &ExcludedAdjacency::GetDatabaseRowId, "0x2292820");
    check_set(&ExcludedAdjacency::m_DatabaseRowId, &ExcludedAdjacency::SetDatabaseRowId, "0x2233010");
    check_set(&ExcludedAdjacency::m_CollectionIndex, &ExcludedAdjacency::SetCollectionIndex, "0x22c9ce0");
    check_set(&ExcludedAdjacency::m_TraitReference, &ExcludedAdjacency::SetTraitReference, "0x2292840");
    check_get(&ExcludedDistrict::m_DatabaseRowId, &ExcludedDistrict::GetDatabaseRowId, "0x228e440");
    check_set(&ExcludedDistrict::m_DatabaseRowId, &ExcludedDistrict::SetDatabaseRowId, "0x2233180");
    check_set(&ExcludedDistrict::m_CollectionIndex, &ExcludedDistrict::SetCollectionIndex, "0x22c9fe0");
    check_set(&ExcludedDistrict::m_TraitReference, &ExcludedDistrict::SetTraitReference, "0x2292890");
    check_get(&ExcludedGreatPersonClass::m_DatabaseRowId, &ExcludedGreatPersonClass::GetDatabaseRowId, "0x22928d0");
    check_set(&ExcludedGreatPersonClass::m_DatabaseRowId, &ExcludedGreatPersonClass::SetDatabaseRowId, "0x22332f0");
    check_set(&ExcludedGreatPersonClass::m_CollectionIndex, &ExcludedGreatPersonClass::SetCollectionIndex, "0x22ca2e0");
    check_set(&ExcludedGreatPersonClass::m_TraitReference, &ExcludedGreatPersonClass::SetTraitReference, "0x22928f0");
    check_pair(&ExclusiveAgenda::SetDatabaseRowId, &ExclusiveAgenda::GetDatabaseRowId, "0x2292930", "0x2233460");
    check_get(&Feature_AdjacentYield::m_DatabaseRowId, &Feature_AdjacentYield::GetDatabaseRowId, "0x2292ae0");
    check_set(&Feature_AdjacentYield::m_DatabaseRowId, &Feature_AdjacentYield::SetDatabaseRowId, "0x22349d0");
    check_set(&Feature_AdjacentYield::m_CollectionIndex, &Feature_AdjacentYield::SetCollectionIndex, "0x22cb3f0");
    check_set(&Feature_AdjacentYield::m_YieldChange, &Feature_AdjacentYield::SetYieldChange, "0x22349e0");
    check_set(&Feature_AdjacentYield::m_YieldReference, &Feature_AdjacentYield::SetYieldReference, "0x2293970");
    check_set(&Feature_Floodplain::m_DatabaseRowId, &Feature_Floodplain::SetDatabaseRowId, "0x2234b30");
    check_set(&Feature_Floodplain::m_CollectionIndex, &Feature_Floodplain::SetCollectionIndex, "0x22cb710");
    check_get(&Feature_Remove::m_DatabaseRowId, &Feature_Remove::GetDatabaseRowId, "0x2292e60");
    check_set(&Feature_Remove::m_DatabaseRowId, &Feature_Remove::SetDatabaseRowId, "0x2234ba0");
    check_set(&Feature_Remove::m_CollectionIndex, &Feature_Remove::SetCollectionIndex, "0x22cbf20");
    check_set(&Feature_Remove::m_Yield, &Feature_Remove::SetYield, "0x2234bb0");
    check_set(&Feature_Remove::m_FeatureReference, &Feature_Remove::SetFeatureReference, "0x22939c0");
    check_set(&Feature_Remove::m_YieldReference, &Feature_Remove::SetYieldReference, "0x22939f0");
    check_pair(&Feature_UnitMovement::SetDatabaseRowId, &Feature_UnitMovement::GetDatabaseRowId, "0x22932a0", "0x2234e00");
    check_set(&Feature_XP2::m_DatabaseRowId, &Feature_XP2::SetDatabaseRowId, "0x2234e70");
    check_set(&Feature_XP2::m_CollectionIndex, &Feature_XP2::SetCollectionIndex, "0x22cca70");
    check_set(&Feature_XP2::m_Eruptable, &Feature_XP2::SetIsEruptable, "0x2234e80");
    check_set(&Feature_XP2::m_ValidDistrictPlacement, &Feature_XP2::SetIsValidDistrictPlacement, "0x2234e90");
    check_set(&Feature_XP2::m_ValidForReplacement, &Feature_XP2::SetIsValidForReplacement, "0x2234ea0");
    check_set(&Feature_XP2::m_ValidWonderPlacement, &Feature_XP2::SetIsValidWonderPlacement, "0x2234eb0");
    check_set(&Feature_XP2::m_Volcano, &Feature_XP2::SetIsVolcano, "0x2234ec0");
    check_get(&Feature_YieldChange::m_DatabaseRowId, &Feature_YieldChange::GetDatabaseRowId, "0x2293650");
    check_set(&Feature_YieldChange::m_DatabaseRowId, &Feature_YieldChange::SetDatabaseRowId, "0x2234f30");
    check_set(&Feature_YieldChange::m_CollectionIndex, &Feature_YieldChange::SetCollectionIndex, "0x22cd270");
    check_set(&Feature_YieldChange::m_YieldChange, &Feature_YieldChange::SetYieldChange, "0x2234f40");
    check_get(&Feature_YieldChange::m_YieldReference, &Feature_YieldChange::GetYieldReference, "0x21d6760");
    check_set(&Feature_YieldChange::m_YieldReference, &Feature_YieldChange::SetYieldReference, "0x2293a40");
    check_get(&GameSpeed_Duration::m_DatabaseRowId, &GameSpeed_Duration::GetDatabaseRowId, "0x2294240");
    check_set(&GameSpeed_Duration::m_DatabaseRowId, &GameSpeed_Duration::SetDatabaseRowId, "0x2235420");
    check_set(&GameSpeed_Duration::m_CollectionIndex, &GameSpeed_Duration::SetCollectionIndex, "0x22ce5c0");
    check_set(&GameSpeed_Duration::m_NumberOfTurnsOnStandard, &GameSpeed_Duration::SetNumberOfTurnsOnStandard, "0x2235430");
    check_set(&GameSpeed_Duration::m_NumberOfTurnsScaled, &GameSpeed_Duration::SetNumberOfTurnsScaled, "0x2235440");
    check_get(&GameSpeed_Scaling::m_DatabaseRowId, &GameSpeed_Scaling::GetDatabaseRowId, "0x2293b20");
    check_set(&GameSpeed_Scaling::m_DatabaseRowId, &GameSpeed_Scaling::SetDatabaseRowId, "0x22354e0");
    check_set(&GameSpeed_Scaling::m_CollectionIndex, &GameSpeed_Scaling::SetCollectionIndex, "0x22ce8e0");
    check_get(&GameSpeed_Scaling::m_GameSpeedScalingTypeHash, &GameSpeed_Scaling::GetTypeHash, "0x22cee10");
    check_set(&GameSpeed_Scaling::m_DefaultCostMultiplier, &GameSpeed_Scaling::SetDefaultCostMultiplier, "0x22354f0");
    check_set(&GameSpeed_Scaling::m_GameSpeedDurationCollection, &GameSpeed_Scaling::SetGameSpeedDurationCollection, "0x2294480");
    check_get(&GameSpeed_Turn::m_DatabaseRowId, &GameSpeed_Turn::GetDatabaseRowId, "0x2293ea0");
    check_set(&GameSpeed_Turn::m_DatabaseRowId, &GameSpeed_Turn::SetDatabaseRowId, "0x2235670");
    check_set(&GameSpeed_Turn::m_CollectionIndex, &GameSpeed_Turn::SetCollectionIndex, "0x22cf0f0");
    check_set(&GameSpeed_Turn::m_MonthIncrement, &GameSpeed_Turn::SetMonthIncrement, "0x2235680");
    check_set(&GameSpeed_Turn::m_TurnsPerIncrement, &GameSpeed_Turn::SetTurnsPerIncrement, "0x2235690");
    check_set(&GameSpeed_Turn::m_GameSpeedReference, &GameSpeed_Turn::SetGameSpeedReference, "0x22945b0");
    check_get(&GoodyHut::m_DatabaseRowId, &GoodyHut::GetDatabaseRowId, "0x22945f0");
    check_set(&GoodyHut::m_DatabaseRowId, &GoodyHut::SetDatabaseRowId, "0x2235810");
    check_set(&GoodyHut::m_CollectionIndex, &GoodyHut::SetCollectionIndex, "0x22cf410");
    check_set(&GoodyHut::m_ShowMoment, &GoodyHut::SetIsShowMoment, "0x2235820");
    check_set(&GoodyHut::m_Weight, &GoodyHut::SetWeight, "0x2235830");
    check_set(&GoodyHut::m_ImprovementReference, &GoodyHut::SetImprovementReference, "0x2294610");
    check_set(&GoodyHut::m_SubTypeGoodyHutCollection, &GoodyHut::SetSubTypeGoodyHutCollection, "0x2294900");
    check_get(&GoodyHutSubType::m_DatabaseRowId, &GoodyHutSubType::GetDatabaseRowId, "0x22946c0");
    check_set(&GoodyHutSubType::m_DatabaseRowId, &GoodyHutSubType::SetDatabaseRowId, "0x2235b00");
    check_set(&GoodyHutSubType::m_CollectionIndex, &GoodyHutSubType::SetCollectionIndex, "0x22cfc40");
    check_set(&GoodyHutSubType::m_Experience, &GoodyHutSubType::SetIsExperience, "0x2235b10");
    check_set(&GoodyHutSubType::m_Heal, &GoodyHutSubType::SetHeal, "0x2235b20");
    check_set(&GoodyHutSubType::m_MinOneCity, &GoodyHutSubType::SetIsMinOneCity, "0x2235b30");
    check_set(&GoodyHutSubType::m_Relic, &GoodyHutSubType::SetIsRelic, "0x2235b40");
    check_set(&GoodyHutSubType::m_RequiresUnit, &GoodyHutSubType::SetIsRequiresUnit, "0x2235b50");
    check_set(&GoodyHutSubType::m_Trader, &GoodyHutSubType::SetIsTrader, "0x2235b60");
    check_set(&GoodyHutSubType::m_Turn, &GoodyHutSubType::SetTurn, "0x2235b70");
    check_set(&GoodyHutSubType::m_UpgradeUnit, &GoodyHutSubType::SetIsUpgradeUnit, "0x2235b80");
    check_set(&GoodyHutSubType::m_Weight, &GoodyHutSubType::SetWeight, "0x2235b90");
    check_set(&GoodyHutSubType_XP2::m_DatabaseRowId, &GoodyHutSubType_XP2::SetDatabaseRowId, "0x2235be0");
    check_set(&GoodyHutSubType_XP2::m_CollectionIndex, &GoodyHutSubType_XP2::SetCollectionIndex, "0x22d0470");
    check_set(&GoodyHutSubType_XP2::m_CityState, &GoodyHutSubType_XP2::SetIsCityState, "0x2235bf0");
    check_set(&GoodyHutSubType_XP2::m_StrategicResources, &GoodyHutSubType_XP2::SetIsStrategicResources, "0x2235c00");
    check_pair(&Gossip::SetCollectionIndex, &Gossip::GetCollectionIndex, "0x295be20", "0x22d0ca0");
    check_pair(&Gossip::SetErasUntilObsolete, &Gossip::GetErasUntilObsolete, "0x29c43c0", "0x2235cb0");
    check_pair(&Gossip::SetIsFilter, &Gossip::IsFilter, "0x29b3620", "0x2235cc0");
    check_pair(&Gossip::SetLevelRequired, &Gossip::GetLevelRequired, "0x29c5610", "0x2235cd0");
    check_pair(&Gossip::SetVisibilityLevel, &Gossip::GetVisibilityLevel, "0x2756e30", "0x2235ce0");
    check_set(&GovernmentBonusName::m_DatabaseRowId, &GovernmentBonusName::SetDatabaseRowId, "0x2236340");
    check_set(&GovernmentBonusName::m_CollectionIndex, &GovernmentBonusName::SetCollectionIndex, "0x22d2800");
    check_get(&GovernmentSlot::m_DatabaseRowId, &GovernmentSlot::GetDatabaseRowId, "0x2294ee0");
    check_set(&GovernmentSlot::m_DatabaseRowId, &GovernmentSlot::SetDatabaseRowId, "0x22363b0");
    check_set(&GovernmentSlot::m_CollectionIndex, &GovernmentSlot::SetCollectionIndex, "0x22d3030");
    check_set(&GovernmentSlot::m_AllowsAnyPolicy, &GovernmentSlot::SetIsAllowsAnyPolicy, "0x22363c0");
    check_get(&GovernmentTier::m_DatabaseRowId, &GovernmentTier::GetDatabaseRowId, "0x2284450");
    check_set(&GovernmentTier::m_DatabaseRowId, &GovernmentTier::SetDatabaseRowId, "0x2236420");
    check_set(&GovernmentTier::m_CollectionIndex, &GovernmentTier::SetCollectionIndex, "0x22d3840");
    check_set(&GovernmentTier::m_Sorting, &GovernmentTier::SetSorting, "0x2236430");
    check_set(&GovernmentTier::m_GovernmentsOfTier, &GovernmentTier::SetGovernmentsOfTier, "0x2294e10");
    check_get(&Government_SlotCount::m_DatabaseRowId, &Government_SlotCount::GetDatabaseRowId, "0x2294a60");
    check_set(&Government_SlotCount::m_DatabaseRowId, &Government_SlotCount::SetDatabaseRowId, "0x22365d0");
    check_set(&Government_SlotCount::m_CollectionIndex, &Government_SlotCount::SetCollectionIndex, "0x22d1cc0");
    check_set(&Government_SlotCount::m_NumSlots, &Government_SlotCount::SetNumSlots, "0x22365e0");
    check_set(&Government_SlotCount::m_GovernmentReference, &Government_SlotCount::SetGovernmentReference, "0x2294e60");
    check_set(&Government_SlotCount::m_SlotReference, &Government_SlotCount::SetSlotReference, "0x2294ef0");
    check_set(&Government_XP2::m_DatabaseRowId, &Government_XP2::SetDatabaseRowId, "0x2236830");
    check_set(&Government_XP2::m_CollectionIndex, &Government_XP2::SetCollectionIndex, "0x22d1fe0");
    check_set(&Government_XP2::m_Favor, &Government_XP2::SetFavor, "0x2236840");
    check_get(&GovernorPromotion::m_DatabaseRowId, &GovernorPromotion::GetDatabaseRowId, "0x2294fd0");
    check_set(&GovernorPromotion::m_DatabaseRowId, &GovernorPromotion::SetDatabaseRowId, "0x2236d60");
    check_set(&GovernorPromotion::m_CollectionIndex, &GovernorPromotion::SetCollectionIndex, "0x22d5bd0");
    check_set(&GovernorPromotion::m_BaseAbility, &GovernorPromotion::SetIsBaseAbility, "0x2236d70");
    check_set(&GovernorPromotion::m_Column, &GovernorPromotion::SetColumn, "0x2236d80");
    check_get(&GovernorPromotion::m_GovernorPromotionTypeHash, &GovernorPromotion::GetGovernorPromotionTypeHash, "0x2dcec20");
    check_get(&GovernorPromotion::m_Level, &GovernorPromotion::GetLevel, "0x21d5d10");
    check_set(&GovernorPromotion::m_Level, &GovernorPromotion::SetLevel, "0x2236d90");
    check_set(&GovernorPromotion::m_GovernorCollection, &GovernorPromotion::SetGovernorCollection, "0x2295920");
    check_set(&GovernorPromotion::m_PrereqGovernorPromotions, &GovernorPromotion::SetPrereqGovernorPromotions, "0x22959e0");
    check_get(&GovernorPromotionCondition::m_DatabaseRowId, &GovernorPromotionCondition::GetDatabaseRowId, "0x2295a20");
    check_set(&GovernorPromotionCondition::m_DatabaseRowId, &GovernorPromotionCondition::SetDatabaseRowId, "0x2237060");
    check_set(&GovernorPromotionCondition::m_CollectionIndex, &GovernorPromotionCondition::SetCollectionIndex, "0x22d63e0");
    check_get(&GovernorPromotionCondition::m_GovernorPromotionTypeHash, &GovernorPromotionCondition::GetTypeHash, "0x22d6910");
    check_set(&GovernorPromotionCondition::m_HiddenWithoutPrereqs, &GovernorPromotionCondition::SetIsHiddenWithoutPrereqs, "0x2237070");
    check_set(&GovernorPromotionCondition::m_EarliestGameEraReference, &GovernorPromotionCondition::SetEarliestGameEraReference, "0x2295a40");
    check_get(&GovernorPromotionModifier::m_DatabaseRowId, &GovernorPromotionModifier::GetDatabaseRowId, "0x2295a80");
    check_set(&GovernorPromotionModifier::m_DatabaseRowId, &GovernorPromotionModifier::SetDatabaseRowId, "0x22371e0");
    check_set(&GovernorPromotionModifier::m_CollectionIndex, &GovernorPromotionModifier::SetCollectionIndex, "0x22d6bf0");
    check_set(&GovernorPromotionModifier::m_GovernorPromotionReference, &GovernorPromotionModifier::SetGovernorPromotionReference, "0x2295aa0");
    check_get(&GovernorReplace::m_DatabaseRowId, &GovernorReplace::GetDatabaseRowId, "0x2295ae0");
    check_set(&GovernorReplace::m_DatabaseRowId, &GovernorReplace::SetDatabaseRowId, "0x2237430");
    check_set(&GovernorReplace::m_CollectionIndex, &GovernorReplace::SetCollectionIndex, "0x22d74f0");
    check_set(&GovernorReplace::m_BaseGovernorReference, &GovernorReplace::SetBaseGovernorReference, "0x2295b00");
    check_set(&GovernorReplace::m_ReplacementGovernorReference, &GovernorReplace::SetReplacementGovernorReference, "0x2295b30");
    check_set(&Governor_XP2::m_DatabaseRowId, &Governor_XP2::SetDatabaseRowId, "0x2237680");
    check_set(&Governor_XP2::m_CollectionIndex, &Governor_XP2::SetCollectionIndex, "0x22d4880");
    check_set(&Governor_XP2::m_AssignToMajor, &Governor_XP2::SetIsAssignToMajor, "0x2237690");
    check_get(&GreatPersonClass::m_DatabaseRowId, &GreatPersonClass::GetDatabaseRowId, "0x2287690");
    check_set(&GreatPersonClass::m_DatabaseRowId, &GreatPersonClass::SetDatabaseRowId, "0x22377b0");
    check_set(&GreatPersonClass::m_CollectionIndex, &GreatPersonClass::SetCollectionIndex, "0x22d7810");
    check_set(&GreatPersonClass::m_AvailableInTimeline, &GreatPersonClass::SetIsAvailableInTimeline, "0x22377c0");
    check_set(&GreatPersonClass::m_GenerateDuplicateIndividuals, &GreatPersonClass::SetIsGenerateDuplicateIndividuals, "0x22377d0");
    check_set(&GreatPersonClass::m_MaxPlayerInstances, &GreatPersonClass::SetMaxPlayerInstances, "0x22377e0");
    check_set(&GreatPersonClass::m_DistrictReference, &GreatPersonClass::SetDistrictReference, "0x2295b80");
    check_set(&GreatPersonClass::m_ExclusionReference, &GreatPersonClass::SetExclusionReference, "0x2295e60");
    check_set(&GreatPersonClass::m_PseudoYieldReference, &GreatPersonClass::SetPseudoYieldReference, "0x2295f20");
    check_set(&GreatPersonClass::m_UnitReference, &GreatPersonClass::SetUnitReference, "0x2295f50");
    check_get(&GreatPersonIndividual::m_DatabaseRowId, &GreatPersonIndividual::GetDatabaseRowId, "0x228cce0");
    check_set(&GreatPersonIndividual::m_DatabaseRowId, &GreatPersonIndividual::SetDatabaseRowId, "0x2237eb0");
    check_set(&GreatPersonIndividual::m_CollectionIndex, &GreatPersonIndividual::SetCollectionIndex, "0x22d8020");
    check_set(&GreatPersonIndividual::m_ActionCharges, &GreatPersonIndividual::SetActionCharges, "0x2237ec0");
    check_set(&GreatPersonIndividual::m_ActionEffectTileHighlighting, &GreatPersonIndividual::SetIsActionEffectTileHighlighting, "0x2237ed0");
    check_set(&GreatPersonIndividual::m_ActionRequiresAdjacentBarbarianUnit, &GreatPersonIndividual::SetIsActionRequiresAdjacentBarbarianUnit, "0x2237ef0");
    check_set(&GreatPersonIndividual::m_ActionRequiresAdjacentMountain, &GreatPersonIndividual::SetIsActionRequiresAdjacentMountain, "0x2237f10");
    check_set(&GreatPersonIndividual::m_ActionRequiresAdjacentOwnedTile, &GreatPersonIndividual::SetIsActionRequiresAdjacentOwnedTile, "0x2237f30");
    check_set(&GreatPersonIndividual::m_ActionRequiresCityStateTerritory, &GreatPersonIndividual::SetIsActionRequiresCityStateTerritory, "0x2237f50");
    check_set(&GreatPersonIndividual::m_ActionRequiresEnemyMilitaryUnitWithinXTiles, &GreatPersonIndividual::SetActionRequiresEnemyMilitaryUnitWithinXTiles, "0x2237f70");
    check_set(&GreatPersonIndividual::m_ActionRequiresEnemyTerritory, &GreatPersonIndividual::SetIsActionRequiresEnemyTerritory, "0x2237f80");
    check_set(&GreatPersonIndividual::m_ActionRequiresGoldCost, &GreatPersonIndividual::SetActionRequiresGoldCost, "0x2237fa0");
    check_set(&GreatPersonIndividual::m_ActionRequiresIncompleteSpaceRaceProject, &GreatPersonIndividual::SetIsActionRequiresIncompleteSpaceRaceProject, "0x2237fb0");
    check_set(&GreatPersonIndividual::m_ActionRequiresIncompleteWonder, &GreatPersonIndividual::SetIsActionRequiresIncompleteWonder, "0x2237fd0");
    check_set(&GreatPersonIndividual::m_ActionRequiresLandMilitaryUnitWithinXTiles, &GreatPersonIndividual::SetActionRequiresLandMilitaryUnitWithinXTiles, "0x2237ff0");
    check_set(&GreatPersonIndividual::m_ActionRequiresNoMilitaryUnit, &GreatPersonIndividual::SetIsActionRequiresNoMilitaryUnit, "0x2238000");
    check_set(&GreatPersonIndividual::m_ActionRequiresNonHostileTerritory, &GreatPersonIndividual::SetIsActionRequiresNonHostileTerritory, "0x2238020");
    check_set(&GreatPersonIndividual::m_ActionRequiresOnOrAdjacentNaturalWonder, &GreatPersonIndividual::SetIsActionRequiresOnOrAdjacentNaturalWonder, "0x2238040");
    check_set(&GreatPersonIndividual::m_ActionRequiresOwnedTile, &GreatPersonIndividual::SetIsActionRequiresOwnedTile, "0x2238060");
    check_set(&GreatPersonIndividual::m_ActionRequiresPlayerRelicSlot, &GreatPersonIndividual::SetIsActionRequiresPlayerRelicSlot, "0x2238080");
    check_set(&GreatPersonIndividual::m_ActionRequiresSuzerainTerritory, &GreatPersonIndividual::SetIsActionRequiresSuzerainTerritory, "0x22380a0");
    check_set(&GreatPersonIndividual::m_ActionRequiresUnitCanGainExperience, &GreatPersonIndividual::SetIsActionRequiresUnitCanGainExperience, "0x22380c0");
    check_set(&GreatPersonIndividual::m_ActionRequiresUnownedTile, &GreatPersonIndividual::SetIsActionRequiresUnownedTile, "0x22380e0");
    check_set(&GreatPersonIndividual::m_ActionRequiresVisibleLuxury, &GreatPersonIndividual::SetIsActionRequiresVisibleLuxury, "0x2238100");
    check_get(&GreatPersonIndividual::m_AreaHighlightRadius, &GreatPersonIndividual::GetAreaHighlightRadius, "0x2803540");
    check_set(&GreatPersonIndividual::m_AreaHighlightRadius, &GreatPersonIndividual::SetAreaHighlightRadius, "0x2238120");
    check_set(&GreatPersonIndividual::m_ActionRequiresCityGreatWorkObjectTypeReference, &GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectTypeReference, "0x2295fa0");
    check_set(&GreatPersonIndividual::m_ActionRequiresCompletedDistrictReference, &GreatPersonIndividual::SetActionRequiresCompletedDistrictReference, "0x2295fd0");
    check_set(&GreatPersonIndividual::m_ActionRequiresMissingBuildingTypeReference, &GreatPersonIndividual::SetActionRequiresMissingBuildingTypeReference, "0x2296000");
    check_set(&GreatPersonIndividual::m_ActionRequiresOnOrAdjacentFeatureTypeReference, &GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureTypeReference, "0x2296030");
    check_set(&GreatPersonIndividual::m_EraReference, &GreatPersonIndividual::SetEraReference, "0x2296060");
    check_set(&GreatPersonIndividual::m_GreatPersonClassReference, &GreatPersonIndividual::SetGreatPersonClassReference, "0x2296090");
    check_set(&GreatPersonIndividual::m_GreatWorkCollection, &GreatPersonIndividual::SetGreatWorkCollection, "0x2296380");
    check_get(&GreatWork::m_DatabaseRowId, &GreatWork::GetDatabaseRowId, "0x2296140");
    check_set(&GreatWork::m_DatabaseRowId, &GreatWork::SetDatabaseRowId, "0x22389a0");
    check_set(&GreatWork::m_CollectionIndex, &GreatWork::SetCollectionIndex, "0x22d8840");
    check_set(&GreatWork::m_Tourism, &GreatWork::SetTourism, "0x22389b0");
    check_get(&GreatWork::m_BuildingCollection, &GreatWork::GetBuildingCollection, "0x26d7520");
    check_set(&GreatWork::m_BuildingCollection, &GreatWork::SetBuildingCollection, "0x2296460");
    check_set(&GreatWork::m_EraReference, &GreatWork::SetEraReference, "0x2296490");
    check_get(&GreatWork::m_GreatPersonReference, &GreatWork::GetGreatPersonReference, "0x20591c0");
    check_set(&GreatWork::m_GreatPersonReference, &GreatWork::SetGreatPersonReference, "0x22964c0");
    check_set(&GreatWork::m_GreatWorkObjectReference, &GreatWork::SetGreatWorkObjectReference, "0x22964f0");
    check_set(&GreatWork::m_YieldChanges, &GreatWork::SetYieldChanges, "0x22967e0");
    check_get(&GreatWorkObjectType::m_DatabaseRowId, &GreatWorkObjectType::GetDatabaseRowId, "0x2287770");
    check_set(&GreatWorkObjectType::m_DatabaseRowId, &GreatWorkObjectType::SetDatabaseRowId, "0x2239030");
    check_set(&GreatWorkObjectType::m_CollectionIndex, &GreatWorkObjectType::SetCollectionIndex, "0x22da9d0");
    check_set(&GreatWorkObjectType::m_Value, &GreatWorkObjectType::SetValue, "0x2239040");
    check_set(&GreatWorkObjectType::m_BuildingCollection, &GreatWorkObjectType::SetBuildingCollection, "0x22968c0");
    check_get(&GreatWorkObjectType::m_PseudoYieldReference, &GreatWorkObjectType::GetPseudoYieldReference, "0x203b900");
    check_set(&GreatWorkObjectType::m_PseudoYieldReference, &GreatWorkObjectType::SetPseudoYieldReference, "0x22968f0");
    check_get(&GreatWorkSlotType::m_DatabaseRowId, &GreatWorkSlotType::GetDatabaseRowId, "0x22969d0");
    check_set(&GreatWorkSlotType::m_DatabaseRowId, &GreatWorkSlotType::SetDatabaseRowId, "0x22392c0");
    check_set(&GreatWorkSlotType::m_CollectionIndex, &GreatWorkSlotType::SetCollectionIndex, "0x22db1e0");
    check_set(&GreatWork_MODE::m_DatabaseRowId, &GreatWork_MODE::SetDatabaseRowId, "0x22393c0");
    check_set(&GreatWork_MODE::m_CollectionIndex, &GreatWork_MODE::SetCollectionIndex, "0x22d98a0");
    check_get(&GreatWork_ValidSubType::m_DatabaseRowId, &GreatWork_ValidSubType::GetDatabaseRowId, "0x2296930");
    check_set(&GreatWork_ValidSubType::m_DatabaseRowId, &GreatWork_ValidSubType::SetDatabaseRowId, "0x2239430");
    check_set(&GreatWork_ValidSubType::m_CollectionIndex, &GreatWork_ValidSubType::SetCollectionIndex, "0x22da0b0");
    check_get(&GreatWork_ValidSubType::m_ObjectReference, &GreatWork_ValidSubType::GetObjectReference, "0x205ae10");
    check_set(&GreatWork_ValidSubType::m_ObjectReference, &GreatWork_ValidSubType::SetObjectReference, "0x2296950");
    check_get(&GreatWork_ValidSubType::m_SlotReference, &GreatWork_ValidSubType::GetSlotReference, "0x205adf0");
    check_set(&GreatWork_ValidSubType::m_SlotReference, &GreatWork_ValidSubType::SetSlotReference, "0x22969e0");
    check_get(&GreatWork_YieldChange::m_DatabaseRowId, &GreatWork_YieldChange::GetDatabaseRowId, "0x22965a0");
    check_set(&GreatWork_YieldChange::m_DatabaseRowId, &GreatWork_YieldChange::SetDatabaseRowId, "0x22396a0");
    check_set(&GreatWork_YieldChange::m_CollectionIndex, &GreatWork_YieldChange::SetCollectionIndex, "0x22da3b0");
    check_set(&GreatWork_YieldChange::m_YieldChange, &GreatWork_YieldChange::SetYieldChange, "0x22396b0");
    check_set(&GreatWork_YieldChange::m_YieldReference, &GreatWork_YieldChange::SetYieldReference, "0x2296a30");
    check_set(&Happiness::m_DatabaseRowId, &Happiness::SetDatabaseRowId, "0x2239840");
    check_set(&Happiness::m_CollectionIndex, &Happiness::SetCollectionIndex, "0x22dba10");
    check_set(&Happiness::m_GrowthModifier, &Happiness::SetGrowthModifier, "0x2239850");
    check_set(&Happiness::m_MaximumAmenityScore, &Happiness::SetMaximumAmenityScore, "0x2239880");
    check_set(&Happiness::m_MinimumAmenityScore, &Happiness::SetMinimumAmenityScore, "0x2239890");
    check_set(&Happiness::m_NonFoodYieldModifier, &Happiness::SetNonFoodYieldModifier, "0x22398a0");
    check_set(&Happiness::m_RebellionPoints, &Happiness::SetRebellionPoints, "0x22398b0");
    check_set(&Happiness_XP1::m_DatabaseRowId, &Happiness_XP1::SetDatabaseRowId, "0x2239900");
    check_set(&Happiness_XP1::m_CollectionIndex, &Happiness_XP1::SetCollectionIndex, "0x22dc240");
    check_set(&Happiness_XP1::m_IdentityPerTurnChange, &Happiness_XP1::SetIdentityPerTurnChange, "0x2239910");
    check_pair(&HeroClass::SetDatabaseRowId, &HeroClass::GetDatabaseRowId, "0x2296a70", "0x2239a40");
    check_pair(&HeroClass::SetCollectionIndex, &HeroClass::GetCollectionIndex, "0x20e32f0", "0x22dca70");
    check_pair(&HeroClass::SetDiscoveryMinEraReference, &HeroClass::GetDiscoveryMinEraReference, "0x269ed80", "0x2296a90");
    check_pair(&HeroClass::SetUnitReference, &HeroClass::GetUnitReference, "0x265a6a0", "0x2296ac0");
    check_pair(&HeroClassProgression::SetDatabaseRowId, &HeroClassProgression::GetDatabaseRowId, "0x2296b00", "0x2239cd0");
    check_pair(&HeroClassProgression::SetAbilityCharges, &HeroClassProgression::GetAbilityCharges, "0x265b1a0", "0x2239ce0");
    check_pair(&HeroClassProgression::SetCombatStrength, &HeroClassProgression::GetCombatStrength, "0x265b160", "0x2239cf0");
    check_pair(&HeroClassProgression::SetRangedCombatStrength, &HeroClassProgression::GetRangedCombatStrength, "0x265b180", "0x2239d00");
    check_pair(&HeroClassUnitCommand::SetDatabaseRowId, &HeroClassUnitCommand::GetDatabaseRowId, "0x2296bb0", "0x2239e80");
    check_pair(&HeroClassUnitCommand::SetIsPassive, &HeroClassUnitCommand::IsPassive, "0x265b350", "0x2239e90");
    check_pair(&HeroClassUnitCommand::SetHeroClassReference, &HeroClassUnitCommand::GetHeroClassReference, "0x265b340", "0x2296bd0");
    check_get(&Improvement::m_DatabaseRowId, &Improvement::GetDatabaseRowId, "0x2282070");
    check_set(&Improvement::m_DatabaseRowId, &Improvement::SetDatabaseRowId, "0x223a2e0");
    check_set(&Improvement::m_CollectionIndex, &Improvement::SetCollectionIndex, "0x22dd8a0");
    check_set(&Improvement::m_AdjacentSeaResource, &Improvement::SetIsAdjacentSeaResource, "0x223a2f0");
    check_set(&Improvement::m_AdjacentToLand, &Improvement::SetIsAdjacentToLand, "0x223a310");
    check_set(&Improvement::m_AirSlots, &Improvement::SetAirSlots, "0x223a330");
    check_set(&Improvement::m_Appeal, &Improvement::SetAppeal, "0x223a340");
    check_set(&Improvement::m_BarbarianCamp, &Improvement::SetIsBarbarianCamp, "0x223a350");
    check_set(&Improvement::m_Buildable, &Improvement::SetIsBuildable, "0x223a370");
    check_set(&Improvement::m_BuildInLine, &Improvement::SetIsBuildInLine, "0x223a390");
    check_set(&Improvement::m_BuildOnFrontier, &Improvement::SetIsBuildOnFrontier, "0x223a3b0");
    check_set(&Improvement::m_CanBuildOutsideTerritory, &Improvement::SetIsCanBuildOutsideTerritory, "0x223a3d0");
    check_set(&Improvement::m_Capturable, &Improvement::SetIsCapturable, "0x223a3f0");
    check_set(&Improvement::m_Coast, &Improvement::SetIsCoast, "0x223a410");
    check_set(&Improvement::m_DefenseModifier, &Improvement::SetDefenseModifier, "0x223a430");
    check_set(&Improvement::m_DispersalGold, &Improvement::SetDispersalGold, "0x223a440");
    check_set(&Improvement::m_EnforceTerrain, &Improvement::SetIsEnforceTerrain, "0x223a450");
    check_set(&Improvement::m_Goody, &Improvement::SetIsGoody, "0x223a470");
    check_set(&Improvement::m_GoodyNotify, &Improvement::SetIsGoodyNotify, "0x223a490");
    check_set(&Improvement::m_GoodyRange, &Improvement::SetGoodyRange, "0x223a4b0");
    check_set(&Improvement::m_GrantFortification, &Improvement::SetGrantFortification, "0x223a4c0");
    check_set(&Improvement::m_Housing, &Improvement::SetHousing, "0x223a4d0");
    check_set(&Improvement::m_MinimumAppeal, &Improvement::SetMinimumAppeal, "0x223a4e0");
    check_set(&Improvement::m_MovementChange, &Improvement::SetMovementChange, "0x223a4f0");
    check_set(&Improvement::m_NoAdjacentSpecialtyDistrict, &Improvement::SetIsNoAdjacentSpecialtyDistrict, "0x223a500");
    check_set(&Improvement::m_OnePerCity, &Improvement::SetIsOnePerCity, "0x223a520");
    check_set(&Improvement::m_OnlyOpenBorders, &Improvement::SetIsOnlyOpenBorders, "0x223a540");
    check_set(&Improvement::m_PlunderAmount, &Improvement::SetPlunderAmount, "0x223a560");
    check_set(&Improvement::m_ReligiousUnitHealRate, &Improvement::SetReligiousUnitHealRate, "0x223a570");
    check_set(&Improvement::m_Removable, &Improvement::SetIsRemovable, "0x223a580");
    check_set(&Improvement::m_RemoveOnEntry, &Improvement::SetIsRemoveOnEntry, "0x223a5a0");
    check_set(&Improvement::m_RequiresAdjacentBonusOrLuxury, &Improvement::SetIsRequiresAdjacentBonusOrLuxury, "0x223a5c0");
    check_set(&Improvement::m_RequiresAdjacentLuxury, &Improvement::SetIsRequiresAdjacentLuxury, "0x223a5e0");
    check_set(&Improvement::m_RequiresRiver, &Improvement::SetRequiresRiver, "0x223a600");
    check_set(&Improvement::m_SameAdjacentValid, &Improvement::SetIsSameAdjacentValid, "0x223a610");
    check_set(&Improvement::m_TilesPerGoody, &Improvement::SetTilesPerGoody, "0x223a630");
    check_set(&Improvement::m_TilesRequired, &Improvement::SetTilesRequired, "0x223a640");
    check_set(&Improvement::m_ValidAdjacentTerrainAmount, &Improvement::SetValidAdjacentTerrainAmount, "0x223a650");
    check_get(&Improvement::m_WeaponSlots, &Improvement::GetWeaponSlots, "0x281fc20");
    check_set(&Improvement::m_WeaponSlots, &Improvement::SetWeaponSlots, "0x223a660");
    check_set(&Improvement::m_Workable, &Improvement::SetIsWorkable, "0x223a670");
    check_set(&Improvement::m_YieldFromAppealPercent, &Improvement::SetYieldFromAppealPercent, "0x223a690");
    check_set(&Improvement::m_AdjacencyYieldChanges, &Improvement::SetAdjacencyYieldChanges, "0x2296f70");
    check_set(&Improvement::m_BonusYieldChanges, &Improvement::SetBonusYieldChanges, "0x22972f0");
    check_set(&Improvement::m_InvalidAdjacentFeature, &Improvement::SetInvalidAdjacentFeature, "0x2297670");
    check_set(&Improvement::m_PrereqCivicReference, &Improvement::SetPrereqCivicReference, "0x2297730");
    check_set(&Improvement::m_PrereqTechReference, &Improvement::SetPrereqTechReference, "0x2297760");
    check_get(&Improvement::m_TourismCollection, &Improvement::GetTourismCollection, "0x21d5e30");
    check_set(&Improvement::m_TourismCollection, &Improvement::SetTourismCollection, "0x2297790");
    check_set(&Improvement::m_TraitReference, &Improvement::SetTraitReference, "0x22977c0");
    check_set(&Improvement::m_ValidAdjacentResources, &Improvement::SetValidAdjacentResources, "0x2297ab0");
    check_set(&Improvement::m_ValidAdjacentTerrains, &Improvement::SetValidAdjacentTerrains, "0x2297e30");
    check_set(&Improvement::m_ValidBuildUnits, &Improvement::SetValidBuildUnits, "0x22981b0");
    check_set(&Improvement::m_ValidFeatures, &Improvement::SetValidFeatures, "0x2298270");
    check_set(&Improvement::m_ValidResources, &Improvement::SetValidResources, "0x2298560");
    check_set(&Improvement::m_ValidTerrains, &Improvement::SetValidTerrains, "0x2298620");
    check_set(&Improvement::m_YieldChanges, &Improvement::SetYieldChanges, "0x2298910");
    check_set(&Improvement::m_YieldFromAppealReference, &Improvement::SetYieldFromAppealReference, "0x22989d0");
    check_get(&Improvement_Adjacency::m_DatabaseRowId, &Improvement_Adjacency::GetDatabaseRowId, "0x2296d30");
    check_set(&Improvement_Adjacency::m_DatabaseRowId, &Improvement_Adjacency::SetDatabaseRowId, "0x223b810");
    check_set(&Improvement_Adjacency::m_CollectionIndex, &Improvement_Adjacency::SetCollectionIndex, "0x22de090");
    check_set(&Improvement_Adjacency::m_YieldChangeReference, &Improvement_Adjacency::SetYieldChangeReference, "0x2298a20");
    check_get(&Improvement_BonusYieldChange::m_DatabaseRowId, &Improvement_BonusYieldChange::GetDatabaseRowId, "0x22970b0");
    check_set(&Improvement_BonusYieldChange::m_DatabaseRowId, &Improvement_BonusYieldChange::SetDatabaseRowId, "0x223b9b0");
    check_set(&Improvement_BonusYieldChange::m_CollectionIndex, &Improvement_BonusYieldChange::SetCollectionIndex, "0x22de390");
    check_set(&Improvement_BonusYieldChange::m_BonusYieldChange, &Improvement_BonusYieldChange::SetBonusYieldChange, "0x223b9c0");
    check_set(&Improvement_BonusYieldChange::m_Id, &Improvement_BonusYieldChange::SetId, "0x223b9d0");
    check_set(&Improvement_BonusYieldChange::m_ImprovementReference, &Improvement_BonusYieldChange::SetImprovementReference, "0x2298a70");
    check_set(&Improvement_BonusYieldChange::m_PrereqCivicReference, &Improvement_BonusYieldChange::SetPrereqCivicReference, "0x2298aa0");
    check_set(&Improvement_BonusYieldChange::m_PrereqTechReference, &Improvement_BonusYieldChange::SetPrereqTechReference, "0x2298ad0");
    check_set(&Improvement_BonusYieldChange::m_YieldReference, &Improvement_BonusYieldChange::SetYieldReference, "0x2298b00");
    check_get(&Improvement_InvalidAdjacentFeature::m_DatabaseRowId, &Improvement_InvalidAdjacentFeature::GetDatabaseRowId, "0x2297430");
    check_set(&Improvement_InvalidAdjacentFeature::m_DatabaseRowId, &Improvement_InvalidAdjacentFeature::SetDatabaseRowId, "0x223be40");
    check_set(&Improvement_InvalidAdjacentFeature::m_CollectionIndex, &Improvement_InvalidAdjacentFeature::SetCollectionIndex, "0x22de690");
    check_set(&Improvement_InvalidAdjacentFeature::m_FeatureReference, &Improvement_InvalidAdjacentFeature::SetFeatureReference, "0x2298b50");
    check_set(&Improvement_InvalidAdjacentFeature::m_ImprovementReference, &Improvement_InvalidAdjacentFeature::SetImprovementReference, "0x2298b80");
    check_set(&Improvement_MODE::m_DatabaseRowId, &Improvement_MODE::SetDatabaseRowId, "0x223c090");
    check_set(&Improvement_MODE::m_CollectionIndex, &Improvement_MODE::SetCollectionIndex, "0x22de9b0");
    check_get(&Improvement_MODE::m_Corporation, &Improvement_MODE::IsCorporation, "0x264cab0");
    check_set(&Improvement_MODE::m_Corporation, &Improvement_MODE::SetIsCorporation, "0x223c0a0");
    check_set(&Improvement_MODE::m_Industry, &Improvement_MODE::SetIsIndustry, "0x223c0b0");
    check_get(&Improvement_Tourism::m_DatabaseRowId, &Improvement_Tourism::GetDatabaseRowId, "0x2288860");
    check_set(&Improvement_Tourism::m_DatabaseRowId, &Improvement_Tourism::SetDatabaseRowId, "0x223c150");
    check_set(&Improvement_Tourism::m_CollectionIndex, &Improvement_Tourism::SetCollectionIndex, "0x22df1e0");
    check_get(&Improvement_Tourism::m_ScalingFactor, &Improvement_Tourism::GetScalingFactor, "0x21d5e70");
    check_set(&Improvement_Tourism::m_ScalingFactor, &Improvement_Tourism::SetScalingFactor, "0x223c160");
    check_get(&Improvement_Tourism::m_ImprovementReference, &Improvement_Tourism::GetImprovementReference, "0x21d6290");
    check_set(&Improvement_Tourism::m_ImprovementReference, &Improvement_Tourism::SetImprovementReference, "0x2298bd0");
    check_set(&Improvement_Tourism::m_PrereqCivicReference, &Improvement_Tourism::SetPrereqCivicReference, "0x2298c00");
    check_set(&Improvement_Tourism::m_PrereqTechReference, &Improvement_Tourism::SetPrereqTechReference, "0x2298c30");
    check_get(&Improvement_ValidAdjacentResource::m_DatabaseRowId, &Improvement_ValidAdjacentResource::GetDatabaseRowId, "0x2297870");
    check_set(&Improvement_ValidAdjacentResource::m_DatabaseRowId, &Improvement_ValidAdjacentResource::SetDatabaseRowId, "0x223c4d0");
    check_set(&Improvement_ValidAdjacentResource::m_CollectionIndex, &Improvement_ValidAdjacentResource::SetCollectionIndex, "0x22df9f0");
    check_set(&Improvement_ValidAdjacentResource::m_ImprovementReference, &Improvement_ValidAdjacentResource::SetImprovementReference, "0x2298c80");
    check_set(&Improvement_ValidAdjacentResource::m_ResourceReference, &Improvement_ValidAdjacentResource::SetResourceReference, "0x2298cb0");
    check_get(&Improvement_ValidAdjacentTerrain::m_DatabaseRowId, &Improvement_ValidAdjacentTerrain::GetDatabaseRowId, "0x2297bf0");
    check_set(&Improvement_ValidAdjacentTerrain::m_DatabaseRowId, &Improvement_ValidAdjacentTerrain::SetDatabaseRowId, "0x223c740");
    check_set(&Improvement_ValidAdjacentTerrain::m_CollectionIndex, &Improvement_ValidAdjacentTerrain::SetCollectionIndex, "0x22dfcf0");
    check_set(&Improvement_ValidAdjacentTerrain::m_ImprovementReference, &Improvement_ValidAdjacentTerrain::SetImprovementReference, "0x2298d00");
    check_set(&Improvement_ValidAdjacentTerrain::m_TerrainReference, &Improvement_ValidAdjacentTerrain::SetTerrainReference, "0x2298d30");
    check_get(&Improvement_ValidBuildUnit::m_DatabaseRowId, &Improvement_ValidBuildUnit::GetDatabaseRowId, "0x2297f70");
    check_set(&Improvement_ValidBuildUnit::m_DatabaseRowId, &Improvement_ValidBuildUnit::SetDatabaseRowId, "0x223c9b0");
    check_set(&Improvement_ValidBuildUnit::m_CollectionIndex, &Improvement_ValidBuildUnit::SetCollectionIndex, "0x22dfff0");
    check_set(&Improvement_ValidBuildUnit::m_ConsumesCharge, &Improvement_ValidBuildUnit::SetIsConsumesCharge, "0x223c9c0");
    check_set(&Improvement_ValidBuildUnit::m_ValidRepairOnly, &Improvement_ValidBuildUnit::SetIsValidRepairOnly, "0x223c9d0");
    check_set(&Improvement_ValidBuildUnit::m_UnitReference, &Improvement_ValidBuildUnit::SetUnitReference, "0x2298d80");
    check_get(&Improvement_ValidFeature::m_DatabaseRowId, &Improvement_ValidFeature::GetDatabaseRowId, "0x2298dc0");
    check_set(&Improvement_ValidFeature::m_DatabaseRowId, &Improvement_ValidFeature::SetDatabaseRowId, "0x223cb70");
    check_set(&Improvement_ValidFeature::m_CollectionIndex, &Improvement_ValidFeature::SetCollectionIndex, "0x22e02f0");
    check_set(&Improvement_ValidFeature::m_FeatureReference, &Improvement_ValidFeature::SetFeatureReference, "0x2298de0");
    check_set(&Improvement_ValidFeature::m_PrereqCivicReference, &Improvement_ValidFeature::SetPrereqCivicReference, "0x2298e10");
    check_set(&Improvement_ValidFeature::m_PrereqTechReference, &Improvement_ValidFeature::SetPrereqTechReference, "0x2298e40");
    check_get(&Improvement_ValidResource::m_DatabaseRowId, &Improvement_ValidResource::GetDatabaseRowId, "0x2298320");
    check_set(&Improvement_ValidResource::m_DatabaseRowId, &Improvement_ValidResource::SetDatabaseRowId, "0x223cee0");
    check_set(&Improvement_ValidResource::m_CollectionIndex, &Improvement_ValidResource::SetCollectionIndex, "0x22e05f0");
    check_set(&Improvement_ValidResource::m_MustRemoveFeature, &Improvement_ValidResource::SetIsMustRemoveFeature, "0x223cef0");
    check_set(&Improvement_ValidResource::m_ImprovementReference, &Improvement_ValidResource::SetImprovementReference, "0x2298e90");
    check_set(&Improvement_ValidResource::m_ResourceReference, &Improvement_ValidResource::SetResourceReference, "0x2298ec0");
    check_get(&Improvement_ValidTerrain::m_DatabaseRowId, &Improvement_ValidTerrain::GetDatabaseRowId, "0x2298f00");
    check_set(&Improvement_ValidTerrain::m_DatabaseRowId, &Improvement_ValidTerrain::SetDatabaseRowId, "0x223d190");
    check_set(&Improvement_ValidTerrain::m_CollectionIndex, &Improvement_ValidTerrain::SetCollectionIndex, "0x22e08f0");
    check_get(&Improvement_ValidTerrain::m_ImprovementReference, &Improvement_ValidTerrain::GetImprovementReference, "0x2194d00");
    check_set(&Improvement_ValidTerrain::m_ImprovementReference, &Improvement_ValidTerrain::SetImprovementReference, "0x2298f20");
    check_set(&Improvement_ValidTerrain::m_PrereqCivicReference, &Improvement_ValidTerrain::SetPrereqCivicReference, "0x2298f50");
    check_set(&Improvement_ValidTerrain::m_PrereqTechReference, &Improvement_ValidTerrain::SetPrereqTechReference, "0x2298f80");
    check_set(&Improvement_ValidTerrain::m_TerrainReference, &Improvement_ValidTerrain::SetTerrainReference, "0x2298fb0");
    check_get(&Improvement_YieldChange::m_DatabaseRowId, &Improvement_YieldChange::GetDatabaseRowId, "0x22986d0");
    check_set(&Improvement_YieldChange::m_DatabaseRowId, &Improvement_YieldChange::SetDatabaseRowId, "0x223d690");
    check_set(&Improvement_YieldChange::m_CollectionIndex, &Improvement_YieldChange::SetCollectionIndex, "0x22e1420");
    check_set(&Improvement_YieldChange::m_YieldChange, &Improvement_YieldChange::SetYieldChange, "0x223d6a0");
    check_set(&Improvement_YieldChange::m_ImprovementReference, &Improvement_YieldChange::SetImprovementReference, "0x2299000");
    check_set(&Improvement_YieldChange::m_YieldReference, &Improvement_YieldChange::SetYieldReference, "0x2299030");
    check_set(&Improvement_YieldsOutsideTerritory::m_DatabaseRowId, &Improvement_YieldsOutsideTerritory::SetDatabaseRowId, "0x223d8f0");
    check_set(&Improvement_YieldsOutsideTerritory::m_CollectionIndex, &Improvement_YieldsOutsideTerritory::SetCollectionIndex, "0x22e1740");
    check_get(&Improvement_YieldsOutsideTerritory::m_ImprovementTypeHash, &Improvement_YieldsOutsideTerritory::GetTypeHash, "0x22e1c70");
    check_get(&Leader::m_DatabaseRowId, &Leader::GetDatabaseRowId, "0x2282d80");
    check_set(&Leader::m_DatabaseRowId, &Leader::SetDatabaseRowId, "0x223da40");
    check_set(&Leader::m_CollectionIndex, &Leader::SetCollectionIndex, "0x22e2270");
    check_get(&Leader::m_IsBarbarianLeader, &Leader::IsIsBarbarianLeader, "0x2104020");
    check_set(&Leader::m_IsBarbarianLeader, &Leader::SetIsIsBarbarianLeader, "0x223da50");
    check_set(&Leader::m_SameSexPercentage, &Leader::SetSameSexPercentage, "0x223da60");
    check_set(&Leader::m_SceneLayers, &Leader::SetSceneLayers, "0x223da70");
    check_set(&Leader::m_CivilizationCollection, &Leader::SetCivilizationCollection, "0x2299330");
    check_set(&Leader::m_InheritLeaderReference, &Leader::SetInheritLeaderReference, "0x22993f0");
    check_set(&Leader::m_PreferredAgendaCollection, &Leader::SetPreferredAgendaCollection, "0x22996d0");
    check_get(&Leader::m_ReligionCollection, &Leader::GetReligionCollection, "0x217a460");
    check_set(&Leader::m_ReligionCollection, &Leader::SetReligionCollection, "0x2299790");
    check_set(&Leader::m_TraitCollection, &Leader::SetTraitCollection, "0x22997c0");
    check_set(&Leader_XP2::m_DatabaseRowId, &Leader_XP2::SetDatabaseRowId, "0x223e110");
    check_set(&Leader_XP2::m_CollectionIndex, &Leader_XP2::SetCollectionIndex, "0x22e2a90");
    check_set(&Leader_XP2::m_OceanStart, &Leader_XP2::SetIsOceanStart, "0x223e120");
    check_set(&LoyaltyLevel::m_DatabaseRowId, &LoyaltyLevel::SetDatabaseRowId, "0x223e1b0");
    check_set(&LoyaltyLevel::m_CollectionIndex, &LoyaltyLevel::SetCollectionIndex, "0x22e35c0");
    check_get(&LoyaltyLevel::m_LoyaltyLevelTypeHash, &LoyaltyLevel::GetTypeHash, "0x22e3af0");
    check_set(&LoyaltyLevel::m_GrowthChange, &LoyaltyLevel::SetGrowthChange, "0x223e1c0");
    check_set(&LoyaltyLevel::m_IdentityChange, &LoyaltyLevel::SetIdentityChange, "0x223e1d0");
    check_set(&LoyaltyLevel::m_LoyaltyMax, &LoyaltyLevel::SetLoyaltyMax, "0x223e1e0");
    check_set(&LoyaltyLevel::m_LoyaltyMin, &LoyaltyLevel::SetLoyaltyMin, "0x223e1f0");
    check_set(&LoyaltyLevel::m_YieldChange, &LoyaltyLevel::SetYieldChange, "0x223e200");
    check_get(&MajorStartingUnit::m_DatabaseRowId, &MajorStartingUnit::GetDatabaseRowId, "0x2291390");
    check_set(&MajorStartingUnit::m_DatabaseRowId, &MajorStartingUnit::SetDatabaseRowId, "0x223e2a0");
    check_set(&MajorStartingUnit::m_CollectionIndex, &MajorStartingUnit::SetCollectionIndex, "0x22e3dd0");
    check_set(&MajorStartingUnit::m_AiOnly, &MajorStartingUnit::SetIsAiOnly, "0x223e2b0");
    check_set(&MajorStartingUnit::m_DifficultyDelta, &MajorStartingUnit::SetDifficultyDelta, "0x223e2c0");
    check_set(&MajorStartingUnit::m_NotStartTile, &MajorStartingUnit::SetIsNotStartTile, "0x223e2d0");
    check_set(&MajorStartingUnit::m_OnDistrictCreated, &MajorStartingUnit::SetIsOnDistrictCreated, "0x223e2e0");
    check_set(&MajorStartingUnit::m_Quantity, &MajorStartingUnit::SetQuantity, "0x223e2f0");
    check_set(&MajorStartingUnit::m_DifficultyReference, &MajorStartingUnit::SetDifficultyReference, "0x2299810");
    check_set(&MajorStartingUnit::m_EraReference, &MajorStartingUnit::SetEraReference, "0x2299840");
    check_set(&MajorStartingUnit::m_UnitReference, &MajorStartingUnit::SetUnitReference, "0x2299870");
    check_get(&Map::m_DatabaseRowId, &Map::GetDatabaseRowId, "0x22998b0");
    check_set(&Map::m_DatabaseRowId, &Map::SetDatabaseRowId, "0x223e690");
    check_set(&Map::m_CollectionIndex, &Map::SetCollectionIndex, "0x22e40f0");
    check_set(&Map::m_Continents, &Map::SetContinents, "0x223e6a0");
    check_set(&Map::m_DefaultPlayers, &Map::SetDefaultPlayers, "0x223e6b0");
    check_set(&Map::m_EstimatedNumCities, &Map::SetEstimatedNumCities, "0x223e6c0");
    check_set(&Map::m_FeatureGrainChange, &Map::SetFeatureGrainChange, "0x223e6d0");
    check_set(&Map::m_FogTilesPerBarbarianCamp, &Map::SetFogTilesPerBarbarianCamp, "0x223e6e0");
    check_set(&Map::m_GridHeight, &Map::SetGridHeight, "0x223e6f0");
    check_set(&Map::m_GridWidth, &Map::SetGridWidth, "0x223e700");
    check_set(&Map::m_NumCitiesPolicyCostMod, &Map::SetNumCitiesPolicyCostMod, "0x223e710");
    check_set(&Map::m_NumCitiesTechCostMod, &Map::SetNumCitiesTechCostMod, "0x223e720");
    check_set(&Map::m_NumCitiesUnhealthPercent, &Map::SetNumCitiesUnhealthPercent, "0x223e730");
    check_set(&Map::m_NumNaturalWonders, &Map::SetNumNaturalWonders, "0x223e740");
    check_set(&Map::m_PlateValue, &Map::SetPlateValue, "0x223e750");
    check_set(&Map::m_ResearchPercent, &Map::SetResearchPercent, "0x223e760");
    check_set(&Map::m_TargetNumCities, &Map::SetTargetNumCities, "0x223e770");
    check_set(&Map::m_TerrainGrainChange, &Map::SetTerrainGrainChange, "0x223e780");
    check_set(&Map::m_UnitNameModifier, &Map::SetUnitNameModifier, "0x223e790");
    check_set(&Map::m_GreatPersonClassesReference, &Map::SetGreatPersonClassesReference, "0x2299b90");
    check_pair(&MapTemperature::SetAverageStartingTemperature, &MapTemperature::GetAverageStartingTemperature, "0x2973ec0", "0x223e970");
    check_get(&Map_GreatPersonClass::m_DatabaseRowId, &Map_GreatPersonClass::GetDatabaseRowId, "0x2299950");
    check_set(&Map_GreatPersonClass::m_DatabaseRowId, &Map_GreatPersonClass::SetDatabaseRowId, "0x223e9f0");
    check_set(&Map_GreatPersonClass::m_CollectionIndex, &Map_GreatPersonClass::SetCollectionIndex, "0x22e4900");
    check_set(&Map_GreatPersonClass::m_MaxWorldInstances, &Map_GreatPersonClass::SetMaxWorldInstances, "0x223ea00");
    check_set(&Map_GreatPersonClass::m_GreatPersonClassReference, &Map_GreatPersonClass::SetGreatPersonClassReference, "0x2299c70");
    check_set(&Map_GreatPersonClass::m_MapSizeReference, &Map_GreatPersonClass::SetMapSizeReference, "0x2299cf0");
    check_set(&Map_XP2::m_DatabaseRowId, &Map_XP2::SetDatabaseRowId, "0x223ec50");
    check_set(&Map_XP2::m_CollectionIndex, &Map_XP2::SetCollectionIndex, "0x22e4c20");
    check_set(&Map_XP2::m_CO2For1DegreeTempRise, &Map_XP2::SetCO2For1DegreeTempRise, "0x223ec60");
    check_set(&Map_XP2::m_DesertPlotCountToLabel, &Map_XP2::SetDesertPlotCountToLabel, "0x223ec70");
    check_set(&Map_XP2::m_LakePlotCountToLabel, &Map_XP2::SetLakePlotCountToLabel, "0x223ec80");
    check_set(&Map_XP2::m_MountainPlotCountToLabel, &Map_XP2::SetMountainPlotCountToLabel, "0x223ec90");
    check_set(&Map_XP2::m_OceanPlotCountToLabel, &Map_XP2::SetOceanPlotCountToLabel, "0x223eca0");
    check_set(&Map_XP2::m_SeaPlotCountToLabel, &Map_XP2::SetSeaPlotCountToLabel, "0x223ecb0");
    check_set(&MinorCivBonus::m_DatabaseRowId, &MinorCivBonus::SetDatabaseRowId, "0x223ed20");
    check_set(&MinorCivBonus::m_CollectionIndex, &MinorCivBonus::SetCollectionIndex, "0x22e5c80");
    check_get(&Moment::m_DatabaseRowId, &Moment::GetDatabaseRowId, "0x2299d30");
    check_set(&Moment::m_DatabaseRowId, &Moment::SetDatabaseRowId, "0x223eee0");
    check_get(&Moment::m_CollectionIndex, &Moment::GetCollectionIndex, "0x295be90");
    check_set(&Moment::m_CollectionIndex, &Moment::SetCollectionIndex, "0x22e6490");
    check_set(&Moment::m_EraScore, &Moment::SetEraScore, "0x223eef0");
    check_get(&Moment::m_InterestLevel, &Moment::GetInterestLevel, "0x2792100");
    check_set(&Moment::m_InterestLevel, &Moment::SetInterestLevel, "0x223ef00");
    check_set(&Moment::m_RepeatTurnCooldown, &Moment::SetRepeatTurnCooldown, "0x223ef10");
    check_set(&Moment::m_CommemorationReference, &Moment::SetCommemorationReference, "0x2299d50");
    check_set(&Moment::m_MaximumGameEraReference, &Moment::SetMaximumGameEraReference, "0x2299d80");
    check_set(&Moment::m_MinimumGameEraReference, &Moment::SetMinimumGameEraReference, "0x2299db0");
    check_set(&Moment::m_ObsoleteEraReference, &Moment::SetObsoleteEraReference, "0x2299de0");
    check_get(&MutuallyExclusiveBuilding::m_DatabaseRowId, &MutuallyExclusiveBuilding::GetDatabaseRowId, "0x22854d0");
    check_set(&MutuallyExclusiveBuilding::m_DatabaseRowId, &MutuallyExclusiveBuilding::SetDatabaseRowId, "0x223f550");
    check_set(&MutuallyExclusiveBuilding::m_CollectionIndex, &MutuallyExclusiveBuilding::SetCollectionIndex, "0x22e8830");
    check_set(&MutuallyExclusiveBuilding::m_BuildingReference, &MutuallyExclusiveBuilding::SetBuildingReference, "0x2299e30");
    check_set(&MutuallyExclusiveBuilding::m_MutuallyExclusiveBuildingReference, &MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference, "0x2299e60");
    check_get(&MutuallyExclusiveDistrict::m_DatabaseRowId, &MutuallyExclusiveDistrict::GetDatabaseRowId, "0x228eb40");
    check_set(&MutuallyExclusiveDistrict::m_DatabaseRowId, &MutuallyExclusiveDistrict::SetDatabaseRowId, "0x223f7c0");
    check_set(&MutuallyExclusiveDistrict::m_CollectionIndex, &MutuallyExclusiveDistrict::SetCollectionIndex, "0x22e8b30");
    check_set(&MutuallyExclusiveDistrict::m_DistrictReference, &MutuallyExclusiveDistrict::SetDistrictReference, "0x2299eb0");
    check_set(&MutuallyExclusiveDistrict::m_MutuallyExclusiveDistrictReference, &MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference, "0x2299ee0");
    check_get(&NamedDesert::m_DatabaseRowId, &NamedDesert::GetDatabaseRowId, "0x2299f20");
    check_set(&NamedDesert::m_DatabaseRowId, &NamedDesert::SetDatabaseRowId, "0x223fa40");
    check_set(&NamedDesert::m_CollectionIndex, &NamedDesert::SetCollectionIndex, "0x22e8e50");
    check_set(&NamedDesert::m_DesertCivilizations, &NamedDesert::SetDesertCivilizations, "0x2299f40");
    check_get(&NamedDesertCivilization::m_DatabaseRowId, &NamedDesertCivilization::GetDatabaseRowId, "0x2299f80");
    check_set(&NamedDesertCivilization::m_DatabaseRowId, &NamedDesertCivilization::SetDatabaseRowId, "0x223fbe0");
    check_set(&NamedDesertCivilization::m_CollectionIndex, &NamedDesertCivilization::SetCollectionIndex, "0x22e9660");
    check_set(&NamedDesertCivilization::m_NamedDesertReference, &NamedDesertCivilization::SetNamedDesertReference, "0x2299ff0");
    check_get(&NamedLake::m_DatabaseRowId, &NamedLake::GetDatabaseRowId, "0x229a030");
    check_set(&NamedLake::m_DatabaseRowId, &NamedLake::SetDatabaseRowId, "0x223fd60");
    check_set(&NamedLake::m_CollectionIndex, &NamedLake::SetCollectionIndex, "0x22e9980");
    check_set(&NamedLake::m_LakeCivilizations, &NamedLake::SetLakeCivilizations, "0x229a050");
    check_get(&NamedLakeCivilization::m_DatabaseRowId, &NamedLakeCivilization::GetDatabaseRowId, "0x229a090");
    check_set(&NamedLakeCivilization::m_DatabaseRowId, &NamedLakeCivilization::SetDatabaseRowId, "0x223ff00");
    check_set(&NamedLakeCivilization::m_CollectionIndex, &NamedLakeCivilization::SetCollectionIndex, "0x22ea190");
    check_set(&NamedLakeCivilization::m_NamedLakeReference, &NamedLakeCivilization::SetNamedLakeReference, "0x229a100");
    check_get(&NamedMountain::m_DatabaseRowId, &NamedMountain::GetDatabaseRowId, "0x229a140");
    check_set(&NamedMountain::m_DatabaseRowId, &NamedMountain::SetDatabaseRowId, "0x2240080");
    check_set(&NamedMountain::m_CollectionIndex, &NamedMountain::SetCollectionIndex, "0x22ea4b0");
    check_set(&NamedMountain::m_MountainCivilizations, &NamedMountain::SetMountainCivilizations, "0x229a160");
    check_get(&NamedMountainCivilization::m_DatabaseRowId, &NamedMountainCivilization::GetDatabaseRowId, "0x229a1a0");
    check_set(&NamedMountainCivilization::m_DatabaseRowId, &NamedMountainCivilization::SetDatabaseRowId, "0x2240220");
    check_set(&NamedMountainCivilization::m_CollectionIndex, &NamedMountainCivilization::SetCollectionIndex, "0x22eacc0");
    check_set(&NamedMountainCivilization::m_NamedMountainReference, &NamedMountainCivilization::SetNamedMountainReference, "0x229a210");
    check_get(&NamedOcean::m_DatabaseRowId, &NamedOcean::GetDatabaseRowId, "0x229a250");
    check_set(&NamedOcean::m_DatabaseRowId, &NamedOcean::SetDatabaseRowId, "0x22403a0");
    check_set(&NamedOcean::m_CollectionIndex, &NamedOcean::SetCollectionIndex, "0x22eafe0");
    check_set(&NamedOcean::m_OceanCivilizations, &NamedOcean::SetOceanCivilizations, "0x229a270");
    check_get(&NamedOceanCivilization::m_DatabaseRowId, &NamedOceanCivilization::GetDatabaseRowId, "0x229a2b0");
    check_set(&NamedOceanCivilization::m_DatabaseRowId, &NamedOceanCivilization::SetDatabaseRowId, "0x2240540");
    check_set(&NamedOceanCivilization::m_CollectionIndex, &NamedOceanCivilization::SetCollectionIndex, "0x22eb7f0");
    check_set(&NamedOceanCivilization::m_NamedOceanReference, &NamedOceanCivilization::SetNamedOceanReference, "0x229a320");
    check_get(&NamedRiver::m_DatabaseRowId, &NamedRiver::GetDatabaseRowId, "0x229a360");
    check_set(&NamedRiver::m_DatabaseRowId, &NamedRiver::SetDatabaseRowId, "0x22406c0");
    check_set(&NamedRiver::m_CollectionIndex, &NamedRiver::SetCollectionIndex, "0x22ebb10");
    check_set(&NamedRiver::m_RiverCivilizations, &NamedRiver::SetRiverCivilizations, "0x229a380");
    check_get(&NamedRiverCivilization::m_DatabaseRowId, &NamedRiverCivilization::GetDatabaseRowId, "0x229a3c0");
    check_set(&NamedRiverCivilization::m_DatabaseRowId, &NamedRiverCivilization::SetDatabaseRowId, "0x2240860");
    check_set(&NamedRiverCivilization::m_CollectionIndex, &NamedRiverCivilization::SetCollectionIndex, "0x22ec320");
    check_set(&NamedRiverCivilization::m_NamedRiverReference, &NamedRiverCivilization::SetNamedRiverReference, "0x229a430");
    check_get(&NamedSea::m_DatabaseRowId, &NamedSea::GetDatabaseRowId, "0x229a470");
    check_set(&NamedSea::m_DatabaseRowId, &NamedSea::SetDatabaseRowId, "0x22409e0");
    check_set(&NamedSea::m_CollectionIndex, &NamedSea::SetCollectionIndex, "0x22ec640");
    check_set(&NamedSea::m_SeaCivilizations, &NamedSea::SetSeaCivilizations, "0x229a490");
    check_get(&NamedSeaCivilization::m_DatabaseRowId, &NamedSeaCivilization::GetDatabaseRowId, "0x229a4d0");
    check_set(&NamedSeaCivilization::m_DatabaseRowId, &NamedSeaCivilization::SetDatabaseRowId, "0x2240b80");
    check_set(&NamedSeaCivilization::m_CollectionIndex, &NamedSeaCivilization::SetCollectionIndex, "0x22ece50");
    check_set(&NamedSeaCivilization::m_NamedSeaReference, &NamedSeaCivilization::SetNamedSeaReference, "0x229a540");
    check_get(&NamedVolcano::m_DatabaseRowId, &NamedVolcano::GetDatabaseRowId, "0x229a580");
    check_set(&NamedVolcano::m_DatabaseRowId, &NamedVolcano::SetDatabaseRowId, "0x2240d00");
    check_set(&NamedVolcano::m_CollectionIndex, &NamedVolcano::SetCollectionIndex, "0x22ed170");
    check_set(&NamedVolcano::m_VolcanoCivilizations, &NamedVolcano::SetVolcanoCivilizations, "0x229a5a0");
    check_get(&NamedVolcanoCivilization::m_DatabaseRowId, &NamedVolcanoCivilization::GetDatabaseRowId, "0x229a5e0");
    check_set(&NamedVolcanoCivilization::m_DatabaseRowId, &NamedVolcanoCivilization::SetDatabaseRowId, "0x2240ea0");
    check_set(&NamedVolcanoCivilization::m_CollectionIndex, &NamedVolcanoCivilization::SetCollectionIndex, "0x22ed980");
    check_set(&NamedVolcanoCivilization::m_NamedVolcanoReference, &NamedVolcanoCivilization::SetNamedVolcanoReference, "0x229a650");
    check_pair(&NodeDefinition::SetCollectionIndex, &NodeDefinition::GetCollectionIndex, "0x26ef090", "0x22edca0");
    check_set(&Notification::m_DatabaseRowId, &Notification::SetDatabaseRowId, "0x2241140");
    check_set(&Notification::m_CollectionIndex, &Notification::SetCollectionIndex, "0x22ee4d0");
    check_set(&Notification::m_AutoActivate, &Notification::SetIsAutoActivate, "0x2241150");
    check_set(&Notification::m_AutoNotify, &Notification::SetIsAutoNotify, "0x2241170");
    check_set(&Notification::m_ExpiresEndOfNextTurn, &Notification::SetIsExpiresEndOfNextTurn, "0x2241190");
    check_set(&Notification::m_ExpiresEndOfTurn, &Notification::SetIsExpiresEndOfTurn, "0x22411b0");
    check_set(&Notification::m_ShowIconSinglePlayer, &Notification::SetIsShowIconSinglePlayer, "0x22411d0");
    check_get(&Notification::m_VisibleInUI, &Notification::IsVisibleInUI, "0x2d2e8c0");
    check_set(&Notification::m_VisibleInUI, &Notification::SetIsVisibleInUI, "0x22411f0");
    check_get(&ObsoletePolicy::m_DatabaseRowId, &ObsoletePolicy::GetDatabaseRowId, "0x229a690");
    check_set(&ObsoletePolicy::m_DatabaseRowId, &ObsoletePolicy::SetDatabaseRowId, "0x2241290");
    check_set(&ObsoletePolicy::m_CollectionIndex, &ObsoletePolicy::SetCollectionIndex, "0x22eece0");
    check_set(&ObsoletePolicy::m_ObsoletePolicyReference, &ObsoletePolicy::SetObsoletePolicyReference, "0x229a6b0");
    check_set(&ObsoletePolicy::m_PolicyReference, &ObsoletePolicy::SetPolicyReference, "0x229a6e0");
    check_set(&ObsoletePolicy::m_RequiresAvailableGreatPersonClassReference, &ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference, "0x229a710");
    check_pair(&PlotEvalCondition::SetDatabaseRowId, &PlotEvalCondition::GetDatabaseRowId, "0x2113010", "0x2241620");
    check_pair(&PlotEvalCondition::SetCollectionIndex, &PlotEvalCondition::GetCollectionIndex, "0x2113000", "0x22ef000");
    check_pair(&PlotEvalCondition::SetGoodValue, &PlotEvalCondition::GetGoodValue, "0x2126cc0", "0x2241630");
    check_pair(&PlotEvalCondition::SetPoorValue, &PlotEvalCondition::GetPoorValue, "0x2126bc0", "0x2241640");
    check_get(&Policy::m_DatabaseRowId, &Policy::GetDatabaseRowId, "0x210c7d0");
    check_set(&Policy::m_DatabaseRowId, &Policy::SetDatabaseRowId, "0x2241750");
    check_set(&Policy::m_CollectionIndex, &Policy::SetCollectionIndex, "0x22ef820");
    check_set(&Policy::m_ExplicitUnlock, &Policy::SetIsExplicitUnlock, "0x2241760");
    check_set(&Policy::m_RequiresGovernmentUnlock, &Policy::SetIsRequiresGovernmentUnlock, "0x2241770");
    check_set(&Policy::m_PolicyModifiers, &Policy::SetPolicyModifiers, "0x229aa20");
    check_set(&Policy::m_PrereqCivicReference, &Policy::SetPrereqCivicReference, "0x229aae0");
    check_set(&Policy::m_PrereqTechReference, &Policy::SetPrereqTechReference, "0x229ab10");
    check_set(&Policy::m_SlotReference, &Policy::SetSlotReference, "0x229ab40");
    check_pair(&PolicyModifier::SetDatabaseRowId, &PolicyModifier::GetDatabaseRowId, "0x229a7e0", "0x2241c10");
    check_set(&Policy_GovernmentExclusive_XP2::m_DatabaseRowId, &Policy_GovernmentExclusive_XP2::SetDatabaseRowId, "0x2241c80");
    check_set(&Policy_GovernmentExclusive_XP2::m_CollectionIndex, &Policy_GovernmentExclusive_XP2::SetCollectionIndex, "0x22f0010");
    check_get(&Policy_XP1::m_DatabaseRowId, &Policy_XP1::GetDatabaseRowId, "0x229ab80");
    check_set(&Policy_XP1::m_DatabaseRowId, &Policy_XP1::SetDatabaseRowId, "0x2241d10");
    check_set(&Policy_XP1::m_CollectionIndex, &Policy_XP1::SetCollectionIndex, "0x22f0330");
    check_set(&Policy_XP1::m_RequiresDarkAge, &Policy_XP1::SetIsRequiresDarkAge, "0x2241d20");
    check_set(&Policy_XP1::m_RequiresGoldenAge, &Policy_XP1::SetIsRequiresGoldenAge, "0x2241d30");
    check_set(&Policy_XP1::m_MaximumGameEraReference, &Policy_XP1::SetMaximumGameEraReference, "0x229aba0");
    check_set(&Policy_XP1::m_MinimumGameEraReference, &Policy_XP1::SetMinimumGameEraReference, "0x229abd0");
    check_set(&PrevailingWind::m_DatabaseRowId, &PrevailingWind::SetDatabaseRowId, "0x2241f80");
    check_set(&PrevailingWind::m_CollectionIndex, &PrevailingWind::SetCollectionIndex, "0x22f0e30");
    check_set(&PrevailingWind::m_MaximumLatitude, &PrevailingWind::SetMaximumLatitude, "0x2241f90");
    check_set(&PrevailingWind::m_MinimumLatitude, &PrevailingWind::SetMinimumLatitude, "0x2241fa0");
    check_set(&PrevailingWind::m_Weight, &PrevailingWind::SetWeight, "0x2241fb0");
    check_get(&ProjectPrereq::m_DatabaseRowId, &ProjectPrereq::GetDatabaseRowId, "0x229aca0");
    check_set(&ProjectPrereq::m_DatabaseRowId, &ProjectPrereq::SetDatabaseRowId, "0x2242dc0");
    check_set(&ProjectPrereq::m_CollectionIndex, &ProjectPrereq::SetCollectionIndex, "0x22f3db0");
    check_set(&ProjectPrereq::m_MinimumPlayerInstances, &ProjectPrereq::SetMinimumPlayerInstances, "0x2242dd0");
    check_set(&ProjectPrereq::m_PrereqProjectReference, &ProjectPrereq::SetPrereqProjectReference, "0x229b810");
    check_get(&ProjectPrereq::m_ProjectReference, &ProjectPrereq::GetProjectReference, "0x21d5fe0");
    check_set(&ProjectPrereq::m_ProjectReference, &ProjectPrereq::SetProjectReference, "0x229b840");
    check_get(&Project_BuildingCost::m_DatabaseRowId, &Project_BuildingCost::GetDatabaseRowId, "0x229b880");
    check_set(&Project_BuildingCost::m_DatabaseRowId, &Project_BuildingCost::SetDatabaseRowId, "0x2243040");
    check_set(&Project_BuildingCost::m_CollectionIndex, &Project_BuildingCost::SetCollectionIndex, "0x22f1940");
    check_set(&Project_BuildingCost::m_ConsumedBuildingReference, &Project_BuildingCost::SetConsumedBuildingReference, "0x229b8a0");
    check_set(&Project_BuildingCost::m_ProjectReference, &Project_BuildingCost::SetProjectReference, "0x229b8d0");
    check_get(&Project_GreatPersonPoint::m_DatabaseRowId, &Project_GreatPersonPoint::GetDatabaseRowId, "0x229b020");
    check_set(&Project_GreatPersonPoint::m_DatabaseRowId, &Project_GreatPersonPoint::SetDatabaseRowId, "0x22432d0");
    check_set(&Project_GreatPersonPoint::m_CollectionIndex, &Project_GreatPersonPoint::SetCollectionIndex, "0x22f1c40");
    check_set(&Project_GreatPersonPoint::m_PointProgressionParam1, &Project_GreatPersonPoint::SetPointProgressionParam1, "0x22432e0");
    check_set(&Project_GreatPersonPoint::m_Points, &Project_GreatPersonPoint::SetPoints, "0x22432f0");
    check_set(&Project_GreatPersonPoint::m_GreatPersonClassReference, &Project_GreatPersonPoint::SetGreatPersonClassReference, "0x229b920");
    check_set(&Project_GreatPersonPoint::m_ProjectReference, &Project_GreatPersonPoint::SetProjectReference, "0x229b950");
    check_set(&Project_MODE::m_DatabaseRowId, &Project_MODE::SetDatabaseRowId, "0x2243580");
    check_set(&Project_MODE::m_CollectionIndex, &Project_MODE::SetCollectionIndex, "0x22f1f60");
    check_get(&Project_ResourceCost::m_DatabaseRowId, &Project_ResourceCost::GetDatabaseRowId, "0x229b990");
    check_set(&Project_ResourceCost::m_DatabaseRowId, &Project_ResourceCost::SetDatabaseRowId, "0x22435f0");
    check_set(&Project_ResourceCost::m_CollectionIndex, &Project_ResourceCost::SetCollectionIndex, "0x22f2770");
    check_set(&Project_ResourceCost::m_StartProductionCost, &Project_ResourceCost::SetStartProductionCost, "0x2243600");
    check_set(&Project_ResourceCost::m_ProjectReference, &Project_ResourceCost::SetProjectReference, "0x229b9b0");
    check_set(&Project_ResourceCost::m_ResourceReference, &Project_ResourceCost::SetResourceReference, "0x229b9e0");
    check_set(&Project_XP1::m_DatabaseRowId, &Project_XP1::SetDatabaseRowId, "0x2243850");
    check_set(&Project_XP1::m_CollectionIndex, &Project_XP1::SetCollectionIndex, "0x22f2a90");
    check_set(&Project_XP1::m_IdentityPerCitizenChange, &Project_XP1::SetIdentityPerCitizenChange, "0x2243860");
    check_set(&Project_XP1::m_UnlocksFromEffect, &Project_XP1::SetIsUnlocksFromEffect, "0x2243870");
    check_get(&Project_XP2::m_DatabaseRowId, &Project_XP2::GetDatabaseRowId, "0x229ba20");
    check_set(&Project_XP2::m_DatabaseRowId, &Project_XP2::SetDatabaseRowId, "0x2243930");
    check_set(&Project_XP2::m_CollectionIndex, &Project_XP2::SetCollectionIndex, "0x22f32b0");
    check_set(&Project_XP2::m_FullyPoweredWhileActive, &Project_XP2::SetIsFullyPoweredWhileActive, "0x2243940");
    check_set(&Project_XP2::m_MaxSimultaneousInstances, &Project_XP2::SetMaxSimultaneousInstances, "0x2243950");
    check_set(&Project_XP2::m_ReligiousPressureModifier, &Project_XP2::SetReligiousPressureModifier, "0x2243960");
    check_set(&Project_XP2::m_RequiredPowerWhileActive, &Project_XP2::SetRequiredPowerWhileActive, "0x2243970");
    check_set(&Project_XP2::m_UnlocksFromEffect, &Project_XP2::SetIsUnlocksFromEffect, "0x2243980");
    check_get(&Project_XP2::m_BuildingCostCollectionReference, &Project_XP2::GetBuildingCostCollectionReference, "0x21d61d0");
    check_set(&Project_XP2::m_BuildingCostCollectionReference, &Project_XP2::SetBuildingCostCollectionReference, "0x229bcf0");
    check_set(&Project_XP2::m_CreateBuildingReference, &Project_XP2::SetCreateBuildingReference, "0x229bdb0");
    check_get(&Project_XP2::m_EmergencyScoreCollectionReference, &Project_XP2::GetEmergencyScoreCollectionReference, "0x21d60f0");
    check_set(&Project_XP2::m_EmergencyScoreCollectionReference, &Project_XP2::SetEmergencyScoreCollectionReference, "0x229bde0");
    check_set(&Project_XP2::m_RequiredBuildingReference, &Project_XP2::SetRequiredBuildingReference, "0x229be10");
    check_get(&Project_YieldConversion::m_DatabaseRowId, &Project_YieldConversion::GetDatabaseRowId, "0x229b4f0");
    check_set(&Project_YieldConversion::m_DatabaseRowId, &Project_YieldConversion::SetDatabaseRowId, "0x2243e50");
    check_set(&Project_YieldConversion::m_CollectionIndex, &Project_YieldConversion::SetCollectionIndex, "0x22f3ab0");
    check_set(&Project_YieldConversion::m_PercentOfProductionRate, &Project_YieldConversion::SetPercentOfProductionRate, "0x2243e60");
    check_set(&Project_YieldConversion::m_ProjectReference, &Project_YieldConversion::SetProjectReference, "0x229be60");
    check_set(&Project_YieldConversion::m_YieldReference, &Project_YieldConversion::SetYieldReference, "0x229be90");
    check_get(&PseudoYield::m_DatabaseRowId, &PseudoYield::GetDatabaseRowId, "0x210f090");
    check_set(&PseudoYield::m_DatabaseRowId, &PseudoYield::SetDatabaseRowId, "0x22441f0");
    check_set(&PseudoYield::m_CollectionIndex, &PseudoYield::SetCollectionIndex, "0x22f5130");
    check_get(&PseudoYield::m_DefaultValue, &PseudoYield::GetDefaultValue, "0x206f390");
    check_set(&PseudoYield::m_DefaultValue, &PseudoYield::SetDefaultValue, "0x2244200");
    check_set(&Quest::m_DatabaseRowId, &Quest::SetDatabaseRowId, "0x2244330");
    check_set(&Quest::m_CollectionIndex, &Quest::SetCollectionIndex, "0x22f5940");
    check_get(&RandomAgenda::m_DatabaseRowId, &RandomAgenda::GetDatabaseRowId, "0x2282650");
    check_set(&RandomAgenda::m_DatabaseRowId, &RandomAgenda::SetDatabaseRowId, "0x2244390");
    check_set(&RandomAgenda::m_CollectionIndex, &RandomAgenda::SetCollectionIndex, "0x22f6170");
    check_get(&RandomAgenda::m_AgendaTypeHash, &RandomAgenda::GetTypeHash, "0x22f66a0");
    check_set(&RandomAgenda::m_GameLimit, &RandomAgenda::SetGameLimit, "0x22443a0");
    check_set(&RandomAgenda::m_AgendaReference, &RandomAgenda::SetAgendaReference, "0x229bee0");
    check_set(&RandomAgenda::m_LeaderCollection, &RandomAgenda::SetLeaderCollection, "0x229c170");
    check_get(&RandomAgendaForCivic::m_DatabaseRowId, &RandomAgendaForCivic::GetDatabaseRowId, "0x229c240");
    check_set(&RandomAgendaForCivic::m_DatabaseRowId, &RandomAgendaForCivic::SetDatabaseRowId, "0x2244730");
    check_set(&RandomAgendaForCivic::m_CollectionIndex, &RandomAgendaForCivic::SetCollectionIndex, "0x22f77d0");
    check_get(&RandomAgendaForCivic::m_CivicTypeHash, &RandomAgendaForCivic::GetTypeHash, "0x22f7d00");
    check_set(&RandomAgendaForCivic::m_NumAgendas, &RandomAgendaForCivic::SetNumAgendas, "0x2244740");
    check_set(&RandomAgendaForCivic::m_AgendaTagCollection, &RandomAgendaForCivic::SetAgendaTagCollection, "0x229c510");
    check_set(&RandomAgendaForCivic::m_CivicReference, &RandomAgendaForCivic::SetCivicReference, "0x229c5d0");
    check_set(&RandomAgendaForCivic::m_VisibilityReference, &RandomAgendaForCivic::SetVisibilityReference, "0x229c660");
    check_get(&RandomAgendaInEra::m_DatabaseRowId, &RandomAgendaInEra::GetDatabaseRowId, "0x229c6a0");
    check_set(&RandomAgendaInEra::m_DatabaseRowId, &RandomAgendaInEra::SetDatabaseRowId, "0x2244af0");
    check_set(&RandomAgendaInEra::m_CollectionIndex, &RandomAgendaInEra::SetCollectionIndex, "0x22f8000");
    check_get(&RandomAgendaInEra::m_EraTypeHash, &RandomAgendaInEra::GetTypeHash, "0x22f8530");
    check_set(&RandomAgendaInEra::m_NumAgendas, &RandomAgendaInEra::SetNumAgendas, "0x2244b00");
    check_set(&RandomAgendaInEra::m_AgendaTagCollection, &RandomAgendaInEra::SetAgendaTagCollection, "0x229c6c0");
    check_set(&RandomAgendaInEra::m_EraReference, &RandomAgendaInEra::SetEraReference, "0x229c6f0");
    check_set(&RandomAgendaInEra::m_VisibilityReference, &RandomAgendaInEra::SetVisibilityReference, "0x229c720");
    check_get(&RandomAgenda_XP2::m_DatabaseRowId, &RandomAgenda_XP2::GetDatabaseRowId, "0x229c760");
    check_set(&RandomAgenda_XP2::m_DatabaseRowId, &RandomAgenda_XP2::SetDatabaseRowId, "0x2244eb0");
    check_set(&RandomAgenda_XP2::m_CollectionIndex, &RandomAgenda_XP2::SetCollectionIndex, "0x22f69a0");
    check_set(&RandomAgenda_XP2::m_RequiresReligion, &RandomAgenda_XP2::SetIsRequiresReligion, "0x2244ec0");
    check_set(&RandomAgenda_XP2::m_AgendaReference, &RandomAgenda_XP2::SetAgendaReference, "0x229c780");
    check_set(&RandomAgenda_XP2::m_RandomAgendaCollection, &RandomAgenda_XP2::SetRandomAgendaCollection, "0x229c7b0");
    check_get(&RandomEvent::m_DatabaseRowId, &RandomEvent::GetDatabaseRowId, "0x229c7f0");
    check_set(&RandomEvent::m_DatabaseRowId, &RandomEvent::SetDatabaseRowId, "0x2245290");
    check_set(&RandomEvent::m_CollectionIndex, &RandomEvent::SetCollectionIndex, "0x22f8830");
    check_set(&RandomEvent::m_AvoidTerritory, &RandomEvent::SetIsAvoidTerritory, "0x22452a0");
    check_set(&RandomEvent::m_ChanceIncreasePerDegree, &RandomEvent::SetChanceIncreasePerDegree, "0x22452c0");
    check_set(&RandomEvent::m_ClimateChangePoints, &RandomEvent::SetClimateChangePoints, "0x22452d0");
    check_set(&RandomEvent::m_Duration, &RandomEvent::SetDuration, "0x22452e0");
    check_set(&RandomEvent::m_FertilityRemovalChance, &RandomEvent::SetFertilityRemovalChance, "0x22452f0");
    check_set(&RandomEvent::m_Global, &RandomEvent::SetIsGlobal, "0x2245300");
    check_set(&RandomEvent::m_HaltsFloodFertility, &RandomEvent::SetIsHaltsFloodFertility, "0x2245320");
    check_set(&RandomEvent::m_HaltsStormFertility, &RandomEvent::SetIsHaltsStormFertility, "0x2245340");
    check_set(&RandomEvent::m_Hexes, &RandomEvent::SetHexes, "0x2245360");
    check_set(&RandomEvent::m_IceLoss, &RandomEvent::SetIceLoss, "0x2245370");
    check_set(&RandomEvent::m_MinTurnAtRisk, &RandomEvent::SetMinTurnAtRisk, "0x2245380");
    check_set(&RandomEvent::m_MitigatedYieldReduction, &RandomEvent::SetMitigatedYieldReduction, "0x2245390");
    check_set(&RandomEvent::m_Movement, &RandomEvent::SetMovement, "0x22453a0");
    check_set(&RandomEvent::m_Severity, &RandomEvent::SetSeverity, "0x22453b0");
    check_set(&RandomEvent::m_Spacing, &RandomEvent::SetSpacing, "0x22453c0");
    check_set(&RandomEvent::m_TargetCities, &RandomEvent::SetIsTargetCities, "0x22453d0");
    check_set(&RandomEvent::m_UnitTriggered, &RandomEvent::SetIsUnitTriggered, "0x22453f0");
    check_set(&RandomEvent::m_DamageCollection, &RandomEvent::SetDamageCollection, "0x229cad0");
    check_set(&RandomEvent::m_FrequencyCollection, &RandomEvent::SetFrequencyCollection, "0x229ce50");
    check_set(&RandomEvent::m_NaturalWonderReference, &RandomEvent::SetNaturalWonderReference, "0x229cf10");
    check_set(&RandomEvent::m_PillagedImprovementCollection, &RandomEvent::SetPillagedImprovementCollection, "0x229d200");
    check_set(&RandomEvent::m_TerrainCollection, &RandomEvent::SetTerrainCollection, "0x229d580");
    check_set(&RandomEvent::m_YieldCollection, &RandomEvent::SetYieldCollection, "0x229d900");
    check_get(&RandomEvent_Damage::m_DatabaseRowId, &RandomEvent_Damage::GetDatabaseRowId, "0x229c890");
    check_set(&RandomEvent_Damage::m_DatabaseRowId, &RandomEvent_Damage::SetDatabaseRowId, "0x2245b80");
    check_set(&RandomEvent_Damage::m_CollectionIndex, &RandomEvent_Damage::SetCollectionIndex, "0x22f9040");
    check_set(&RandomEvent_Damage::m_CoastalLowlandPercentage, &RandomEvent_Damage::SetCoastalLowlandPercentage, "0x2245b90");
    check_set(&RandomEvent_Damage::m_ExtraRangePercentage, &RandomEvent_Damage::SetExtraRangePercentage, "0x2245ba0");
    check_set(&RandomEvent_Damage::m_FalloutDuration, &RandomEvent_Damage::SetFalloutDuration, "0x2245bb0");
    check_set(&RandomEvent_Damage::m_MaxHP, &RandomEvent_Damage::SetMaxHP, "0x2245bc0");
    check_set(&RandomEvent_Damage::m_MaxTurn, &RandomEvent_Damage::SetMaxTurn, "0x2245bd0");
    check_set(&RandomEvent_Damage::m_MinHP, &RandomEvent_Damage::SetMinHP, "0x2245be0");
    check_set(&RandomEvent_Damage::m_MinTurn, &RandomEvent_Damage::SetMinTurn, "0x2245bf0");
    check_set(&RandomEvent_Damage::m_Percentage, &RandomEvent_Damage::SetPercentage, "0x2245c00");
    check_set(&RandomEvent_Damage::m_RandomEventReference, &RandomEvent_Damage::SetRandomEventReference, "0x229da30");
    check_set(&RandomEvent_DamagedUnit::m_DatabaseRowId, &RandomEvent_DamagedUnit::SetDatabaseRowId, "0x2245d70");
    check_set(&RandomEvent_DamagedUnit::m_CollectionIndex, &RandomEvent_DamagedUnit::SetCollectionIndex, "0x22f9340");
    check_set(&RandomEvent_Feature::m_DatabaseRowId, &RandomEvent_Feature::SetDatabaseRowId, "0x2245de0");
    check_set(&RandomEvent_Feature::m_CollectionIndex, &RandomEvent_Feature::SetCollectionIndex, "0x22f9640");
    check_get(&RandomEvent_Frequency::m_DatabaseRowId, &RandomEvent_Frequency::GetDatabaseRowId, "0x229cc10");
    check_set(&RandomEvent_Frequency::m_DatabaseRowId, &RandomEvent_Frequency::SetDatabaseRowId, "0x2245e50");
    check_set(&RandomEvent_Frequency::m_CollectionIndex, &RandomEvent_Frequency::SetCollectionIndex, "0x22f9940");
    check_set(&RandomEvent_Frequency::m_OccurrencesPerGame, &RandomEvent_Frequency::SetOccurrencesPerGame, "0x2245e60");
    check_set(&RandomEvent_ImprovementPlacement::m_DatabaseRowId, &RandomEvent_ImprovementPlacement::SetDatabaseRowId, "0x2245ed0");
    check_set(&RandomEvent_ImprovementPlacement::m_CollectionIndex, &RandomEvent_ImprovementPlacement::SetCollectionIndex, "0x22f9c40");
    check_set(&RandomEvent_Notification::m_DatabaseRowId, &RandomEvent_Notification::SetDatabaseRowId, "0x2245f90");
    check_set(&RandomEvent_Notification::m_CollectionIndex, &RandomEvent_Notification::SetCollectionIndex, "0x22f9f40");
    check_set(&RandomEvent_Notification::m_CompilationRadius, &RandomEvent_Notification::SetCompilationRadius, "0x2245fa0");
    check_set(&RandomEvent_Notification::m_MaxTurn, &RandomEvent_Notification::SetMaxTurn, "0x2245fb0");
    check_set(&RandomEvent_Notification::m_MinTurn, &RandomEvent_Notification::SetMinTurn, "0x2245fc0");
    check_set(&RandomEvent_PillagedBuilding::m_DatabaseRowId, &RandomEvent_PillagedBuilding::SetDatabaseRowId, "0x2246030");
    check_set(&RandomEvent_PillagedBuilding::m_CollectionIndex, &RandomEvent_PillagedBuilding::SetCollectionIndex, "0x22fa240");
    check_set(&RandomEvent_PillagedDistrict::m_DatabaseRowId, &RandomEvent_PillagedDistrict::SetDatabaseRowId, "0x22460a0");
    check_set(&RandomEvent_PillagedDistrict::m_CollectionIndex, &RandomEvent_PillagedDistrict::SetCollectionIndex, "0x22fa540");
    check_get(&RandomEvent_PillagedImprovement::m_DatabaseRowId, &RandomEvent_PillagedImprovement::GetDatabaseRowId, "0x229cfc0");
    check_set(&RandomEvent_PillagedImprovement::m_DatabaseRowId, &RandomEvent_PillagedImprovement::SetDatabaseRowId, "0x2246110");
    check_set(&RandomEvent_PillagedImprovement::m_CollectionIndex, &RandomEvent_PillagedImprovement::SetCollectionIndex, "0x22fa840");
    check_get(&RandomEvent_Terrain::m_DatabaseRowId, &RandomEvent_Terrain::GetDatabaseRowId, "0x229d340");
    check_set(&RandomEvent_Terrain::m_DatabaseRowId, &RandomEvent_Terrain::SetDatabaseRowId, "0x2246180");
    check_set(&RandomEvent_Terrain::m_CollectionIndex, &RandomEvent_Terrain::SetCollectionIndex, "0x22fab40");
    check_get(&RandomEvent_Yield::m_DatabaseRowId, &RandomEvent_Yield::GetDatabaseRowId, "0x229d6c0");
    check_set(&RandomEvent_Yield::m_DatabaseRowId, &RandomEvent_Yield::SetDatabaseRowId, "0x2246220");
    check_set(&RandomEvent_Yield::m_CollectionIndex, &RandomEvent_Yield::SetCollectionIndex, "0x22fae40");
    check_set(&RandomEvent_Yield::m_Amount, &RandomEvent_Yield::SetAmount, "0x2246230");
    check_set(&RandomEvent_Yield::m_Percentage, &RandomEvent_Yield::SetPercentage, "0x2246240");
    check_set(&RandomEvent_Yield::m_ReplaceFeature, &RandomEvent_Yield::SetIsReplaceFeature, "0x2246250");
    check_set(&RandomEvent_Yield::m_Turn, &RandomEvent_Yield::SetTurn, "0x2246260");
    check_set(&RealismSetting::m_DatabaseRowId, &RealismSetting::SetDatabaseRowId, "0x22462d0");
    check_set(&RealismSetting::m_CollectionIndex, &RealismSetting::SetCollectionIndex, "0x22fb160");
    check_set(&RealismSetting::m_ClimateChangePoints, &RealismSetting::SetClimateChangePoints, "0x22462e0");
    check_set(&RealismSetting::m_ExtraRange, &RealismSetting::SetIsExtraRange, "0x22462f0");
    check_set(&RealismSetting::m_PercentVolcanoesActive, &RealismSetting::SetPercentVolcanoesActive, "0x2246300");
    check_get(&Religion::m_DatabaseRowId, &Religion::GetDatabaseRowId, "0x2289ea0");
    check_set(&Religion::m_DatabaseRowId, &Religion::SetDatabaseRowId, "0x22463a0");
    check_set(&Religion::m_CollectionIndex, &Religion::SetCollectionIndex, "0x22fb990");
    check_set(&Religion::m_Pantheon, &Religion::SetIsPantheon, "0x22463b0");
    check_set(&Religion::m_RequiresCustomName, &Religion::SetIsRequiresCustomName, "0x22463c0");
    check_get(&ResolutionEffect::m_DatabaseRowId, &ResolutionEffect::GetDatabaseRowId, "0x231f590");
    check_set(&ResolutionEffect::m_DatabaseRowId, &ResolutionEffect::SetDatabaseRowId, "0x226b4d0");
    check_set(&ResolutionEffect::m_CollectionIndex, &ResolutionEffect::SetCollectionIndex, "0x22fc990");
    check_set(&ResolutionEffect::m_ResolutionEffectId, &ResolutionEffect::SetResolutionEffectId, "0x226b4e0");
    check_set(&ResolutionEffect::m_WhichEffect, &ResolutionEffect::SetWhichEffect, "0x226b4f0");
    check_set(&ResourceIndustry::m_DatabaseRowId, &ResourceIndustry::SetDatabaseRowId, "0x226c4a0");
    check_set(&ResourceIndustry::m_CollectionIndex, &ResourceIndustry::SetCollectionIndex, "0x2300240");
    check_get(&Resource_Condition::m_DatabaseRowId, &Resource_Condition::GetDatabaseRowId, "0x2320480");
    check_set(&Resource_Condition::m_DatabaseRowId, &Resource_Condition::SetDatabaseRowId, "0x226c4f0");
    check_set(&Resource_Condition::m_CollectionIndex, &Resource_Condition::SetCollectionIndex, "0x22fd4c0");
    check_get(&Resource_Condition::m_ResourceTypeHash, &Resource_Condition::GetTypeHash, "0x22fd9f0");
    check_set(&Resource_Condition::m_UnlocksFromEffect, &Resource_Condition::SetIsUnlocksFromEffect, "0x226c500");
    check_set(&Resource_Condition::m_ResourceReference, &Resource_Condition::SetResourceReference, "0x23204a0");
    check_get(&Resource_Harvest::m_DatabaseRowId, &Resource_Harvest::GetDatabaseRowId, "0x231f910");
    check_set(&Resource_Harvest::m_DatabaseRowId, &Resource_Harvest::SetDatabaseRowId, "0x226c9e0");
    check_set(&Resource_Harvest::m_CollectionIndex, &Resource_Harvest::SetCollectionIndex, "0x22fe7f0");
    check_set(&Resource_Harvest::m_Amount, &Resource_Harvest::SetAmount, "0x226c9f0");
    check_set(&Resource_Harvest::m_PrereqTechReference, &Resource_Harvest::SetPrereqTechReference, "0x2320540");
    check_get(&Resource_Harvest::m_YieldReference, &Resource_Harvest::GetYieldReference, "0x21d6810");
    check_set(&Resource_Harvest::m_YieldReference, &Resource_Harvest::SetYieldReference, "0x2320570");
    check_pair(&Resource_TradeRouteYield::SetDatabaseRowId, &Resource_TradeRouteYield::GetDatabaseRowId, "0x231fde0", "0x226ce00");
    check_get(&Resource_YieldChange::m_DatabaseRowId, &Resource_YieldChange::GetDatabaseRowId, "0x2320190");
    check_set(&Resource_YieldChange::m_DatabaseRowId, &Resource_YieldChange::SetDatabaseRowId, "0x226cff0");
    check_set(&Resource_YieldChange::m_CollectionIndex, &Resource_YieldChange::SetCollectionIndex, "0x22ff6f0");
    check_set(&Resource_YieldChange::m_YieldChange, &Resource_YieldChange::SetYieldChange, "0x226d000");
    check_set(&Resource_YieldChange::m_YieldReference, &Resource_YieldChange::SetYieldReference, "0x23205d0");
    check_get(&Route_ValidBuildUnit::m_DatabaseRowId, &Route_ValidBuildUnit::GetDatabaseRowId, "0x23206c0");
    check_set(&Route_ValidBuildUnit::m_DatabaseRowId, &Route_ValidBuildUnit::SetDatabaseRowId, "0x226d720");
    check_set(&Route_ValidBuildUnit::m_CollectionIndex, &Route_ValidBuildUnit::SetCollectionIndex, "0x2301580");
    check_set(&Route_ValidBuildUnit::m_RouteReference, &Route_ValidBuildUnit::SetRouteReference, "0x2320a80");
    check_set(&Route_ValidBuildUnit::m_UnitReference, &Route_ValidBuildUnit::SetUnitReference, "0x2320ab0");
    check_pair(&SavingType::SetDatabaseRowId, &SavingType::GetDatabaseRowId, "0x210d560", "0x226dc00");
    check_pair(&SavingType::SetCollectionIndex, &SavingType::GetCollectionIndex, "0x210d550", "0x23020d0");
    check_get(&ScoringCategory::m_DatabaseRowId, &ScoringCategory::GetDatabaseRowId, "0x2320b40");
    check_set(&ScoringCategory::m_DatabaseRowId, &ScoringCategory::SetDatabaseRowId, "0x226dd10");
    check_set(&ScoringCategory::m_CollectionIndex, &ScoringCategory::SetCollectionIndex, "0x2302bf0");
    check_get(&ScoringCategory::m_CategoryTypeHash, &ScoringCategory::GetTypeHash, "0x2303120");
    check_set(&ScoringCategory::m_Multiplier, &ScoringCategory::SetMultiplier, "0x226dd20");
    check_set(&ScoringCategory::m_ScoringLineItemCollection, &ScoringCategory::SetScoringLineItemCollection, "0x2320e20");
    check_pair(&SecretSociety::SetDatabaseRowId, &SecretSociety::GetDatabaseRowId, "0x2295350", "0x226e370");
    check_pair(&SecretSociety::SetCollectionIndex, &SecretSociety::GetCollectionIndex, "0x2118ee0", "0x2304480");
    check_pair(&SecretSociety::SetDiscoverAtBarbarianCampBaseChance, &SecretSociety::GetDiscoverAtBarbarianCampBaseChance, "0x2dcec40", "0x226e380");
    check_pair(&SecretSociety::SetDiscoverAtCityStateBaseChance, &SecretSociety::GetDiscoverAtCityStateBaseChance, "0x2dcec50", "0x226e390");
    check_pair(&SecretSociety::SetDiscoverAtGoodyHutBaseChance, &SecretSociety::GetDiscoverAtGoodyHutBaseChance, "0x2dcec60", "0x226e3a0");
    check_pair(&SecretSociety::SetDiscoverAtNaturalWonderBaseChance, &SecretSociety::GetDiscoverAtNaturalWonderBaseChance, "0x2dcec30", "0x226e3b0");
    check_pair(&SecretSociety::SetGovernorReference, &SecretSociety::GetGovernorReference, "0x2dceba0", "0x2320f60");
    check_pair(&SettlementPreference::SetDatabaseRowId, &SettlementPreference::GetDatabaseRowId, "0x210a4a0", "0x226e500");
    check_pair(&SettlementPreference::SetCollectionIndex, &SettlementPreference::GetCollectionIndex, "0x210a490", "0x2304ca0");
    check_pair(&StartBiasFeature::SetDatabaseRowId, &StartBiasFeature::GetDatabaseRowId, "0x228a220", "0x226e570");
    check_pair(&StartBiasResource::SetDatabaseRowId, &StartBiasResource::GetDatabaseRowId, "0x228a5a0", "0x226e7f0");
    check_pair(&StartBiasRiver::SetDatabaseRowId, &StartBiasRiver::GetDatabaseRowId, "0x228a920", "0x226ea50");
    check_pair(&StartBiasTerrain::SetDatabaseRowId, &StartBiasTerrain::GetDatabaseRowId, "0x228aca0", "0x226ebd0");
    check_set(&StartEra_XP2::m_DatabaseRowId, &StartEra_XP2::SetDatabaseRowId, "0x226f0c0");
    check_set(&StartEra_XP2::m_CollectionIndex, &StartEra_XP2::SetCollectionIndex, "0x2306e20");
    check_set(&StartEra_XP2::m_DiploVP, &StartEra_XP2::SetDiploVP, "0x226f0d0");
    check_get(&StartingBoostedCivic::m_DatabaseRowId, &StartingBoostedCivic::GetDatabaseRowId, "0x2291740");
    check_set(&StartingBoostedCivic::m_DatabaseRowId, &StartingBoostedCivic::SetDatabaseRowId, "0x226f140");
    check_set(&StartingBoostedCivic::m_CollectionIndex, &StartingBoostedCivic::SetCollectionIndex, "0x2307630");
    check_set(&StartingBoostedCivic::m_CivicReference, &StartingBoostedCivic::SetCivicReference, "0x2321110");
    check_set(&StartingBoostedCivic::m_EraReference, &StartingBoostedCivic::SetEraReference, "0x2321140");
    check_get(&StartingBoostedTechnology::m_DatabaseRowId, &StartingBoostedTechnology::GetDatabaseRowId, "0x22921f0");
    check_set(&StartingBoostedTechnology::m_DatabaseRowId, &StartingBoostedTechnology::SetDatabaseRowId, "0x226f3b0");
    check_set(&StartingBoostedTechnology::m_CollectionIndex, &StartingBoostedTechnology::SetCollectionIndex, "0x2307930");
    check_set(&StartingBoostedTechnology::m_EraReference, &StartingBoostedTechnology::SetEraReference, "0x2321170");
    check_set(&StartingBoostedTechnology::m_TechnologyReference, &StartingBoostedTechnology::SetTechnologyReference, "0x23211a0");
    check_get(&StartingBuilding::m_DatabaseRowId, &StartingBuilding::GetDatabaseRowId, "0x2286010");
    check_set(&StartingBuilding::m_DatabaseRowId, &StartingBuilding::SetDatabaseRowId, "0x226f650");
    check_set(&StartingBuilding::m_CollectionIndex, &StartingBuilding::SetCollectionIndex, "0x2307c30");
    check_set(&StartingBuilding::m_MinorOnly, &StartingBuilding::SetIsMinorOnly, "0x226f660");
    check_set(&StartingBuilding::m_BuildingReference, &StartingBuilding::SetBuildingReference, "0x23211d0");
    check_set(&StartingBuilding::m_DifficultyReference, &StartingBuilding::SetDifficultyReference, "0x2321200");
    check_set(&StartingBuilding::m_DistrictReference, &StartingBuilding::SetDistrictReference, "0x2321230");
    check_set(&StartingBuilding::m_EraReference, &StartingBuilding::SetEraReference, "0x2321260");
    check_get(&StartingCivic::m_DatabaseRowId, &StartingCivic::GetDatabaseRowId, "0x22892e0");
    check_set(&StartingCivic::m_DatabaseRowId, &StartingCivic::SetDatabaseRowId, "0x226fad0");
    check_set(&StartingCivic::m_CollectionIndex, &StartingCivic::SetCollectionIndex, "0x2307f30");
    check_set(&StartingCivic::m_CivicReference, &StartingCivic::SetCivicReference, "0x2321290");
    check_set(&StartingCivic::m_EraReference, &StartingCivic::SetEraReference, "0x23212c0");
    check_get(&StartingGovernment::m_DatabaseRowId, &StartingGovernment::GetDatabaseRowId, "0x2291e70");
    check_set(&StartingGovernment::m_DatabaseRowId, &StartingGovernment::SetDatabaseRowId, "0x226fd40");
    check_set(&StartingGovernment::m_CollectionIndex, &StartingGovernment::SetCollectionIndex, "0x2308230");
    check_set(&StartingGovernment::m_Change, &StartingGovernment::SetIsChange, "0x226fd50");
    check_set(&StartingGovernment::m_EraReference, &StartingGovernment::SetEraReference, "0x23212f0");
    check_set(&StartingGovernment::m_GovernmentReference, &StartingGovernment::SetGovernmentReference, "0x2321320");
    check_pair(&Strategy::SetDatabaseRowId, &Strategy::GetDatabaseRowId, "0x2115100", "0x226ffe0");
    check_pair(&Strategy::SetCollectionIndex, &Strategy::GetCollectionIndex, "0x20a0f70", "0x2308550");
    check_pair(&Strategy::SetNumConditionsNeeded, &Strategy::GetNumConditionsNeeded, "0x21dd460", "0x226fff0");
    check_pair(&Strategy::SetConditionCollection, &Strategy::GetConditionCollection, "0x21dd470", "0x2321610");
    check_pair(&Strategy::SetPriorityCollection, &Strategy::GetPriorityCollection, "0x21dd5a0", "0x2321990");
    check_pair(&Strategy::SetVictoryReference, &Strategy::GetVictoryReference, "0x20a0f50", "0x2321ab0");
    check_pair(&Strategy::SetYieldCollection, &Strategy::GetYieldCollection, "0x21dd540", "0x2321da0");
    check_pair(&StrategyCondition::SetDatabaseRowId, &StrategyCondition::GetDatabaseRowId, "0x23213d0", "0x2270510");
    check_pair(&StrategyCondition::SetIsDisqualifier, &StrategyCondition::IsDisqualifier, "0x21dd510", "0x2270520");
    check_pair(&StrategyCondition::SetIsExclusive, &StrategyCondition::IsExclusive, "0x21dd500", "0x2270530");
    check_pair(&StrategyCondition::SetIsForbidden, &StrategyCondition::IsForbidden, "0x21dd520", "0x2270540");
    check_pair(&StrategyCondition::SetThresholdValue, &StrategyCondition::GetThresholdValue, "0x21dd4c0", "0x2270550");
    check_pair(&Strategy_Priority::SetDatabaseRowId, &Strategy_Priority::GetDatabaseRowId, "0x2321750", "0x22706c0");
    check_pair(&Strategy_YieldPriority::SetDatabaseRowId, &Strategy_YieldPriority::GetDatabaseRowId, "0x2321b60", "0x2270750");
    check_pair(&Strategy_YieldPriority::SetPercentageDelta, &Strategy_YieldPriority::GetPercentageDelta, "0x21dd580", "0x2270760");
    check_pair(&Strategy_YieldPriority::SetPseudoYieldReference, &Strategy_YieldPriority::GetPseudoYieldReference, "0x21dd590", "0x2321e90");
    check_pair(&Strategy_YieldPriority::SetYieldReference, &Strategy_YieldPriority::GetYieldReference, "0x21dd570", "0x2321ec0");
    check_set(&TargetType::m_DatabaseRowId, &TargetType::SetDatabaseRowId, "0x22709b0");
    check_set(&TargetType::m_CollectionIndex, &TargetType::SetCollectionIndex, "0x2309660");
    check_get(&TechnologyPrereq::m_DatabaseRowId, &TechnologyPrereq::GetDatabaseRowId, "0x2322440");
    check_set(&TechnologyPrereq::m_CollectionIndex, &TechnologyPrereq::SetCollectionIndex, "0x230ae90");
    check_set(&TechnologyPrereq::m_PrereqTechReference, &TechnologyPrereq::SetPrereqTechReference, "0x23227a0");
    check_set(&TechnologyPrereq::m_TechnologyReference, &TechnologyPrereq::SetTechnologyReference, "0x23227d0");
    check_get(&TechnologyRandomCost::m_DatabaseRowId, &TechnologyRandomCost::GetDatabaseRowId, "0x23227f0");
    check_set(&TechnologyRandomCost::m_CollectionIndex, &TechnologyRandomCost::SetCollectionIndex, "0x230b190");
    check_set(&TechnologyRandomCost::m_TechnologyReference, &TechnologyRandomCost::SetTechnologyReference, "0x2322810");
    check_set(&Technology_XP2::m_CollectionIndex, &Technology_XP2::SetCollectionIndex, "0x230a680");
    check_get(&TerrainClass::m_DatabaseRowId, &TerrainClass::GetDatabaseRowId, "0x2322c90");
    check_set(&TerrainClass::m_DatabaseRowId, &TerrainClass::SetDatabaseRowId, "0x22726a0");
    check_set(&TerrainClass::m_CollectionIndex, &TerrainClass::SetCollectionIndex, "0x230bfc0");
    check_set(&TerrainClass::m_Terrains, &TerrainClass::SetTerrains, "0x23232b0");
    check_get(&Terrain_YieldChange::m_DatabaseRowId, &Terrain_YieldChange::GetDatabaseRowId, "0x23232d0");
    check_set(&Terrain_YieldChange::m_DatabaseRowId, &Terrain_YieldChange::SetDatabaseRowId, "0x2272840");
    check_set(&Terrain_YieldChange::m_CollectionIndex, &Terrain_YieldChange::SetCollectionIndex, "0x230bca0");
    check_set(&Terrain_YieldChange::m_YieldChange, &Terrain_YieldChange::SetYieldChange, "0x2272850");
    check_set(&Terrain_YieldChange::m_YieldReference, &Terrain_YieldChange::SetYieldReference, "0x23232f0");
    check_get(&Trait::m_DatabaseRowId, &Trait::GetDatabaseRowId, "0x2282a00");
    check_set(&Trait::m_DatabaseRowId, &Trait::SetDatabaseRowId, "0x22729f0");
    check_set(&Trait::m_CollectionIndex, &Trait::SetCollectionIndex, "0x230c7f0");
    check_set(&Trait::m_InternalOnly, &Trait::SetIsInternalOnly, "0x2272a00");
    check_get(&Trait::m_ModifierCollection, &Trait::GetModifierCollection, "0x2915680");
    check_set(&Trait::m_ModifierCollection, &Trait::SetModifierCollection, "0x23235e0");
    check_pair(&TraitModifier::SetDatabaseRowId, &TraitModifier::GetDatabaseRowId, "0x23233a0", "0x2272ba0");
    check_pair(&TriggeredBehaviorTree::SetDatabaseRowId, &TriggeredBehaviorTree::GetDatabaseRowId, "0x2112160", "0x2272c40");
    check_pair(&TriggeredBehaviorTree::SetPriority, &TriggeredBehaviorTree::GetPriority, "0x21124f0", "0x2272c50");
    check_pair(&TriggeredBehaviorTree::SetEventReference, &TriggeredBehaviorTree::GetEventReference, "0x2112140", "0x2323700");
    check_get(&Unit::m_DatabaseRowId, &Unit::GetDatabaseRowId, "0x2114a70");
    check_set(&Unit::m_DatabaseRowId, &Unit::SetDatabaseRowId, "0x22736f0");
    check_set(&Unit::m_CollectionIndex, &Unit::SetCollectionIndex, "0x230f6e0");
    check_set(&Unit::m_AirSlots, &Unit::SetAirSlots, "0x2273700");
    check_set(&Unit::m_AllowBarbarians, &Unit::SetIsAllowBarbarians, "0x2273710");
    check_set(&Unit::m_AntiAirCombat, &Unit::SetAntiAirCombat, "0x2273730");
    check_set(&Unit::m_BaseMoves, &Unit::SetBaseMoves, "0x2273740");
    check_set(&Unit::m_BaseSightRange, &Unit::SetBaseSightRange, "0x2273750");
    check_set(&Unit::m_Bombard, &Unit::SetBombard, "0x2273760");
    check_set(&Unit::m_BuildCharges, &Unit::SetBuildCharges, "0x2273770");
    check_set(&Unit::m_CanCapture, &Unit::SetIsCanCapture, "0x2273780");
    check_set(&Unit::m_CanEarnExperience, &Unit::SetIsCanEarnExperience, "0x22737a0");
    check_set(&Unit::m_CanRetreatWhenCaptured, &Unit::SetIsCanRetreatWhenCaptured, "0x22737c0");
    check_set(&Unit::m_CanTargetAir, &Unit::SetIsCanTargetAir, "0x22737e0");
    check_set(&Unit::m_CanTrain, &Unit::SetIsCanTrain, "0x2273800");
    check_set(&Unit::m_Combat, &Unit::SetCombat, "0x2273820");
    check_set(&Unit::m_Cost, &Unit::SetCost, "0x2273830");
    check_set(&Unit::m_CostProgressionParam1, &Unit::SetCostProgressionParam1, "0x2273840");
    check_set(&Unit::m_DisasterCharges, &Unit::SetDisasterCharges, "0x2273850");
    check_set(&Unit::m_EnabledByReligion, &Unit::SetIsEnabledByReligion, "0x2273860");
    check_set(&Unit::m_ExtractsArtifacts, &Unit::SetIsExtractsArtifacts, "0x22738a0");
    check_set(&Unit::m_FoundCity, &Unit::SetIsFoundCity, "0x22738c0");
    check_set(&Unit::m_FoundReligion, &Unit::SetIsFoundReligion, "0x22738e0");
    check_set(&Unit::m_IgnoreMoves, &Unit::SetIsIgnoreMoves, "0x2273900");
    check_get(&Unit::m_ImmediatelyName, &Unit::IsImmediatelyName, "0x2d8ce50");
    check_set(&Unit::m_ImmediatelyName, &Unit::SetIsImmediatelyName, "0x2273920");
    check_set(&Unit::m_InitialLevel, &Unit::SetInitialLevel, "0x2273940");
    check_set(&Unit::m_Maintenance, &Unit::SetMaintenance, "0x2273970");
    check_set(&Unit::m_MakeTradeRoute, &Unit::SetIsMakeTradeRoute, "0x2273980");
    check_set(&Unit::m_MustPurchase, &Unit::SetIsMustPurchase, "0x22739a0");
    check_set(&Unit::m_NumRandomChoices, &Unit::SetNumRandomChoices, "0x22739c0");
    check_set(&Unit::m_ParkCharges, &Unit::SetParkCharges, "0x22739d0");
    check_set(&Unit::m_PopulationCost, &Unit::SetPopulationCost, "0x22739e0");
    check_set(&Unit::m_PrereqPopulation, &Unit::SetPrereqPopulation, "0x22739f0");
    check_get(&Unit::m_PurchaseYieldHash, &Unit::GetPurchaseYieldHash, "0x200dd30");
    check_set(&Unit::m_Range, &Unit::SetRange, "0x2273a00");
    check_set(&Unit::m_RangedCombat, &Unit::SetRangedCombat, "0x2273a10");
    check_set(&Unit::m_ReligionEvictPercent, &Unit::SetReligionEvictPercent, "0x2273a20");
    check_set(&Unit::m_ReligiousHealCharges, &Unit::SetReligiousHealCharges, "0x2273a30");
    check_set(&Unit::m_ReligiousStrength, &Unit::SetReligiousStrength, "0x2273a40");
    check_set(&Unit::m_RequiresInquisition, &Unit::SetIsRequiresInquisition, "0x2273a50");
    check_set(&Unit::m_SpreadCharges, &Unit::SetSpreadCharges, "0x2273a70");
    check_set(&Unit::m_Spy, &Unit::SetIsSpy, "0x2273a80");
    check_set(&Unit::m_Stackable, &Unit::SetIsStackable, "0x2273aa0");
    check_set(&Unit::m_TeamVisibility, &Unit::SetIsTeamVisibility, "0x2273ac0");
    check_set(&Unit::m_TrackReligion, &Unit::SetIsTrackReligion, "0x2273ae0");
    check_set(&Unit::m_UseMaxMeleeTrainedStrength, &Unit::SetIsUseMaxMeleeTrainedStrength, "0x2273b00");
    check_get(&Unit::m_WMDCapable, &Unit::IsWMDCapable, "0x21d64f0");
    check_set(&Unit::m_WMDCapable, &Unit::SetIsWMDCapable, "0x2273b20");
    check_set(&Unit::m_ZoneOfControl, &Unit::SetIsZoneOfControl, "0x2273b40");
    check_get(&Unit::m_AiInfoCollection, &Unit::GetAiInfoCollection, "0x2166960");
    check_set(&Unit::m_AiInfoCollection, &Unit::SetAiInfoCollection, "0x2323b40");
    check_get(&Unit::m_BaseUnitCollection, &Unit::GetBaseUnitCollection, "0x21d55e0");
    check_set(&Unit::m_BaseUnitCollection, &Unit::SetBaseUnitCollection, "0x2323ec0");
    check_set(&Unit::m_BonusMinorStartingUnitCollection, &Unit::SetBonusMinorStartingUnitCollection, "0x2323f80");
    check_set(&Unit::m_CaptureCollection, &Unit::SetCaptureCollection, "0x2324270");
    check_set(&Unit::m_MajorStartingUnitCollection, &Unit::SetMajorStartingUnitCollection, "0x2324330");
    check_set(&Unit::m_MandatoryObsoleteCivicReference, &Unit::SetMandatoryObsoleteCivicReference, "0x2324360");
    check_set(&Unit::m_MandatoryObsoleteTechReference, &Unit::SetMandatoryObsoleteTechReference, "0x2324390");
    check_set(&Unit::m_ObsoleteCivicReference, &Unit::SetObsoleteCivicReference, "0x23243c0");
    check_set(&Unit::m_ObsoleteTechReference, &Unit::SetObsoleteTechReference, "0x23243f0");
    check_set(&Unit::m_PrereqBuildingCollection, &Unit::SetPrereqBuildingCollection, "0x2324420");
    check_set(&Unit::m_PrereqCivicReference, &Unit::SetPrereqCivicReference, "0x2324450");
    check_set(&Unit::m_PrereqDistrictReference, &Unit::SetPrereqDistrictReference, "0x2324480");
    check_set(&Unit::m_PrereqTechReference, &Unit::SetPrereqTechReference, "0x23244b0");
    check_set(&Unit::m_PromotionClassReference, &Unit::SetPromotionClassReference, "0x23244e0");
    check_get(&Unit::m_PseudoYieldReference, &Unit::GetPseudoYieldReference, "0x1fe4c90");
    check_set(&Unit::m_PseudoYieldReference, &Unit::SetPseudoYieldReference, "0x2324510");
    check_set(&Unit::m_ReplacedByCollection, &Unit::SetReplacedByCollection, "0x2324800");
    check_set(&Unit::m_ReplacesCollection, &Unit::SetReplacesCollection, "0x23248c0");
    check_set(&Unit::m_StrategicResourceReference, &Unit::SetStrategicResourceReference, "0x23248f0");
    check_set(&Unit::m_TraitReference, &Unit::SetTraitReference, "0x2324920");
    check_set(&Unit::m_UpgradeUnitCollection, &Unit::SetUpgradeUnitCollection, "0x2324950");
    check_set(&Unit::m_YieldReference, &Unit::SetYieldReference, "0x2324980");
    check_get(&UnitAbility::m_DatabaseRowId, &UnitAbility::GetDatabaseRowId, "0x23249a0");
    check_set(&UnitAbility::m_DatabaseRowId, &UnitAbility::SetDatabaseRowId, "0x22752a0");
    check_set(&UnitAbility::m_CollectionIndex, &UnitAbility::SetCollectionIndex, "0x2311d60");
    check_set(&UnitAbility::m_Inactive, &UnitAbility::SetIsInactive, "0x22752b0");
    check_set(&UnitAbility::m_Permanent, &UnitAbility::SetIsPermanent, "0x22752c0");
    check_set(&UnitAbility::m_ShowFloatTextWhenEarned, &UnitAbility::SetIsShowFloatTextWhenEarned, "0x22752d0");
    check_get(&UnitAbility::m_UnitAbilityModifierCollection, &UnitAbility::GetUnitAbilityModifierCollection, "0x20dfbb0");
    check_set(&UnitAbility::m_UnitAbilityModifierCollection, &UnitAbility::SetUnitAbilityModifierCollection, "0x2324c80");
    check_pair(&UnitAbilityModifier::SetDatabaseRowId, &UnitAbilityModifier::GetDatabaseRowId, "0x2324a40", "0x2275470");
    check_pair(&UnitAiInfo::SetDatabaseRowId, &UnitAiInfo::GetDatabaseRowId, "0x2323900", "0x22754e0");
    check_pair(&UnitAiInfo::SetUnitAiTypeReference, &UnitAiInfo::GetUnitAiTypeReference, "0x21c0ff0", "0x2324da0");
    check_pair(&UnitAiType::SetDatabaseRowId, &UnitAiType::GetDatabaseRowId, "0x2324d90", "0x2275650");
    check_pair(&UnitAiType::SetCollectionIndex, &UnitAiType::GetCollectionIndex, "0x214f220", "0x2312b80");
    check_pair(&UnitAiType::SetIsPriority, &UnitAiType::IsPriority, "0x21c1410", "0x2275660");
    check_get(&UnitCapture::m_DatabaseRowId, &UnitCapture::GetDatabaseRowId, "0x2324030");
    check_set(&UnitCapture::m_DatabaseRowId, &UnitCapture::SetDatabaseRowId, "0x22756e0");
    check_set(&UnitCapture::m_CollectionIndex, &UnitCapture::SetCollectionIndex, "0x2313380");
    check_set(&UnitCapture::m_BecomeUnitReference, &UnitCapture::SetBecomeUnitReference, "0x2324dd0");
    check_get(&UnitCommand::m_DatabaseRowId, &UnitCommand::GetDatabaseRowId, "0x2296c50");
    check_set(&UnitCommand::m_DatabaseRowId, &UnitCommand::SetDatabaseRowId, "0x2275980");
    check_get(&UnitCommand::m_CollectionIndex, &UnitCommand::GetCollectionIndex, "0x295cb60");
    check_set(&UnitCommand::m_CollectionIndex, &UnitCommand::SetCollectionIndex, "0x23136a0");
    check_set(&UnitCommand::m_HoldCycling, &UnitCommand::SetIsHoldCycling, "0x2275990");
    check_set(&UnitCommand::m_MaxEra, &UnitCommand::SetMaxEra, "0x22759b0");
    check_set(&UnitCommand::m_VisibleInUI, &UnitCommand::SetIsVisibleInUI, "0x22759c0");
    check_set(&UnitCommand::m_PrereqCivicReference, &UnitCommand::SetPrereqCivicReference, "0x2324e00");
    check_set(&UnitCommand::m_PrereqTechReference, &UnitCommand::SetPrereqTechReference, "0x2324e30");
    check_set(&UnitOperation_XP2::m_DatabaseRowId, &UnitOperation_XP2::SetDatabaseRowId, "0x2276190");
    check_set(&UnitOperation_XP2::m_CollectionIndex, &UnitOperation_XP2::SetCollectionIndex, "0x23146e0");
    check_get(&UnitOperation_XP2::m_OperationTypeHash, &UnitOperation_XP2::GetTypeHash, "0x2314c10");
    check_get(&UnitOperation_XP2::m_CO2Production, &UnitOperation_XP2::GetCO2Production, "0x2d99a30");
    check_set(&UnitOperation_XP2::m_CO2Production, &UnitOperation_XP2::SetCO2Production, "0x22761a0");
    check_set(&UnitOperation_XP2::m_IsDisabled, &UnitOperation_XP2::SetIsIsDisabled, "0x22761b0");
    check_get(&UnitPromotion::m_DatabaseRowId, &UnitPromotion::GetDatabaseRowId, "0x2324ef0");
    check_set(&UnitPromotion::m_DatabaseRowId, &UnitPromotion::SetDatabaseRowId, "0x2276280");
    check_set(&UnitPromotion::m_CollectionIndex, &UnitPromotion::SetCollectionIndex, "0x2314f10");
    check_set(&UnitPromotion::m_Column, &UnitPromotion::SetColumn, "0x2276290");
    check_get(&UnitPromotion::m_Level, &UnitPromotion::GetLevel, "0x21d6360");
    check_set(&UnitPromotion::m_Level, &UnitPromotion::SetLevel, "0x22762a0");
    check_set(&UnitPromotion::m_PrereqUnitPromotionCollection, &UnitPromotion::SetPrereqUnitPromotionCollection, "0x23251d0");
    check_set(&UnitPromotion::m_PromotionClassReference, &UnitPromotion::SetPromotionClassReference, "0x2325290");
    check_get(&UnitPromotionClass::m_DatabaseRowId, &UnitPromotionClass::GetDatabaseRowId, "0x2110820");
    check_set(&UnitPromotionClass::m_DatabaseRowId, &UnitPromotionClass::SetDatabaseRowId, "0x2276550");
    check_set(&UnitPromotionClass::m_CollectionIndex, &UnitPromotionClass::SetCollectionIndex, "0x2315740");
    check_set(&UnitPromotionClass::m_PromotionCollection, &UnitPromotionClass::SetPromotionCollection, "0x2325570");
    check_set(&UnitPromotionClass::m_UnitCollection, &UnitPromotionClass::SetUnitCollection, "0x2325630");
    check_get(&UnitPromotionPrereq::m_DatabaseRowId, &UnitPromotionPrereq::GetDatabaseRowId, "0x2324f90");
    check_set(&UnitPromotionPrereq::m_DatabaseRowId, &UnitPromotionPrereq::SetDatabaseRowId, "0x2276820");
    check_set(&UnitPromotionPrereq::m_CollectionIndex, &UnitPromotionPrereq::SetCollectionIndex, "0x2315f30");
    check_set(&UnitPromotionPrereq::m_PrereqUnitPromotionReference, &UnitPromotionPrereq::SetPrereqUnitPromotionReference, "0x2325660");
    check_set(&UnitPromotionPrereq::m_UnitPromotionReference, &UnitPromotionPrereq::SetUnitPromotionReference, "0x2325690");
    check_get(&UnitReplace::m_DatabaseRowId, &UnitReplace::GetDatabaseRowId, "0x23245c0");
    check_set(&UnitReplace::m_DatabaseRowId, &UnitReplace::SetDatabaseRowId, "0x2276a90");
    check_set(&UnitReplace::m_CollectionIndex, &UnitReplace::SetCollectionIndex, "0x2316250");
    check_get(&UnitReplace::m_CivUniqueUnitTypeHash, &UnitReplace::GetTypeHash, "0x2316780");
    check_set(&UnitReplace::m_BaseUnitReference, &UnitReplace::SetBaseUnitReference, "0x23256c0");
    check_set(&UnitReplace::m_ReplacementUnitReference, &UnitReplace::SetReplacementUnitReference, "0x23256f0");
    check_set(&UnitRetreat_XP1::m_DatabaseRowId, &UnitRetreat_XP1::SetDatabaseRowId, "0x2276d30");
    check_set(&UnitRetreat_XP1::m_CollectionIndex, &UnitRetreat_XP1::SetCollectionIndex, "0x2316a60");
    check_get(&UnitUpgrade::m_DatabaseRowId, &UnitUpgrade::GetDatabaseRowId, "0x2323c80");
    check_set(&UnitUpgrade::m_DatabaseRowId, &UnitUpgrade::SetDatabaseRowId, "0x2276da0");
    check_set(&UnitUpgrade::m_CollectionIndex, &UnitUpgrade::SetCollectionIndex, "0x2316d60");
    check_get(&UnitUpgrade::m_UnitReference, &UnitUpgrade::GetUnitReference, "0x21d5610");
    check_set(&UnitUpgrade::m_UnitReference, &UnitUpgrade::SetUnitReference, "0x2325720");
    check_set(&UnitUpgrade::m_UpgradeUnitReference, &UnitUpgrade::SetUpgradeUnitReference, "0x2325750");
    check_get(&Unit_BuildingPrereq::m_DatabaseRowId, &Unit_BuildingPrereq::GetDatabaseRowId, "0x2325770");
    check_set(&Unit_BuildingPrereq::m_DatabaseRowId, &Unit_BuildingPrereq::SetDatabaseRowId, "0x2277010");
    check_set(&Unit_BuildingPrereq::m_CollectionIndex, &Unit_BuildingPrereq::SetCollectionIndex, "0x230fed0");
    check_set(&Unit_BuildingPrereq::m_NumSupported, &Unit_BuildingPrereq::SetNumSupported, "0x2277020");
    check_set(&Unit_BuildingPrereq::m_PrereqBuildingReference, &Unit_BuildingPrereq::SetPrereqBuildingReference, "0x2325790");
    check_set(&Unit_BuildingPrereq::m_UnitReference, &Unit_BuildingPrereq::SetUnitReference, "0x23257c0");
    check_set(&Unit_MODE::m_DatabaseRowId, &Unit_MODE::SetDatabaseRowId, "0x2277270");
    check_set(&Unit_MODE::m_CollectionIndex, &Unit_MODE::SetCollectionIndex, "0x23101f0");
    check_set(&Unit_MODE::m_ActionCharges, &Unit_MODE::SetActionCharges, "0x2277280");
    check_set(&Unit_RebellionTag::m_DatabaseRowId, &Unit_RebellionTag::SetDatabaseRowId, "0x22772f0");
    check_set(&Unit_RebellionTag::m_CollectionIndex, &Unit_RebellionTag::SetCollectionIndex, "0x23109f0");
    check_set(&Unit_RebellionTag::m_NumCreated, &Unit_RebellionTag::SetNumCreated, "0x2277300");
    check_set(&Unit_RebellionTag::m_RebellionLevel, &Unit_RebellionTag::SetRebellionLevel, "0x2277310");
    check_set(&Unit_RockbandResult_XP2::m_DatabaseRowId, &Unit_RockbandResult_XP2::SetDatabaseRowId, "0x22773a0");
    check_set(&Unit_RockbandResult_XP2::m_CollectionIndex, &Unit_RockbandResult_XP2::SetCollectionIndex, "0x2310d10");
    check_set(&Unit_RockbandResult_XP2::m_AlbumSales, &Unit_RockbandResult_XP2::SetAlbumSales, "0x22773b0");
    check_set(&Unit_RockbandResult_XP2::m_BaseProbability, &Unit_RockbandResult_XP2::SetBaseProbability, "0x22773c0");
    check_set(&Unit_RockbandResult_XP2::m_Dies, &Unit_RockbandResult_XP2::SetIsDies, "0x22773d0");
    check_set(&Unit_RockbandResult_XP2::m_ExtraPromotion, &Unit_RockbandResult_XP2::SetIsExtraPromotion, "0x22773e0");
    check_set(&Unit_RockbandResult_XP2::m_GainsLevel, &Unit_RockbandResult_XP2::SetIsGainsLevel, "0x22773f0");
    check_set(&Unit_RockbandResult_XP2::m_PerformanceStars, &Unit_RockbandResult_XP2::SetPerformanceStars, "0x2277400");
    check_set(&Unit_RockbandResult_XP2::m_TourismBomb, &Unit_RockbandResult_XP2::SetTourismBomb, "0x2277410");
    check_get(&Unit_XP2::m_DatabaseRowId, &Unit_XP2::GetDatabaseRowId, "0x23257e0");
    check_set(&Unit_XP2::m_DatabaseRowId, &Unit_XP2::SetDatabaseRowId, "0x2277480");
    check_set(&Unit_XP2::m_CollectionIndex, &Unit_XP2::SetCollectionIndex, "0x2311540");
    check_get(&Unit_XP2::m_CanCauseDisasters, &Unit_XP2::IsCanCauseDisasters, "0x26da270");
    check_set(&Unit_XP2::m_CanCauseDisasters, &Unit_XP2::SetIsCanCauseDisasters, "0x2277490");
    check_set(&Unit_XP2::m_CanEarnExperience, &Unit_XP2::SetIsCanEarnExperience, "0x22774a0");
    check_set(&Unit_XP2::m_CanFormMilitaryFormation, &Unit_XP2::SetIsCanFormMilitaryFormation, "0x22774b0");
    check_set(&Unit_XP2::m_CanSacrificeUnits, &Unit_XP2::SetIsCanSacrificeUnits, "0x22774c0");
    check_set(&Unit_XP2::m_MajorCivOnly, &Unit_XP2::SetIsMajorCivOnly, "0x22774d0");
    check_set(&Unit_XP2::m_ResourceCost, &Unit_XP2::SetResourceCost, "0x22774e0");
    check_set(&Unit_XP2::m_ResourceMaintenanceAmount, &Unit_XP2::SetResourceMaintenanceAmount, "0x22774f0");
    check_set(&Unit_XP2::m_TourismBomb, &Unit_XP2::SetTourismBomb, "0x2277500");
    check_set(&Unit_XP2::m_TourismBombPossible, &Unit_XP2::SetIsTourismBombPossible, "0x2277510");
    check_set(&Unit_XP2::m_ResourceReference, &Unit_XP2::SetResourceReference, "0x2325800");
    check_get(&Victory::m_DatabaseRowId, &Victory::GetDatabaseRowId, "0x2321aa0");
    check_set(&Victory::m_DatabaseRowId, &Victory::SetDatabaseRowId, "0x2277700");
    check_set(&Victory::m_CollectionIndex, &Victory::SetCollectionIndex, "0x2317080");
    check_get(&Victory::m_CriticalPercentage, &Victory::GetCriticalPercentage, "0x206df30");
    check_set(&Victory::m_CriticalPercentage, &Victory::SetCriticalPercentage, "0x2277710");
    check_set(&Victory::m_EnabledByDefault, &Victory::SetIsEnabledByDefault, "0x2277720");
    check_set(&Victory::m_OneMoreTurn, &Victory::SetIsOneMoreTurn, "0x2277730");
    check_set(&Victory::m_RequiresMultipleTeams, &Victory::SetIsRequiresMultipleTeams, "0x2277740");
    check_get(&Victory::m_VictoryTypeHash, &Victory::GetVictoryTypeHash, "0x20a0f60");
    check_get(&Visibility::m_DatabaseRowId, &Visibility::GetDatabaseRowId, "0x229c650");
    check_set(&Visibility::m_DatabaseRowId, &Visibility::SetDatabaseRowId, "0x22777b0");
    check_set(&Visibility::m_CollectionIndex, &Visibility::SetCollectionIndex, "0x23178b0");
    check_get(&Visibility::m_VisibilityTypeHash, &Visibility::GetTypeHash, "0x2317de0");
    check_set(&Visibility::m_RevealAgendas, &Visibility::SetIsRevealAgendas, "0x22777c0");
    check_pair(&VotingBlocker::SetIsNoDownvote, &VotingBlocker::IsNoDownvote, "0x2038ed0", "0x22778b0");
    check_pair(&VotingBlocker::SetIsNoUpvote, &VotingBlocker::IsNoUpvote, "0x2038ee0", "0x22778c0");
    check_pair(&WMD::SetCollectionIndex, &WMD::GetCollectionIndex, "0x20e3280", "0x2319960");
    check_pair(&WMD::SetIsAffectBuildings, &WMD::IsAffectBuildings, "0x28e0df0", "0x2277940");
    check_pair(&WMD::SetIsAffectImprovements, &WMD::IsAffectImprovements, "0x28e0e00", "0x2277950");
    check_pair(&WMD::SetIsAffectPopulation, &WMD::IsAffectPopulation, "0x28e0de0", "0x2277960");
    check_pair(&WMD::SetIsAffectRoutes, &WMD::IsAffectRoutes, "0x28e0e10", "0x2277980");
    check_pair(&WMD::SetIsAffectUnits, &WMD::IsAffectUnits, "0x28e0e20", "0x2277990");
    check_pair(&WMD::SetBlastRadius, &WMD::GetBlastRadius, "0x20df540", "0x22779a0");
    check_pair(&WMD::SetFalloutDuration, &WMD::GetFalloutDuration, "0x28e0e90", "0x22779b0");
    check_pair(&WMD::SetICBMStrikeRange, &WMD::GetICBMStrikeRange, "0x281fc30", "0x22779c0");
    check_pair(&WMD::SetMaintenance, &WMD::GetMaintenance, "0x2b9cdd0", "0x22779d0");
    check_set(&War::m_DatabaseRowId, &War::SetDatabaseRowId, "0x2277a60");
    check_get(&War::m_CollectionIndex, &War::GetCollectionIndex, "0x295d020");
    check_set(&War::m_CollectionIndex, &War::SetCollectionIndex, "0x2319130");
    check_get(&Yield::m_DatabaseRowId, &Yield::GetDatabaseRowId, "0x2110120");
    check_set(&Yield::m_DatabaseRowId, &Yield::SetDatabaseRowId, "0x2277b20");
    check_set(&Yield::m_CollectionIndex, &Yield::SetCollectionIndex, "0x231a190");
    check_get(&Yield::m_DefaultValue, &Yield::GetDefaultValue, "0x206f3a0");
    check_set(&Yield::m_DefaultValue, &Yield::SetDefaultValue, "0x2277b30");
    check_set(&Yield::m_OccupiedCityChange, &Yield::SetOccupiedCityChange, "0x2277b40");
    check_set(&Yield::m_FeatureChange_Refs, &Yield::SetFeatureChange_Refs, "0x2325830");
    check_set(&Yield::m_ImprovementChange_Refs, &Yield::SetImprovementChange_Refs, "0x2325860");
    check_set(&Yield::m_ResourceChange_Refs, &Yield::SetResourceChange_Refs, "0x2325890");
    check_set(&Yield::m_TerrainChange_Refs, &Yield::SetTerrainChange_Refs, "0x2325b70");
}
