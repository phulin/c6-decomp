#pragma once

#include "c6/initialization.hpp"

namespace c6::deals { class Manager; }
namespace c6::elimination { struct World; }
namespace c6::messages { struct PauseState; }
namespace c6::wonders { struct World; }
namespace c6 { struct ZoningDefinition; }

namespace c6::initialization {

// Each delegated record is unframed. Its owner must consume or produce the
// complete body using the same stream as the surrounding Game or Context.
enum class GameRecord {
    keyed_parameters, map, religion, global_ai, barbarians, free_cities, trade,
    great_people, quests, emergencies, climate, random_events, national_parks,
    stats, history, eras, archaeology, pairings, relations, gossip, names,
    congress, fallout, societies, heroes, economy, culture, techs, properties,
    game_effects, notifications, summary, victory, legacy_configuration,
    tutorial, achievements
};

enum class RestoreStep {
    uninitialize_components, unsubscribe_lua, unsubscribe_map, uninitialize_victory,
    uninitialize_analysis, destroy_effects, uninitialize_summary, uninitialize_diplomacy,
    uninitialize_messages, uninitialize_operations, uninitialize_combat,
    uninitialize_trade_movement, uninitialize_formation_movement, uninitialize_map,
    uninitialize_rules, clear_keyed_parameters, outgoing_visibility, resolve_free_cities,
    plot_yields, valid_domains, district_domains, yield_monitor, techs, culture,
    heroes, analysis, rules, barbarians, global_ai, startup_scripts,
    startup_achievements, startup_summary
};

void UninitializeAutoplay(Autoplay&);
void UninitializeProcessor(Processor&);

struct RuleStream {
    Hash placement_version = 0; // Used when placement rules are not registered.
    std::function<void(Hash, std::istream&)> read_legacy_rule{};
    [[nodiscard]] static Hash PlacementID();
    static void WritePlacement(std::ostream&);
    static void ReadPlacement(std::istream&, Hash& version);
    void Write(std::ostream&) const;
    void Read(std::istream&, components::Game*);
};

struct GameStream {
    Initializer& game;
    TurnEffects& turns;
    messages::PauseState& pause;
    deals::Manager& deals; // Initialize via Step::deals, just as on a new game.
    Initializer::PlayerWriter write_player{};
    Initializer::PlayerReader read_player{};
    std::function<void(GameRecord, std::ostream&)> write{};
    std::function<void(GameRecord, std::istream&)> read{};
    std::function<void(RestoreStep)> run{};
    // External GlobalAi query. A missing leader triggers cleanup, never a choice.
    std::function<Id(const Player&)> leader_type{};
    elimination::World* elimination = nullptr;
    wonders::World* plots = nullptr;
    std::span<const ZoningDefinition> districts{};
    RuleStream rules{};

    void Uninitialize();
    void Reset();
};

std::ostream& operator<<(std::ostream&, const GameStream&);
std::istream& operator>>(std::istream&, GameStream&);

struct IndexSerializer {
    Id version = 1;
    void InitializePostLoad();
    void SaveVersion(std::ostream&) const;
    void LoadVersion(std::istream&);
    void SetNoVersion();
    [[nodiscard]] Id GetVersion() const;
};

struct Metadata {
    Hash major = 0, minor = 0;
    std::string guid{};
};

struct ContextStream {
    GameStream& stream;
    IndexSerializer indices{};
    bool scripting = true, achievements = true;
    bool loading = false;
    [[nodiscard]] bool IsLoading() const;
    void SetLoadingState(bool);
    void InitializeExistingGame();
    [[nodiscard]] Metadata MakeMetaData() const;
    [[nodiscard]] Id ReadMetaData(const Metadata&) const;
    Id Write(std::ostream&) const;
    Id Read(std::istream&);
};

} // namespace c6::initialization
