#pragma once

#include "c6/builder.hpp"
#include "c6/governors.hpp"
#include "c6/random_events.hpp"
#include "c6/unit_lifetime.hpp"

namespace c6::disaster_damage {

using random_events::DamageByPlayer;
using random_events::Hash;
using random_events::Id;
using random_events::PossibleEvent;
using found_city::Record;
using initialization::StartingUnit;

// Indexed by DamageRule::index. event is the raw RandomEventType hash, or the
// resolved index when the manager has no event_index lookup.
struct Rule {
    Hash type;
    Id event, min_hp = 0, max_hp = 0, duration = 0;
};

struct Targets {
    // Resolved rows for one event in definition order, including duplicates.
    std::vector<Id> buildings{}, districts{}, units{};
};

struct Building {
    Id cost;
    bool wonder = false, pillage = true;
};

struct Manager {
    random_events::Manager& events;
    world::RandomEvents& world;
    builder::World& builder;
    unit_lifetime::Manager& lifetime;
    combat::HealthEffects& health;
    CityEndEffects& defenses;
    std::vector<Rule> rules{};
    std::map<Id, Targets> targets{}; // Keyed by event index.
    std::vector<Building> buildings{};
    std::set<Id> resistant{}, retreat_on_capture{}, retreat_xp1{};
    std::map<Id, DistrictWork*> districts{}; // By plot, sharing state with the yield map.
    std::function<const governors::Instance*(WorkerCityID)> assigned{};
    std::function<const PopulationEffects*(Record&)> population{};
    std::function<void(Id plot)> improvement_pillaged{};
    std::function<Id(const Record&, Id building)> building_cost{};
    std::function<void(Record&, Id building)> building_pillaged{}, remove_building{};
    std::function<void(Record&, DistrictWork&)> district_pillaged{};
    std::function<void(Id owner, Record&)> city_signal{};
    std::function<void(Record&, bool)> destroy_and_move_capital{};
    std::function<bool(Id player, Id event)> immune{};
    std::function<Id(Id player, Id event)> opposing_percent{};
    std::function<skip_turn::Manager&(StartingUnit&)> operations{};

    // Message localization and delivery are supplied by the reporting service.
    std::function<void(Id recipient, Hash notice, PlotCoord, Id event, Id owner)> report_avoidance{};

    const movement::Relations* relations = nullptr;
    void GetLocationsForPossibleTriggerableEvents(Id player, std::vector<Id>& plots, Id owner = -1) const;
    [[nodiscard]] bool IsPossibleToTriggerEventForTile(Id player, Id plot) const;
    [[nodiscard]] std::vector<PossibleEvent> GetPossibleTriggerableEventsForTile(Id player, Id plot) const;
    void Bind();
    [[nodiscard]] bool AvoidsRandomEvent(Id plot, Id event) const;
    void AvoidsRandomEventNotification(Id plot, Id event) const;
    void DealEventDamage(Hash index, Id plot, DamageByPlayer&, Random&);
    Id PillageImprovement(Id plot);
    Id DestroyImprovement(Id plot);
    Id PillageDistrict(Id plot);
    Id PillageImprovement(Id plot, Id& owner);
    Id DestroyImprovement(Id plot, Id& owner);
    Id PillageSpecifiedImprovement(Id plot, Id event, Id& owner);
    Id DestroySpecifiedImprovement(Id plot, Id event, Id& owner);
    Id DestroySpecifiedBuilding(Id plot, Id event, Id& owner);
    Id PillageSpecifiedDistrict(Id plot, Id event, Id& owner);
    [[nodiscard]] Id GetFirstPillagableBuilding(const Record&, const DistrictWork&) const;
    [[nodiscard]] Id GetWonderAtLocation(const CityBuildings&, Id plot) const;
    Id PillageBuilding(Id plot, Id& owner);
    Id PillageDistrict(Id plot, Id& owner);
    Id DestroyCity(Id plot, Id& owner);
    Id LosePopulation(Id plot, Id& owner);
    Id KillCivilian(Id plot, Id event, Id& owner);
    Id DamageUnit(Id plot, Id domain, Id low, Id high, Id event, Id& owner, Random&);
    Id DamageSpecifiedUnit(Id plot, Id event, Id& owner, Id low, Id high, Random&);
    Id DamageGarrison(Id plot, Id low, Id high, Id event, Id& owner, Random&);
    Id DamageOuterDefenses(Id plot, Id low, Id high, Id event, Id& owner, Random&);
    [[nodiscard]] bool IsAdjacent(const Map::Plot&, const Map::Plot*) const;
    [[nodiscard]] bool IsPossibleEventOkayForTile(PossibleEvent&, Id plot) const;
    void CollectSpread(std::vector<PossibleEvent>&, Id event, const Map::Plot&) const;
    Id SpreadEvent(Id plot, Id event, Id& owner, Random&);

private:
    bool at_war(Id player, Id other) const;
    Record* city_at(Id plot) const;
    bool protected_city(const Record&) const;
    DistrictWork* district_at(Id plot) const;
    TurnDistrict* defense_at(Id plot) const;
    Id change_improvement(Id plot, Id& owner, bool destroy, std::optional<Id> event);
    void pillage(Record&, Id building);
    Id pillage_district(Id plot, Id& owner, bool specified);
    std::span<const initialization::Occupant> occupants(Id plot) const;
    bool damage_unit(StartingUnit&, Id plot, Id event, Id& owner, Id amount, bool specified);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::RandomEvents
public:
    // XP2 declaration 0x2a0f280
    // XP2 declaration 0x2a0f2e0
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Game::RandomEvents &);
    // No separate body
    GameCore::Game::RandomEvents & operator=(const GameCore::Game::RandomEvents &);
    // XP2 declaration 0x2cb7340
    GameCore::FixedPoint GetStormPercentChance() const;
    // XP2 declaration 0x2cb7360
    GameCore::FixedPoint GetDroughtPercentChance() const;
    // XP2 declaration 0x2cb73c0
    GameCore::FixedPoint GetFirePercentChance() const;
    // XP2 declaration 0x2cb7380
    GameCore::FixedPoint GetFloodPercentChance() const;
    // XP2 declaration 0x2cb73a0
    GameCore::FixedPoint GetEruptionPercentChance() const;
    // XP2 declaration 0x2cb73e0
    GameCore::FixedPoint GetStormClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7400
    GameCore::FixedPoint GetDroughtClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7460
    GameCore::FixedPoint GetFireClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7420
    GameCore::FixedPoint GetFloodClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7440
    GameCore::FixedPoint GetEruptionClimateIncreasedChance() const;
private:
    // XP2 declaration 0x2a0f720
    void LogPossibleEvents(GameCore::RealismSettingTypes eRealism);
#endif // XP2 scaffold
};

} // namespace c6::disaster_damage
