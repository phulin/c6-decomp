#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace Simulation::RandomEvents {
namespace {

Id add(Id a, Id b) {
    return static_cast<Id>(static_cast<Hash>(a) + b);
}

Id multiply(Id a, Id b) {
    return static_cast<Id>(static_cast<Hash>(a) * b);
}

Id truncate(float value) {
    return value >= -0x1p31f && value < 0x1p31f ? static_cast<Id>(value)
                                               : std::numeric_limits<Id>::min();
}

Id index(const std::function<Id(Id)>& lookup, Id key) {
    return lookup ? lookup(key) : key;
}

} // namespace

using namespace Detail;

const Definition* Detail::find_event(const Manager& manager, Id type) {
    const auto row = std::ranges::find(manager.definitions, type, &Definition::type);
    return row == manager.definitions.end() ? nullptr : &*row;
}

namespace {

void push_weight(EventChoices& out, Id weight) {
    out.weights.push_back({static_cast<Id>(out.events.size() - 1), weight});
}

Id weight(const Manager& manager, const Definition& row, Id base, EventChoices& out,
          Id& increase) {
    const float change = static_cast<float>(base) * row.chance_increase_per_degree;
    const auto extra = truncate(change * manager.climate.GetTemperatureChange()) / 100;
    const auto result = add(base, extra);
    push_weight(out, result);
    increase = add(increase, extra);
    return result;
}

Id local_weight(const Manager& manager, const Definition& row, float frequency,
                Id previous, EventChoices& out, Id& increase) {
    const auto percent = previous > 0 ? 100 : add(100, manager.first_time_boost);
    const auto base = multiply(truncate(frequency * 10.0f), percent) / 100;
    return weight(manager, row, base, out, increase);
}

} // namespace

} // namespace Simulation::RandomEvents

namespace GameCore::Game {

// Linux XP2 RVA 0x2a0ef80
const RandomEvents* RandomEvents::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const RandomEvents*>(game.GetComponentByIndex(game.events_index));
}

// Linux XP2 RVA 0x2a0efa0
RandomEvents* RandomEvents::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<RandomEvents*>(game.EditComponentByIndex(game.events_index));
}

// Linux XP2 RVA 0x2a0efc0
void RandomEvents::RegisterComponent(Simulation::Components::Game& game, const char* name,
                                     GameCore::Game::CreateComponentFunc factory) {
    game.events_index = game.RegisterComponent(name, std::move(factory));
    game.events_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2a0f040
std::unique_ptr<RandomEvents> RandomEvents::CreateComponent(Climate::Manager& climate,
        GameCore::Map::Improvement::Builder& builder, GameCore::Unit::Manager& lifetime,
        Simulation::Combat::HealthEffects& health, Simulation::CityEndEffects& defenses) {
    return std::make_unique<RandomEvents>(climate, builder, lifetime, health, defenses);
}

// Linux XP2 RVA 0x2a0f0b0
RandomEvents::RandomEvents(Climate::Manager& climate, GameCore::Map::Improvement::Builder& builder,
        GameCore::Unit::Manager& lifetime, Simulation::Combat::HealthEffects& health, Simulation::CityEndEffects& defenses)
    : archive_id(GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_RANDOM_EVENTS}.GetBits()), events{climate}, builder(builder),
      lifetime(lifetime), health(health), defenses(defenses) {}

// Linux XP2 RVA 0x2a0f280
// Linux XP2 RVA 0x2a0f2e0
RandomEvents::~RandomEvents() = default;

// Linux XP2 RVA 0x2a0f300
void RandomEvents::Initialize(GameCore::Game::IInstance* owner) {
    parent = owner;
    Bind();
    world.manager = &events;
    for (auto* category : {&events.eruptions, &events.floods, &events.storms,
                           &events.droughts, &events.fires, &events.one_offs})
        *category = {};
    world.realism = -1;
    events.history.clear();
}

// Linux XP2 RVA 0x2a0f450
void RandomEvents::Uninitialize() {}

// Linux XP2 RVA 0x2a0f460
void RandomEvents::Reset() { Initialize(parent); }

// Linux XP2 RVA 0x2a12d20
void RandomEvents::SetRealism(int setting, std::span<const GameCore::Definition::RealismSetting* const> definitions,
                              int turn, GameCore::Random& gameplay) {
    for (const auto* row : definitions) {
        if (row->GetTypeHash() != unsigned(setting) && row->GetCollectionIndex() != unsigned(setting)) continue;
        world.realism = int(row->GetCollectionIndex());
        events.CompilePossibleEvents(world, world.realism, turn, gameplay);
        return;
    }
}

// Linux XP2 RVA 0x2a13760
HistoricalEvent::HistoricalEvent() = default;

// Linux XP2 RVA 0x2a14060
HistoricalEvent::HistoricalEvent(const HistoricalEvent&) = default;

// Linux XP2 RVA 0x2a143a0
HistoricalEvent::HistoricalEvent(HistoricalEvent&&) noexcept = default;

} // namespace GameCore::Game

namespace Simulation::RandomEvents {

// Linux XP2 RVA 0x2cb7340
FixedPointT<8> Manager::GetStormPercentChance() const {
    return FixedPointT<8>::FromRaw(storms.percent_q8);
}

// Linux XP2 RVA 0x2cb7360
FixedPointT<8> Manager::GetDroughtPercentChance() const {
    return FixedPointT<8>::FromRaw(droughts.percent_q8);
}

// Linux XP2 RVA 0x2cb7380
FixedPointT<8> Manager::GetFloodPercentChance() const {
    return FixedPointT<8>::FromRaw(floods.percent_q8);
}

// Linux XP2 RVA 0x2cb73a0
FixedPointT<8> Manager::GetEruptionPercentChance() const {
    return FixedPointT<8>::FromRaw(eruptions.percent_q8);
}

// Linux XP2 RVA 0x2cb73c0
FixedPointT<8> Manager::GetFirePercentChance() const {
    return FixedPointT<8>::FromRaw(fires.percent_q8);
}

// Linux XP2 RVA 0x2cb73e0
FixedPointT<8> Manager::GetStormClimateIncreasedChance() const {
    return FixedPointT<8>::FromRaw(storms.climate_increase_q8);
}

// Linux XP2 RVA 0x2cb7400
FixedPointT<8> Manager::GetDroughtClimateIncreasedChance() const {
    return FixedPointT<8>::FromRaw(droughts.climate_increase_q8);
}

// Linux XP2 RVA 0x2cb7420
FixedPointT<8> Manager::GetFloodClimateIncreasedChance() const {
    return FixedPointT<8>::FromRaw(floods.climate_increase_q8);
}

// Linux XP2 RVA 0x2cb7440
FixedPointT<8> Manager::GetEruptionClimateIncreasedChance() const {
    return FixedPointT<8>::FromRaw(eruptions.climate_increase_q8);
}

// Linux XP2 RVA 0x2cb7460
FixedPointT<8> Manager::GetFireClimateIncreasedChance() const {
    return FixedPointT<8>::FromRaw(fires.climate_increase_q8);
}

// Linux XP2 RVA 0x2a11fe0
float Manager::GetFrequency(Id setting, Id type) const {
    const auto* row = find_event(*this, index(event_index, type));
    if (row) {
        for (const auto& entry : row->frequencies) {
            if (entry.setting == setting) return entry.occurrences;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a12090
bool Manager::IsEventAllowed(const Definition& row) const {
    switch (row.effect_operator) {
    case fire: case meteor_shower: case solar_flare: case comet_strike:
        return local_player == -1 || allowance == 1 || (multiplayer && allowance == 2);
    default:
        return true;
    }
}

// Linux XP2 RVA 0x29709d0
Id Manager::GetScaledWeightForMap(Id base) const {
    if (!standard_map_area) return base;
    if (!climate.map || *standard_map_area <= 0)
        throw std::invalid_argument("map scaling requires a map and a positive standard area");
    return multiply(base, static_cast<Id>(climate.map->map.GetPlotCount())) / *standard_map_area;
}

// Linux XP2 RVA 0x2970890
Id Manager::PopulateClimateEvents(Id type, float frequency, EventChoices& out, Id& increase) const {
    const auto* row = find_event(*this, type);
    if (!row || !(frequency > 0)) return 0;
    out.events.push_back({type, row->severity});
    return weight(*this, *row, GetScaledWeightForMap(truncate(frequency * 10.0f)), out, increase);
}

// Linux XP2 RVA 0x2de7c60
Id Manager::PopulateRiverEvents(Id type, float frequency, EventChoices& out, Id& increase) const {
    const auto* row = find_event(*this, type);
    if (!row) return 0;
    Id total = 0;
    if (!rivers) throw std::logic_error("missing river manager");
    for (const auto* river : rivers->rivers) {
        if (!river->IsFloodable()) continue;
        const auto previous = river->GetFloods(row->severity);
        out.events.push_back({type, row->severity, river->type});
        total = add(total, local_weight(*this, *row, frequency, previous, out, increase));
    }
    return total;
}

// Linux XP2 RVA 0x2dd4990
Id Manager::PopulateVolcanoEvents(const World::Volcanoes& sites, Id type, float frequency,
                                  EventChoices& out, Id& increase) const {
    const auto* row = find_event(*this, type);
    if (!row || row->effect_operator != volcano || !(frequency > 0)) return 0;
    Id total = 0;
    for (const auto& site : sites.normal) {
        if (!site.IsActive() || site.type == -1) continue;
        const auto previous = site.GetEruptions(row->severity);
        out.events.push_back({type, row->severity, -1, site.type});
        total = add(total, local_weight(*this, *row, frequency, previous, out, increase));
    }
    return total;
}

// Linux XP2 RVA 0x2dd6ea0
Id Manager::PopulatePossibleEventsNaturalWonders(const World::Volcanoes& sites, Id type,
    float frequency, EventChoices& out, Id wonder, Id& increase) const {
    const auto* row = find_event(*this, type);
    if (!row) throw std::invalid_argument("missing natural wonder event definition");
    Id total = 0;
    for (const auto& site : sites.wonders) {
        if (site.feature != wonder) continue;
        const auto previous = site.GetEruptions(row->severity);
        out.events.push_back({type, row->severity, -1, -1, wonder});
        total = add(total, local_weight(*this, *row, frequency, previous, out, increase));
    }
    return total;
}

// Linux XP2 RVA 0x2a0e190
void Manager::CompilePossibleEvents(World::RandomEvents& world, Id setting, Id turn, GameCore::Random& gameplay) {
    Chances* categories[] = {&eruptions, &floods, &storms, &droughts, &fires, &one_offs};
    for (auto* group : categories) *group = {};
    triggerable.clear();
    auto& choices = world.choices;
    choices.events.clear();
    choices.weights.clear();
    EventChoices unit;
    unit.events.swap(triggerable);
    const auto turns = world.GetExpectedGameTurns();
    Id accident_weight = 0;

    for (const auto& row : definitions) {
        const auto frequency = GetFrequency(setting, row.type);
        if (frequency <= 0 || !IsEventAllowed(row)) continue;
        auto& out = row.unit_triggered ? unit : choices;
        Id increase = 0, contribution = 0;
        Chances* group = nullptr;
        switch (row.effect_operator) {
        case volcano:
            group = &eruptions;
            contribution = PopulateVolcanoEvents(world.volcanoes, row.type, frequency, out, increase);
            break;
        case feature:
            if (!row.natural_wonder) continue;
            group = &eruptions;
            contribution = PopulatePossibleEventsNaturalWonders(
                world.volcanoes, row.type, frequency, out, *row.natural_wonder, increase);
            break;
        case floodplain:
            group = &floods;
            contribution = PopulateRiverEvents(row.type, frequency, out, increase);
            break;
        case nuclear_accident:
            if (!fallout) throw std::logic_error("missing fallout manager");
            contribution = PopulatePossibleNuclearAccidents(setting, row.type, out);
            if (!row.unit_triggered) accident_weight = add(accident_weight, contribution);
            continue;
        case storm: case drought: case fire:
        case meteor_shower: case solar_flare: case comet_strike: case one_off:
            if (row.effect_operator == storm) group = &storms;
            else if (row.effect_operator == drought) group = &droughts;
            else if (row.effect_operator == fire) group = &fires;
            else group = &one_offs;
            contribution = PopulateClimateEvents(row.type, frequency, out, increase);
            break;
        default:
            continue;
        }
        if (row.unit_triggered) continue;
        group->percent_q8 = add(group->percent_q8, multiply(contribution, 256));
        if (increase > 0)
            group->climate_increase_q8 = add(group->climate_increase_q8, multiply(increase, 256));
    }
    triggerable.swap(unit.events);

    // A threshold crossing discards the automatic list, but leaves both sets of
    // accumulated chance counters and the unit-triggerable events intact.
    bool forced = false;
    for (const auto& row : definitions) {
        if (GetFrequency(setting, row.type) <= 0 || row.effect_operator != Climate::sea_level ||
            climate.GetClimateChangeForLastSeaLevelEvent() >= row.climate_points ||
            climate.GetClimateChangeLevel() < row.climate_points) continue;
        choices.events = {{row.type, row.severity}};
        choices.weights = {{0, 1}};
        forced = true;
        break;
    }
    if (choices.events.empty()) return;
    Id sum = accident_weight;
    for (const auto* group : categories) sum = add(sum, group->percent_q8 >> 8);
    const Id budget = multiply(turns, 10);
    if (!forced && budget > sum) {
        choices.events.emplace_back();
        push_weight(choices, static_cast<Id>(static_cast<Hash>(budget) - sum));
    }
    const Id divisor = budget > sum ? (turns == 0 ? 1 : budget) : (sum == 0 ? 1 : sum);
    const auto percent = [divisor](Id q8) {
        return multiply(multiply(q8 >> 8, 100) / divisor, 256);
    };
    for (auto* group : categories) {
        group->percent_q8 = percent(group->percent_q8);
        group->climate_increase_q8 = percent(group->climate_increase_q8);
    }
}

void Detail::accumulate(DamageTotals& out, const Damage& incoming) {
    out.tiles = add(out.tiles, incoming.tiles);
    out.population = add(out.population, incoming.population);
    out.units = add(out.units, incoming.units);
}

void Detail::finish_damage(const Manager& manager, Id type, const GameCore::Game::PlayerRandomDamageArray& damage, Damage& out) {
    damage.SendSignal(manager, type);
    for (Id player : manager.alive_players) {
        if (auto it = damage.totals.find(player); it != damage.totals.end()) accumulate(out, it->second);
    }
}

void Detail::roll_damage(const Manager& manager, Id rule, Id percent, Id plot,
                         GameCore::Game::PlayerRandomDamageArray& damage, GameCore::Random& gameplay) {
    if (percent <= gameplay.Get(100)) return;
    if (manager.damage_manager) {
        manager.damage_manager->DealEventDamage(rule, plot, damage, gameplay);
        return;
    }
    if (!manager.effects.deal_damage) throw std::logic_error("missing event damage handler");
    manager.effects.deal_damage(rule, plot, damage, gameplay);
}

namespace {

void record_site(const Manager& manager, const PossibleEvent& event, GameCore::Game::HistoricalEvent& record,
                 Id plot, const Damage& damage, Id fertility) {
    record.start_plot = record.current_plot = plot;
    record.direction = -1;
    accumulate(record.damage, damage);
    record.fertility_added = add(record.fertility_added, fertility);
    if (manager.effects.site_name) record.name = manager.effects.site_name(event);
}

} // namespace

GameCore::Map::Improvement::Yields& Detail::map_rules(const Manager& manager) {
    if (!manager.climate.map) throw std::logic_error("event requires a map");
    return *manager.climate.map;
}

namespace {

void erupt_adjacent(Manager& manager, const Definition& row, PlotCoord origin,
                    GameCore::Game::PlayerRandomDamageArray& damage, GameCore::Random& gameplay) {
    const auto& rules = map_rules(manager);
    for (const auto& rule : row.damage) {
        for (Id direction = 0; direction < 6; ++direction) {
            const auto* plot = rules.map.GetAdjacentPlot(origin, direction);
            if (!plot) continue;
            const auto& tile = rules.plots.at(plot->index);
            if (tile.impassable) continue;
            if (tile.feature >= 0 && tile.feature < std::ssize(rules.defs.features) &&
                !manager.climate.removable_features.contains(tile.feature) &&
                !manager.eruptable_features.contains(tile.feature)) continue;
            manager.RemoveBonusResource(plot->index);
            roll_damage(manager, rule.index, rule.percentage, plot->index, damage, gameplay);
        }
    }
}

void spread_adjacent(Manager& manager, PlotCoord origin, const Definition& row,
                     Id& fertility, GameCore::Random& gameplay) {
    auto& rules = map_rules(manager);
    for (const auto& rule : row.yields) {
        if (rule.yield == -1 || rule.feature == -1) continue;
        for (Id direction = 0; direction < 6; ++direction) {
            const auto* plot = rules.map.GetAdjacentPlot(origin, direction);
            if (!plot) continue;
            auto& tile = rules.plots.at(plot->index);
            if (tile.impassable || tile.IsWater(rules.defs)) continue;
            if (tile.feature != -1 && tile.feature != rule.feature &&
                !manager.climate.removable_features.contains(tile.feature)) continue;
            if (rule.percentage <= gameplay.Get(100)) continue;
            if (rule.replace_feature && tile.feature != rule.feature) {
                tile.feature = static_cast<std::int16_t>(rule.feature);
                if (manager.effects.feature_changed)
                    manager.effects.feature_changed(plot->index, rule.feature);
            }
            manager.AddPlotYield(plot->index, rule.yield, 1);
            fertility = add(fertility, 1);
        }
    }
}

} // namespace

// Linux XP2 RVA 0x29a91c0
Id Manager::PopulatePossibleNuclearAccidents(Id setting, Id type, EventChoices& out) const {
    const auto* row = find_event(*this, type);
    if (!row || row->effect_operator != nuclear_accident) return 0;
    float frequency = 1;
    for (const auto& entry : row->frequencies) {
        if (entry.setting == setting) {
            frequency = entry.occurrences;
            break;
        }
    }
    const auto building = fallout->reactor_building();
    if (building == -1) return 0;
    Id total = 0;
    for (const auto& reactor : fallout->reactors) {
        if (fallout->map.GetPlot(reactor.plot) && buildings_at) {
            const auto* buildings = buildings_at(reactor.plot);
            if (buildings && buildings->IsPillaged(building)) continue;
        }
        const auto minimum = AdjustWholeForGameSpeed(economic, row->min_turn_at_risk);
        if (reactor.age < minimum) continue;
        out.events.push_back({type, row->severity, -1, -1, -1, reactor.plot});
        const auto weight = truncate(static_cast<float>(reactor.age) * frequency - minimum);
        push_weight(out, weight);
        total = add(total, weight);
    }
    return total;
}

// Linux XP2 RVA 0x29aa690
void Manager::RollAccidentDamage(const DamageRule& rule, const GameCore::Map::IInstance::Plot& plot,
                                 GameCore::Game::PlayerRandomDamageArray& damage, GameCore::Random& gameplay) const {
    if (map_rules(*this).plots.at(plot.index).impassable) return;
    roll_damage(*this, rule.index, rule.percentage, plot.index, damage, gameplay);
}

// Linux XP2 RVA 0x29a9690
void Manager::TriggerNuclearAccident(const PossibleEvent& event, GameCore::Game::HistoricalEvent& record,
                                     Id turn, GameCore::Random& gameplay) {
    const auto* center = fallout->map.GetPlot(event.plot);
    if (!center || !center->location.IsValid()) return;
    fallout->SetReactorAccidentTurn(event.plot, turn);
    const auto* row = find_event(*this, event.type);
    if (!row) return;
    GameCore::Game::PlayerRandomDamageArray damage;
    for (const auto& rule : row->damage) {
        const auto building = fallout->reactor_building();
        if (building != -1 && fallout->district_type && fallout->district_type(event.plot) != -1 &&
            fallout->is_city && !fallout->is_city(event.plot)) {
            if (pillage_reactor) pillage_reactor(event.plot, building);
            else if (buildings_at) {
                if (auto* buildings = buildings_at(event.plot))
                    buildings->entries.at(building).pillaged = true;
            }
        }
        roll_damage(*this, rule.index, rule.percentage, event.plot, damage, gameplay);
        const auto [x, y] = center->location;
        for (Id i = 0; i < row->hexes; ++i) {
            fallout->map.IterateRing(x, y, static_cast<Hash>(i) + 1, [&](const GameCore::Map::IInstance::Plot* plot) {
                RollAccidentDamage(rule, *plot, damage, gameplay);
            });
        }
    }
    // This operator totals living players and updates history before sending the signal.
    Damage total;
    for (Id player : alive_players) {
        if (const auto it = damage.totals.find(player); it != damage.totals.end()) accumulate(total, it->second);
    }
    record_site(*this, event, record, event.plot, total, 0);
    damage.SendSignal(*this, event.type);
    if (effects.report_event) effects.report_event(event.type, event.plot, row->severity, false);
    if (effects.notify) effects.notify(event, false, total, 0);
}

// Linux XP2 RVA 0x2dd36f0
void Manager::AddPlotYield(Id plot, Id yield, Id amount) {
    auto& rules = map_rules(*this);
    if (yield < 0 || yield >= std::ssize(rules.defs.yields))
        throw std::out_of_range("event yield index");
    const bool valid = rules.map.GetPlot(plot) != nullptr;
    if (amount > 0 && valid && effects.visible && effects.visible(plot) && effects.report_yield)
        effects.report_yield(plot, yield, amount);
    auto& data = rules.features;
    auto& values = valid ? data.changes.try_emplace(plot, data.fallback).first->second : data.fallback;
    if (values.size() < rules.defs.yields.size()) values.resize(rules.defs.yields.size());
    values[yield] = add(values[yield], amount);
}

// Linux XP2 RVA 0x2dd39d0
void Manager::RemovePlotYield(Id plot, Id yield, Id amount) {
    auto& rules = map_rules(*this);
    if (yield < 0 || yield >= std::ssize(rules.defs.yields))
        throw std::out_of_range("event yield index");
    const bool valid = rules.map.GetPlot(plot) != nullptr;
    if (amount > 0 && valid && effects.visible && effects.visible(plot) && effects.report_yield)
        effects.report_yield(plot, yield, -amount);
    auto& data = rules.features;
    auto& values = valid ? data.changes.try_emplace(plot, data.fallback).first->second : data.fallback;
    if (values.size() < rules.defs.yields.size()) values.resize(rules.defs.yields.size());
    values[yield] = static_cast<Id>(static_cast<Hash>(values[yield]) - amount);
}

// Linux XP2 RVA 0x2dd3c90
Id Manager::ComputePlotYieldDrop(Id plot, Id yield, Id chance, GameCore::Random& gameplay) const {
    const auto& rules = map_rules(*this);
    if (chance <= 0 || !rules.map.GetPlot(plot)) return 0;
    const auto amount = rules.features.GetPlotYield(plot, yield);
    if (amount <= 0) return 0;
    const auto scaled = multiply(amount, std::min(chance, 100));
    return scaled / 100 + (scaled % 100 > gameplay.Get(100));
}

// Linux XP2 RVA 0x2dd3d50
Id Manager::DropAllYields(Id plot, Id chance, GameCore::Random& gameplay) {
    Id total = 0;
    const auto& yields = map_rules(*this).defs.yields;
    for (Id yield = 0; yield < std::ssize(yields); ++yield) {
        const Id drop = ComputePlotYieldDrop(plot, yield, chance, gameplay);
        if (drop > 0) {
            RemovePlotYield(plot, yield, drop);
            total = add(total, drop);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2de8410
void Manager::SpreadRiverYields(Id river, Id type, bool prevented, Id& fertility, GameCore::Random& gameplay) {
    if (!rivers) throw std::logic_error("missing river manager");
    const auto* row = find_event(*this, type);
    const auto* site = rivers->GetRiver(river);
    if (!row || !site) return;
    for (const auto& rule : row->yields) {
        if (rule.yield == -1 || rule.feature == -1) continue;
        Id chance = rule.percentage;
        if (prevented) {
            auto retained = static_cast<Id>(100u - static_cast<Hash>(row->mitigated_yield_reduction));
            chance = multiply(chance, retained) / 100;
        }
        for (Id plot : site->floodplains) {
            if (chance <= gameplay.Get(100)) continue;
            if (map_rules(*this).plots.at(plot).feature != rule.feature) continue;
            AddPlotYield(plot, rule.yield, 1);
            fertility = add(fertility, 1);
        }
    }
}

// Linux XP2 RVA 0x2dd5260
void Manager::SpreadVolcanoYields(const World::Volcanoes& sites, Id type, Id event, Id& fertility,
                                  GameCore::Random& gameplay) {
    const auto origin = sites.GetVolcanoLocation(type, map_rules(*this).map);
    if (const auto* row = find_event(*this, event))
        spread_adjacent(*this, origin, *row, fertility, gameplay);
}

// Linux XP2 RVA 0x2dd7620
void Manager::SpreadNaturalWondersYields(const World::Volcanoes& sites, Id wonder, Id event,
                                         Id& fertility, GameCore::Random& gameplay) {
    for (Id plot : sites.GetNaturalWonderVolcanoLocation(wonder)) {
        const auto origin = map_rules(*this).map.GetPlotXY(plot);
        if (const auto* row = find_event(*this, event))
            spread_adjacent(*this, origin, *row, fertility, gameplay);
    }
}

// Linux XP2 RVA 0x2de8010
bool Manager::FloodRiver(Id river, Id type, Id turn, Id& protector, Damage& out, GameCore::Random& gameplay) {
    const auto* row = find_event(*this, type);
    if (!rivers) throw std::logic_error("missing river manager");
    const auto* site = rivers->GetRiver(river);
    const auto location = rivers->GetFloodplainLocation(river);
    if (!row || !site) return false;

    const auto district = rivers->GetFloodPreventionDistrict();
    const auto building = rivers->GetFloodPreventionBuilding();
    bool prevented = district != -1 && rivers->HasDistrictOnFloodplain(district, river, true, -1, protector);
    if (rivers->districts.empty() && prevention_districts.contains(river)) {
        protector = prevention_districts.at(river);
        prevented = true;
    }
    if (!prevented) {
        prevented = building != -1 && rivers->HasWonderOnFloodplain(building, river, true, -1, protector);
        if (rivers->buildings.empty() && prevention_wonders.contains(river)) {
            protector = prevention_wonders.at(river);
            prevented = true;
        }
    }
    rivers->MarkFlooded(river, row->severity, turn, prevented);
    if (effects.report_event) {
        const auto plot = location.IsValid() ? rivers->Rules().map.GetPlotIndex(location) : -1;
        effects.report_event(type, plot, row->severity, prevented);
    }
    if (prevented) return true;

    GameCore::Game::PlayerRandomDamageArray damage;
    bool notified = false;
    for (const auto& rule : row->damage) {
        for (Id plot : site->floodplains) {
            const bool avoided = effects.avoids
                ? rivers->AvoidsRandomEvent(plot, type, effects.avoids)
                : damage_manager && damage_manager->AvoidsRandomEvent(plot, type);
            if (avoided) {
                if (!notified) {
                    if (effects.notify_avoided) effects.notify_avoided(plot, type);
                    else if (damage_manager) damage_manager->AvoidsRandomEventNotification(plot, type);
                }
                notified = true;
                continue;
            }
            roll_damage(*this, rule.index, rule.percentage, plot, damage, gameplay);
        }
    }
    finish_damage(*this, type, damage, out);
    return false;
}

// Linux XP2 RVA 0x2de7e60
void Manager::TriggerRiverEvent(const PossibleEvent& event, GameCore::Game::HistoricalEvent& record, GameCore::Random& gameplay) {
    Id protector = -1;
    Damage damage;
    const bool prevented = FloodRiver(event.river, event.type, record.start_turn, protector, damage, gameplay);
    Id fertility = 0;
    if (!climate.GetAtmosphereModel().HaltFloodFertility())
        SpreadRiverYields(event.river, event.type, prevented, fertility, gameplay);
    if (effects.notify) effects.notify(event, protector != -1, damage, fertility);
    const auto* site = rivers->GetRiver(event.river);
    if (!site) throw std::invalid_argument("missing river");
    record_site(*this, event, record, site->floodplains.at(0), damage, fertility);
    if (!effects.site_name) record.name = rivers->GetRiverName(event.river);
    if (protector != -1) {
        if (const auto* roster = climate.GetValues().resources.roster; roster && roster->game_attached)
            roster->signals->river_flood_mitigated.Emit(protector, event.river, event.type);
        if (effects.prevention_signal) effects.prevention_signal(protector, event.river, event.type);
    }
}

// Linux XP2 RVA 0x2dd5ce0
void Manager::RemoveBonusResource(Id plot) {
    auto& rules = map_rules(*this);
    auto& tile = rules.plots.at(plot);
    if (tile.resource == -1 || rules.defs.resources.at(tile.resource).class_hash != 0xa3fcd07b) return;
    tile.resource = -1;
    if (climate.effects.resource_changed) climate.effects.resource_changed(plot, -1, 0);
}

// Linux XP2 RVA 0x2dd4d20
void Manager::EruptVolcano(World::Volcanoes& sites, Id type, Id event, Id turn,
                           Damage& out, GameCore::Random& gameplay) {
    const auto* row = find_event(*this, event);
    if (!row) return;
    const auto& rules = map_rules(*this);
    if (!features) throw std::logic_error("missing feature manager");
    const auto origin = sites.GetVolcanoLocation(type, rules.map);
    const auto plot = rules.map.GetPlotIndex(origin);
    sites.MarkErupted(type, row->severity, turn, *features);
    GameCore::Game::PlayerRandomDamageArray damage;
    erupt_adjacent(*this, *row, origin, damage, gameplay);
    if (extra_range) {
        // The outer ring visits every rule for a plot before advancing to the next plot.
        for (Id dq = -2; dq <= 2; ++dq) {
            for (Id dr = -2; dr <= 2; ++dr) {
                const auto* adjacent = rules.map.GetPlotFromDeltaWithRangeCheck(origin, dq, dr, 2);
                if (!adjacent || rules.plots.at(adjacent->index).impassable ||
                    rules.map.GetPlotDistance(plot, adjacent->index) != 2) continue;
                for (const auto& rule : row->damage) {
                    const Id chance = multiply(rule.percentage, rule.extra_range_percentage) / 100;
                    roll_damage(*this, rule.index, chance, adjacent->index, damage, gameplay);
                }
            }
        }
    }
    if (effects.report_event) effects.report_event(event, plot, row->severity, false);
    finish_damage(*this, event, damage, out);
}

// Linux XP2 RVA 0x2dd71a0
void Manager::EruptVolcanoNaturalWonders(World::Volcanoes& sites, Id wonder, Id event, Id turn,
                                         Damage& out, GameCore::Random& gameplay) {
    const auto& plots = sites.GetNaturalWonderVolcanoLocation(wonder);
    const auto* row = find_event(*this, event);
    GameCore::Game::PlayerRandomDamageArray damage;
    if (row) {
        if (!features) throw std::logic_error("missing feature manager");
        sites.MarkEruptedNaturalWonder(wonder, row->severity, turn, *features);
        for (Id plot : plots) {
            const auto origin = map_rules(*this).map.GetPlotXY(plot);
            if (origin.IsValid()) erupt_adjacent(*this, *row, origin, damage, gameplay);
        }
        if (!plots.empty() && map_rules(*this).map.GetPlotXY(plots.front()).IsValid() && effects.report_event)
            effects.report_event(event, plots.front(), row->severity, false);
    }
    finish_damage(*this, event, damage, out);
}

// Linux XP2 RVA 0x2dd4bd0
void Manager::TriggerVolcanoEvent(World::Volcanoes& sites, const PossibleEvent& event,
                                 GameCore::Game::HistoricalEvent& record, GameCore::Random& gameplay) {
    Damage damage;
    EruptVolcano(sites, event.volcano, event.type, record.start_turn, damage, gameplay);
    Id fertility = 0;
    SpreadVolcanoYields(sites, event.volcano, event.type, fertility, gameplay);
    if (effects.notify) effects.notify(event, false, damage, fertility);
    const auto& map = map_rules(*this).map;
    const auto plot = map.GetPlotIndex(sites.GetVolcanoLocation(event.volcano, map));
    record_site(*this, event, record, plot, damage, fertility);
}

// Linux XP2 RVA 0x2dd78e0
void Manager::SendNaturalWonderNotification(const World::Volcanoes& sites, Id wonder,
                                             Id type, Damage damage, Id fertility) const {
    const auto* row = find_event(*this, type);
    constexpr Hash notices[] = {0xab83acad, 0xdc849c3b, 0x458dcd81};
    if (!row || Hash(row->severity) >= std::size(notices) || !effects.notify_wonder) return;
    const auto& plots = sites.GetNaturalWonderVolcanoLocation(wonder);
    if (plots.empty() || alive_majors.empty()) return;
    const auto& rules = map_rules(*this);
    if (!rules.visibility) throw std::logic_error("missing natural wonder notification visibility");
    const Hash notice = notices[row->severity];
    for (Id plot : plots) {
        const auto location = rules.map.GetPlotXY(plot);
        bool sent = false;
        for (Id player : alive_majors) {
            if (!rules.visibility->GetVisibility(player).IsRevealed(location)) continue;
            effects.notify_wonder(player, notice, location, wonder, damage, fertility);
            sent = true;
        }
        // First revealed footprint tile wins for the entire major player list.
        if (sent) return;
    }
}

// Linux XP2 RVA 0x2dd70a0
void Manager::TriggerNaturalWonderEvent(World::Volcanoes& sites, const PossibleEvent& event,
                                        GameCore::Game::HistoricalEvent& record, GameCore::Random& gameplay) {
    Damage damage;
    EruptVolcanoNaturalWonders(sites, event.feature, event.type, record.start_turn, damage, gameplay);
    Id fertility = 0;
    SpreadNaturalWondersYields(sites, event.feature, event.type, fertility, gameplay);
    if (effects.notify_wonder) SendNaturalWonderNotification(sites, event.feature, event.type, damage, fertility);
    else if (effects.notify) effects.notify(event, false, damage, fertility);
    const auto plot = sites.GetNaturalWonderVolcanoLocation(event.feature).at(0);
    record_site(*this, event, record, plot, damage, fertility);
}

// Linux XP2 RVA 0x2a0fa00
void Manager::ApplyEvent(World::RandomEvents& world, const PossibleEvent& selected,
                         Id turn, GameCore::Random& gameplay) {
    auto event = selected;
    event.type = index(event_index, event.type);
    event.river = index(river_index, event.river);
    event.volcano = index(volcano_index, event.volcano);
    event.feature = index(feature_index, event.feature);
    const auto* row = find_event(*this, event.type);
    if (!row || !IsEventAllowed(*row)) return;

    GameCore::Game::HistoricalEvent record;
    record.type = event.type;
    record.river = event.river;
    record.volcano = event.volcano;
    record.feature = event.feature;
    record.start_turn = record.end_turn = turn;
    record.spread = event.severity == -2;
    if (record.spread || event.severity == -1) event.severity = row->severity;

    switch (row->effect_operator) {
    case volcano:
        TriggerVolcanoEvent(world.volcanoes, event, record, gameplay);
        break;
    case feature:
        if (row->natural_wonder) TriggerNaturalWonderEvent(world.volcanoes, event, record, gameplay);
        break;
    case floodplain:
        TriggerRiverEvent(event, record, gameplay);
        break;
    case Climate::sea_level:
        if (weather) weather->TriggerEvent(event, record, gameplay);
        else if (!climate.TriggerEvent(event)) throw std::logic_error("missing sea level definition");
        break;
    case storm: case drought: case fire:
    case meteor_shower: case solar_flare: case comet_strike: case one_off:
        if (weather) weather->TriggerEvent(event, record, gameplay);
        else if (trigger_climate) trigger_climate(event, record, gameplay);
        else throw std::logic_error("missing climate trigger handler");
        record.end_turn = add(record.start_turn, row->effect_operator == drought
            ? AdjustWholeForGameSpeed(economic, row->duration) : row->duration);
        break;
    case nuclear_accident:
        if (trigger_accident) trigger_accident(event, record, gameplay);
        else if (fallout) TriggerNuclearAccident(event, record, turn, gameplay);
        else throw std::logic_error("missing accident trigger handler");
        break;
    default:
        break;
    }
    history.push_back(std::move(record));
}

// Linux XP2 RVA 0x2a121a0
std::vector<GameCore::Game::HistoricalEvent*> Manager::GetEventsForTurn(Id turn) {
    std::vector<GameCore::Game::HistoricalEvent*> result;
    for (auto& event : history) {
        if (event.start_turn == turn) result.push_back(&event);
    }
    return result;
}

// Linux XP2 RVA 0x2a12120
GameCore::Game::HistoricalEvent* Manager::GetCurrentTurnEventAtPlot(Id turn, Id plot) {
    for (auto* event : GetEventsForTurn(turn)) {
        if (event->start_plot == plot) return event;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a12240
GameCore::Game::HistoricalEvent* Manager::GetCurrentTurnEvent(Id turn) {
    for (auto* event : GetEventsForTurn(turn)) {
        const auto* row = find_event(*this, event->type);
        if (row && !row->unit_triggered && !event->spread) return event;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a122f0
std::vector<WorkerCityID> Manager::GetCurrentAffectedCities(Id turn, const World::Volcanoes& sites) {
    std::vector<WorkerCityID> cities;
    const auto* event = GetCurrentTurnEvent(turn);
    if (!event) return cities;
    const auto* row = find_event(*this, event->type);
    if (!row) return cities;

    std::vector<Id> plots;
    const auto wonder_plots = [&] {
        if (!features) throw std::logic_error("missing feature manager");
        return features->GetAffectedNaturalWonderPlots(event->feature, sites);
    };
    switch (row->effect_operator) {
    case storm: {
        const auto id = climate.GetStormModel().GetFirstActiveStorm();
        climate.GetStormModel().GetStormPlots(id, plots);
        break;
    }
    case floodplain:
        if (!rivers) throw std::logic_error("missing river manager");
        if (const auto* river = rivers->GetRiverInstanceForFloodplain(event->current_plot))
            plots = river->GetFloodplains();
        break;
    case feature:
        if (row->natural_wonder) plots = wonder_plots();
        break;
    case volcano: {
        if (!climate.effects.terrain) throw std::logic_error("missing volcano plot lookup");
        const auto site = climate.effects.terrain->GetVolcanoAt(event->current_plot);
        if (const auto* normal = std::get_if<const GameCore::Map::Feature::Volcano*>(&site))
            plots = (*normal)->GetAffectedPlots();
        else if (std::holds_alternative<const GameCore::Map::Feature::NaturalWonderVolcano*>(site))
            plots = wonder_plots();
        break;
    }
    default:
        break;
    }
    for (Id plot : plots) {
        const auto& tile = map_rules(*this).plots.at(plot);
        if (!tile.IsOwned()) continue;
        const auto owner = TeleportOperations::GetOwningCity(tile);
        const WorkerCityID city{int(owner.GetOwner()), owner.GetID()};
        if (std::ranges::find(cities, city) == cities.end()) cities.push_back(city);
    }
    return cities;
}

} // namespace Simulation::RandomEvents

namespace GameCore::Game {

// XP2 pending 0x2a137c0
void HistoricalEvent::Destruct() {
    /* XP2 assembly
    0x2a137c0: add    rdi,0x38
    0x2a137c4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    ::xp2::unimplemented(0x2a137c0);
}

// XP2 pending 0x2a13f20
GameCore::Game::HistoricalEvent & HistoricalEvent::Assign(const GameCore::Game::HistoricalEvent &) {
    /* XP2 assembly
    0x2a13f20: push   r14
    0x2a13f22: push   rbx
    0x2a13f23: push   rax
    0x2a13f24: mov    r14,rsi
    0x2a13f27: mov    rbx,rdi
    0x2a13f2a: mov    eax,DWORD PTR [r14+0x30]
    0x2a13f2e: mov    DWORD PTR [rbx+0x30],eax
    0x2a13f31: movups xmm0,XMMWORD PTR [r14]
    0x2a13f35: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2a13f3a: movups xmm2,XMMWORD PTR [r14+0x20]
    0x2a13f3f: movups XMMWORD PTR [rbx+0x20],xmm2
    0x2a13f43: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2a13f47: movups XMMWORD PTR [rbx],xmm0
    0x2a13f4a: lea    rdi,[rbx+0x38]
    0x2a13f4e: lea    rsi,[r14+0x38]
    0x2a13f52: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a13f57: mov    al,BYTE PTR [r14+0x40]
    0x2a13f5b: mov    BYTE PTR [rbx+0x40],al
    0x2a13f5e: mov    rax,rbx
    0x2a13f61: add    rsp,0x8
    0x2a13f65: pop    rbx
    0x2a13f66: pop    r14
    0x2a13f68: ret
    */
    ::xp2::unimplemented(0x2a13f20);
}

// XP2 pending 0x2a14520
GameCore::Game::HistoricalEvent & HistoricalEvent::Assign(GameCore::Game::HistoricalEvent &&) {
    /* XP2 assembly
    0x2a14520: push   r14
    0x2a14522: push   rbx
    0x2a14523: push   rax
    0x2a14524: mov    r14,rsi
    0x2a14527: mov    rbx,rdi
    0x2a1452a: mov    eax,DWORD PTR [r14+0x30]
    0x2a1452e: mov    DWORD PTR [rbx+0x30],eax
    0x2a14531: movups xmm0,XMMWORD PTR [r14]
    0x2a14535: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2a1453a: movups xmm2,XMMWORD PTR [r14+0x20]
    0x2a1453f: movups XMMWORD PTR [rbx+0x20],xmm2
    0x2a14543: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2a14547: movups XMMWORD PTR [rbx],xmm0
    0x2a1454a: lea    rdi,[rbx+0x38]
    0x2a1454e: lea    rsi,[r14+0x38]
    0x2a14552: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a14557: mov    al,BYTE PTR [r14+0x40]
    0x2a1455b: mov    BYTE PTR [rbx+0x40],al
    0x2a1455e: mov    rax,rbx
    0x2a14561: add    rsp,0x8
    0x2a14565: pop    rbx
    0x2a14566: pop    r14
    0x2a14568: ret
    */
    ::xp2::unimplemented(0x2a14520);
}

// XP2 pending 0x2974b50
void PlayerRandomDamageArray::Destruct() {
    /* XP2 assembly
    0x2974b50: add    rdi,0x1300
    0x2974b57: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    ::xp2::unimplemented(0x2974b50);
}

Simulation::RandomEvents::Damage& PlayerRandomDamageArray::operator[](Simulation::RandomEvents::Id player) { return totals[player]; }

const Simulation::RandomEvents::Damage& PlayerRandomDamageArray::at(Simulation::RandomEvents::Id player) const { return totals.at(player); }

bool PlayerRandomDamageArray::empty() const { return totals.empty(); }

} // namespace GameCore::Game
