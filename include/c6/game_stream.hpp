#pragma once

#include "c6/initialization.hpp"
#include "c6/blocking.hpp"

namespace c6::deals { class Manager; }
namespace c6::elimination { struct World; }
namespace c6::messages { struct PauseState; }
namespace c6::wonders { struct World; }
namespace c6::yield_monitor { struct Context; }
namespace c6 { struct ZoningDefinition; }

namespace c6::initialization {

// Each delegated record is unframed. Its owner must consume or produce the
// complete body using the same stream as the surrounding Game or Context.
enum class GameRecord {
    keyed_parameters, map, religion, global_ai, barbarians, free_cities, trade,
    great_people, quests, emergencies, climate, random_events, national_parks,
    stats, history, eras, archaeology, pairings, relations, gossip, names,
    congress, fallout, societies, heroes, economy, culture, techs, properties,
    game_effects, notifications, summary, victory, legacy_configuration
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
    yield_monitor::Context* monitor = nullptr;

    void Uninitialize();
    void Reset();
};

std::ostream& operator<<(std::ostream&, const GameStream&);
std::istream& operator>>(std::istream&, GameStream&);

struct IndexSerializer {
    Id version = 1;
    Id yield_count = 0;
    void Initialize(plot_yield::Definitions&);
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

struct ContextTrailers {
    bool tutorial = false;
    std::vector<Id> last_civic_boost, last_tech_boost, civic_boosts, tech_boosts;
    std::vector<Id> formal_war, surprise_war, emergencies, golden_ages, golden_age_era;
    bool darwin = false, newton = false;
    std::vector<Hash> dido_continents;
    std::vector<Id> units_trained, cities_conquered, carbon_recaptures, nobel_bits;
    struct ComponentOrder {
        bool operator()(NotificationTarget a, NotificationTarget b) const { return a.GetBits() < b.GetBits(); }
    };
    std::map<NotificationTarget, Hash, ComponentOrder> pillaged_districts;
    std::vector<Id> plague_doctors;
    bool comet_strike = false;
    Id cities_lost_in_dark_age = 0, tech_boosts_past_era = 0;

    std::istream& ReadTutorial(std::istream&);
    std::ostream& WriteTutorial(std::ostream&) const;
    std::istream& ReadAchievements(std::istream&);
    std::ostream& WriteAchievements(std::ostream&) const;
};

struct ContextStream {
    GameStream& stream;
    IndexSerializer indices{};
    bool scripting = true, achievements = true;
    bool loading = false;
    ContextTrailers trailers{};
    [[nodiscard]] bool IsLoading() const;
    void SetLoadingState(bool);
    void InitializeExistingGame();
    [[nodiscard]] Metadata MakeMetaData() const;
    [[nodiscard]] Id ReadMetaData(const Metadata&) const;
    Id Write(std::ostream&) const;
    Id Read(std::istream&);

#if 0 // XP2 scaffold
// GameCore::Context::Instance
public:
    // XP2 declaration 0x290c000
    ContextStream();
    // XP2 declaration 0x290c200
    // XP2 declaration 0x290c310
    virtual ~ContextStream();  // virtual slot 0
    // XP2 declaration 0x290c320
    virtual bool Initialize();  // virtual slot 2
    // XP2 declaration 0x290c460
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x290c910
    bool IsInitialized() const;
    // XP2 declaration 0x290c930
    Database::IDatabaseConnection1 * GetGameplayDatabase();
    // XP2 declaration 0x290c920
    Database::IDatabaseConnection1 * GetConfigurationDatabase();
    // XP2 declaration 0x290c940
    virtual bool InitializeDatabase(Database::IDatabaseConnection1 * db) const;  // virtual slot 4
    // XP2 declaration 0x290c980
    virtual bool ValidateDatabase(Database::IDatabaseConnection1 * db) const;  // virtual slot 5
    // XP2 declaration 0x290c9b0
    const GameCore::Definition::Repository * GetDefinitions() const;
    // XP2 declaration 0x290c9c0
    const GameCore::Game::Capabilities::Manager * GetCapabilities() const;
    // XP2 declaration 0x290c9d0
    GameCore::Game::Capabilities::Manager * EditCapabilities();
    // XP2 declaration 0x290c9e0
    const GameCore::Tag::Repository * GetTags() const;
    // XP2 declaration 0x290c9f0
    void SetConfiguration(const Data::TypedVariantMap & kSourceConfig);
    // XP2 declaration 0x263d890
    GameCore::Configuration::Game::Instance & EditConfiguration();
    // XP2 declaration 0x24264d0
    const GameCore::Configuration::Game::Instance & GetConfiguration();
    // XP2 declaration 0x290ca30
    virtual bool InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults);  // virtual slot 6
    // XP2 declaration 0x290cd40
    virtual bool RestoreVisualState();  // virtual slot 9
    // XP2 declaration 0x290cd60
    virtual bool InitializeVisualState();  // virtual slot 10
    // XP2 declaration 0x290cda0
    virtual void StartupGame();  // virtual slot 11
    // XP2 declaration 0x290d380
    virtual void ShutdownGame();  // virtual slot 12
    // No separate body
    const GameCore::Context::Achievements * GetAchievements() const;
    // XP2 declaration 0x2cb5190
    GameCore::Context::Achievements * EditAchievements();
    // XP2 declaration 0x2906890
    GameCore::Game::Instance * GetGame();
    // No separate body
    GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x27226b0
    const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x2da4dd0
    GameCore::Tutorial::Instance * GetTutorial();
    // XP2 declaration 0x290d880
    GameCore::Tuner::Manager & GetTuner();
    // XP2 declaration 0x2d4d8b0
    GameCore::Scripting::Manager & GetScripting();
    // XP2 declaration 0x290cd10
    GameCore::WorldBuilder::Manager & GetWorldBuilder();
    // No separate body
    virtual Types::GUID GetDLLGUID() const = 0;  // virtual slot 17
    // No separate body
    virtual const char * GetDLLVersion() const = 0;  // virtual slot 18
    // No separate body
    virtual void GetSerializationVersion(uint *, uint *, const char **) const = 0;  // virtual slot 19
protected:
    // XP2 declaration 0x290d510
    virtual GameCore::Game::Instance * CreateGame();  // virtual slot 20
    // XP2 declaration 0x290d590
    virtual GameCore::Tutorial::Instance * CreateTutorial();  // virtual slot 21
    // XP2 declaration 0x290d610
    virtual GameCore::Scripting::Manager * CreateScriptingManager();  // virtual slot 22
    // XP2 declaration 0x290d680
    virtual GameCore::WorldBuilder::Manager * CreateWorldBuilderManager();  // virtual slot 23
    // XP2 declaration 0x290d6f0
    virtual GameCore::Cache::Context::Instance * CreateCacheContext();  // virtual slot 24
    // XP2 declaration 0x290cfc0
    void RegisterAutoArchiveTypes();
    // XP2 declaration 0x290c5d0
    void UnRegisterAutoArchiveTypes();
#endif // XP2 scaffold
};

} // namespace c6::initialization
