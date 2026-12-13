#pragma once

#include "c6/initialization.hpp"
#include "c6/map_signal.hpp"
#include "c6/player_districts.hpp"
#include "c6/player/player_signals.hpp"
#include "c6/requirements.hpp"
#include "c6/stockpile.hpp"

namespace c6 { struct BarbarianTribe; }
namespace c6::deals { struct Instance; struct Item; }
namespace c6::random_events { struct DamageByPlayer; }
namespace c6::found_city { struct Record; }
namespace c6::congress { struct Manager; struct Resolution; }
namespace c6::village { struct Plot; struct GoodyHut; struct SubType; }
namespace c6::builder { struct World; struct Parameters; struct Routes; }
namespace c6::ranged_operations { struct Results; }
namespace c6::harvest { struct World; }
namespace c6::unit_pillage { struct World; }
namespace c6::governors { struct Instance; struct Governors; struct Site; }
namespace c6::influence { struct EnvoyOrders; }
namespace c6::trade { struct Manager; struct CityTrade; }

namespace c6::initialization {

struct StartingUnit;

// Shared by the producers and all players in one game. Player IDs refer to
// the live manager slots. Callees needing the original object use it directly.
struct GameSignals {
    GameSignals();
    using Plot = Map::Plot;
    using City = found_city::Record;
    template<class... Args> using Signal = requirements::Signal<Args...>;
    // XP2 declaration order. Existing producers use resolved IDs or local
    // objects for some payloads. Unbound channels start with no listeners.
    Signal<const Player*, Id, Id, Id> anarchy_begins;
    Signal<const StartingUnit*, const Plot*, Id> artifact_extracted;
    Signal<BarbarianTribe*> barbarian_tribe_created;
    Signal<BarbarianTribe*> barbarian_tribe_destroyed;
    Signal<Id, const City*> barbarian_spotted_city;
    Signal<Id, const City*> barbarian_raid_started;
    Signal<Id, const City*> barbarian_invasion_started;
    Signal<Id, const City*> barbarian_attack_at_city;
    Signal<StartingUnit*> unit_enter_barbarian_camp;
    Signal<BarbarianTribe*, Id> barbarian_tribe_conversion_points_changed;
    Signal<BarbarianTribe*, Id> barbarian_tribe_converted_to_civ;
    Signal<BarbarianTribe*, Id> barbarian_tribe_claimed_unique_unit;
    Signal<BarbarianTribe*, Id> barbarian_tribe_stole_tech;
    Signal<BarbarianTribe*, Id> barbarian_tribe_raided;
    Signal<BarbarianTribe*, Id, Id> barbarian_tribe_hired;
    Signal<BarbarianTribe*, Id> barbarian_tribe_bribed;
    Signal<BarbarianTribe*, Id> barbarian_tribe_bribe_expired;
    Signal<BarbarianTribe*, StartingUnit*, Id> barbarian_tribe_unit_ransomed;
    Signal<BarbarianTribe*, Id, Id> barbarian_tribe_incited;
    Signal<Id, Id, Id> belief_added_to_religion;

    Signal<Id, Id, Id> belief_added_to_pantheon;
    Signal<City*, Id, Id, bool> building_constructed;
    Signal<City*, Id, Id, bool> building_destroyed;
    Signal<const City*, Id, bool> building_pillage_changed;
    Signal<City*, Id> building_themed;
    Signal<const StartingUnit*, const StartingUnit*> captured_unit_coastal_raid;
    Signal<City*> city_besieged;
    Signal<City*, bool> city_built;
    Signal<City*, Id> city_founded_new_continent;
    Signal<Id, const City*, const StartingUnit*> pre_city_conquered;
    Signal<Id, const City*> city_conquered;
    Signal<const City*> city_destroyed;
    Signal<Id, const City*> city_liberated;
    Signal<Id, const City*> city_loyalty_changed;
    Signal<Id, const City*> city_loyalty_changed_pre_transfer;
    Signal<City*> city_loyalty_score_changed;
    Signal<Id, const City*> city_occupied;
    Signal<Id, const City*> last_occupied;
    Signal<const City*, Id> city_population_changed;
    Signal<Id, const City*> city_razed;

    Signal<const City*, Id, Hash> city_transferred;
    Signal<Id, const City*> city_ceded;
    Signal<Id, const City*> city_returned;
    Signal<const City*> capital_city_changed;
    Signal<City*, Id, Id> city_changes_pantheon;
    Signal<City*, Id, Id> city_changes_religion;
    Signal<const City*, bool> city_power_changed;
    Signal<const City*, Id> city_power_generated_from_resource;
    Signal<City*> city_lost_to_dark_age;
    Signal<Id, Id> civic_culturevated;
    Signal<Player*, Id> civic_boost_triggered;
    Signal<const ranged_operations::Results&> combat_occurred;
    Signal<StartingUnit*, const Plot*, Player&> contamination_cleared;
    Signal<Id, Id, bool> diplomatic_vp_changed;
    Signal<Id, const City*> disloyal_city_kept;
    Signal<DistrictWork*, bool> district_constructed;
    Signal<const DistrictWork*> district_pillaged;
    Signal<const DistrictWork*> district_repaired;
    Signal<const DistrictWork*> district_destroyed;
    Signal<const Player*, const Player*, Id, const deals::Instance&> deal_offered;

    Signal<Id, Id, const deals::Instance&> deal_enacted;
    Signal<Id, Id, const deals::Item&> deal_item_expired;
    Signal<Id, Id, const deals::Item&> deal_item_reneged;
    Signal<Id, Id> encounter_unit;
    Signal<Id, Id> faith_earned;
    Signal<Id, Id, Id> check_new_faith_purchases;
    Signal<const Plot*, Id> feature_placed;
    Signal<const Plot*, Id> feature_removed;
    Signal<Id, Id> find_new_continent;
    Signal<Id, Id, PlotCoord> find_wonder;
    Signal<const StartingUnit*, Id> unit_find_new_continent;
    Signal<const StartingUnit*, Id, PlotCoord> unit_find_wonder;
    Signal<Id, Id> game_era_changed;
    Signal<> game_resumed;
    Signal<> game_started;
    Signal<Hash> turn_started;
    Signal<Hash, Hash> turn_phase_started;
    Signal<Hash> turn_phase_ended;
    Signal<Hash> turn_ended;
    Signal<Id, Id> government_enacted;

    Signal<Id, Id> government_retracted;
    Signal<great_people::GreatPeoplePoints*, Id, Id, Id> great_person_points;
    Signal<StartingUnit*, Id, Id, Id> great_person_created;
    Signal<const StartingUnit*, Id> great_person_activated;
    Signal<const Player&, Id, Id> import_resource;
    Signal<const Plot*, const builder::Parameters&> improvement_constructed;
    Signal<const Plot*, Id> improvement_pillaged;
    Signal<const Plot*, Id> improvement_repaired;
    Signal<const Plot*, Id, Id, bool> improvement_destroyed;
    Signal<Id, const StartingUnit*> improvement_destroyed_by_unit;
    Signal<Id, Id> inquisition_launched;
    Signal<Id, PlotCoord> park_constructed;
    Signal<Id, PlotCoord> national_park_destroyed;
    Signal<Id, Id> new_majority_religion;
    Signal<const StartingUnit*, Id, Id, Id, Id> unit_pillaged;
    Signal<Player*> player_initialized;
    Signal<Id> player_destroyed;
    Signal<const Player*> player_revived;
    Signal<const Player*, Id> player_introduced;
    Signal<const Player*, Id, Id> player_agenda_added;

    Signal<const Player*, Hash, Id> player_property_changed;
    Signal<Id, Id, Id> player_era_changed;
    Signal<Id> player_turn_start;
    Signal<Player*> player_turn_ended;
    Signal<Player*> player_new_turn_phase_started;
    Signal<Player*> player_turn_initialization_complete;
    Signal<Id, Id> player_treasury_changed;
    Signal<Id, bool> player_dark_age_changed;
    Signal<Id, bool> player_golden_age_changed;
    Signal<Id, Id> commemoration_begun;
    Signal<Id, Id> commemoration_ended;
    Signal<Id, Id, Id, Id> pride_moment_complimented;
    Signal<Id, Hash, Id> moment_recorded;
    Signal<Id, Id, Id> emergency_available;
    Signal<Id, Id, Id> emergency_started;
    Signal<Id, Id, Id> emergency_ended;
    Signal<Id, Id, Id> emergency_rejected;
    Signal<Id, Id, Id> emergency_member_killed;
    Signal<congress::Manager&> world_congress_normal_stage_this_phase;
    Signal<congress::Manager&> world_congress_special_stage_this_phase;

    Signal<congress::Manager&> world_congress_ready_for_stage1;
    Signal<congress::Manager&> world_congress_ready_for_stage2;
    Signal<congress::Manager&> world_congress_ready_for_stage3;
    Signal<congress::Manager&, const congress::Resolution&, Id> resolution_bid_successful;
    Signal<congress::Manager&, const congress::Resolution&> resolution_vote_successful;
    Signal<congress::Manager&, const congress::Resolution&, Id> world_congress_resolution_apply;
    Signal<Id, Id, Id> river_flood_mitigated;
    Signal<WorkerCityID, Id> coastal_flood_mitigated;
    Signal<Id, Id> team_victorious;
    Signal<Id, Id> player_defeated;
    Signal<Id, const random_events::DamageByPlayer&> random_event_damage;
    Signal<Id, Id, Hash, Hash, Hash> player_hit_by_random_event;
    Signal<Id> random_event_sea_level;
    Signal<Id, Id> players_met;
    Signal<Id, Id, Id, Id, bool> gave_influence_token;
    Signal<Player*, bool> player_suzerain_unique_bonus_disable_changed;
    Signal<Id, Id, Hash, bool> war_declared;
    Signal<Id, Id> peace_declared;
    Signal<const Player*, const Player*> player_denounced;
    Signal<const Player*, const Player*> denounce_ended;

    Signal<Player*, Player*> friendship_declared;
    Signal<const Player*, const Player*> friendship_ended;
    Signal<const Player*, const Player*, Id> alliance_declared;
    Signal<const Player*, const Player*, Id> alliance_ended;
    Signal<Player&, Player&, Id> alliance_leveled;
    Signal<const Player*, const Player*> defensive_pact_declared;
    Signal<const Player*, const Player*> defensive_pact_ended;
    Signal<const Player*, const Player*> open_borders_declared;
    Signal<const Player*, const Player*> open_borders_ended;
    Signal<const Player*, const Player*> research_agreement_declared;
    Signal<const Player*, const Player*> research_agreement_ended;
    Signal<const Player*, const Player*> demand_received;
    Signal<const Player*, const Player*> delegation_established;
    Signal<const Player*, const Player*> delegation_ended;
    Signal<const Player*, const Player*> embassy_established;
    Signal<const Player*, const Player*> embassy_ended;
    Signal<const Player*, const Player*> diplomatic_visibility_changed;
    Signal<const Player*, const Player*, Hash> kudo_sent;
    Signal<const Player*, const Player*, Hash> warning_sent;
    Signal<Id, City*, bool> spy_captured;

    Signal<const Player*, const Player*> spy_detected;
    Signal<Id, PlotCoord, Id> nuke_used;
    Signal<const Player*, Id, Id> wmd_count_changed;
    Signal<Id, City*, bool> spy_disrupt_rocketry;
    Signal<Id, City*, bool> spy_great_work_heist;
    Signal<Id, City*, bool> spy_recruit_partisans;
    Signal<Id, City*, bool> spy_sabotage_production;
    Signal<Id, City*, bool> spy_siphon_funds;
    Signal<Id, City*, bool> spy_steal_tech_boost;
    Signal<Id, City*, bool> spy_fabricate_scandal;
    Signal<Id, City*, bool> spy_foment_unrest;
    Signal<Id, City*, bool> spy_neutralize_governor;
    Signal<Id, City*, bool> spy_breach_dam;
    Signal<const Player*, const Player*, Id> promise_broken;
    Signal<const Player*, const Player*, Id> promise_kept;
    Signal<const Player&, Id> ai_begin_war_preparation;
    Signal<const Player&, Id, const char*> ai_begin_military_operation;
    Signal<const Player&, Id, bool> ai_strategy_change;
    Signal<const Plot*, Id> plot_appeal_changed;
    Signal<const StartingUnit*, const Plot*> plot_revealed;

    Signal<const Player&, City*, Plot*> plot_purchased;
    Signal<Id, City*, Plot*, WorkerCityID> plot_annexed;
    Signal<Id, const PlotCoord&, const PlotCoord&, Id, Id, Id> plot_acquired_from_culture_bomb;
    Signal<PlotCoord, WorkerCityID, WorkerCityID> plot_city_ownership_changed;
    Signal<PlotCoord, Hash, Id> plot_property_changed;
    Signal<PlotCoord, Id, Id> fallout_changed;
    Signal<PlotCoord, bool> plot_pre_submerged_state_changed;
    Signal<PlotCoord, bool> plot_submerged_state_changed;
    Signal<const Player*, Id> policy_enacted;
    Signal<const Player*, Id> policy_retracted;
    Signal<const Player*, Id> policy_obsoleted;
    Signal<const City*, Id> project_started_in_city;
    Signal<City*, Id> project_advanced_in_city;
    Signal<Id, Id> player_levy_military;
    Signal<Id, Id, ResourceOwnership, Id> resources_changed;
    Signal<Plot*, Id> resource_harvested;
    Signal<Id, Id> relic_received;
    Signal<PlotCoord, Id, Id> route_changed;
    Signal<Player*, Id> player_resource_visibility_changed;
    Signal<Player*, Id, const Plot*> player_resources_plot_visibility_changed;

    Signal<const Player*, Id> tile_resource_visibility_changed;
    Signal<Id> science_vp_changed;
    Signal<Id, Id> tech_researched;
    Signal<Player*, Id> technology_boost_triggered;
    Signal<Id, WorkerCityID, WorkerCityID> resource_traded;
    Signal<WorkerCityID, WorkerCityID> route_started;
    Signal<Id, Id> route_ended;
    Signal<const StartingUnit*, const StartingUnit*, PlotCoord> trade_route_plundered;
    Signal<WorkerCityID, WorkerCityID> potential_trade_route_started;
    Signal<Player*, Player*, WorkerCityID, WorkerCityID> potential_trade_route_ended;
    Signal<> potential_trade_routes_cleared;
    Signal<const trade::CityTrade*, Id> trade_post_creating;
    Signal<WorkerCityID, Id, bool> trading_post_changed;
    Signal<StartingUnit*, const PlotCoord&> unit_air_lifted;
    Signal<StartingUnit*, const PlotCoord&> unit_paradropped;
    Signal<StartingUnit*, const City*> unit_created;
    Signal<StartingUnit*, const City*> unit_initialized;
    Signal<StartingUnit*, const City*> unit_created_in_city;
    Signal<const StartingUnit*> unit_destroyed;
    Signal<StartingUnit*, Id> unit_discovered_volcano;

    Signal<const StartingUnit*, const StartingUnit*> unit_killed_in_combat;
    Signal<StartingUnit*> unit_retreated;
    Signal<const StartingUnit*, Id> unit_religious_heal;
    Signal<const StartingUnit*, Id> unit_trigger_goody_hut;
    Signal<const village::Plot*, Id> plot_trigger_goody_hut;
    Signal<const StartingUnit*, Id, Id> unit_healed;
    Signal<const StartingUnit*, const StartingUnit*> unit_sacrificed;
    Signal<const StartingUnit*, Id, Id> unit_take_defense_damage;
    Signal<const StartingUnit*, Id> unit_ability_earned;
    Signal<const StartingUnit*, Id> unit_ability_revoked;
    Signal<const StartingUnit*, Id> unit_promoted;
    Signal<City*, const Plot*, Id> city_wmd_strike;
    Signal<StartingUnit*, const Plot*, Id> unit_wmd_strike;
    Signal<const Player*, Id> wmd_city_hits_changed;
    Signal<Player*, Id> wmd_built;
    Signal<StartingUnit*> unit_named;
    Signal<StartingUnit*, Hash> unit_property_changed;
    Signal<const StartingUnit*, Id> unit_promotion_earned;
    Signal<StartingUnit*, Id> post_unit_promotion_earned;
    Signal<const StartingUnit*, Id> unit_promotion_revoked;

    Signal<const StartingUnit*> unit_formation_changed;
    Signal<const StartingUnit*> unit_army_formed;
    Signal<const StartingUnit*> unit_corps_formed;
    Signal<StartingUnit*> unit_levied;
    Signal<StartingUnit*, const PlotCoord&, const PlotCoord&> unit_moved;
    Signal<StartingUnit*, const PlotCoord&, Id, Id> unit_tourism_bomb;
    Signal<City*, Id> wonder_started;
    Signal<Id, PlotCoord> world_circumnavigated;
    Signal<Id, Id> pantheon_founded;
    Signal<Id, Id> religion_founded;
    Signal<Player*, Player*, const City&> city_converted;
    Signal<Id, Player&, Id> city_religion_changed;
    Signal<const governors::Instance*, const City*> governor_established;
    Signal<const governors::Instance*, const City*> governor_assigned_to_city;
    Signal<const governors::Instance*, const City*> governor_removed_from_city;
    Signal<const governors::Instance*, Id> governor_promoted;
    Signal<const governors::Instance*> governor_appointed;
    Signal<Id, Id> society_discovered;
    Signal<Id, Id> society_joined;
    Signal<Id, Id> society_left;

    MapInitializedSignal map_initialized;
    Signal<Id> player_connected;
    Signal<Id> player_disconnected;
    Signal<Id, bool&> initialize_visual_state;
    Signal<Id, bool&> restore_visual_state;
    Signal<Hash> map_generation_complete;
    Signal<bool> state_locked;
    Signal<const City&> city_renamed;
    Signal<const City*, Hash, Id> city_property_changed;
    Signal<StartingUnit*, Id> hero_created;
    Signal<StartingUnit*, Id> hero_expired;
    Signal<const Player*, Id> player_discovered_hero;
    Signal<Id, Id> resource_monopoly_gained;
    Signal<Id, Id> resource_monopoly_lost;
    Signal<const City*, Id> great_work_added;
    Signal<const City*, Id> great_work_removed;

    // Simulator completion event, distinct from project start and progress.
    Signal<const City*, Id> project_completed;
    // These effect callbacks require the original manager and resolved row or site.
    Signal<village::GoodyHut&, StartingUnit*, const village::SubType*> unit_hut_effect;
    Signal<village::GoodyHut&, const village::Plot*, const village::SubType*> plot_hut_effect;
    Signal<governors::Governors&, governors::Instance*, governors::Site*> governor_established_effect,
        governor_removed_effect;
    Signal<governors::Governors&, governors::Instance*, Id> governor_promoted_effect;

    // Borrow these worlds for the lifetime of the subscriptions.
    influence::EnvoyOrders* envoys = nullptr;
    trade::Manager* trade = nullptr;
    builder::World* build = nullptr;
    const builder::Routes* routes = nullptr;
    unit_pillage::World* pillage = nullptr;
    harvest::World* harvest = nullptr;
    std::span<const ZoningDefinition> districts{};
    std::span<const DistrictTraits::Row> district_traits{};
    std::span<const BuildingDefinition> buildings{};
    std::span<const TrainingDefinition> unit_definitions{};
    std::span<const std::string> citizen_names{};
    Id camp = -1;
    struct CivicAgenda { Id civic, count; std::vector<Id> tags; Id visibility; };
    std::vector<CivicAgenda> agendas{};
    // External component calls. The first argument identifies the listener.
    std::function<void(Player&, DistrictWork*, bool)> district_grants{};
    std::function<void(Player&, City*, Id, Id, bool)> building_grants{};
    std::function<void(Player&, Id, Hash)> project_points{};
    std::function<void(Player&, StartingUnit*, Id, Id, Id)> person_points{};
    std::function<void(Player&, Id, Id, Hash, bool)> diplomacy_war{};
    [[nodiscard]] Id GetEraOfPrereqs(Id building, const Configuration&) const;
};

// Player::Resources event methods share the tile and stockpile state of
// builder::World. The owner is the listener, even for foreign plots.
struct ResourceEvents {
    GameSignals& world;
    Id owner;

    [[nodiscard]] Id GetResourceExtractableAt(const Map::Plot*, Id district) const;
    void OnDistrictConstructed(const DistrictWork*);
    void OnDistrictPillaged(const DistrictWork*);
    void OnDistrictRepaired(const DistrictWork*);
    void OnDistrictDestroyed(const DistrictWork*);
    void OnBuildingConstructed(const found_city::Record*, Id, Id, bool);
    void OnBuildingDestroyed(const found_city::Record*, Id, Id, bool);
    void OnResourceTraded(PlayerResources&, const ResourceEffects&, Id, WorkerCityID, WorkerCityID);

private:
    const Map::Plot* district_plot(const DistrictWork*) const;
    const Map::Plot* building_plot(const found_city::Record*, Id, Id) const;
    void change(const Map::Plot&, Id before_district, Id after_district);
};

void TechEraChanged(PlayerUpkeep&, Id owner, Id source, Id era, Random&);
void CivicEraChanged(PlayerUpkeep&, Id owner, Id source, Id era, Random&);
void UnlockBuildingPolicy(PlayerUpkeep&, Id city_owner, Id building);
void TechBuildingConstructed(PlayerUpkeep&, Initializer&, Id owner, Id city_owner, Id type, bool constructed);
void CivicBuildingConstructed(PlayerUpkeep&, Initializer&, Id owner, Id city_owner, Id type, bool constructed);

struct EventManager {
    PlayerSignals local;
    explicit EventManager(Player* = nullptr);
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;
    ~EventManager();

    Player* owner = nullptr;
    void Initialize(Player*);
    void Reset();
    void InitializeListeners(Initializer*);
    void Uninitialize(bool game_present);

    void OnGovernmentEnacted(Id, Id);
    void OnGovernmentRetracted(Id, Id);
    void OnPlayerEraChanged(Id, Id);
    void OnPlayerTechResearched(Id, Id);
    void OnPlayerCivicCulturevated(Id, Id);
    void OnPlayerDestroyed(Id);
    void OnCityLiberated(Id, const found_city::Record*);
    void OnDistrictConstructed(DistrictWork*, bool);
    void OnDistrictPillaged(const DistrictWork*);
    void OnDistrictRepaired(const DistrictWork*);
    void OnDistrictDestroyed(const DistrictWork*);
    void OnBuildingConstructed(found_city::Record*, Id, Id, bool);
    void OnBuildingDestroyed(found_city::Record*, Id, Id, bool);
    void OnProjectAdvanced(Id, Hash);
    void OnCityBuilt(found_city::Record*, bool);
    void OnPlayerResourcesChanged(Id, Id, ResourceOwnership, Id);
    void OnImprovementConstructed(const Map::Plot*, const builder::Parameters&);
    void OnImprovementPillaged(const Map::Plot*, Id);
    void OnImprovementRepaired(const Map::Plot*, Id);
    void OnImprovementDestroyed(const Map::Plot*, Id, Id, bool);
    void OnImprovementDestroyedByUnit(Id, const StartingUnit*);
    void OnResourceTraded(Id, WorkerCityID, WorkerCityID);
    void OnTradePostToBeCreated(const trade::CityTrade*, Id);
    void OnTradeRouteStarted(WorkerCityID, WorkerCityID);
    void OnPlayersMet(Id, Id);
    void OnWarDeclared(Id, Id, Hash, bool);
    void OnPeaceDeclared(Id, Id);
    void OnFeatureRemoved(const Map::Plot*, Id);
    void OnNationalParkConstructed(Id, PlotCoord);
    void OnFeaturePlaced(const Map::Plot*, Id);
    void OnGreatPersonCreated(StartingUnit*, Id, Id, Id);

private:
    std::array<requirements::Unsubscribe, 31> handles{};
    Initializer* game = nullptr;
    GameSignals& signals() const;
    ResourceEvents resources() const;
    trade::Manager* trades() const;
    influence::EnvoyOrders* envoys() const;
};

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Game::Instance::ComponentEntry
namespace GameCore::Game {
struct Instance::ComponentEntry {
public:
    // XP2 declaration 0x2662420
    ComponentEntry();
    // XP2 declaration 0x2662440
    ~ComponentEntry();
    // XP2 declaration 0x2694ec0
    ComponentEntry(GameCore::Game::Instance::ComponentEntry &&);
    uint m_uiID;  // offset 0x0
    String::BasicA m_szID;  // offset 0x8
    GameCore::Game::CreateComponentFunc m_kCreator;  // offset 0x10
};
}
#endif // XP2 scaffold
