#pragma once

#include "c6/initialization.hpp"
#include "c6/map_signal.hpp"
#include "c6/player_districts.hpp"
#include "c6/requirements.hpp"
#include "c6/stockpile.hpp"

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
    using Plot = Map::Plot;
    using City = found_city::Record;
    template<class... Args> using Signal = requirements::Signal<Args...>;
    MapInitializedSignal map_initialized;
    Signal<Hash> map_generation_complete;
    Signal<bool> state_locked;
    Signal<const StartingUnit*, const Plot*, Id> artifact_extracted;
    Signal<Id, Id, bool> diplomatic_vp_changed;
    Signal<congress::Manager&, const congress::Resolution&, Id> resolution_bid_successful;
    Signal<congress::Manager&, const congress::Resolution&> resolution_vote_successful;
    Signal<Id, Id> government_enacted, government_retracted;
    Signal<Id, Id> tech_researched, civic_culturevated;
    Signal<Id> player_destroyed;
    Signal<Id, const City*> city_liberated;
    Signal<Id, const City*> city_conquered{};
    Signal<Id, const City*> city_occupied{}, last_occupied{}, city_ceded{}, city_razed{}, city_returned{};
    Signal<Hash> turn_started{}, turn_ended{};
    Signal<Id> player_connected{}, player_turn_start{};
    Signal<Id, Id> team_victorious{};
    Signal<Id, Id> route_ended{};
    Signal<WorkerCityID, Id> coastal_flood_mitigated;
    Signal<PlotCoord, WorkerCityID, WorkerCityID> plot_city_ownership_changed;
    Signal<PlotCoord, bool> plot_submerged_state_changed;
    Signal<const City*, Id> city_power_generated_from_resource;
    Signal<Id, Id, Id> river_flood_mitigated;
    Signal<Id> random_event_sea_level;
    Signal<WorkerCityID, Id, bool> trading_post_changed;
    Signal<PlotCoord, Id, Id> route_changed;
    Signal<DistrictWork*, bool> district_constructed;
    Signal<const DistrictWork*> district_pillaged, district_repaired, district_destroyed;
    Signal<City*, Id, Id, bool> building_constructed, building_destroyed;
    Signal<City*, bool> city_built;
    Signal<const City*, Id> city_population_changed;
    Signal<const City*, Id, Hash> city_transferred;
    Signal<Id, const City*> disloyal_city_kept;
    Signal<const Player*, Id> tile_resource_visibility_changed;
    Signal<Id, Id, ResourceOwnership, Id> resources_changed;
    Signal<const Plot*, const builder::Parameters&> improvement_constructed;
    Signal<const Plot*, Id> improvement_pillaged, improvement_repaired;
    Signal<const Plot*, Id, Id, bool> improvement_destroyed;
    Signal<Id, const StartingUnit*> improvement_destroyed_by_unit;
    Signal<Id, WorkerCityID, WorkerCityID> resource_traded;
    Signal<const trade::CityTrade*, Id> trade_post_creating;
    Signal<WorkerCityID, WorkerCityID> route_started;
    Signal<Id, Id> players_met, player_levy_military;
    Signal<Id, Hash, Id> moment_recorded;
    Signal<Id, Id, Hash, bool> war_declared;
    Signal<Id, Id> peace_declared;
    Signal<const ranged_operations::Results&> combat_occurred;
    Signal<const Plot*, Id> feature_removed, feature_placed;
    Signal<Id, PlotCoord> park_constructed;
    Signal<Id, Id> resource_monopoly_gained;
    Signal<const City*, Id> project_completed;
    // Player allocation (+0x1428) precedes placement and initialization (+0x1440).
    Signal<StartingUnit*, const City*> unit_created, unit_initialized;
    Signal<const StartingUnit*, Id> unit_promoted;
    Signal<const StartingUnit*> unit_army_formed, unit_corps_formed;
    Signal<StartingUnit*, Id> hero_created, hero_expired;
    Signal<StartingUnit*, const PlotCoord&, Id, Id> unit_tourism_bomb;
    Signal<StartingUnit*, Id, Id, Id> great_person_created;
    Signal<const StartingUnit*, Id> great_person_activated;
    Signal<great_people::GreatPeoplePoints*, Id, Id, Id> great_person_points;
    Signal<const governors::Instance*> governor_appointed;
    Signal<const governors::Instance*, Id> governor_promoted{};
    Signal<Id, Id, PlotCoord> find_wonder;
    Signal<Id, Id> find_new_continent{};
    Signal<Id, PlotCoord> world_circumnavigated{};
    Signal<const village::Plot*, Id> plot_trigger_goody_hut{};
    Signal<Id, Id, Id, Id, bool> gave_influence_token;
    Signal<const StartingUnit*, Id> unit_trigger_goody_hut;
    Signal<const Player*, const Player*> diplomatic_visibility_changed;
    Signal<Id, Id> society_discovered, society_joined, society_left;
    Signal<Id, Id> game_era_changed;
    Signal<Id, Id, Id> player_era_changed;

    Signal<Id, Id, Id> belief_added_to_religion, belief_added_to_pantheon;
    Signal<const City*, Id, bool> building_pillage_changed;
    Signal<const City*> city_destroyed;
    Signal<const Player*, Id, Id> player_agenda_added;
    Signal<const Player*, Id> policy_enacted, policy_retracted, policy_obsoleted;
    Signal<> game_started;
    Signal<const StartingUnit*> unit_destroyed;
    Signal<const StartingUnit*, Id> unit_ability_earned, unit_ability_revoked;
    Signal<const StartingUnit*, Id> unit_promotion_earned, unit_promotion_revoked;
    Signal<Id, Id> commemoration_begun, commemoration_ended;
    Signal<Id, Id, Id, Id> pride_moment_complimented;
    Signal<const City*, Id> great_work_added, great_work_removed;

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
    explicit EventManager(Player* = nullptr);
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;
    ~EventManager();

    // These two subscriptions belong to Player::Instance::GetSignals().
    requirements::Signal<Id, Id> era_changed;
    requirements::Signal<Id, Hash> project_advanced;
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
    // XP2 declaration 0x26950f0  stock constructor
    ComponentEntry(const GameCore::Game::Instance::ComponentEntry &);
    uint m_uiID;  // offset 0x0
    String::BasicA m_szID;  // offset 0x8
    GameCore::Game::CreateComponentFunc m_kCreator;  // offset 0x10
};
}
#endif // XP2 scaffold
