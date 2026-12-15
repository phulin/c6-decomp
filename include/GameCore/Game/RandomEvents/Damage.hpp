#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace Simulation::Movement { struct Relations; }
namespace Simulation { struct PopulationEffects; }

namespace Simulation::DisasterDamage {

struct Operations;

using Simulation::RandomEvents::Hash;
using Simulation::RandomEvents::Id;
using Simulation::RandomEvents::PossibleEvent;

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

}

namespace GameCore::Game {

struct RandomEvents final : Component::IInstance {
    RandomEvents(Climate::Manager&, GameCore::Map::Improvement::Builder&, GameCore::Unit::Manager&,
                 Simulation::Combat::HealthEffects&, Simulation::CityEndEffects&);
    ~RandomEvents() override;
    static const RandomEvents* Get(const Simulation::Components::Game&);
    static RandomEvents* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<RandomEvents> CreateComponent(Climate::Manager&, GameCore::Map::Improvement::Builder&,
        GameCore::Unit::Manager&, Simulation::Combat::HealthEffects&, Simulation::CityEndEffects&);
    void Initialize(GameCore::Game::IInstance*) override;
    void Uninitialize() override;
    void Reset();
    void SetRealism(int setting, std::span<const GameCore::Definition::RealismSetting* const> definitions,
                    int turn, GameCore::Random&);

    std::uint64_t archive_id;
    Simulation::RandomEvents::Manager events;
    Simulation::World::RandomEvents world{};
    GameCore::Map::Improvement::Builder& builder;
    GameCore::Unit::Manager& lifetime;
    Simulation::Combat::HealthEffects& health;
    Simulation::CityEndEffects& defenses;
    std::vector<Simulation::DisasterDamage::Rule> rules{};
    std::map<Simulation::DisasterDamage::Id, Simulation::DisasterDamage::Targets> targets{}; // Keyed by event index.
    std::vector<Simulation::DisasterDamage::Building> buildings{};
    std::set<Simulation::DisasterDamage::Id> resistant{}, retreat_on_capture{}, retreat_xp1{};
    std::map<Simulation::DisasterDamage::Id, Simulation::DistrictWork*> districts{}; // By plot, sharing state with the yield map.
    std::function<const GameCore::Governor::Instance*(Simulation::WorkerCityID)> assigned{};
    std::function<const Simulation::PopulationEffects*(GameCore::City::Instance&)> population{};
    std::function<void(Simulation::DisasterDamage::Id plot)> improvement_pillaged{};
    std::function<Simulation::DisasterDamage::Id(const GameCore::City::Instance&, Simulation::DisasterDamage::Id building)> building_cost{};
    std::function<void(GameCore::City::Instance&, Simulation::DisasterDamage::Id building)> building_pillaged{}, remove_building{};
    std::function<void(GameCore::City::Instance&, Simulation::DistrictWork&)> district_pillaged{};
    std::function<void(Simulation::DisasterDamage::Id owner, GameCore::City::Instance&)> city_signal{};
    std::function<void(GameCore::City::Instance&, bool)> destroy_and_move_capital{};
    std::function<GameCore::Unit::Operations::Manager&(GameCore::Unit::Instance&)> operations{};

    // Message localization and delivery are supplied by the reporting service.
    std::function<void(Simulation::DisasterDamage::Id recipient, Simulation::DisasterDamage::Hash notice, Simulation::PlotCoord, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id owner)> report_avoidance{};

    const Simulation::Movement::Relations* relations = nullptr;
    void GetLocationsForPossibleTriggerableEvents(Simulation::DisasterDamage::Id player, std::vector<Simulation::DisasterDamage::Id>& plots, Simulation::DisasterDamage::Id owner = -1) const;
    [[nodiscard]] bool IsPossibleToTriggerEventForTile(Simulation::DisasterDamage::Id player, Simulation::DisasterDamage::Id plot) const;
    [[nodiscard]] std::vector<Simulation::World::PossibleEvent> GetPossibleTriggerableEventsForTile(Simulation::DisasterDamage::Id player, Simulation::DisasterDamage::Id plot) const;
    void Bind();
    [[nodiscard]] bool AvoidsRandomEvent(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event) const;
    void AvoidsRandomEventNotification(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event) const;
    void DealEventDamage(Simulation::DisasterDamage::Hash index, Simulation::DisasterDamage::Id plot, PlayerRandomDamageArray&, GameCore::Random&);
    Simulation::DisasterDamage::Id PillageImprovement(Simulation::DisasterDamage::Id plot);
    Simulation::DisasterDamage::Id DestroyImprovement(Simulation::DisasterDamage::Id plot);
    Simulation::DisasterDamage::Id PillageDistrict(Simulation::DisasterDamage::Id plot);
    Simulation::DisasterDamage::Id PillageImprovement(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id DestroyImprovement(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id PillageSpecifiedImprovement(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id DestroySpecifiedImprovement(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id DestroySpecifiedBuilding(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id PillageSpecifiedDistrict(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner);
    [[nodiscard]] Simulation::DisasterDamage::Id GetFirstPillagableBuilding(const GameCore::City::Instance&, const Simulation::DistrictWork&) const;
    [[nodiscard]] Simulation::DisasterDamage::Id GetWonderAtLocation(const GameCore::City::Buildings&, Simulation::DisasterDamage::Id plot) const;
    Simulation::DisasterDamage::Id PillageBuilding(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id PillageDistrict(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id DestroyCity(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id LosePopulation(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id KillCivilian(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner);
    Simulation::DisasterDamage::Id DamageUnit(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id domain, Simulation::DisasterDamage::Id low, Simulation::DisasterDamage::Id high, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner, GameCore::Random&);
    Simulation::DisasterDamage::Id DamageSpecifiedUnit(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner, Simulation::DisasterDamage::Id low, Simulation::DisasterDamage::Id high, GameCore::Random&);
    Simulation::DisasterDamage::Id DamageGarrison(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id low, Simulation::DisasterDamage::Id high, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner, GameCore::Random&);
    Simulation::DisasterDamage::Id DamageOuterDefenses(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id low, Simulation::DisasterDamage::Id high, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner, GameCore::Random&);
    [[nodiscard]] bool IsAdjacent(const GameCore::Map::IInstance::Plot&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] bool IsPossibleEventOkayForTile(Simulation::World::PossibleEvent&, Simulation::DisasterDamage::Id plot) const;
    void CollectSpread(std::vector<Simulation::World::PossibleEvent>&, Simulation::DisasterDamage::Id event, const GameCore::Map::IInstance::Plot&) const;
    Simulation::DisasterDamage::Id SpreadEvent(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner, GameCore::Random&);

private:
    friend struct Simulation::DisasterDamage::Operations;
    bool at_war(Simulation::DisasterDamage::Id player, Simulation::DisasterDamage::Id other) const;
    GameCore::City::Instance* city_at(Simulation::DisasterDamage::Id plot) const;
    bool protected_city(const GameCore::City::Instance&) const;
    Simulation::DistrictWork* district_at(Simulation::DisasterDamage::Id plot) const;
    Simulation::TurnDistrict* defense_at(Simulation::DisasterDamage::Id plot) const;
    Simulation::DisasterDamage::Id change_improvement(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner, bool destroy, std::optional<Simulation::DisasterDamage::Id> event);
    void pillage(GameCore::City::Instance&, Simulation::DisasterDamage::Id building);
    Simulation::DisasterDamage::Id pillage_district(Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id& owner, bool specified);
    std::span<const GameCore::Player::ComponentID> occupants(Simulation::DisasterDamage::Id plot) const;
    bool damage_unit(GameCore::Unit::Instance&, Simulation::DisasterDamage::Id plot, Simulation::DisasterDamage::Id event, Simulation::DisasterDamage::Id& owner, Simulation::DisasterDamage::Id amount, bool specified);

public:
    // XP2 declaration 0x2a0f720
    void LogPossibleEvents(GameCore::RealismSettingTypes eRealism);
};

} // namespace GameCore::Game
