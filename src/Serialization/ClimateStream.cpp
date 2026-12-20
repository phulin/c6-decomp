#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "Serialization/ClimateStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "Serialization/ArrayStream.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/StringStream.hpp"
#include "Simulation/EventInputs.hpp"

namespace Serialization {
namespace {
namespace wire = Simulation::MessageStream;
namespace Climate = GameCore::Game::Climate;
using Repository = GameCore::Definition::Repository;
using Hash = std::uint32_t;

constexpr int climate_version = 28, events_version = 8, history_version = 4;

void version(std::istream& in, int expected) {
    int value;
    wire::Read(in, value);
    if (value != expected) throw std::runtime_error("unsupported XP2 climate or event version");
}

const Repository& definitions() {
    using GameCore::Context::Globals;
    const auto* repo = Globals::GetContext() ? Globals::GetDefinitions() : nullptr;
    if (!repo) throw std::logic_error("climate and event types require game definitions");
    return *repo;
}

template<class Getter>
void write_type(std::ostream& out, int index, Getter get) {
    if (index == -1) wire::Write(out, UINT32_MAX);
    else WriteIndexToHash(out, index, (definitions().*get)());
}

template<class Getter>
void read_type(std::istream& in, int& index, Getter get) {
    Hash key;
    wire::Read(in, key);
    index = key == UINT32_MAX ? -1 : HashToIndex(key, (definitions().*get)());
}

template<class T>
void write_rows(std::ostream& out, const std::vector<T>& rows, void (*write)(std::ostream&, const T&)) {
    if (rows.size() > UINT32_MAX) throw std::length_error("too many XP2 event rows");
    wire::Write(out, Hash(rows.size()));
    for (const auto& row : rows) write(out, row);
}

template<class T>
void read_rows(std::istream& in, std::vector<T>& rows, void (*read)(std::istream&, T&)) {
    Hash count;
    wire::Read(in, count);
    rows.clear();
    for (Hash i = 0; i < count; ++i) read(in, rows.emplace_back());
}

void read_plot(std::istream& in, int& plot) { wire::Read(in, plot); }

template<std::size_t N>
void read_emissions(std::istream& in, std::array<int, N>& values) {
    Hash count;
    wire::Read(in, count);
    if (count != N) throw std::runtime_error("invalid XP2 emission vector length");
    for (auto& value : values) wire::Read(in, value);
}

// Linux XP2 RVA 0x2966b00
void write_storm(std::ostream& out, const Climate::Storm& row) {
    wire::Write(out, climate_version);
    write_type(out, row.type, &Repository::GetRandomEventDefinitions);
    wire::Write(out, row.severity);
    wire::Write(out, row.active);
    wire::Write(out, row.start_turn);
    wire::Write(out, row.start_plot);
    wire::Write(out, row.current_plot);
    wire::Write(out, row.direction);
    wire::WriteArray(out, row.endpoints);
    wire::WriteArray(out, row.affected);
    wire::WriteString(out, row.name);
}

// Linux XP2 RVA 0x2966ba0
void read_storm(std::istream& in, Climate::Storm& row) {
    version(in, climate_version);
    read_type(in, row.type, &Repository::GetRandomEventDefinitions);
    wire::Read(in, row.severity);
    wire::Read(in, row.active);
    wire::Read(in, row.start_turn);
    wire::Read(in, row.start_plot);
    wire::Read(in, row.current_plot);
    wire::Read(in, row.direction);
    read_rows(in, row.endpoints, read_plot);
    read_rows(in, row.affected, read_plot);
    wire::ReadString(in, row.name);
}

// Linux XP2 RVA 0x2966ce0
void write_drought(std::ostream& out, const Climate::Drought& row) {
    wire::Write(out, climate_version);
    write_type(out, row.type, &Repository::GetRandomEventDefinitions);
    wire::Write(out, row.severity);
    wire::Write(out, row.active);
    wire::Write(out, row.start_turn);
    wire::Write(out, row.start_plot);
    wire::Write(out, row.end_turn);
    wire::Write(out, row.current_plot);
    wire::WriteArray(out, row.plots);
    wire::WriteString(out, row.name);
}

// Linux XP2 RVA 0x2966e70
void read_drought(std::istream& in, Climate::Drought& row) {
    version(in, climate_version);
    read_type(in, row.type, &Repository::GetRandomEventDefinitions);
    wire::Read(in, row.severity);
    wire::Read(in, row.active);
    wire::Read(in, row.start_turn);
    wire::Read(in, row.start_plot);
    wire::Read(in, row.end_turn);
    wire::Read(in, row.current_plot);
    read_rows(in, row.plots, read_plot);
    wire::ReadString(in, row.name);
}

// Linux XP2 RVA 0x2966e00
void write_one_off(std::ostream& out, const Climate::OneOff& row) {
    wire::Write(out, climate_version);
    write_type(out, row.type, &Repository::GetRandomEventDefinitions);
    wire::Write(out, row.severity);
    wire::Write(out, row.start_turn);
    wire::Write(out, row.start_plot);
    wire::WriteString(out, row.name);
    wire::WriteArray(out, row.plots);
}

// Linux XP2 RVA 0x2966d70
void read_one_off(std::istream& in, Climate::OneOff& row) {
    version(in, climate_version);
    read_type(in, row.type, &Repository::GetRandomEventDefinitions);
    wire::Read(in, row.severity);
    wire::Read(in, row.start_turn);
    wire::Read(in, row.start_plot);
    wire::ReadString(in, row.name);
    read_rows(in, row.plots, read_plot);
}

// Linux XP2 RVA 0x2966f40
void write_consumption(std::ostream& out, const Climate::ResourceConsumed& row) {
    wire::Write(out, climate_version);
    wire::Write(out, row.owner);
    write_type(out, row.resource, &Repository::GetResourceDefinitions);
    wire::Write(out, row.weighted_q8);
    wire::Write(out, row.turn_weighted_q8);
    wire::Write(out, row.amount_q8);
    wire::Write(out, row.turn_amount_q8);
}

// Linux XP2 RVA 0x2966fb0
void read_consumption(std::istream& in, Climate::ResourceConsumed& row) {
    version(in, climate_version);
    wire::Read(in, row.owner);
    read_type(in, row.resource, &Repository::GetResourceDefinitions);
    wire::Read(in, row.weighted_q8);
    wire::Read(in, row.turn_weighted_q8);
    wire::Read(in, row.amount_q8);
    wire::Read(in, row.turn_amount_q8);
}

// Linux XP2 RVA 0x29670c0
void write_carbon(std::ostream& out, const Simulation::Climate::Carbon& row) {
    wire::Write(out, climate_version);
    wire::Write(out, row.owner);
    wire::Write(out, row.amount);
}

// Linux XP2 RVA 0x2967100
void read_carbon(std::istream& in, Simulation::Climate::Carbon& row) {
    version(in, climate_version);
    wire::Read(in, row.owner);
    wire::Read(in, row.amount);
}

// Linux XP2 RVA 0x2a0db90
void write_history(std::ostream& out, const GameCore::Game::HistoricalEvent& row) {
    wire::Write(out, history_version);
    write_type(out, row.type, &Repository::GetRandomEventDefinitions);
    write_type(out, row.river, &Repository::GetNamedRiverDefinitions);
    write_type(out, row.volcano, &Repository::GetNamedVolcanoDefinitions);
    write_type(out, row.feature, &Repository::GetFeatureDefinitions);
    wire::Write(out, row.start_plot);
    wire::Write(out, row.current_plot);
    wire::Write(out, row.direction);
    wire::Write(out, row.start_turn);
    wire::Write(out, row.end_turn);
    wire::Write(out, row.damage.tiles);
    wire::Write(out, row.damage.population);
    wire::Write(out, row.damage.units);
    wire::Write(out, row.fertility_added);
    wire::WriteString(out, row.name);
    wire::Write(out, row.spread);
}

// Linux XP2 RVA 0x2a0dc70
void read_history(std::istream& in, GameCore::Game::HistoricalEvent& row) {
    version(in, history_version);
    read_type(in, row.type, &Repository::GetRandomEventDefinitions);
    read_type(in, row.river, &Repository::GetNamedRiverDefinitions);
    read_type(in, row.volcano, &Repository::GetNamedVolcanoDefinitions);
    read_type(in, row.feature, &Repository::GetFeatureDefinitions);
    wire::Read(in, row.start_plot);
    wire::Read(in, row.current_plot);
    wire::Read(in, row.direction);
    wire::Read(in, row.start_turn);
    wire::Read(in, row.end_turn);
    wire::Read(in, row.damage.tiles);
    wire::Read(in, row.damage.population);
    wire::Read(in, row.damage.units);
    wire::Read(in, row.fertility_added);
    wire::ReadString(in, row.name);
    wire::Read(in, row.spread);
}
} // namespace

// Linux XP2 RVA 0x2967140
std::ostream& Write(std::ostream& out, const Climate::Manager& manager) {
    wire::Write(out, climate_version);
    const auto& data = manager.GetValues();
    write_rows(out, data.resources.consumed, write_consumption);
    wire::WriteArray(out, data.resources.co2_by_usage);
    write_rows(out, data.sequestered, write_carbon);
    wire::Write(out, data.last_sea_level_points);
    wire::Write(out, data.last_severity);
    wire::Write(out, data.tiles_flooded);
    wire::Write(out, data.tiles_submerged);
    wire::Write(out, data.forested_tiles);
    wire::Write(out, data.first_resource_turn);
    wire::Write(out, data.cumulative_points);
    wire::Write(out, data.co2_modifier);
    write_type(out, data.deforestation_type, &Repository::GetDeforestationLevelDefinitions);
    wire::Write(out, data.next_ice_loss_turns);
    wire::Write(out, data.next_sea_level_turns);
    wire::Write(out, data.halt_flood_fertility);
    wire::Write(out, data.halt_storm_fertility);
    wire::Write(out, data.fertility_removal_chance);
    wire::WriteArray(out, data.this_co2);
    wire::WriteArray(out, data.last_co2);
    wire::Write(out, data.worst_last_co2);
    wire::Write(out, data.average_last_co2);
    write_rows(out, data.storms, write_storm);
    write_rows(out, data.droughts, write_drought);
    write_rows(out, data.one_offs, write_one_off);
    return out;
}

// Linux XP2 RVA 0x2967380
std::istream& Read(std::istream& in, Climate::Manager& manager, int turn) {
    version(in, climate_version);
    auto& data = manager.EditValues();
    read_rows(in, data.resources.consumed, read_consumption);
    read_emissions(in, data.resources.co2_by_usage);
    read_rows(in, data.sequestered, read_carbon);
    wire::Read(in, data.last_sea_level_points);
    wire::Read(in, data.last_severity);
    wire::Read(in, data.tiles_flooded);
    wire::Read(in, data.tiles_submerged);
    wire::Read(in, data.forested_tiles);
    wire::Read(in, data.first_resource_turn);
    wire::Read(in, data.cumulative_points);
    wire::Read(in, data.co2_modifier);
    read_type(in, data.deforestation_type, &Repository::GetDeforestationLevelDefinitions);
    wire::Read(in, data.next_ice_loss_turns);
    wire::Read(in, data.next_sea_level_turns);
    wire::Read(in, data.halt_flood_fertility);
    wire::Read(in, data.halt_storm_fertility);
    wire::Read(in, data.fertility_removal_chance);
    read_emissions(in, data.this_co2);
    read_emissions(in, data.last_co2);
    wire::Read(in, data.worst_last_co2);
    wire::Read(in, data.average_last_co2);
    read_rows(in, data.storms, read_storm);
    read_rows(in, data.droughts, read_drought);
    read_rows(in, data.one_offs, read_one_off);
    manager.PostUnserialize(turn);
    return in;
}

// Linux XP2 RVA 0x2a0dda0
std::ostream& Write(std::ostream& out, const GameCore::Game::RandomEvents& manager) {
    wire::Write(out, events_version);
    const auto& events = manager.events;
    for (auto* group : {&events.storms, &events.droughts, &events.floods, &events.eruptions})
        wire::Write(out, group->percent_q8);
    for (auto* group : {&events.storms, &events.droughts, &events.floods, &events.eruptions})
        wire::Write(out, group->climate_increase_q8);
    write_rows(out, events.history, write_history);
    wire::Write(out, events.fires.percent_q8);
    wire::Write(out, events.one_offs.percent_q8);
    wire::Write(out, events.fires.climate_increase_q8);
    wire::Write(out, events.one_offs.climate_increase_q8);
    return wire::Write(out, manager.world.realism);
}

// Linux XP2 RVA 0x2a0dea0
std::istream& Read(std::istream& in, GameCore::Game::RandomEvents& manager,
                   Simulation::Initialization::Initializer& game) {
    version(in, events_version);
    auto& events = manager.events;
    for (auto* group : {&events.storms, &events.droughts, &events.floods, &events.eruptions})
        wire::Read(in, group->percent_q8);
    for (auto* group : {&events.storms, &events.droughts, &events.floods, &events.eruptions})
        wire::Read(in, group->climate_increase_q8);
    read_rows(in, events.history, read_history);
    wire::Read(in, events.fires.percent_q8);
    wire::Read(in, events.one_offs.percent_q8);
    wire::Read(in, events.fires.climate_increase_q8);
    wire::Read(in, events.one_offs.climate_increase_q8);
    auto& world = manager.world;
    wire::Read(in, world.realism);

    // Compile from the restored roster, climate and map. XP2 passes the raw
    // override here, even when GetRealism() would use the configured value.
    world.manager = &events;
    Simulation::UpdateEventInputs(game, world);
    Simulation::UpdateClimatePlayers(game, events.climate);
    if (game.components) {
        events.features = GameCore::Map::Feature::Manager::Edit(*game.components);
        events.rivers = GameCore::Map::River::Manager::Edit(*game.components);
        events.fallout = GameCore::Game::Fallout::Manager::Edit(*game.components);
    }
    events.climate.EditValues().realism = world.GetRealism();
    events.CompilePossibleEvents(world, world.realism, game.GetCurrentGameTurn(), game.gameplay);
    return in;
}

} // namespace Serialization
