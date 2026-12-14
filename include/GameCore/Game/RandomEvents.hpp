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

namespace c6 { struct CityBuildings; }
namespace c6::weather { struct Manager; }
namespace c6::disaster_damage { struct Manager; }

namespace c6::random_events {

using world::EventChoices;
using world::Id;
using world::PossibleEvent;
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

struct HistoricalEvent {
    HistoricalEvent();
    HistoricalEvent(const HistoricalEvent&);
    HistoricalEvent(HistoricalEvent&&) noexcept;
    HistoricalEvent& operator=(const HistoricalEvent&) = default;
    HistoricalEvent& operator=(HistoricalEvent&&) noexcept = default;
    Id type = -1, river = -1, volcano = -1, feature = -1;
    Id start_plot = -1, current_plot = -1, direction = -1;
    Id start_turn = -1, end_turn = -1;
    DamageTotals damage{};
    Id fertility_added = 0;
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

struct Manager;

struct DamageByPlayer {
    DamageByPlayer();
    std::array<std::array<Id, 19>, 64> counts;
    std::vector<Id> districts{};
    // Summary view for existing event consumers and externally supplied damage.
    std::map<Id, Damage> totals{};
    Damage& operator[](Id player) { return totals[player]; }
    const Damage& at(Id player) const { return totals.at(player); }
    bool empty() const { return totals.empty(); }

    void add_count(Id player, Id slot, Id amount);
    void SendSignal(const Manager&, Id event) const;
    [[nodiscard]] Id GetAffectedTilesCount(Id player) const;
    [[nodiscard]] Id GetKilledPopCount(Id player) const;
    [[nodiscard]] Id GetKilledUnitsCount(Id player) const;
    void AdjustFertility(Id player, Id amount);
    [[nodiscard]] Id GetFertilityAdded(Id player) const;
    [[nodiscard]] const std::vector<Id>& GetDistrictsPillaged() const;

public:
    // XP2 declaration 0x2974b50
    void Destruct();
};
using Trigger = std::function<void(PossibleEvent&, HistoricalEvent&, Random&)>;

// These calls have their own map effects and may consume the same gameplay stream.
struct MapEffects {
    std::function<std::string(const PossibleEvent&)> site_name{};
    std::function<void(Id type, Id location, Id severity, bool prevented)> report_event{};
    std::function<void(Id player, Id river, Id type)> prevention_signal{};
    std::function<bool(Id plot, Id type)> avoids{};
    std::function<void(Id plot, Id type)> notify_avoided{};
    std::function<void(Id rule, Id plot, DamageByPlayer&, Random&)> deal_damage{};
    std::function<void(Id type, const DamageByPlayer&)> damage_signal{};
    std::function<void(Id type, Id player, Hash tiles, Hash population, Hash units)> player_damage{};
    std::function<void(Id plot, Id feature)> feature_changed{};
    std::function<bool(Id plot)> visible{};
    std::function<void(Id plot, Id yield, Id amount)> report_yield{};
    std::function<void(const PossibleEvent&, bool prevented, Damage, Id fertility)> notify{};
    // Player, severity-specific notification hash, location, feature, damage and fertility.
    std::function<void(Id, Hash, PlotCoord, Id, Damage, Id)> notify_wonder{};
};

struct Manager {
    climate::Manager& climate;
    std::vector<Definition> definitions{};
    std::vector<HistoricalEvent> history{};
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

    map_turn::RiverManager* rivers = nullptr;
    map_turn::FeatureManager* features = nullptr;
    std::set<Id> eruptable_features{};
    bool extra_range = false;
    std::vector<Id> alive_players{};
    std::vector<Id> alive_majors{}; // Used for damage signals when weather is absent.
    // Resolved owners by river when the corresponding XP2 definition list is absent.
    std::map<Id, Id> prevention_districts{}, prevention_wonders{};
    MapEffects effects{};
    disaster_damage::Manager* damage_manager = nullptr;
    weather::Manager* weather = nullptr;
    world::Fallout* fallout = nullptr;
    std::function<CityBuildings*(Id plot)> buildings_at{};
    std::function<void(Id plot, Id building)> pillage_reactor{};
    Id PopulatePossibleNuclearAccidents(Id setting, Id type, EventChoices& out) const;
    void RollAccidentDamage(const DamageRule&, const Map::Plot&, DamageByPlayer&, Random&) const;
    void TriggerNuclearAccident(const PossibleEvent&, HistoricalEvent&, Id turn, Random&);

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
    Id PopulateVolcanoEvents(const world::Volcanoes&, Id type, float frequency,
                             EventChoices& out, Id& increase) const;
    Id PopulatePossibleEventsNaturalWonders(const world::Volcanoes&, Id type, float frequency,
                                            EventChoices& out, Id wonder, Id& increase) const;
    void CompilePossibleEvents(world::RandomEvents&, Id setting, Id turn, Random& gameplay);

    void AddPlotYield(Id plot, Id yield, Id amount);
    void RemovePlotYield(Id plot, Id yield, Id amount);
    Id ComputePlotYieldDrop(Id plot, Id yield, Id chance, Random&) const;
    Id DropAllYields(Id plot, Id chance, Random&);
    void SpreadRiverYields(Id river, Id type, bool prevented, Id& fertility, Random&);
    void SpreadVolcanoYields(const world::Volcanoes&, Id volcano, Id type, Id& fertility, Random&);
    void SpreadNaturalWondersYields(const world::Volcanoes&, Id wonder, Id type, Id& fertility, Random&);
    bool FloodRiver(Id river, Id type, Id turn, Id& protector, Damage&, Random& gameplay);
    void TriggerRiverEvent(const PossibleEvent&, HistoricalEvent&, Random& gameplay);
    void RemoveBonusResource(Id plot);
    void EruptVolcano(world::Volcanoes&, Id volcano, Id type, Id turn, Damage&, Random&);
    void EruptVolcanoNaturalWonders(world::Volcanoes&, Id wonder, Id type, Id turn, Damage&, Random&);
    void TriggerVolcanoEvent(world::Volcanoes&, const PossibleEvent&, HistoricalEvent&, Random&);
    void SendNaturalWonderNotification(const world::Volcanoes&, Id wonder, Id type,
                                       Damage, Id fertility) const;
    void TriggerNaturalWonderEvent(world::Volcanoes&, const PossibleEvent&, HistoricalEvent&, Random&);
    void ApplyEvent(world::RandomEvents&, const PossibleEvent&, Id turn, Random& gameplay);

    [[nodiscard]] std::vector<HistoricalEvent*> GetEventsForTurn(Id turn);
    [[nodiscard]] HistoricalEvent* GetCurrentTurnEventAtPlot(Id turn, Id plot);
    [[nodiscard]] HistoricalEvent* GetCurrentTurnEvent(Id turn);
    [[nodiscard]] std::vector<WorkerCityID> GetCurrentAffectedCities(Id turn, const world::Volcanoes&);
};

// The world and event manager outlive the component. Other services use
// those same instances for the active map, climate and turn scheduler.
struct Component final : components::Component {
    world::RandomEvents& world;
    Manager& events;
    std::uint64_t archive_id;
    Component(world::RandomEvents&, Manager&);
    static const Component* Get(const components::Game&);
    static Component* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Component> CreateComponent(world::RandomEvents&, Manager&);
    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    void SetRealism(Id setting, std::span<const GameCore::Definition::RealismSetting* const> definitions, Id turn, Random&);
};

// Shared local helpers for the event and weather implementations.
namespace detail {
const Definition* find_event(const Manager&, Id type);
plot_yield::Rules& map_rules(const Manager&);
void accumulate(DamageTotals&, const Damage&);
void finish_damage(const Manager&, Id type, const DamageByPlayer&, Damage&);
void roll_damage(const Manager&, Id rule, Id percent, Id plot, DamageByPlayer&, Random&);
}

} // namespace c6::random_events
