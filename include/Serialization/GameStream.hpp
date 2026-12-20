#pragma once

#include "GameCore/Tuner/Manager.hpp"
#include "XP2/Types.hpp"
#include "FAutoArchive.hpp"
#include <map>
#include "Simulation/PlotYield/Types.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "Simulation/Components/Context.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/Repository.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Diplomacy::Deal { class Manager; }
namespace Simulation::Movement { struct Unit; }
namespace GameCore::Cache::Player { struct Manager; }
namespace Simulation::Elimination { struct World; }
namespace Simulation::Map { struct Stream; }
namespace Simulation::Modifiers::Events { struct ObjectStream; }
namespace Simulation::Messages { struct PauseState; }
namespace Simulation { class TurnEffects; }

namespace Simulation::Initialization {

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
    uninitialize_rules, clear_keyed_parameters, outgoing_visibility,
    plot_yields, valid_domains, district_domains, yield_monitor, techs, culture,
    heroes, analysis, rules, barbarians, global_ai, startup_scripts,
    startup_achievements, startup_summary
};

void UninitializeAutoplay(GameCore::Game::Autoplay::Manager&);
void UninitializeProcessor(GameCore::Phase::Processor&);

struct RuleStream {
    Hash placement_version = 0; // Used when placement rules are not registered.
    std::function<void(Hash, std::istream&)> read_legacy_rule{};
    static void WritePlacement(std::ostream&);
    static void ReadPlacement(std::istream&, Hash& version);
    void Write(std::ostream&) const;
    void Read(std::istream&, Components::Game*);
};

struct PlayerManagerStream;

struct GameStream {
    Initializer& game;
    TurnEffects& turns;
    Messages::PauseState& pause;
    GameCore::Diplomacy::Deal::Manager& deals; // Initialize via Step::deals, just as on a new game.
    const PlayerManagerStream* players = nullptr;
    std::function<void(GameRecord, std::ostream&)> write{};
    std::function<void(GameRecord, std::istream&)> read{};
    std::function<void(RestoreStep)> run{};
    // External GlobalAi query. A missing leader triggers cleanup, never a choice.
    std::function<Id(const GameCore::Player::Instance&)> leader_type{};
    Elimination::World* elimination = nullptr;
    RuleStream rules{};

    // A live map borrows its ordered type catalogs for both directions.
    const Map::Stream* map_stream = nullptr;
    const Modifiers::Events::ObjectStream* object_stream = nullptr;

    // Supplied by the host after binding the live roster. Unit sync fields
    // differ from the versioned player save record.
    std::function<void(Serialization::IStream&, GameCore::Unit::Instance&, Movement::Unit&)> load_unit{};
    GameCore::Cache::Player::Manager* cached_players = nullptr;

    void Uninitialize();
    void Reset();
};

std::ostream& operator<<(std::ostream&, const GameStream&);
std::istream& operator>>(std::istream&, GameStream&);

struct IndexSerializer {
    Id version = 1;
    Id yield_count = 0;
    PlotYield::YieldTypes yield_types{};
    void Initialize(GameCore::AI::ValueManager&);
    void Initialize();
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
        bool operator()(GameCore::Player::ComponentID a, GameCore::Player::ComponentID b) const;
    };
    std::map<GameCore::Player::ComponentID, Hash, ComponentOrder> pillaged_districts;
    std::vector<Id> plague_doctors;
    bool comet_strike = false;
    Id cities_lost_in_dark_age = 0, tech_boosts_past_era = 0;

    std::istream& ReadTutorial(std::istream&);
    std::ostream& WriteTutorial(std::ostream&) const;
    std::istream& ReadAchievements(std::istream&);
    std::ostream& WriteAchievements(std::ostream&) const;
};

}

namespace GameCore::Context {

struct Instance : Simulation::Components::Context {
    explicit Instance(Simulation::Initialization::GameStream&);
    [[nodiscard]] Simulation::Initialization::GameStream& GetStream() const;
    Simulation::Initialization::IndexSerializer indices{};
    bool scripting = true, achievements = true;
    bool loading = false;
    Simulation::Initialization::ContextTrailers trailers{};
    using Connection = std::unique_ptr<Database::IDatabaseConnection1>;
    bool m_Initialized = false;
    Connection m_pConfigurationDatabase{}, m_pGameplayDatabase{};
    std::unique_ptr<GameCore::Definition::Repository> m_pkDefinitions{};
    std::unique_ptr<GameCore::Tag::Repository> m_pkTags{};
    GameCore::Game::Capabilities::Manager* previous_capabilities = nullptr;
    ~Instance() override;
    [[nodiscard]] bool IsLoading() const;
    void SetLoadingState(bool);
    void InitializeExistingGame();
    [[nodiscard]] Simulation::Initialization::Metadata MakeMetaData() const;
    [[nodiscard]] Simulation::Initialization::Id ReadMetaData(const Simulation::Initialization::Metadata&) const;
    Simulation::Initialization::Id Write(std::ostream&) const;
    Simulation::Initialization::Id Read(std::istream&);

public:
    const GameCore::Configuration::Game::Instance & GetConfiguration();
    GameCore::Configuration::Game::Instance & EditConfiguration();
    const GameCore::Game::Instance * GetGame() const;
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
    bool InitializeDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x290c980
    bool ValidateDatabase(Database::IDatabaseConnection1 * db) const;
    const GameCore::Definition::Repository * GetDefinitions() const;
    const GameCore::Game::Capabilities::Manager * GetCapabilities() const;
    GameCore::Game::Capabilities::Manager * EditCapabilities();
    const GameCore::Tag::Repository * GetTags() const;
    void SetConfiguration(const ::Data::TypedVariantMap & kSourceConfig);
    virtual bool InitializeNewGame(const ::Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults);
    // XP2 declaration 0x290cd10
    GameCore::WorldBuilder::Manager & GetWorldBuilder();
    // XP2 declaration 0x290cd40
    bool RestoreVisualState();
    // XP2 declaration 0x290cd60
    bool InitializeVisualState();
    void LoadCatalogs();
    virtual void StartupGame();
    // XP2 declaration 0x290cfc0
    void RegisterAutoArchiveTypes();
    struct ArchiveFactory {
        FAutoArchive* (*create)(FAutoArchiveHeader&, Serialization::IStream&);
        bool (*destroy)(FAutoArchiveHeader&);
    };
    std::map<std::string, ArchiveFactory> archiveFactories;
    virtual void ShutdownGame();
    virtual GameCore::Game::Instance * CreateGame();
    // XP2 declaration 0x290d590
    virtual GameCore::Tutorial::Instance * CreateTutorial();
    virtual GameCore::Scripting::Manager* CreateScriptingManager();
    // XP2 declaration 0x290d680
    virtual GameCore::WorldBuilder::Manager * CreateWorldBuilderManager();
    // XP2 declaration 0x290d6f0
    GameCore::Cache::Context::Instance * CreateCacheContext();
    // XP2 declaration 0x290d880
    GameCore::Tuner::Manager & GetTuner();
    // XP2 declaration 0x2cb5190
    GameCore::Context::Achievements * EditAchievements();
    GameCore::Scripting::Manager & GetScripting();
    // XP2 declaration 0x2da4dd0
    GameCore::Tutorial::Instance * GetTutorial();

protected:
    Instance();

private:
    Simulation::Initialization::GameStream* host = nullptr;
    std::unique_ptr<GameCore::Game::Instance> m_pkGame;
    std::unique_ptr<GameCore::Tutorial::Instance> m_pkTutorial;
    GameCore::Tuner::Manager m_kTuner;
    std::unique_ptr<GameCore::Scripting::Manager> m_pkScriptingManager;
    std::unique_ptr<GameCore::WorldBuilder::Manager> m_pkWorldBuilder;
    void ReleaseManagers();
    mutable std::optional<Simulation::Initialization::GameStream> game_stream;
    void ReleaseGame(bool release_rules_first);
    void DetachCapabilities();
};

} // namespace GameCore::Context
