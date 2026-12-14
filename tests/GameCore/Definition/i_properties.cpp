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
#include "c6/builder/builder.hpp"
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
#include "c6/stockpile.hpp"
#include "c6/turn.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "c6/victory/team_victory.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "GameCore/Definition/PropertyManagerAccessor.hpp"

#include "Database/sqlite.hpp"
#include "GameCore/Definition/AgendaCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/functions.hpp"

#include <stdexcept>
#include <string_view>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
}

namespace {
using namespace GameCore::Definition;

struct TestPropertyMap final : PropertyMap {
    explicit TestPropertyMap(int& count) : PropertyMap(&owner), released(count) {}
    ~TestPropertyMap() override { ++released; }
    PropertyManager owner;
    int& released;
    Property value, fallback;
    const Property* FindProperty(std::uint32_t id) const override { return id == 42 ? &value : nullptr; }
    const Property& GetProperty(std::uint32_t id) const override { return id == 42 ? value : fallback; }
};

struct Row : IProperties {
    using IProperties::m_pkProperties;
};

using Query = Database::IDatabaseQuery1;
using Value = Data::VariantValueType;
constexpr auto row_hash = 0xed684baeu;
constexpr auto test_key = 0x278081f3u;

void check(bool ok) {
    if (!ok) throw std::runtime_error("definition property mismatch");
}

template<class T>
void check_row(Query* query, void (T::*set)(const char*)) {
    T row{};
    (row.*set)("ROW");
    check(std::string_view(row.GetTypeName()) == "ROW");
    row.ResolveProperties(query);
    check(row.GetProperty(test_key).AsInt() == 42);
}

template<class T>
void check_view(T& row, Query* query) {
    check(std::string_view(row.GetTypeName()) == "ROW");
    row.ResolveProperties(query);
    check(row.definition_properties && row.definition_properties->GetProperty(test_key).AsInt() == 42);
}

void check_rows(Query* query) {
    Adjacency_YieldChange{}.ResolveProperties(nullptr);
    Adjacent_AppealYieldChange{}.ResolveProperties(nullptr);
    check_row(query, &Agenda::SetAgendaType);
    AgendaPreferredLeader{}.ResolveProperties(nullptr);
    check_row(query, &AgendaTag::SetAgendaTagType);
    AgendaTrait{}.ResolveProperties(nullptr);
    AiBuildSpecialization{}.ResolveProperties(nullptr);
    check_row(query, &AiEvent::SetEventType);
    AiList{}.ResolveProperties(nullptr);
    check_row(query, &AiOperationType::SetOperationType);
    check_row(query, &AiScoutUse::SetScoutUseType);
    check_row(query, &Alliance::SetAllianceType);
    AllianceEffect{}.ResolveProperties(nullptr);
    check_row(query, &AllowedMove::SetAllowedMoveType);
    AppealHousingChange{}.ResolveProperties(nullptr);
    check_row(query, &BarbarianAttackForce::SetAttackForceType);
    check_row(query, &BarbarianTribe::SetTribeType);
    BarbarianTribe_ExtraUnit{}.ResolveProperties(nullptr);
    BarbarianTribe_MapCondition{}.ResolveProperties(nullptr);
    check_row(query, &BarbarianTribe_MapConditionSet::SetMapConditionSetType);
    BarbarianTribe_UnitCondition{}.ResolveProperties(nullptr);
    BarbarianTribeForce{}.ResolveProperties(nullptr);
    check_row(query, &BarbarianTribeName::SetTribeNameType);
    BehaviorTree{}.ResolveProperties(nullptr);
    check_row(query, &Belief::SetBeliefType);
    check_row(query, &BeliefClass::SetBeliefClassType);
    BonusMinorStartingUnit{}.ResolveProperties(nullptr);
    Boost{}.ResolveProperties(nullptr);
    BoostHandler{}.ResolveProperties(nullptr);
    check_row(query, &BoostName::SetBoostType);
    check_row(query, &Building::SetBuildingType);
    Building_BuildChargeProduction{}.ResolveProperties(nullptr);
    Building_CitizenYieldChange{}.ResolveProperties(nullptr);
    Building_GreatPersonPoint{}.ResolveProperties(nullptr);
    Building_GreatWork{}.ResolveProperties(nullptr);
    Building_ResourceCost{}.ResolveProperties(nullptr);
    check_row(query, &Building_TourismBomb_XP2::SetBuildingType);
    {
        Building_XP2 row{};
        row.SetBuildingType("ROW");
        check(row.building_type_hash == row_hash);
        check_view(row, query);
        row.SetBuildingType(nullptr);
        check(!*row.GetTypeName() && row.building_type_hash == 0);
    }
    Building_YieldChange{}.ResolveProperties(nullptr);
    Building_YieldChangeBonusWithPower{}.ResolveProperties(nullptr);
    Building_YieldDistrictCopy{}.ResolveProperties(nullptr);
    Building_YieldPerEra{}.ResolveProperties(nullptr);
    check_row(query, &BuildingCondition::SetBuildingType);
    BuildingPrereq{}.ResolveProperties(nullptr);
    BuildingReplace{}.ResolveProperties(nullptr);
    check_row(query, &Calendar::SetCalendarType);
    check_row(query, &CityEvent::SetEventType);
    CityName{}.ResolveProperties(nullptr);
    {
        Civic row{};
        row.type_name = "ROW";
        check_view(row, query);
    }
    check_row(query, &Civic_XP2::SetCivicType);
    CivicPrereq{}.ResolveProperties(nullptr);
    CivicRandomCost{}.ResolveProperties(nullptr);
    check_row(query, &Civilization::SetCivilizationType);
    CivilizationCitizenName{}.ResolveProperties(nullptr);
    CivilizationLeader{}.ResolveProperties(nullptr);
    check_row(query, &CivilizationLevel::SetCivilizationLevelType);
    CivilizationTrait{}.ResolveProperties(nullptr);
    check_row(query, &CoastalLowland::SetCoastalLowlandType);
    CommemorationModifiers{}.ResolveProperties(nullptr);
    check_row(query, &CommemorationType::SetCommemorationType);
    ComplimentModifiers{}.ResolveProperties(nullptr);
    CongressAiChange{}.ResolveProperties(nullptr);
    check_row(query, &Continent::SetContinentType);
    CorporationName{}.ResolveProperties(nullptr);
    check_row(query, &DealItem::SetDealItemType);
    check_row(query, &Defeat::SetDefeatType);
    check_row(query, &DeforestationEffect::SetDeforestationEffectType);
    check_row(query, &DeforestationLevel::SetDeforestationType);
    check_row(query, &Difficulty::SetDifficultyType);
    check_row(query, &DiplomaticAction::SetDiplomaticActionType);
    check_row(query, &DiplomaticAction_XP1::SetDiplomaticActionType);
    check_row(query, &DiplomaticAction_XP2::SetDiplomaticActionType);
    DiplomaticStartState{}.ResolveProperties(nullptr);
    check_row(query, &DiplomaticState::SetStateType);
    DiplomaticStateAction{}.ResolveProperties(nullptr);
    DiplomaticStateTransition{}.ResolveProperties(nullptr);
    check_row(query, &DiplomaticTrigger::SetTriggerType);
    DiplomaticTriggeredTransition{}.ResolveProperties(nullptr);
    DiplomaticTriggers_RequiredState{}.ResolveProperties(nullptr);
    check_row(query, &DiplomaticVisibilitySource::SetVisibilitySourceType);
    check_row(query, &DiplomaticVisibilitySource_XP1::SetVisibilitySourceType);
    check_row(query, &Discussion::SetDiscussionType);
    check_row(query, &District::SetDistrictType);
    District_BuildChargeProduction{}.ResolveProperties(nullptr);
    District_CitizenGreatPersonPoint{}.ResolveProperties(nullptr);
    District_CitizenYieldChange{}.ResolveProperties(nullptr);
    District_GreatPersonPoint{}.ResolveProperties(nullptr);
    District_TradeRouteYield{}.ResolveProperties(nullptr);
    check_row(query, &District_XP2::SetDistrictType);
    check_row(query, &DistrictReplace::SetCivUniqueDistrictType);
    check_row(query, &EmergencyAlliance::SetEmergencyType);
    check_row(query, &EmergencyAlliance_XP2::SetEmergencyType);
    EmergencyBuff{}.ResolveProperties(nullptr);
    check_row(query, &EmergencyGoalText::SetGoalType);
    EmergencyReward{}.ResolveProperties(nullptr);
    check_row(query, &EmergencyScoreSource::SetScoreSourceType);
    check_row(query, &EmergencyText::SetType);
    check_row(query, &Era::SetEraType);
    check_row(query, &Era_XP1::SetEraType);
    check_row(query, &Era_XP2::SetEraType);
    ExcludedAdjacency{}.ResolveProperties(nullptr);
    ExcludedDistrict{}.ResolveProperties(nullptr);
    ExcludedGreatPersonClass{}.ResolveProperties(nullptr);
    ExclusiveAgenda{}.ResolveProperties(nullptr);
    FavoredReligion{}.ResolveProperties(nullptr);
    {
        Feature row{};
        row.name = "ROW";
        check_view(row, query);
    }
    Feature_AdjacentYield{}.ResolveProperties(nullptr);
    check_row(query, &Feature_Floodplain::SetFeatureType);
    Feature_Remove{}.ResolveProperties(nullptr);
    check_row(query, &Feature_UnitMovement::SetFeatureType);
    check_row(query, &Feature_XP2::SetFeatureType);
    Feature_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &Flavor::SetFlavorType);
    {
        GameSpeed row{};
        row.SetGameSpeedType("ROW");
        check(row.hash == row_hash);
        check_view(row, query);
        row.SetGameSpeedType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    GameSpeed_Duration{}.ResolveProperties(nullptr);
    check_row(query, &GameSpeed_Scaling::SetGameSpeedScalingType);
    GameSpeed_Turn{}.ResolveProperties(nullptr);
    check_row(query, &GoodyHut::SetGoodyHutType);
    check_row(query, &GoodyHutSubType::SetSubTypeGoodyHut);
    check_row(query, &GoodyHutSubType_XP2::SetSubTypeGoodyHut);
    check_row(query, &Gossip::SetGossipType);
    {
        Government row{};
        row.type = "ROW";
        check_view(row, query);
    }
    Government_SlotCount{}.ResolveProperties(nullptr);
    check_row(query, &Government_XP2::SetGovernmentType);
    check_row(query, &GovernmentBonusName::SetGovernmentBonusType);
    check_row(query, &GovernmentSlot::SetGovernmentSlotType);
    check_row(query, &GovernmentTier::SetTierType);
    {
        Governor row{};
        row.governor_type = "ROW";
        check_view(row, query);
    }
    check_row(query, &Governor_XP2::SetGovernorType);
    {
        GovernorCannotAssign row{};
        row.SetGovernorType("ROW");
        check(row.hash == row_hash);
        check_view(row, query);
        row.SetGovernorType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    GovernorModifiers{}.ResolveProperties(nullptr);
    check_row(query, &GovernorPromotion::SetGovernorPromotionType);
    check_row(query, &GovernorPromotionCondition::SetGovernorPromotionType);
    GovernorPromotionModifier{}.ResolveProperties(nullptr);
    GovernorPromotionPrereq{}.ResolveProperties(nullptr);
    GovernorPromotionSet{}.ResolveProperties(nullptr);
    GovernorReplace{}.ResolveProperties(nullptr);
    check_row(query, &GreatPersonClass::SetGreatPersonClassType);
    check_row(query, &GreatPersonIndividual::SetGreatPersonIndividualType);
    check_row(query, &GreatWork::SetGreatWorkType);
    check_row(query, &GreatWork_ImprovementType::SetGreatWorkType);
    check_row(query, &GreatWork_MODE::SetGreatWorkType);
    GreatWork_ValidSubType{}.ResolveProperties(nullptr);
    GreatWork_YieldChange{}.ResolveProperties(nullptr);
    GreatWorkModifier{}.ResolveProperties(nullptr);
    check_row(query, &GreatWorkObjectType::SetGreatWorkObjectType);
    check_row(query, &GreatWorkSlotType::SetGreatWorkSlotType);
    check_row(query, &Happiness::SetHappinessType);
    check_row(query, &Happiness_XP1::SetHappinessType);
    check_row(query, &HeroClass::SetHeroClassType);
    HeroClassProgression{}.ResolveProperties(nullptr);
    HeroClassUnitCommand{}.ResolveProperties(nullptr);
    check_row(query, &Improvement::SetImprovementType);
    Improvement_Adjacency{}.ResolveProperties(nullptr);
    Improvement_BonusYieldChange{}.ResolveProperties(nullptr);
    Improvement_InvalidAdjacentFeature{}.ResolveProperties(nullptr);
    check_row(query, &Improvement_MODE::SetImprovementType);
    check_row(query, &Improvement_Tourism::SetImprovementType);
    Improvement_ValidAdjacentResource{}.ResolveProperties(nullptr);
    Improvement_ValidAdjacentTerrain{}.ResolveProperties(nullptr);
    Improvement_ValidBuildUnit{}.ResolveProperties(nullptr);
    Improvement_ValidFeature{}.ResolveProperties(nullptr);
    Improvement_ValidResource{}.ResolveProperties(nullptr);
    Improvement_ValidTerrain{}.ResolveProperties(nullptr);
    {
        Improvement_XP2 row{};
        row.SetImprovementType("ROW");
        check(row.improvement_type_hash == row_hash);
        check_view(row, query);
        row.SetImprovementType(nullptr);
        check(!*row.GetTypeName() && row.improvement_type_hash == 0);
    }
    Improvement_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &Improvement_YieldsOutsideTerritory::SetImprovementType);
    Kind{}.ResolveProperties(nullptr);
    check_row(query, &Leader::SetLeaderType);
    check_row(query, &Leader_XP2::SetLeaderType);
    LeaderTrait{}.ResolveProperties(nullptr);
    check_row(query, &LoyaltyLevel::SetLoyaltyLevelType);
    MajorStartingUnit{}.ResolveProperties(nullptr);
    check_row(query, &Map::SetMapSizeType);
    Map_GreatPersonClass{}.ResolveProperties(nullptr);
    check_row(query, &Map_XP2::SetMapSizeType);
    check_row(query, &MapTemperature::SetMapTemperatureType);
    check_row(query, &MinorCivBonus::SetMinorCivBonusType);
    check_row(query, &Moment::SetMomentType);
    check_row(query, &MomentDataType::SetMomentDataType);
    MomentIllustration{}.ResolveProperties(nullptr);
    check_row(query, &MomentIllustrationType::SetMomentIllustrationType);
    check_row(query, &Month::SetMonthType);
    MutuallyExclusiveBuilding{}.ResolveProperties(nullptr);
    MutuallyExclusiveDistrict{}.ResolveProperties(nullptr);
    check_row(query, &NamedDesert::SetNamedDesertType);
    NamedDesertCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedLake::SetNamedLakeType);
    NamedLakeCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedMountain::SetNamedMountainType);
    NamedMountainCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedOcean::SetNamedOceanType);
    NamedOceanCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedRiver::SetNamedRiverType);
    NamedRiverCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedSea::SetNamedSeaType);
    NamedSeaCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NamedVolcano::SetNamedVolcanoType);
    NamedVolcanoCivilization{}.ResolveProperties(nullptr);
    check_row(query, &NodeDefinition::SetNodeType);
    check_row(query, &Notification::SetNotificationType);
    ObsoletePolicy{}.ResolveProperties(nullptr);
    check_row(query, &PlotEvalCondition::SetConditionType);
    check_row(query, &Policy::SetPolicyType);
    Policy_GovernmentExclusive_XP2{}.ResolveProperties(nullptr);
    check_row(query, &Policy_XP1::SetPolicyType);
    PolicyModifier{}.ResolveProperties(nullptr);
    PrevailingWind{}.ResolveProperties(nullptr);
    {
        Project row{};
        row.type = "ROW";
        check_view(row, query);
    }
    Project_BuildingCost{}.ResolveProperties(nullptr);
    Project_GreatPersonPoint{}.ResolveProperties(nullptr);
    check_row(query, &Project_MODE::SetProjectType);
    Project_ResourceCost{}.ResolveProperties(nullptr);
    check_row(query, &Project_XP1::SetProjectType);
    check_row(query, &Project_XP2::SetProjectType);
    Project_YieldConversion{}.ResolveProperties(nullptr);
    ProjectPrereq{}.ResolveProperties(nullptr);
    check_row(query, &ProposalBlocker::SetProposalBlockerType);
    check_row(query, &ProposalType::SetProposalType);
    check_row(query, &PseudoYield::SetPseudoYieldType);
    check_row(query, &Quest::SetQuestType);
    check_row(query, &RandomAgenda::SetAgendaType);
    check_row(query, &RandomAgenda_XP2::SetAgendaType);
    RandomAgendaCivicTag{}.ResolveProperties(nullptr);
    RandomAgendaEraTag{}.ResolveProperties(nullptr);
    check_row(query, &RandomAgendaForCivic::SetCivicType);
    check_row(query, &RandomAgendaInEra::SetEraType);
    check_row(query, &RandomEvent::SetRandomEventType);
    RandomEvent_Damage{}.ResolveProperties(nullptr);
    RandomEvent_DamagedUnit{}.ResolveProperties(nullptr);
    RandomEvent_Feature{}.ResolveProperties(nullptr);
    RandomEvent_Frequency{}.ResolveProperties(nullptr);
    RandomEvent_ImprovementPlacement{}.ResolveProperties(nullptr);
    RandomEvent_Notification{}.ResolveProperties(nullptr);
    RandomEvent_PillagedBuilding{}.ResolveProperties(nullptr);
    RandomEvent_PillagedDistrict{}.ResolveProperties(nullptr);
    RandomEvent_PillagedImprovement{}.ResolveProperties(nullptr);
    RandomEvent_Terrain{}.ResolveProperties(nullptr);
    RandomEvent_Yield{}.ResolveProperties(nullptr);
    check_row(query, &RealismSetting::SetRealismSettingType);
    check_row(query, &Religion::SetReligionType);
    {
        Resolution row{};
        row.type = "ROW";
        check_view(row, query);
    }
    ResolutionEffect{}.ResolveProperties(nullptr);
    {
        Resource row{};
        row.name = "ROW";
        check_view(row, query);
    }
    check_row(query, &Resource_Condition::SetResourceType);
    {
        Resource_Consumption row{};
        row.type_name = "ROW";
        check_view(row, query);
    }
    Resource_Distribution{}.ResolveProperties(nullptr);
    Resource_Harvest{}.ResolveProperties(nullptr);
    Resource_SeaLuxury{}.ResolveProperties(nullptr);
    Resource_SeaStrategic{}.ResolveProperties(nullptr);
    Resource_TradeRouteYield{}.ResolveProperties(nullptr);
    Resource_ValidFeature{}.ResolveProperties(nullptr);
    Resource_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &ResourceCorporation::SetResourceType);
    check_row(query, &ResourceIndustry::SetResourceType);
    {
        Route row{};
        row.type = "ROW";
        check_view(row, query);
    }
    Route_ResourceCost{}.ResolveProperties(nullptr);
    Route_ValidBuildUnit{}.ResolveProperties(nullptr);
    {
        Route_XP2 row{};
        row.SetRouteType("ROW");
        check(row.hash == row_hash);
        check_view(row, query);
        row.SetRouteType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    check_row(query, &SavingType::SetSavingType);
    ScenarioSpecificCommand{}.ResolveProperties(nullptr);
    check_row(query, &ScoringCategory::SetCategoryType);
    {
        ScoringLineItem row{};
        row.SetLineItemType("ROW");
        check(row.line_item_type_hash == row_hash);
        check_view(row, query);
        row.SetLineItemType(nullptr);
        check(!*row.GetTypeName() && row.line_item_type_hash == 0);
    }
    check_row(query, &Season::SetSeasonType);
    check_row(query, &SecretSociety::SetSecretSocietyType);
    check_row(query, &SettlementPreference::SetPreferenceType);
    StartBiasFeature{}.ResolveProperties(nullptr);
    StartBiasResource{}.ResolveProperties(nullptr);
    check_row(query, &StartBiasRiver::SetCivilizationType);
    StartBiasTerrain{}.ResolveProperties(nullptr);
    {
        StartEra row{};
        row.SetEraType("ROW");
        check(row.type == row_hash);
        check_view(row, query);
        row.SetEraType(nullptr);
        check(!*row.GetTypeName() && row.type == 0);
    }
    check_row(query, &StartEra_XP2::SetEraType);
    StartingBoostedCivic{}.ResolveProperties(nullptr);
    StartingBoostedTechnology{}.ResolveProperties(nullptr);
    StartingBuilding{}.ResolveProperties(nullptr);
    StartingCivic{}.ResolveProperties(nullptr);
    StartingGovernment{}.ResolveProperties(nullptr);
    check_row(query, &Strategy::SetStrategyType);
    Strategy_Priority{}.ResolveProperties(nullptr);
    Strategy_YieldPriority{}.ResolveProperties(nullptr);
    StrategyCondition{}.ResolveProperties(nullptr);
    check_row(query, &TargetType::SetTargetType);
    {
        Technology row{};
        row.type_name = "ROW";
        check_view(row, query);
    }
    check_row(query, &Technology_XP2::SetTechnologyType);
    TechnologyPrereq{}.ResolveProperties(nullptr);
    TechnologyRandomCost{}.ResolveProperties(nullptr);
    {
        Terrain row{};
        row.name = "ROW";
        check_view(row, query);
    }
    Terrain_YieldChange{}.ResolveProperties(nullptr);
    check_row(query, &TerrainClass::SetTerrainClassType);
    check_row(query, &Trait::SetTraitType);
    TraitModifier{}.ResolveProperties(nullptr);
    check_row(query, &TriggeredBehaviorTree::SetTriggerType);
    TurnPhase{}.ResolveProperties(nullptr);
    {
        TurnSegment row{};
        row.SetTurnSegmentType("ROW");
        check(row.hash == row_hash);
        check_view(row, query);
        row.SetTurnSegmentType(nullptr);
        check(!*row.GetTypeName() && row.hash == 0);
    }
    check_row(query, &TurnTimer::SetTurnTimerType);
    check_row(query, &Type::SetType);
    check_row(query, &Unit::SetUnitType);
    Unit_BuildingPrereq{}.ResolveProperties(nullptr);
    check_row(query, &Unit_MODE::SetUnitType);
    Unit_RebellionTag{}.ResolveProperties(nullptr);
    check_row(query, &Unit_RockbandResult_XP2::SetResultType);
    check_row(query, &Unit_XP2::SetUnitType);
    check_row(query, &UnitAbility::SetUnitAbilityType);
    UnitAbilityModifier{}.ResolveProperties(nullptr);
    UnitAiInfo{}.ResolveProperties(nullptr);
    check_row(query, &UnitAiType::SetAiType);
    UnitCapture{}.ResolveProperties(nullptr);
    check_row(query, &UnitCommand::SetCommandType);
    {
        UnitOperation row{};
        row.operation_type = "ROW";
        check_view(row, query);
    }
    check_row(query, &UnitOperation_XP2::SetOperationType);
    check_row(query, &UnitPromotion::SetUnitPromotionType);
    check_row(query, &UnitPromotionClass::SetPromotionClassType);
    UnitPromotionPrereq{}.ResolveProperties(nullptr);
    check_row(query, &UnitReplace::SetCivUniqueUnitType);
    UnitRetreat_XP1{}.ResolveProperties(nullptr);
    UnitUpgrade{}.ResolveProperties(nullptr);
    check_row(query, &Victory::SetVictoryType);
    check_row(query, &Visibility::SetVisibilityType);
    check_row(query, &Visibility_XP2::SetVisibilityType);
    check_row(query, &VotingBlocker::SetVotingBlockerType);
    check_row(query, &War::SetWarType);
    check_row(query, &WMD::SetWeaponType);
    check_row(query, &Yield::SetYieldType);
}

void check_numbers() {
    bool point = true;
    for (auto* s : {"", "+", "-", "-12", "+0005"}) check(IsNumber(s, &point) && !point);
    for (auto* s : {".", "+.", "-.5", "10.", "1.33"}) check(IsNumber(s, &point) && point);
    for (auto* s : {"1..0", "0-1", ".+", " 4", "0x30", "1e4", "5 "})
        check(!IsNumber(s, &point) && point);
}

void check_database(Database::SQLiteConnection& connection) {
    check(!connection.Query("SELECT missing", -1));
    std::unique_ptr<Query> query(connection.Query(
        "SELECT Flag, ?, ?, 'true', 'T', '1x', 'F', 'yes', 1.5, NULL FROM Flags", -1));
    char text[] = "old";
    check(query && query->Bind(1, text, true) && query->Bind(2, -8));
    text[0] = 'x';
    check(query->Step() && query->ColumnType(0) == 6 && query->GetBool(0));
    check(std::string_view(query->GetText(1)) == "old" && query->GetInt(2) == -8);
    check(query->GetBool(2) && query->GetBool(3) && query->GetBool(4) && query->GetBool(5));
    check(!query->GetBool(6) && !query->GetBool(7) && !query->GetBool(8) && !query->GetBool(9));
    check(query->GetFloat(8) == 1.5f && query->Reset());
    check(query->Step() && !query->GetText(1) && query->ColumnType(2) == Database::Null);
}

void check_properties(sqlite3* db) {
    Database::SQLiteConnection connection(db);
    check(sqlite3_exec(db, R"(
        CREATE TABLE Flags(Flag BOOLEAN);
        INSERT INTO Flags VALUES(1);
        CREATE TABLE Agendas(AgendaType, Description, Name, OperationList);
        INSERT INTO Agendas VALUES('ROW','x','y',NULL),('B','other','b',NULL),('C','','',NULL);
        CREATE TABLE TypeProperties(Type, Name, Value);
        INSERT INTO TypeProperties VALUES
            ('ROW','test','42'),('B','test','-7'),('B','String','old'),
            ('ROW','True','true'),('ROW','False','false'),('ROW','Int','-12'),
            ('ROW','String','1e5'),('ROW','Upper','TRUE'),('ROW','Empty',''),
            ('ROW','Float','+.125'),('ROW','Huge','4294967298'),('ROW','','-1'),
            ('C',NULL,'14'),('C','NoValue',NULL);
    )", nullptr, nullptr, nullptr) == 0);
    check_database(connection);
    PropertyManagerAccessor accessor;
    check(accessor.Get() == accessor.Get());
    check(accessor.Get()->RegisterKey("test") == test_key && accessor.Get()->names.at(test_key) == "test");
    std::unique_ptr<Query> query(connection.Query(
        "SELECT Name, Value FROM TypeProperties WHERE Type = ? ORDER BY Name", -1));
    check_rows(query.get());
    Row row;
    row._ResolveProperties(nullptr, nullptr);
    row._ResolveProperties(nullptr, "");
    row._ResolveProperties(query.get(), "C");
    check(!row.m_pkProperties);
    row._ResolveProperties(query.get(), "ROW");
    check(row.m_pkProperties && row.m_pkProperties->GetSize() == 10);
    check(row.m_pkProperties->begin()->m_key == UINT32_MAX);
    check(row.GetProperty(0xa2311c4c).GetType() == Value::dvt_Bool && bool(row.GetProperty(0xa2311c4c)));
    check(row.GetProperty(0x15f3b8cb).GetType() == Value::dvt_Bool && !bool(row.GetProperty(0x15f3b8cb)));
    check(row.GetProperty(0xd3e363ae).AsInt() == -12 && row.GetProperty(0xc545923d).AsInt() == 2);
    check(row.GetProperty(0x56f9ed3f).GetType() == Value::dvt_Int32 && !row.GetProperty(0x56f9ed3f).AsInt());
    check(row.GetProperty(0xf79b8e6e).GetType() == Value::dvt_Float && float(row.GetProperty(0xf79b8e6e)) == .125f);
    check(row.GetProperty(0x66ed4860).bytes == std::string("1e5", 4));
    check(row.GetProperty(0x50610f67).bytes == std::string("TRUE", 5));
    row._ResolveProperties(query.get(), "B");
    check(row.m_pkProperties->GetSize() == 10 && row.GetProperty(test_key).AsInt() == -7);
    check(row.GetProperty(0x66ed4860).bytes == std::string("old", 4));
    check(!row.FindProperty(0x95911307));
    DefinitionCollectionBuilder builder(&connection);
    DefinitionCollectionWithTypeIndex<Agenda> agendas;
    builder.BuildCollection<AgendaCollectionBuilder>(agendas);
    builder.ResolveProperties<AgendaCollectionBuilder>(agendas);
    check(agendas.size() == 3 && agendas.At(0)->GetProperty(test_key).AsInt() == 42);
    check(agendas.At(1)->GetProperty(test_key).AsInt() == -7 && !agendas.At(2)->FindProperty(test_key));
}
}

int main() {
    check_numbers();
    sqlite3* db{};
    check(sqlite3_open(":memory:", &db) == 0);
    check_properties(db);
    check(sqlite3_close(db) == 0);
    int released = 0;
    {
        Row row;
        if (row.FindProperty(42) || row.GetProperty(42).type ||
            &row.GetProperty(42) != &Row{}.GetProperty(0)) throw std::runtime_error("unbound properties");
        row.m_pkProperties = std::make_unique<TestPropertyMap>(released);
        auto& map = static_cast<TestPropertyMap&>(*row.m_pkProperties);
        if (row.FindProperty(42) != &map.value || row.FindProperty(0) ||
            &row.GetProperty(42) != &map.value || &row.GetProperty(0) != &map.fallback)
            throw std::runtime_error("bound property dispatch");
    }
    if (released != 1) throw std::runtime_error("stack property disposal");
    auto row = std::make_unique<Row>();
    row->m_pkProperties = std::make_unique<TestPropertyMap>(released);
    std::unique_ptr<IProperties> base = std::move(row);
    base.reset();
    if (released != 2) throw std::runtime_error("heap property disposal");
}
