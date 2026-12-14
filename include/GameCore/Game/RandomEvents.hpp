#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Processor.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace GameCore::City { struct Buildings; }
namespace GameCore::Game::Climate { struct ClimateData; }
namespace GameCore::Game { struct RandomEvents; }

namespace Simulation::RandomEvents {

using World::EventChoices;
using World::Id;
using World::PossibleEvent;
using Hash = std::uint32_t;

inline constexpr Hash storm = 0xf927ed0a, drought = 0x949223ba, fire = 0x91b41b84,
    floodplain = 0x4916dab4, volcano = 0x31fbdf53, feature = 0xdf6d7483,
    nuclear_accident = 0x3965526f, meteor_shower = 0x91ddd92e,
    comet_strike = 0x312a5e66, solar_flare = 0x7784fe95, one_off = 0xa4a5401b;

struct Frequency {
    // Resolved RealismSetting reference, absent for a failed hash join.
    std::optional<Id> setting;
    float occurrences;
};

struct DamageRule {
    Id index, percentage, extra_range_percentage = 0;
    std::optional<Id> min_turn{}, max_turn{}, coastal_lowland_percentage{};
};

struct YieldRule {
    // Resolved joins. A missing definition has index -1.
    Id yield, feature, percentage;
    bool replace_feature = false;
    Id amount = 1;
    std::optional<Id> turn{};
};

struct Definition {
    Id type;
    Hash effect_operator;
    Id severity = 0, climate_points = 0, duration = 0, chance_increase_per_degree = 0;
    bool unit_triggered = false;
    std::optional<Id> natural_wonder{};
    std::vector<Frequency> frequencies{};
    std::vector<DamageRule> damage{};
    std::vector<YieldRule> yields{};
    Id mitigated_yield_reduction = 0;
    Id min_turn_at_risk = 0, hexes = 0, spacing = 0, movement = 0;
    bool global = false, avoid_territory = false, target_cities = false;
    // Per-event definition joins in collection order. -1 marks an unresolved reference.
    std::vector<Id> terrains{}, features{}, improvements{};
};

struct Chances {
    Id percent_q8 = 0, climate_increase_q8 = 0;
};

struct DamageTotals {
    Id tiles = 0, population = 0, units = 0;
};

struct Damage : DamageTotals {
    Id fertility = 0;
};

}

namespace GameCore::Game {

struct HistoricalEvent {
    HistoricalEvent();
    HistoricalEvent(const HistoricalEvent&);
    HistoricalEvent(HistoricalEvent&&) noexcept;
    HistoricalEvent& operator=(const HistoricalEvent&) = default;
    HistoricalEvent& operator=(HistoricalEvent&&) noexcept = default;
    Simulation::RandomEvents::Id type = -1, river = -1, volcano = -1, feature = -1;
    Simulation::RandomEvents::Id start_plot = -1, current_plot = -1, direction = -1;
    Simulation::RandomEvents::Id start_turn = -1, end_turn = -1;
    Simulation::RandomEvents::DamageTotals damage{};
    Simulation::RandomEvents::Id fertility_added = 0;
    std::string name{};
    bool spread = false;

public:
    // XP2 declaration 0x2a137c0
    void Destruct();
    // XP2 declaration 0x2a13f20
    GameCore::Game::HistoricalEvent & Assign(const GameCore::Game::HistoricalEvent &);
    // XP2 declaration 0x2a14520
    GameCore::Game::HistoricalEvent & Assign(GameCore::Game::HistoricalEvent &&);
};

} // namespace GameCore::Game

namespace Simulation::RandomEvents {

struct Manager;

}

namespace GameCore::Game {

struct PlayerRandomDamageArray {
    PlayerRandomDamageArray();
    std::array<std::array<Simulation::RandomEvents::Id, 19>, 64> counts;
    std::vector<Simulation::RandomEvents::Id> districts{};
    // Summary view for existing event consumers and externally supplied damage.
    std::map<Simulation::RandomEvents::Id, Simulation::RandomEvents::Damage> totals{};
    Simulation::RandomEvents::Damage& operator[](Simulation::RandomEvents::Id player) { return totals[player]; }
    const Simulation::RandomEvents::Damage& at(Simulation::RandomEvents::Id player) const { return totals.at(player); }
    bool empty() const { return totals.empty(); }

    void add_count(Simulation::RandomEvents::Id player, Simulation::RandomEvents::Id slot, Simulation::RandomEvents::Id amount);
    void SendSignal(const Simulation::RandomEvents::Manager&, Simulation::RandomEvents::Id event) const;
    [[nodiscard]] Simulation::RandomEvents::Id GetAffectedTilesCount(Simulation::RandomEvents::Id player) const;
    [[nodiscard]] Simulation::RandomEvents::Id GetKilledPopCount(Simulation::RandomEvents::Id player) const;
    [[nodiscard]] Simulation::RandomEvents::Id GetKilledUnitsCount(Simulation::RandomEvents::Id player) const;
    void AdjustFertility(Simulation::RandomEvents::Id player, Simulation::RandomEvents::Id amount);
    [[nodiscard]] Simulation::RandomEvents::Id GetFertilityAdded(Simulation::RandomEvents::Id player) const;
    [[nodiscard]] const std::vector<Simulation::RandomEvents::Id>& GetDistrictsPillaged() const;

public:
    // XP2 declaration 0x2974b50
    void Destruct();
};

} // namespace GameCore::Game

namespace Simulation::RandomEvents {
using Trigger = std::function<void(PossibleEvent&, GameCore::Game::HistoricalEvent&, GameCore::Random&)>;

// These calls have their own map effects and may consume the same gameplay stream.
struct MapEffects {
    std::function<std::string(const PossibleEvent&)> site_name{};
    std::function<void(Id type, Id location, Id severity, bool prevented)> report_event{};
    std::function<void(Id player, Id river, Id type)> prevention_signal{};
    std::function<bool(Id plot, Id type)> avoids{};
    std::function<void(Id plot, Id type)> notify_avoided{};
    std::function<void(Id rule, Id plot, GameCore::Game::PlayerRandomDamageArray&, GameCore::Random&)> deal_damage{};
    std::function<void(Id type, const GameCore::Game::PlayerRandomDamageArray&)> damage_signal{};
    std::function<void(Id type, Id player, Hash tiles, Hash population, Hash units)> player_damage{};
    std::function<void(Id plot, Id feature)> feature_changed{};
    std::function<bool(Id plot)> visible{};
    std::function<void(Id plot, Id yield, Id amount)> report_yield{};
    std::function<void(const PossibleEvent&, bool prevented, Damage, Id fertility)> notify{};
    // Player, severity-specific notification hash, location, feature, damage and fertility.
    std::function<void(Id, Hash, PlotCoord, Id, Damage, Id)> notify_wonder{};
};

struct Manager {
    GameCore::Game::Climate::Manager& climate;
    std::vector<Definition> definitions{};
    std::vector<GameCore::Game::HistoricalEvent> history{};
    std::vector<PossibleEvent> triggerable{};
    Chances storms{}, droughts{}, fires{}, floods{}, one_offs{}, eruptions{};
    Economic economic{100};
    Id first_time_boost = 30;
    std::optional<Id> standard_map_area{};
    Id local_player = -1, allowance = 0;
    bool multiplayer = false;

    // The four Types::GetIndex results. Empty callbacks accept resolved indices.
    std::function<Id(Id)> event_index{}, river_index{}, volcano_index{}, feature_index{};
    Trigger trigger_accident{}, trigger_climate{};

    GameCore::Map::River::Manager* rivers = nullptr;
    GameCore::Map::Feature::Manager* features = nullptr;
    std::set<Id> eruptable_features{};
    bool extra_range = false;
    std::vector<Id> alive_players{};
    std::vector<Id> alive_majors{}; // Used for damage signals when weather is absent.
    // Resolved owners by river when the corresponding XP2 definition list is absent.
    std::map<Id, Id> prevention_districts{}, prevention_wonders{};
    MapEffects effects{};
    GameCore::Game::RandomEvents* damage_manager = nullptr;
    GameCore::Game::Climate::ClimateData* weather = nullptr;
    GameCore::Game::Fallout::Manager* fallout = nullptr;
    std::function<GameCore::City::Buildings*(Id plot)> buildings_at{};
    std::function<void(Id plot, Id building)> pillage_reactor{};
    Id PopulatePossibleNuclearAccidents(Id setting, Id type, EventChoices& out) const;
    void RollAccidentDamage(const DamageRule&, const GameCore::Map::IInstance::Plot&, GameCore::Game::PlayerRandomDamageArray&, GameCore::Random&) const;
    void TriggerNuclearAccident(const PossibleEvent&, GameCore::Game::HistoricalEvent&, Id turn, GameCore::Random&);

    FixedPointT<8> GetStormPercentChance() const;
    FixedPointT<8> GetDroughtPercentChance() const;
    FixedPointT<8> GetFloodPercentChance() const;
    FixedPointT<8> GetEruptionPercentChance() const;
    FixedPointT<8> GetFirePercentChance() const;
    FixedPointT<8> GetStormClimateIncreasedChance() const;
    FixedPointT<8> GetDroughtClimateIncreasedChance() const;
    FixedPointT<8> GetFloodClimateIncreasedChance() const;
    FixedPointT<8> GetEruptionClimateIncreasedChance() const;
    FixedPointT<8> GetFireClimateIncreasedChance() const;
    [[nodiscard]] float GetFrequency(Id setting, Id type) const;
    [[nodiscard]] bool IsEventAllowed(const Definition& row) const;
    [[nodiscard]] Id GetScaledWeightForMap(Id weight) const;
    Id PopulateClimateEvents(Id type, float frequency, EventChoices& out, Id& increase) const;
    Id PopulateRiverEvents(Id type, float frequency, EventChoices& out, Id& increase) const;
    Id PopulateVolcanoEvents(const World::Volcanoes&, Id type, float frequency,
                             EventChoices& out, Id& increase) const;
    Id PopulatePossibleEventsNaturalWonders(const World::Volcanoes&, Id type, float frequency,
                                            EventChoices& out, Id wonder, Id& increase) const;
    void CompilePossibleEvents(World::RandomEvents&, Id setting, Id turn, GameCore::Random& gameplay);

    void AddPlotYield(Id plot, Id yield, Id amount);
    void RemovePlotYield(Id plot, Id yield, Id amount);
    Id ComputePlotYieldDrop(Id plot, Id yield, Id chance, GameCore::Random&) const;
    Id DropAllYields(Id plot, Id chance, GameCore::Random&);
    void SpreadRiverYields(Id river, Id type, bool prevented, Id& fertility, GameCore::Random&);
    void SpreadVolcanoYields(const World::Volcanoes&, Id volcano, Id type, Id& fertility, GameCore::Random&);
    void SpreadNaturalWondersYields(const World::Volcanoes&, Id wonder, Id type, Id& fertility, GameCore::Random&);
    bool FloodRiver(Id river, Id type, Id turn, Id& protector, Damage&, GameCore::Random& gameplay);
    void TriggerRiverEvent(const PossibleEvent&, GameCore::Game::HistoricalEvent&, GameCore::Random& gameplay);
    void RemoveBonusResource(Id plot);
    void EruptVolcano(World::Volcanoes&, Id volcano, Id type, Id turn, Damage&, GameCore::Random&);
    void EruptVolcanoNaturalWonders(World::Volcanoes&, Id wonder, Id type, Id turn, Damage&, GameCore::Random&);
    void TriggerVolcanoEvent(World::Volcanoes&, const PossibleEvent&, GameCore::Game::HistoricalEvent&, GameCore::Random&);
    void SendNaturalWonderNotification(const World::Volcanoes&, Id wonder, Id type,
                                       Damage, Id fertility) const;
    void TriggerNaturalWonderEvent(World::Volcanoes&, const PossibleEvent&, GameCore::Game::HistoricalEvent&, GameCore::Random&);
    void ApplyEvent(World::RandomEvents&, const PossibleEvent&, Id turn, GameCore::Random& gameplay);

    [[nodiscard]] std::vector<GameCore::Game::HistoricalEvent*> GetEventsForTurn(Id turn);
    [[nodiscard]] GameCore::Game::HistoricalEvent* GetCurrentTurnEventAtPlot(Id turn, Id plot);
    [[nodiscard]] GameCore::Game::HistoricalEvent* GetCurrentTurnEvent(Id turn);
    [[nodiscard]] std::vector<WorkerCityID> GetCurrentAffectedCities(Id turn, const World::Volcanoes&);
};

// The world and event manager outlive the component. Other services use
// those same instances for the active map, climate and turn scheduler.
struct Component final : Components::Component {
    World::RandomEvents& world;
    Manager& events;
    std::uint64_t archive_id;
    Component(World::RandomEvents&, Manager&);
    static const Component* Get(const Components::Game&);
    static Component* Edit(Components::Game&);
    static void RegisterComponent(Components::Game&, const char*, Components::Factory);
    static std::unique_ptr<Component> CreateComponent(World::RandomEvents&, Manager&);
    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    void SetRealism(Id setting, std::span<const GameCore::Definition::RealismSetting* const> definitions, Id turn, GameCore::Random&);
};

// Shared local helpers for the event and weather implementations.
namespace Detail {
const Definition* find_event(const Manager&, Id type);
GameCore::Map::Improvement::Yields& map_rules(const Manager&);
void accumulate(DamageTotals&, const Damage&);
void finish_damage(const Manager&, Id type, const GameCore::Game::PlayerRandomDamageArray&, Damage&);
void roll_damage(const Manager&, Id rule, Id percent, Id plot, GameCore::Game::PlayerRandomDamageArray&, GameCore::Random&);
}

} // namespace Simulation::RandomEvents
