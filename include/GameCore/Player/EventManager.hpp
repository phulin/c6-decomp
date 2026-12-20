#pragma once

#include "GameCore/City/WorkerCityID.hpp"
#include "XP2/Types.hpp"

#include "Simulation/Initialization/Types.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Resources.hpp"

namespace Simulation { struct BuildingDefinition; struct TrainingDefinition; }
namespace Simulation { struct PlayerUpkeep; }
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Barbarian { struct Instance; }
namespace GameCore::Diplomacy::Deal { struct Instance; }
namespace GameCore::Diplomacy::Deal::Item { struct Instance; }
namespace GameCore::Game { struct PlayerRandomDamageArray; }
namespace GameCore::City { struct Instance; }

namespace GameCore::Congress {

struct Manager;

struct Resolution;

} // namespace GameCore::Congress

namespace Simulation::Village { struct Plot; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Route { struct Builder; }
namespace GameCore::Combat { struct Results; }
namespace Simulation::Harvest { struct World; }
namespace Simulation::UnitPillage { struct World; }
namespace GameCore::Governor { struct Instance; }
namespace GameCore::Player { struct Governors; }
namespace Simulation::Governors { struct Site; }
namespace Simulation::Influence { struct EnvoyOrders; }
namespace GameCore::Trade { struct Manager; }
namespace GameCore::City { struct Trade; }
namespace GameCore::Unit { struct Instance; }

namespace GameCore::Game {

// Shared by the producers and all players in one game. Player IDs refer to
// the live manager slots. Callees needing the original object use it directly.
struct Signals {
    Signals();
    using Plot = GameCore::Map::IInstance::Plot;
    using City = GameCore::City::Instance;
    template<class... Args> using Signal = Simulation::Requirements::Signal<Args...>;
    // XP2 declaration order. Existing producers use resolved IDs or local
    // objects for some payloads. Unbound channels start with no listeners.
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> anarchy_begins;
    Signal<const GameCore::Unit::Instance*, const Plot*, Simulation::Initialization::Id> artifact_extracted;
    Signal<GameCore::Barbarian::Instance*> barbarian_tribe_created;
    Signal<GameCore::Barbarian::Instance*> barbarian_tribe_destroyed;
    Signal<Simulation::Initialization::Id, const City*> barbarian_spotted_city;
    Signal<Simulation::Initialization::Id, const City*> barbarian_raid_started;
    Signal<Simulation::Initialization::Id, const City*> barbarian_invasion_started;
    Signal<Simulation::Initialization::Id, const City*> barbarian_attack_at_city;
    Signal<GameCore::Unit::Instance*> unit_enter_barbarian_camp;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id> barbarian_tribe_conversion_points_changed;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id> barbarian_tribe_converted_to_civ;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id> barbarian_tribe_claimed_unique_unit;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id> barbarian_tribe_stole_tech;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id> barbarian_tribe_raided;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id> barbarian_tribe_hired;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id> barbarian_tribe_bribed;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id> barbarian_tribe_bribe_expired;
    Signal<GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, Simulation::Initialization::Id> barbarian_tribe_unit_ransomed;
    Signal<GameCore::Barbarian::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id> barbarian_tribe_incited;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> belief_added_to_religion;

    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> belief_added_to_pantheon;
    Signal<City*, Simulation::Initialization::Id, Simulation::Initialization::Id, bool> building_constructed;
    Signal<City*, Simulation::Initialization::Id, Simulation::Initialization::Id, bool> building_destroyed;
    Signal<const City*, Simulation::Initialization::Id, bool> building_pillage_changed;
    Signal<City*, Simulation::Initialization::Id> building_themed;
    Signal<const GameCore::Unit::Instance*, const GameCore::Unit::Instance*> captured_unit_coastal_raid;
    Signal<City*> city_besieged;
    Signal<City*, bool> city_built;
    Signal<City*, Simulation::Initialization::Id> city_founded_new_continent;
    Signal<Simulation::Initialization::Id, const City*, const GameCore::Unit::Instance*> pre_city_conquered;
    Signal<Simulation::Initialization::Id, const City*> city_conquered;
    Signal<const City*> city_destroyed;
    Signal<Simulation::Initialization::Id, const City*> city_liberated;
    Signal<Simulation::Initialization::Id, const City*> city_loyalty_changed;
    Signal<Simulation::Initialization::Id, const City*> city_loyalty_changed_pre_transfer;
    Signal<City*> city_loyalty_score_changed;
    Signal<Simulation::Initialization::Id, const City*> city_occupied;
    Signal<Simulation::Initialization::Id, const City*> last_occupied;
    Signal<const City*, Simulation::Initialization::Id> city_population_changed;
    Signal<Simulation::Initialization::Id, const City*> city_razed;

    Signal<const City*, Simulation::Initialization::Id, Simulation::Initialization::Hash> city_transferred;
    Signal<Simulation::Initialization::Id, const City*> city_ceded;
    Signal<Simulation::Initialization::Id, const City*> city_returned;
    Signal<const City*> capital_city_changed;
    Signal<City*, Simulation::Initialization::Id, Simulation::Initialization::Id> city_changes_pantheon;
    Signal<City*, Simulation::Initialization::Id, Simulation::Initialization::Id> city_changes_religion;
    Signal<const City*, bool> city_power_changed;
    Signal<const City*, Simulation::Initialization::Id> city_power_generated_from_resource;
    Signal<City*> city_lost_to_dark_age;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> civic_culturevated;
    Signal<GameCore::Player::Instance*, Simulation::Initialization::Id> civic_boost_triggered;
    Signal<const GameCore::Combat::Results&> combat_occurred;
    Signal<GameCore::Unit::Instance*, const Plot*, GameCore::Player::Instance&> contamination_cleared;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, bool> diplomatic_vp_changed;
    Signal<Simulation::Initialization::Id, const City*> disloyal_city_kept;
    Signal<Simulation::DistrictWork*, bool> district_constructed;
    Signal<const Simulation::DistrictWork*> district_pillaged;
    Signal<const Simulation::DistrictWork*> district_repaired;
    Signal<const Simulation::DistrictWork*> district_destroyed;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*, Simulation::Initialization::Id, const GameCore::Diplomacy::Deal::Instance&> deal_offered;

    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, const GameCore::Diplomacy::Deal::Instance&> deal_enacted;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, const GameCore::Diplomacy::Deal::Item::Instance&> deal_item_expired;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, const GameCore::Diplomacy::Deal::Item::Instance&> deal_item_reneged;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> encounter_unit;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> faith_earned;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> check_new_faith_purchases;
    Signal<const Plot*, Simulation::Initialization::Id> feature_placed;
    Signal<const Plot*, Simulation::Initialization::Id> feature_removed;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> find_new_continent;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::PlotCoord> find_wonder;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_find_new_continent;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id, Simulation::PlotCoord> unit_find_wonder;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> game_era_changed;
    Signal<> game_resumed;
    Signal<> game_started;
    Signal<Simulation::Initialization::Hash> turn_started;
    Signal<Simulation::Initialization::Hash, Simulation::Initialization::Hash> turn_phase_started;
    Signal<Simulation::Initialization::Hash> turn_phase_ended;
    Signal<Simulation::Initialization::Hash> turn_ended;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> government_enacted;

    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> government_retracted;
    Signal<GameCore::Player::GreatPeoplePoints*, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> great_person_points;
    Signal<GameCore::Unit::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> great_person_created;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> great_person_activated;
    Signal<const GameCore::Player::Instance&, Simulation::Initialization::Id, Simulation::Initialization::Id> import_resource;
    Signal<const Plot*, const GameCore::ImprovementInitializationParameters&> improvement_constructed;
    Signal<const Plot*, Simulation::Initialization::Id> improvement_pillaged;
    Signal<const Plot*, Simulation::Initialization::Id> improvement_repaired;
    Signal<const Plot*, Simulation::Initialization::Id, Simulation::Initialization::Id, bool> improvement_destroyed;
    Signal<Simulation::Initialization::Id, const GameCore::Unit::Instance*> improvement_destroyed_by_unit;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> inquisition_launched;
    Signal<Simulation::Initialization::Id, Simulation::PlotCoord> park_constructed;
    Signal<Simulation::Initialization::Id, Simulation::PlotCoord> national_park_destroyed;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> new_majority_religion;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> unit_pillaged;
    Signal<GameCore::Player::Instance*> player_initialized;
    Signal<Simulation::Initialization::Id> player_destroyed;
    Signal<const GameCore::Player::Instance*> player_revived;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id> player_introduced;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id> player_agenda_added;

    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Hash, Simulation::Initialization::Id> player_property_changed;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> player_era_changed;
    Signal<Simulation::Initialization::Id> player_turn_start;
    Signal<GameCore::Player::Instance*> player_turn_ended;
    Signal<GameCore::Player::Instance*> player_new_turn_phase_started;
    Signal<GameCore::Player::Instance*> player_turn_initialization_complete;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> player_treasury_changed;
    Signal<Simulation::Initialization::Id, bool> player_dark_age_changed;
    Signal<Simulation::Initialization::Id, bool> player_golden_age_changed;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> commemoration_begun;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> commemoration_ended;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> pride_moment_complimented;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Hash, Simulation::Initialization::Id> moment_recorded;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> emergency_available;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> emergency_started;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> emergency_ended;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> emergency_rejected;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> emergency_member_killed;
    Signal<GameCore::Congress::Manager&> world_congress_normal_stage_this_phase;
    Signal<GameCore::Congress::Manager&> world_congress_special_stage_this_phase;

    Signal<GameCore::Congress::Manager&> world_congress_ready_for_stage1;
    Signal<GameCore::Congress::Manager&> world_congress_ready_for_stage2;
    Signal<GameCore::Congress::Manager&> world_congress_ready_for_stage3;
    Signal<GameCore::Congress::Manager&, const GameCore::Congress::Resolution&, Simulation::Initialization::Id> resolution_bid_successful;
    Signal<GameCore::Congress::Manager&, const GameCore::Congress::Resolution&> resolution_vote_successful;
    Signal<GameCore::Congress::Manager&, const GameCore::Congress::Resolution&, Simulation::Initialization::Id> world_congress_resolution_apply;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> river_flood_mitigated;
    Signal<Simulation::WorkerCityID, Simulation::Initialization::Id> coastal_flood_mitigated;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> team_victorious;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> player_defeated;
    Signal<Simulation::Initialization::Id, const PlayerRandomDamageArray&> random_event_damage;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Hash, Simulation::Initialization::Hash, Simulation::Initialization::Hash> player_hit_by_random_event;
    Signal<Simulation::Initialization::Id> random_event_sea_level;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> players_met;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id, bool> gave_influence_token;
    Signal<GameCore::Player::Instance*, bool> player_suzerain_unique_bonus_disable_changed;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Hash, bool> war_declared;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> peace_declared;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> player_denounced;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> denounce_ended;

    Signal<GameCore::Player::Instance*, GameCore::Player::Instance*> friendship_declared;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> friendship_ended;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*, Simulation::Initialization::Id> alliance_declared;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*, Simulation::Initialization::Id> alliance_ended;
    Signal<GameCore::Player::Instance&, GameCore::Player::Instance&, Simulation::Initialization::Id> alliance_leveled;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> defensive_pact_declared;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> defensive_pact_ended;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> open_borders_declared;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> open_borders_ended;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> research_agreement_declared;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> research_agreement_ended;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> demand_received;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> delegation_established;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> delegation_ended;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> embassy_established;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> embassy_ended;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> diplomatic_visibility_changed;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*, Simulation::Initialization::Hash> kudo_sent;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*, Simulation::Initialization::Hash> warning_sent;
    Signal<Simulation::Initialization::Id, City*, bool> spy_captured;

    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*> spy_detected;
    Signal<Simulation::Initialization::Id, Simulation::PlotCoord, Simulation::Initialization::Id> nuke_used;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id> wmd_count_changed;
    Signal<Simulation::Initialization::Id, City*, bool> spy_disrupt_rocketry;
    Signal<Simulation::Initialization::Id, City*, bool> spy_great_work_heist;
    Signal<Simulation::Initialization::Id, City*, bool> spy_recruit_partisans;
    Signal<Simulation::Initialization::Id, City*, bool> spy_sabotage_production;
    Signal<Simulation::Initialization::Id, City*, bool> spy_siphon_funds;
    Signal<Simulation::Initialization::Id, City*, bool> spy_steal_tech_boost;
    Signal<Simulation::Initialization::Id, City*, bool> spy_fabricate_scandal;
    Signal<Simulation::Initialization::Id, City*, bool> spy_foment_unrest;
    Signal<Simulation::Initialization::Id, City*, bool> spy_neutralize_governor;
    Signal<Simulation::Initialization::Id, City*, bool> spy_breach_dam;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*, Simulation::Initialization::Id> promise_broken;
    Signal<const GameCore::Player::Instance*, const GameCore::Player::Instance*, Simulation::Initialization::Id> promise_kept;
    Signal<const GameCore::Player::Instance&, Simulation::Initialization::Id> ai_begin_war_preparation;
    Signal<const GameCore::Player::Instance&, Simulation::Initialization::Id, const char*> ai_begin_military_operation;
    Signal<const GameCore::Player::Instance&, Simulation::Initialization::Id, bool> ai_strategy_change;
    Signal<const Plot*, Simulation::Initialization::Id> plot_appeal_changed;
    Signal<const GameCore::Unit::Instance*, const Plot*> plot_revealed;

    Signal<const GameCore::Player::Instance&, City*, Plot*> plot_purchased;
    Signal<Simulation::Initialization::Id, City*, const Plot*, Simulation::WorkerCityID> plot_annexed;
    Signal<Simulation::Initialization::Id, const Simulation::PlotCoord&, const Simulation::PlotCoord&, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id> plot_acquired_from_culture_bomb;
    Signal<Simulation::PlotCoord, Simulation::WorkerCityID, Simulation::WorkerCityID> plot_city_ownership_changed;
    Signal<Simulation::PlotCoord, Simulation::Initialization::Hash, Simulation::Initialization::Id> plot_property_changed;
    Signal<Simulation::PlotCoord, Simulation::Initialization::Id, Simulation::Initialization::Id> fallout_changed;
    Signal<Simulation::PlotCoord, bool> plot_pre_submerged_state_changed;
    Signal<Simulation::PlotCoord, bool> plot_submerged_state_changed;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id> policy_enacted;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id> policy_retracted;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id> policy_obsoleted;
    Signal<const City*, Simulation::Initialization::Id> project_started_in_city;
    Signal<City*, Simulation::Initialization::Id> project_advanced_in_city;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> player_levy_military;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::ResourceOwnership, Simulation::Initialization::Id> resources_changed;
    Signal<Plot*, Simulation::Initialization::Id> resource_harvested;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> relic_received;
    Signal<Simulation::PlotCoord, Simulation::Initialization::Id, Simulation::Initialization::Id> route_changed;
    Signal<GameCore::Player::Instance*, Simulation::Initialization::Id> player_resource_visibility_changed;
    Signal<GameCore::Player::Instance*, Simulation::Initialization::Id, const Plot*> player_resources_plot_visibility_changed;

    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id> tile_resource_visibility_changed;
    Signal<Simulation::Initialization::Id> science_vp_changed;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> tech_researched;
    Signal<GameCore::Player::Instance*, Simulation::Initialization::Id> technology_boost_triggered;
    Signal<Simulation::Initialization::Id, Simulation::WorkerCityID, Simulation::WorkerCityID> resource_traded;
    Signal<Simulation::WorkerCityID, Simulation::WorkerCityID> route_started;
    Signal<Simulation::WorkerCityID, Simulation::WorkerCityID, bool> route_ended;
    Signal<const GameCore::Unit::Instance*, const GameCore::Unit::Instance*, Simulation::PlotCoord> trade_route_plundered;
    Signal<Simulation::WorkerCityID, Simulation::WorkerCityID> potential_trade_route_started;
    Signal<GameCore::Player::Instance*, GameCore::Player::Instance*, Simulation::WorkerCityID, Simulation::WorkerCityID> potential_trade_route_ended;
    Signal<> potential_trade_routes_cleared;
    Signal<const GameCore::City::Trade*, Simulation::Initialization::Id> trade_post_creating;
    Signal<Simulation::WorkerCityID, Simulation::Initialization::Id, bool> trading_post_changed;
    Signal<GameCore::Unit::Instance*, const Simulation::PlotCoord&> unit_air_lifted;
    Signal<GameCore::Unit::Instance*, const Simulation::PlotCoord&> unit_paradropped;
    Signal<GameCore::Unit::Instance*, const City*> unit_created;
    Signal<GameCore::Unit::Instance*, const City*> unit_initialized;
    Signal<GameCore::Unit::Instance*, const City*> unit_created_in_city;
    Signal<GameCore::Unit::Instance*> unit_destroyed;
    Signal<GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_discovered_volcano;

    Signal<const GameCore::Unit::Instance*, const GameCore::Unit::Instance*> unit_killed_in_combat;
    Signal<GameCore::Unit::Instance*> unit_retreated;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_religious_heal;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_trigger_goody_hut;
    Signal<const Simulation::Village::Plot*, Simulation::Initialization::Id> plot_trigger_goody_hut;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id> unit_healed;
    Signal<const GameCore::Unit::Instance*, const GameCore::Unit::Instance*> unit_sacrificed;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id> unit_take_defense_damage;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_ability_earned;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_ability_revoked;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_promoted;
    Signal<City*, const Plot*, Simulation::Initialization::Id> city_wmd_strike;
    Signal<GameCore::Unit::Instance*, const Plot*, Simulation::Initialization::Id> unit_wmd_strike;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id> wmd_city_hits_changed;
    Signal<GameCore::Player::Instance*, Simulation::Initialization::Id> wmd_built;
    Signal<GameCore::Unit::Instance*> unit_named;
    Signal<GameCore::Unit::Instance*, Simulation::Initialization::Hash> unit_property_changed;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_promotion_earned;
    Signal<GameCore::Unit::Instance*, Simulation::Initialization::Id> post_unit_promotion_earned;
    Signal<const GameCore::Unit::Instance*, Simulation::Initialization::Id> unit_promotion_revoked;

    Signal<const GameCore::Unit::Instance*> unit_formation_changed;
    Signal<const GameCore::Unit::Instance*> unit_army_formed;
    Signal<const GameCore::Unit::Instance*> unit_corps_formed;
    Signal<GameCore::Unit::Instance*> unit_levied;
    Signal<GameCore::Unit::Instance*, const Simulation::PlotCoord&, const Simulation::PlotCoord&> unit_moved;
    Signal<GameCore::Unit::Instance*, const Simulation::PlotCoord&, Simulation::Initialization::Id, Simulation::Initialization::Id> unit_tourism_bomb;
    GameCore::Message::Signal<void(City*, GameCore::BuildingTypes)> wonder_started;
    Signal<Simulation::Initialization::Id, Simulation::PlotCoord> world_circumnavigated;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> pantheon_founded;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> religion_founded;
    Signal<GameCore::Player::Instance*, GameCore::Player::Instance*, const City&> city_converted;
    Signal<Simulation::Initialization::Id, GameCore::Player::Instance&, Simulation::Initialization::Id> city_religion_changed;
    Signal<const GameCore::Governor::Instance*, const City*> governor_established;
    Signal<const GameCore::Governor::Instance*, const City*> governor_assigned_to_city;
    Signal<const GameCore::Governor::Instance*, const City*> governor_removed_from_city;
    Signal<const GameCore::Governor::Instance*, Simulation::Initialization::Id> governor_promoted;
    Signal<const GameCore::Governor::Instance*> governor_appointed;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> society_discovered;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> society_joined;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> society_left;

    GameCore::Message::Signal<void(GameCore::Map::Instance*)> map_initialized;
    Signal<Simulation::Initialization::Id> player_connected;
    Signal<Simulation::Initialization::Id> player_disconnected;
    Signal<Simulation::Initialization::Id, bool&> initialize_visual_state;
    Signal<Simulation::Initialization::Id, bool&> restore_visual_state;
    Signal<Simulation::Initialization::Hash> map_generation_complete;
    Signal<bool> state_locked;
    Signal<const City&> city_renamed;
    Signal<const City*, Simulation::Initialization::Hash, Simulation::Initialization::Id> city_property_changed;
    Signal<GameCore::Unit::Instance*, Simulation::Initialization::Id> hero_created;
    Signal<GameCore::Unit::Instance*, Simulation::Initialization::Id> hero_expired;
    Signal<const GameCore::Player::Instance*, Simulation::Initialization::Id> player_discovered_hero;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> resource_monopoly_gained;
    Signal<Simulation::Initialization::Id, Simulation::Initialization::Id> resource_monopoly_lost;
    Signal<const City*, Simulation::Initialization::Id> great_work_added;
    Signal<const City*, Simulation::Initialization::Id> great_work_removed;

    // Simulator completion event, distinct from project start and progress.
    Signal<const City*, Simulation::Initialization::Id> project_completed;
    // These effect callbacks require the original manager and resolved row or site.
    Signal<GameCore::Unit::Instance*, GameCore::GoodyHutTypes> unit_hut_effect;
    Signal<const GameCore::Map::Plot::Instance*, GameCore::GoodyHutTypes> plot_hut_effect;
    Signal<GameCore::Player::Governors&, GameCore::Governor::Instance*, Simulation::Governors::Site*> governor_established_effect,
        governor_removed_effect;
    Signal<GameCore::Player::Governors&, GameCore::Governor::Instance*, Simulation::Initialization::Id> governor_promoted_effect;

    // Borrow these worlds for the lifetime of the subscriptions.
    Simulation::Influence::EnvoyOrders* envoys = nullptr;
    GameCore::Trade::Manager* trade = nullptr;
    GameCore::Map::Improvement::Builder* build = nullptr;
    const GameCore::Map::Route::Builder* routes = nullptr;
    Simulation::UnitPillage::World* pillage = nullptr;
    Simulation::Harvest::World* harvest = nullptr;
    std::span<const Simulation::ZoningDefinition> districts{};
    std::span<const Simulation::Initialization::DistrictTraits::Row> district_traits{};
    std::span<const Simulation::BuildingDefinition> buildings{};
    std::span<const Simulation::TrainingDefinition> unit_definitions{};
    std::span<const std::string> citizen_names{};
    Simulation::Initialization::Id camp = -1;
    struct CivicAgenda { Simulation::Initialization::Id civic, count; std::vector<Simulation::Initialization::Id> tags; Simulation::Initialization::Id visibility; };
    std::vector<CivicAgenda> agendas{};
    // External component calls. The first argument identifies the listener.
    std::function<void(GameCore::Player::Instance&, Simulation::DistrictWork*, bool)> district_grants{};
    std::function<void(GameCore::Player::Instance&, City*, Simulation::Initialization::Id, Simulation::Initialization::Id, bool)> building_grants{};
    std::function<void(GameCore::Player::Instance&, Simulation::Initialization::Id, Simulation::Initialization::Hash)> project_points{};
    std::function<void(GameCore::Player::Instance&, GameCore::Unit::Instance*, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Id)> person_points{};
    std::function<void(GameCore::Player::Instance&, Simulation::Initialization::Id, Simulation::Initialization::Id, Simulation::Initialization::Hash, bool)> diplomacy_war{};
    [[nodiscard]] Simulation::Initialization::Id GetEraOfPrereqs(Simulation::Initialization::Id building, const GameCore::Configuration::Game::Instance&) const;

public:
    // XP2 declaration 0x2695140
    ~Signals();
};

} // namespace GameCore::Game

namespace Simulation::Initialization {

// Player::Resources event methods share the tile and stockpile state of
// builder::World. The owner is the listener, even for foreign plots.
struct ResourceEvents {
    GameCore::Game::Signals& world;
    Id owner;

    [[nodiscard]] Id GetResourceExtractableAt(const GameCore::Map::IInstance::Plot*, Id district) const;
    void OnDistrictConstructed(const DistrictWork*);
    void OnDistrictPillaged(const DistrictWork*);
    void OnDistrictRepaired(const DistrictWork*);
    void OnDistrictDestroyed(const DistrictWork*);
    void OnBuildingConstructed(const GameCore::City::Instance*, Id, Id, bool);
    void OnBuildingDestroyed(const GameCore::City::Instance*, Id, Id, bool);
    void OnResourceTraded(GameCore::Player::Resources&, const ResourceEffects&, Id, WorkerCityID, WorkerCityID);

private:
    const GameCore::Map::IInstance::Plot* district_plot(const DistrictWork*) const;
    const GameCore::Map::IInstance::Plot* building_plot(const GameCore::City::Instance*, Id, Id) const;
    void change(const GameCore::Map::IInstance::Plot&, Id before_district, Id after_district);
};

void TechEraChanged(PlayerUpkeep&, Id owner, Id source, Id era, GameCore::Random&);
void CivicEraChanged(PlayerUpkeep&, Id owner, Id source, Id era, GameCore::Random&);
void UnlockBuildingPolicy(PlayerUpkeep&, Id city_owner, Id building);
void TechBuildingConstructed(PlayerUpkeep&, Initializer&, Id owner, Id city_owner, Id type, bool constructed);
void CivicBuildingConstructed(PlayerUpkeep&, Initializer&, Id owner, Id city_owner, Id type, bool constructed);

struct EventManager {
    explicit EventManager(GameCore::Player::Instance* = nullptr);
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;
    ~EventManager();

    GameCore::Player::Instance* owner = nullptr;
    void Initialize(GameCore::Player::Instance*);
    void Reset();
    void InitializeListeners(Initializer*);
    void Uninitialize(bool game_present);

    void OnGovernmentEnacted(Id, Id);
    void OnGovernmentRetracted(Id, Id);
    void OnPlayerEraChanged(Id, Id);
    void OnPlayerTechResearched(Id, Id);
    void OnPlayerCivicCulturevated(Id, Id);
    void OnPlayerDestroyed(Id);
    void OnCityLiberated(Id, const GameCore::City::Instance*);
    void OnDistrictConstructed(DistrictWork*, bool);
    void OnDistrictPillaged(const DistrictWork*);
    void OnDistrictRepaired(const DistrictWork*);
    void OnDistrictDestroyed(const DistrictWork*);
    void OnBuildingConstructed(GameCore::City::Instance*, Id, Id, bool);
    void OnBuildingDestroyed(GameCore::City::Instance*, Id, Id, bool);
    void OnProjectAdvanced(Id, Hash);
    void OnCityBuilt(GameCore::City::Instance*, bool);
    void OnPlayerResourcesChanged(Id, Id, ResourceOwnership, Id);
    void OnImprovementConstructed(const GameCore::Map::IInstance::Plot*, const GameCore::ImprovementInitializationParameters&);
    void OnImprovementPillaged(const GameCore::Map::IInstance::Plot*, Id);
    void OnImprovementRepaired(const GameCore::Map::IInstance::Plot*, Id);
    void OnImprovementDestroyed(const GameCore::Map::IInstance::Plot*, Id, Id, bool);
    void OnImprovementDestroyedByUnit(Id, const GameCore::Unit::Instance*);
    void OnResourceTraded(Id, WorkerCityID, WorkerCityID);
    void OnTradePostToBeCreated(const GameCore::City::Trade*, Id);
    void OnTradeRouteStarted(WorkerCityID, WorkerCityID);
    void OnPlayersMet(Id, Id);
    void OnWarDeclared(Id, Id, Hash, bool);
    void OnPeaceDeclared(Id, Id);
    void OnFeatureRemoved(const GameCore::Map::IInstance::Plot*, Id);
    void OnNationalParkConstructed(Id, PlotCoord);
    void OnFeaturePlaced(const GameCore::Map::IInstance::Plot*, Id);
    void OnGreatPersonCreated(GameCore::Unit::Instance*, Id, Id, Id);

private:
    std::array<Requirements::Unsubscribe, 31> handles{};
    Initializer* game = nullptr;
    GameCore::Game::Signals& signals() const;
    ResourceEvents resources() const;
    GameCore::Trade::Manager* trades() const;
    Influence::EnvoyOrders* envoys() const;
};

} // namespace Simulation::Initialization
