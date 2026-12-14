#pragma once

#include "xp2/types.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/Repository.hpp"

#include "c6/initialization/initialization.hpp"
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
    plot_yield::YieldTypes yield_types{};
    void Initialize(plot_yield::Definitions&);
    void Initialize(const GameCore::Definition::YieldCollection&);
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
    using Connection = std::unique_ptr<Database::IDatabaseConnection1>;
    bool m_Initialized = false;
    Connection m_pConfigurationDatabase{}, m_pGameplayDatabase{};
    std::unique_ptr<GameCore::Definition::Repository> m_pkDefinitions{};
    std::unique_ptr<capabilities::Manager> m_pkCapabilities{};
    std::unique_ptr<TagRepository> m_pkTags{};
    capabilities::Manager* previous_capabilities = nullptr;
    ~ContextStream();
    [[nodiscard]] bool IsLoading() const;
    void SetLoadingState(bool);
    void InitializeExistingGame();
    [[nodiscard]] Metadata MakeMetaData() const;
    [[nodiscard]] Id ReadMetaData(const Metadata&) const;
    Id Write(std::ostream&) const;
    Id Read(std::istream&);

public:
    const GameCore::Configuration::Game::Instance & GetConfiguration();
    GameCore::Configuration::Game::Instance & EditConfiguration();
    // XP2 declaration 0x27226b0
    const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x2906890
    GameCore::Game::Instance * GetGame();
    // XP2 declaration 0x290c000
    static void Construct();
    // XP2 declaration 0x290c200
    // XP2 declaration 0x290c310
    void Destruct();
    bool Initialize(Connection configuration, Connection gameplay);
    void Uninitialize();
    // XP2 declaration 0x290c5d0
    void UnRegisterAutoArchiveTypes();
    bool IsInitialized() const;
    Database::IDatabaseConnection1 * GetConfigurationDatabase();
    Database::IDatabaseConnection1 * GetGameplayDatabase();
    // XP2 declaration 0x290c940
    bool InitializeDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x290c980
    bool ValidateDatabase(Database::IDatabaseConnection1 * db) const;
    const GameCore::Definition::Repository * GetDefinitions() const;
    const GameCore::Game::Capabilities::Manager * GetCapabilities() const;
    GameCore::Game::Capabilities::Manager * EditCapabilities();
    const GameCore::Tag::Repository * GetTags() const;
    // XP2 declaration 0x290c9f0
    // DWARF: void SetConfiguration(const Data::TypedVariantMap & kSourceConfig);
    void SetConfiguration(const ::Data::TypedVariantMap & kSourceConfig);
    // XP2 declaration 0x290ca30
    // DWARF: virtual bool InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults);
    bool InitializeNewGame(const ::Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults);
    // XP2 declaration 0x290cd10
    GameCore::WorldBuilder::Manager & GetWorldBuilder();
    // XP2 declaration 0x290cd40
    bool RestoreVisualState();
    // XP2 declaration 0x290cd60
    bool InitializeVisualState();
    void StartupGame();
    // XP2 declaration 0x290cfc0
    void RegisterAutoArchiveTypes();
    void ShutdownGame();
    // XP2 declaration 0x290d510
    GameCore::Game::Instance * CreateGame();
    // XP2 declaration 0x290d590
    GameCore::Tutorial::Instance * CreateTutorial();
    // XP2 declaration 0x290d610
    GameCore::Scripting::Manager * CreateScriptingManager();
    // XP2 declaration 0x290d680
    GameCore::WorldBuilder::Manager * CreateWorldBuilderManager();
    // XP2 declaration 0x290d6f0
    GameCore::Cache::Context::Instance * CreateCacheContext();
    // XP2 declaration 0x290d880
    GameCore::Tuner::Manager & GetTuner();
    // XP2 declaration 0x2cb5190
    GameCore::Context::Achievements * EditAchievements();
    // XP2 declaration 0x2d4d8b0
    GameCore::Scripting::Manager & GetScripting();
    // XP2 declaration 0x2da4dd0
    GameCore::Tutorial::Instance * GetTutorial();

private:
    void DetachCapabilities();
};

} // namespace c6::initialization
