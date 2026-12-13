#include "c6/game_stream.hpp"
#include "c6/game_instance.hpp"

#include "c6/deals.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/elimination.hpp"
#include "c6/history_stream.hpp"
#include "c6/map_instance.hpp"
#include "c6/message_stream.hpp"
#include "c6/property_stream.hpp"
#include "c6/string_stream.hpp"
#include "c6/messages.hpp"
#include "c6/placement_rules.hpp"
#include "c6/climate.hpp"
#include "c6/victory.hpp"
#include "c6/yield_monitor.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::initialization {

// Linux XP2 RVA 0x2824810
void UninitializeAutoplay(Autoplay&) {}

// Linux XP2 RVA 0x2a0b2d0
void UninitializeProcessor(Processor& processor) {
    UninitializeAutoplay(processor.autoplay);
}

// Linux XP2 RVA 0x2660fd0
void GameStream::Uninitialize() {
    if (!game.initialized) return;
    using enum RestoreStep;
    game.uninitializing = true;
    game.initialized = false;
    game.SetCurrentGameTurn(1);
    game.processor.auto_player_game = true;
    if (game.components) game.components->UninitializeComponents();
    else run(uninitialize_components);
    run(unsubscribe_lua);
    auto* state = OwnedState(game);
    if (state) state->map_initialized.Unsubscribe();
    else run(unsubscribe_map);
    game.effects.Run(Step::uninitialize_global_ai);
    if (game.victory) game.victory->Uninitialize();
    else run(uninitialize_victory);
    if (game.components && game.components->analysis) game.components->EditAnalysisManager().Uninitialize();
    else run(uninitialize_analysis);
    game.game_effects = nullptr;
    if (state) state->effects.reset();
    else run(destroy_effects);
    if (game.components && game.components->summary) game.components->summary->Uninitialize();
    else run(uninitialize_summary);
    deals.Uninitialize();
    if (auto* setup = game.diplomacy_setup)
        setup->sessions.Uninitialize(setup->registry, game.game_attached ? &setup->turns : nullptr);
    else run(uninitialize_diplomacy);
    UninitializeProcessor(game.processor);
    if (game.messages) game.messages->Uninitialize();
    else run(uninitialize_messages);
    run(uninitialize_operations);
    run(uninitialize_combat);
    run(uninitialize_trade_movement);
    run(uninitialize_formation_movement);
    game.UninitializePlayerManager();
    if (game.map_instance) game.map_instance->Uninitialize();
    else run(uninitialize_map);
    if (game.components) game.components->rules->Uninitialize();
    else run(uninitialize_rules);
    game.signals.reset();
    if (state) state->keyed_parameters.clear();
    else run(clear_keyed_parameters);
    game.uninitializing = false;
    game.game_state_locks = 0;
}

// Linux XP2 RVA 0x2660fb0
void GameStream::Reset() {
    if (game.initialized) Uninitialize();
    rules.placement_version = 0;
    game.InitializeGame();
}

namespace {

// Migrations only change the presence of these records. Earlier games
// additionally store Religion after Quests instead of before the players.
struct Section { GameRecord record; Id since = INT32_MIN; };
using R = GameRecord;
constexpr Section after_random[] = {
    {R::trade}, {R::great_people}, {R::quests}, {R::emergencies, 13}
};
constexpr Section before_pause[] = {
    {R::climate, 18}, {R::random_events, 18}, {R::national_parks, 8}, {R::stats, 3}, {R::history, 3},
    {R::eras, 12}, {R::archaeology, 4}, {R::pairings}, {R::relations}, {R::gossip}, {R::names, 6},
    {R::congress, 19}, {R::fallout, 7}, {R::societies, 20}, {R::heroes, 21}, {R::economy, 22},
    {R::culture, 2}, {R::techs, 19}, {R::properties}
};

} // namespace

// Linux XP2 RVA 0x2bf10c0
Hash RuleStream::PlacementID() { return 0xf3e6941e; }

// Linux XP2 RVA 0x2bef160
void RuleStream::WritePlacement(std::ostream& out) {
    message_stream::Write(out, PlacementID());
    message_stream::Write(out, 1u);
}

// Linux XP2 RVA 0x2bef150
void RuleStream::ReadPlacement(std::istream& in, Hash& version) {
    message_stream::Read(in, version);
}

// Linux XP2 RVA 0x2bec510
void RuleStream::Write(std::ostream& out) const {
    message_stream::Write(out, 1u);
    message_stream::Write(out, 1u);
    WritePlacement(out);
}

// Linux XP2 RVA 0x2bec460
void RuleStream::Read(std::istream& in, components::Game* game) {
    auto* placement = game && game->rules ? components::PlacementRules::Get(*game->rules) : nullptr;
    auto& target = placement ? placement->last_read_version : placement_version;
    Hash version, key;
    message_stream::Read(in, version);
    if (version == 1) {
        Hash ignored;
        message_stream::Read(in, ignored);
        message_stream::Read(in, key);
        if (key == PlacementID()) ReadPlacement(in, target);
        return;
    }
    do {
        message_stream::Read(in, key);
        if (key == PlacementID()) ReadPlacement(in, target);
        else if (read_legacy_rule) read_legacy_rule(key, in);
    } while (key);
}

// Linux XP2 RVA 0x2d7a7c0
std::ostream& operator<<(std::ostream& out, const GameStream& stream) {
    using enum GameRecord;
    const auto& game = stream.game;
    auto save = [&](GameRecord record) {
        if (record == history && game.components) {
            if (const auto* manager = c6::history::Manager::Get(*game.components)) {
                out << *manager;
                return;
            }
        }
        stream.write(record, out);
    };
    message_stream::Write(out, Id{22});
    stream.rules.Write(out);
    game.processor.Write(out, stream.turns.world);
    message_stream::Write(out, game.GetCurrentGameTurn());
    message_stream::Write(out, game.GetMaxGameTurns());
    WritePlayerID(out, game.GetLocalPlayer());
    if (const auto* state = OwnedState(stream.game)) {
        const auto& parameters = state->keyed_parameters;
        message_stream::WriteAttributes(out, parameters.scalars, parameters.arrays);
    } else save(keyed_parameters);
    save(map);
    save(religion);
    game.WritePlayerManager(out, stream.write_player);
    save(global_ai);
    save(barbarians);
    save(free_cities);
    out << game.gameplay;
    for (auto section : after_random) save(section.record);
    for (auto section : before_pause) save(section.record);
    message_stream::Write(out, stream.pause.paused);
    save(game_effects);
    stream.deals.Write(out);
    save(notifications);
    save(summary);
    save(victory);
    return out;
}

namespace {
void restore_free_cities(GameStream& stream) {
    auto& game = stream.game;
    // The native ID and pointer lists share a single membership vector here.
    const auto& living = game.GetAliveFreeCities();
    if (!living.empty()) {
        const auto& ids = game.GetAliveFreeCityIDs();
        game.effects.Run(Step::free_cities_player, ids.empty() ? living.front() : ids.front());
        return;
    }
    stream.run(RestoreStep::resolve_free_cities);
    for (Id id = 0; id < 64; ++id) {
        auto& slot = game.config.slots[id];
        if (slot.level != initialization::free_cities) continue;
        game.InitializePlayer(id);
        slot.alive = true;
        break;
    }
    game.InitializeLists();
}

void restore_plots(GameStream& stream) {
    auto* map = stream.game.EditMap();
    auto* land = stream.plots;
    if (!land && !map) {
        stream.run(RestoreStep::plot_yields);
        stream.run(RestoreStep::valid_domains);
        stream.run(RestoreStep::district_domains);
        return;
    }
    auto& cities = map ? map->EditCities() : land->builder.game;
    if (map) map->GetCityPlots().RestorePlotYieldData();
    else map::CityPlots{cities}.RestorePlotYieldData();
    cities.RestoreValidDomainData();
    if (!land) {
        stream.run(RestoreStep::district_domains);
        return;
    }
    auto& rules = land->builder.yields;
    const auto count = rules.map.GetPlotCount();
    for (Hash i = 0; i < count; ++i) {
        const auto* plot = rules.map.GetPlot(i);
        if (!plot) continue;
        const auto& state = rules.plots.at(i);
        const auto type = state.GetDistrictType();
        if (type == -1 || !state.IsDistrictComplete()) continue;
        const auto& district = rules.defs.districts.at(type);
        const auto row = std::ranges::find(stream.districts, district.hash, &ZoningDefinition::hash);
        auto navigable = [&] {
            cities.EditCityAttributes(*plot).SetDomainValid(1, true);
            land->MarkAdjacentCitiesNavigable(*plot);
        };
        if (row != stream.districts.end() && row->canal && cities.plots.at(i).HasCityAttributes())
            navigable();
        const auto wonder = state.GetWonderType();
        if (!district.internal_only || wonder == -1) continue;
        const auto building = land->definitions.find(wonder);
        if (building == land->definitions.end()) continue;
        // The canal wonder does not require a completed building. A bridge does.
        if (building->second.canal) navigable();
        if (rules.IsWonderComplete(state) && building->second.bridge && cities.plots.at(i).HasCityAttributes())
            cities.plots.at(i).SetDomainValid(4, true);
    }
}

void post_load(GameStream& stream) {
    auto& game = stream.game;
    game.InitializeLocalPlayer();
    restore_plots(stream);
    if (stream.monitor) yield_monitor::EditInstance(*stream.monitor).Initialize();
    else stream.run(RestoreStep::yield_monitor);
    if (game.graphs) {
        game.graphs->techs.InitializePostLoad();
        game.graphs->culture.InitializePostLoad();
    } else {
        auto* tech = game.components ? research::GameTechs::Edit(*game.components) : nullptr;
        if (tech) tech->InitializePostLoad();
        else stream.run(RestoreStep::techs);
        stream.run(RestoreStep::culture);
    }
    stream.run(RestoreStep::heroes);
    if (game.components && game.components->analysis) game.components->EditAnalysisManager().InitializePostLoad();
    else stream.run(RestoreStep::analysis);
    for (auto id : game.GetWasEverAlive()) game.GetPlayer(id)->InitializePostLoad();
    if (game.components) game.components->rules->InitializePostLoad();
    else stream.run(RestoreStep::rules);
    auto* camps = game.components ? BarbarianManager::Edit(*game.components) : nullptr;
    if (camps) camps->InitializePostLoad();
    else stream.run(RestoreStep::barbarians);
    game.InitializeVictoryConditions();

    // Defeats can rebuild the living list. Retain the original traversal order.
    const auto living = game.GetAlive();
    for (Id id : living) {
        auto& player = *game.GetPlayer(id);
        if (stream.leader_type(player) != -1) continue;
        if (!stream.elimination || !player.EditCities())
            throw std::logic_error("missing leader requires defeat and city managers");
        auto& cities = *player.EditCities();
        for (auto it = cities.Begin(); it != cities.End();) {
            auto* city = &(it++)->second;
            stream.elimination->transfers.Destroy(city, true);
        }
        stream.elimination->PlayerDefeated(id, id, -1);
    }
    stream.run(RestoreStep::global_ai);
    game.processor.InitializePostLoad(game.config, stream.turns);
}
} // namespace

// Linux XP2 RVA 0x2d7aaa0
std::istream& operator>>(std::istream& in, GameStream& stream) {
    using enum GameRecord;
    auto& game = stream.game;
    auto load = [&](GameRecord record) {
        if (record == history && game.components) {
            if (auto* manager = c6::history::Manager::Edit(*game.components)) {
                in >> *manager;
                return;
            }
        }
        stream.read(record, in);
        if (record == GameRecord::climate && game.components)
            if (auto* live = c6::climate::Manager::Edit(*game.components))
                live->PostUnserialize(game.GetCurrentGameTurn());
    };
    stream.Reset();
    Id version, local;
    message_stream::Read(in, version);
    if (version >= 14) stream.rules.Read(in, game.components);
    game.processor.Read(in, game.config, stream.turns.world);
    message_stream::Read(in, game.processor.turn);
    message_stream::Read(in, game.max_turns);
    ReadPlayerID(in, local);
    game.SetLocalPlayer(local);
    if (auto* state = OwnedState(game)) {
        auto& parameters = state->keyed_parameters;
        message_stream::ReadAttributes(in, parameters.scalars, parameters.arrays);
    } else load(keyed_parameters);
    load(map);
    if (version >= 9) load(religion);
    game.ReadPlayerManager(in, stream.read_player);
    if (auto* live = game.EditMap()) live->EditPlayerVisibility().RecalculateOutgoingVisibility();
    else if (game.visibility) game.visibility->RecalculateOutgoingVisibility();
    else stream.run(RestoreStep::outgoing_visibility);
    load(global_ai);
    load(barbarians);
    if (version >= 15) load(free_cities);
    else restore_free_cities(stream);
    in >> EditGameplay(game);
    for (auto section : after_random)
        if (version >= section.since) load(section.record);
    if (version <= 8) load(religion);
    for (auto section : before_pause)
        if (version >= section.since) load(section.record);
    if (version <= 16) {
        Id obsolete;
        message_stream::Read(in, obsolete);
    }
    if (version >= 16) message_stream::Read(in, stream.pause.paused);
    stream.turns.WaitForJobs();
    load(game_effects);
    if (version >= 5) stream.deals.Read(in);
    load(notifications);
    if (version >= 10) load(summary);
    if (version >= 11) load(victory);
    post_load(stream);
    return in;
}

// Linux XP2 RVA 0x2d341d0
void IndexSerializer::Initialize(plot_yield::Definitions& defs) {
    version = 1;
    auto index = [&](Hash type) -> Id {
        const auto row = std::ranges::find(defs.yields, type, &plot_yield::Yield::hash);
        return row == defs.yields.end() ? -1 : static_cast<Id>(row - defs.yields.begin());
    };
    defs.types.faith = index(plot_yield::faith);
    defs.types.culture = index(plot_yield::culture);
    defs.types.food = index(plot_yield::food);
    defs.types.gold = index(plot_yield::gold);
    defs.types.production = index(plot_yield::production);
    defs.types.science = index(plot_yield::science);
    yield_count = static_cast<Id>(defs.yields.size());
}

// Linux XP2 RVA 0x2d34270
void IndexSerializer::InitializePostLoad() { version = 1; }

// Linux XP2 RVA 0x2d34280
void IndexSerializer::SaveVersion(std::ostream& out) const { message_stream::Write(out, Id{1}); }

// Linux XP2 RVA 0x2d34290
void IndexSerializer::LoadVersion(std::istream& in) { message_stream::Read(in, version); }

// Linux XP2 RVA 0x2d342a0
void IndexSerializer::SetNoVersion() { version = -1; }

// Linux XP2 RVA 0x2d342b0
Id IndexSerializer::GetVersion() const { return version; }

// Linux XP2 RVA 0x290bbe0
bool ContextStream::IsLoading() const { return loading; }

// Linux XP2 RVA 0x290d7f0
void ContextStream::SetLoadingState(bool value) { loading = value; }

// Linux XP2 RVA 0x290caa0
void ContextStream::InitializeExistingGame() {
    if (scripting) {
        stream.run(RestoreStep::startup_scripts);
        stream.game.effects.Run(Step::load_gameplay_scripts);
    }
    if (achievements) stream.run(RestoreStep::startup_achievements);
    if (stream.game.IsInstanced()) stream.run(RestoreStep::startup_summary);
}

namespace {
constexpr Hash major_key = 0xfd1bbf76, minor_key = 0x4e33fe49, guid_key = 0xf4e540d8;

// XP2 emits the keys in minor, GUID, major order.
void write_metadata(std::ostream& out, const Metadata& data) {
    using message_stream::Write;
    Write(out, 3u);
    auto scalar = [&](Hash key, Hash value) {
        Write(out, key);
        Write(out, 3u);
        Write(out, 0u);
        Write(out, 0u);
        Write(out, value);
    };
    scalar(minor_key, data.minor);
    Write(out, guid_key);
    Write(out, 5u);
    const Hash size = static_cast<Hash>(data.guid.size() + 1);
    Write(out, 0x21000000u | size);
    Write(out, 1u);
    out.write(data.guid.c_str(), size);
    scalar(major_key, data.major);
}

Metadata read_metadata(std::istream& in) {
    plot_yield::PropertyMap fields;
    message_stream::ReadProperties(in, fields);
    Metadata data;
    if (auto it = fields.find(major_key); it != fields.end()) data.major = it->second.AsUnsigned();
    if (auto it = fields.find(minor_key); it != fields.end()) data.minor = it->second.AsUnsigned();
    if (auto it = fields.find(guid_key); it != fields.end())
        if (const char* guid = it->second.AsString()) data.guid = guid;
    return data;
}

// Linux Civ6 host 0x3c3c68f and 0x3c3c3fb. Parse each field separately.
// A bad field clears the entire GUID. The last byte can end after one digit.
using GuidFields = std::array<Hash, 11>;
GuidFields parse_guid(std::string_view text) {
    GuidFields fields{};
    for (std::size_t i = 0; i < fields.size(); ++i) {
        const auto start = text.find_first_not_of(" {-");
        if (start == text.npos) return {};
        text.remove_prefix(start);
        const int width = i == 0 ? 8 : i < 3 ? 4 : 2;
        for (int n = 0; n < width && !text.empty(); ++n) {
            const char digit = text.front();
            Hash value;
            if (digit >= '0' && digit <= '9') value = digit - '0';
            else if (digit >= 'a' && digit <= 'f') value = digit - 'a' + 10;
            else if (digit >= 'A' && digit <= 'F') value = digit - 'A' + 10;
            else return {};
            fields[i] = (fields[i] << 4) | value;
            text.remove_prefix(1);
        }
    }
    return fields;
}

const std::string achievement_marker = "CONTEXT_ACHIEVEMENTS";
} // namespace

// Linux XP2 RVA 0x290bde0
Metadata ContextStream::MakeMetaData() const {
    return {1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53AB2"};
}

// Linux XP2 RVA 0x290bf00
Id ContextStream::ReadMetaData(const Metadata& data) const {
    const auto current = MakeMetaData();
    if (data.major > current.major) return 2;
    const auto guid = parse_guid(data.guid.c_str());
    return guid == GuidFields{} || guid == parse_guid(current.guid) ? 0 : 2;
}

// Linux XP2 RVA 0x2c11de0
std::ostream& ContextTrailers::WriteTutorial(std::ostream& out) const {
    return message_stream::Write(out, tutorial);
}

// Linux XP2 RVA 0x2c11df0
std::istream& ContextTrailers::ReadTutorial(std::istream& in) {
    return message_stream::Read(in, tutorial);
}

// Linux XP2 RVA 0x28ec5d0
std::ostream& ContextTrailers::WriteAchievements(std::ostream& out) const {
    using message_stream::Write;
    const auto vector = [&](const auto& rows) {
        Write(out, Hash(rows.size()));
        for (auto value : rows) Write(out, value);
    };
    message_stream::WriteString(out, achievement_marker);
    Write(out, Id{17});
    vector(last_civic_boost);
    vector(last_tech_boost);
    vector(civic_boosts);
    vector(tech_boosts);
    vector(formal_war);
    vector(surprise_war);
    vector(emergencies);
    vector(golden_ages);
    vector(golden_age_era);
    Write(out, darwin);
    Write(out, newton);
    vector(dido_continents);
    vector(units_trained);
    vector(cities_conquered);
    vector(carbon_recaptures);
    vector(nobel_bits);
    Write(out, Hash(pillaged_districts.size()));
    for (const auto& [key, count] : pillaged_districts) {
        Write(out, key);
        Write(out, count);
    }
    vector(plague_doctors);
    Write(out, comet_strike);
    Write(out, cities_lost_in_dark_age);
    Write(out, tech_boosts_past_era);
    return message_stream::WriteString(out, achievement_marker);
}

// Linux XP2 RVA 0x28ec790
std::istream& ContextTrailers::ReadAchievements(std::istream& in) {
    using message_stream::Read;
    const auto vector = [&](auto& rows) {
        Hash count;
        Read(in, count);
        rows.clear();
        for (; count; --count) Read(in, rows.emplace_back());
    };
    // The native reader consumes the two marker strings without comparing them.
    std::string marker;
    message_stream::ReadString(in, marker);
    Id version;
    Read(in, version);
    if (version != 17) throw std::runtime_error("expected XP2 achievements version 17");
    vector(last_civic_boost);
    vector(last_tech_boost);
    vector(civic_boosts);
    vector(tech_boosts);
    vector(formal_war);
    vector(surprise_war);
    vector(emergencies);
    vector(golden_ages);
    vector(golden_age_era);
    Read(in, darwin);
    Read(in, newton);
    vector(dido_continents);
    vector(units_trained);
    vector(cities_conquered);
    vector(carbon_recaptures);
    vector(nobel_bits);
    Hash count;
    Read(in, count);
    pillaged_districts.clear();
    for (; count; --count) {
        NotificationTarget key;
        Hash value;
        Read(in, key);
        Read(in, value);
        pillaged_districts.emplace(key, value);
    }
    vector(plague_doctors);
    Read(in, comet_strike);
    Read(in, cities_lost_in_dark_age);
    Read(in, tech_boosts_past_era);
    return message_stream::ReadString(in, marker);
}

// Linux XP2 RVA 0x290bbf0
Id ContextStream::Write(std::ostream& out) const {
    message_stream::Write(out, Id{5});
    write_metadata(out, MakeMetaData());
    indices.SaveVersion(out);
    out << stream;
    trailers.WriteTutorial(out);
    trailers.WriteAchievements(out);
    return 0;
}

// Linux XP2 RVA 0x290bca0
Id ContextStream::Read(std::istream& in) {
    SetLoadingState(true);
    Id version;
    message_stream::Read(in, version);
    Id result = 2;
    if (version <= 5) {
        const Metadata metadata = version == 5 ? read_metadata(in) : Metadata{};
        result = ReadMetaData(metadata);
        if (!result) {
            if (version >= 4) indices.LoadVersion(in);
            else indices.SetNoVersion();
            if (version <= 1) stream.read(GameRecord::legacy_configuration, in);
            in >> stream;
            trailers.ReadTutorial(in);
            if (version >= 3) trailers.ReadAchievements(in);
            InitializeExistingGame();
            indices.InitializePostLoad();
        }
    }
    SetLoadingState(false);
    return result;
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Context::Instance
// XP2 pending 0x290c000
c6::initialization::ContextStream::ContextStream() {
    throw "TODO: reconstruct 0x290c000";
}
// XP2 pending 0x290c200
c6::initialization::ContextStream::~ContextStream() {
    throw "TODO: reconstruct 0x290c200";
}
// XP2 pending 0x290c310
c6::initialization::ContextStream::~ContextStream() {
    throw "TODO: reconstruct 0x290c310";
}
// XP2 pending 0x290c320
bool c6::initialization::ContextStream::Initialize() {
    throw "TODO: reconstruct 0x290c320";
}
// XP2 pending 0x290c460
void c6::initialization::ContextStream::Uninitialize() {
    throw "TODO: reconstruct 0x290c460";
}
// XP2 pending 0x290c910
bool c6::initialization::ContextStream::IsInitialized() const {
    throw "TODO: reconstruct 0x290c910";
}
// XP2 pending 0x290c930
Database::IDatabaseConnection1 * c6::initialization::ContextStream::GetGameplayDatabase() {
    throw "TODO: reconstruct 0x290c930";
}
// XP2 pending 0x290c920
Database::IDatabaseConnection1 * c6::initialization::ContextStream::GetConfigurationDatabase() {
    throw "TODO: reconstruct 0x290c920";
}
// XP2 pending 0x290c940
bool c6::initialization::ContextStream::InitializeDatabase(Database::IDatabaseConnection1 * db) const {
    throw "TODO: reconstruct 0x290c940";
}
// XP2 pending 0x290c980
bool c6::initialization::ContextStream::ValidateDatabase(Database::IDatabaseConnection1 * db) const {
    throw "TODO: reconstruct 0x290c980";
}
// XP2 pending 0x290c9b0
const GameCore::Definition::Repository * c6::initialization::ContextStream::GetDefinitions() const {
    throw "TODO: reconstruct 0x290c9b0";
}
// XP2 pending 0x290c9c0
const GameCore::Game::Capabilities::Manager * c6::initialization::ContextStream::GetCapabilities() const {
    throw "TODO: reconstruct 0x290c9c0";
}
// XP2 pending 0x290c9d0
GameCore::Game::Capabilities::Manager * c6::initialization::ContextStream::EditCapabilities() {
    throw "TODO: reconstruct 0x290c9d0";
}
// XP2 pending 0x290c9e0
const GameCore::Tag::Repository * c6::initialization::ContextStream::GetTags() const {
    throw "TODO: reconstruct 0x290c9e0";
}
// XP2 pending 0x290c9f0
void c6::initialization::ContextStream::SetConfiguration(const Data::TypedVariantMap & kSourceConfig) {
    throw "TODO: reconstruct 0x290c9f0";
}
// XP2 pending 0x263d890
GameCore::Configuration::Game::Instance & c6::initialization::ContextStream::EditConfiguration() {
    throw "TODO: reconstruct 0x263d890";
}
// XP2 pending 0x24264d0
const GameCore::Configuration::Game::Instance & c6::initialization::ContextStream::GetConfiguration() {
    throw "TODO: reconstruct 0x24264d0";
}
// XP2 pending 0x290ca30
bool c6::initialization::ContextStream::InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults) {
    throw "TODO: reconstruct 0x290ca30";
}
// XP2 pending 0x290cd40
bool c6::initialization::ContextStream::RestoreVisualState() {
    throw "TODO: reconstruct 0x290cd40";
}
// XP2 pending 0x290cd60
bool c6::initialization::ContextStream::InitializeVisualState() {
    throw "TODO: reconstruct 0x290cd60";
}
// XP2 pending 0x290cda0
void c6::initialization::ContextStream::StartupGame() {
    throw "TODO: reconstruct 0x290cda0";
}
// XP2 pending 0x290d380
void c6::initialization::ContextStream::ShutdownGame() {
    throw "TODO: reconstruct 0x290d380";
}
// XP2 pending 0x2cb5190
GameCore::Context::Achievements * c6::initialization::ContextStream::EditAchievements() {
    throw "TODO: reconstruct 0x2cb5190";
}
// XP2 pending 0x2906890
GameCore::Game::Instance * c6::initialization::ContextStream::GetGame() {
    throw "TODO: reconstruct 0x2906890";
}
// XP2 pending 0x27226b0
const GameCore::Game::Instance * c6::initialization::ContextStream::GetGame() const {
    throw "TODO: reconstruct 0x27226b0";
}
// XP2 pending 0x2da4dd0
GameCore::Tutorial::Instance * c6::initialization::ContextStream::GetTutorial() {
    throw "TODO: reconstruct 0x2da4dd0";
}
// XP2 pending 0x290d880
GameCore::Tuner::Manager & c6::initialization::ContextStream::GetTuner() {
    throw "TODO: reconstruct 0x290d880";
}
// XP2 pending 0x2d4d8b0
GameCore::Scripting::Manager & c6::initialization::ContextStream::GetScripting() {
    throw "TODO: reconstruct 0x2d4d8b0";
}
// XP2 pending 0x290cd10
GameCore::WorldBuilder::Manager & c6::initialization::ContextStream::GetWorldBuilder() {
    throw "TODO: reconstruct 0x290cd10";
}
// XP2 pending 0x290d510
GameCore::Game::Instance * c6::initialization::ContextStream::CreateGame() {
    throw "TODO: reconstruct 0x290d510";
}
// XP2 pending 0x290d590
GameCore::Tutorial::Instance * c6::initialization::ContextStream::CreateTutorial() {
    throw "TODO: reconstruct 0x290d590";
}
// XP2 pending 0x290d610
GameCore::Scripting::Manager * c6::initialization::ContextStream::CreateScriptingManager() {
    throw "TODO: reconstruct 0x290d610";
}
// XP2 pending 0x290d680
GameCore::WorldBuilder::Manager * c6::initialization::ContextStream::CreateWorldBuilderManager() {
    throw "TODO: reconstruct 0x290d680";
}
// XP2 pending 0x290d6f0
GameCore::Cache::Context::Instance * c6::initialization::ContextStream::CreateCacheContext() {
    throw "TODO: reconstruct 0x290d6f0";
}
// XP2 pending 0x290cfc0
void c6::initialization::ContextStream::RegisterAutoArchiveTypes() {
    throw "TODO: reconstruct 0x290cfc0";
}
// XP2 pending 0x290c5d0
void c6::initialization::ContextStream::UnRegisterAutoArchiveTypes() {
    throw "TODO: reconstruct 0x290c5d0";
}
#endif // XP2 scaffold
