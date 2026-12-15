#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Capabilities/Manager.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Simulation::PlotYield { struct PlotInput; }
namespace GameCore::Game { struct Eras; }
namespace Simulation { struct ArchiveSync; }
namespace GameCore { class Random; }
namespace GameCore::Map { struct IInstance; }
namespace Simulation::Initialization { struct Initializer; struct PlayerStorage; }
namespace GameCore::Player { struct Instance; }
namespace GameCore::Configuration::Game { struct Instance; }
namespace Simulation::Initialization { struct Effects; struct GameState; }

namespace GameCore::Rules { struct Manager; }

namespace Simulation::Components {

using Id = std::int32_t;
using Hash = std::uint32_t;

// A binding owns the state it needs or delegates to a longer-lived manager.
struct Component {
    virtual ~Component() = default;
    // Linux XP2 RVA 0x2976d70
    virtual void DoTurn() {}
    // Linux XP2 RVA 0x2976d80
    virtual void Update() {}
    virtual void Initialize() {}
    virtual void InitializePlayer(Id) { Initialize(); }
    virtual void ResetPlayer() {}
    // Linux XP2 RVA 0x2976db0
    virtual void InitializeNewGame() {}
    virtual void InitializePostLoad() {}
    virtual void Uninitialize() {}
};

template<class T>
struct RuleService final : Component {
    std::unique_ptr<T> rule = std::make_unique<T>();
    void Initialize() override { rule->Initialize(); }
    void InitializePostLoad() override { rule->InitializePostLoad(); }
    void Uninitialize() override { if (rule) rule->Uninitialize(rule); }
};

// Each game owns its own singleton slots. Copies of an entry share the slot,
// so releasing a rule clears all views even if registration moved the entry.
struct RuleSlot {
    std::unique_ptr<Component> instance;
};

struct Rule : Component {
protected:
    void ReleaseInstance() {
        if (auto slot = owner.lock()) slot->instance.reset();
    }

private:
    friend struct GameCore::Rules::Manager;
    std::weak_ptr<RuleSlot> owner;
};

struct Game;
}

namespace GameCore::Rules::Units {

struct Instance final : Simulation::Components::Rule {
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;

public:
    // XP2 declaration 0x2bf3fb0
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf3fd0
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf3fe0
    static void Construct();
    // XP2 declaration 0x2bf4010
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf4020
    void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bf56c0
    void Destruct();
    // XP2 declaration 0x2bf56e0
    unsigned int GetID() const;
};

} // namespace GameCore::Rules::Units

namespace GameCore::Rules::Districts {

struct Instance final : Simulation::Components::Rule {
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;

public:
    // XP2 declaration 0x2be2c20
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2c40
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2c50
    static void Construct();
    // XP2 declaration 0x2be2c80
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be2c90
    void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be2d50
    void Destruct();
    // XP2 declaration 0x2be2d70
    unsigned int GetID() const;
};

} // namespace GameCore::Rules::Districts

namespace GameCore::Rules::Improvements {

struct Instance final : Simulation::Components::Rule {
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;

public:
    // XP2 declaration 0x2bea8c0
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bea8e0
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bea8f0
    static void Construct();
    // XP2 declaration 0x2bea920
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bea930
    void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bec190
    void Destruct();
    // XP2 declaration 0x2bec1b0
    unsigned int GetID() const;
};

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules::Yields {

struct Instance final : Simulation::Components::Rule {
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;

public:
    // XP2 declaration 0x2bf5a00
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf5a20
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf5a30
    static void Construct();
    // XP2 declaration 0x2bf5a60
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf5a70
    void Write(Serialization::OStream & stream);
    [[nodiscard]] Simulation::Components::Id GetAdjacencyYield(const GameCore::Map::Instance&, Simulation::PlotYield::PlotInput,
        Simulation::Components::Id player, Simulation::Components::Hash city, Simulation::Components::Id district, Simulation::Components::Id yield);
    // XP2 declaration 0x2bf6ba0
    void Destruct();
    // XP2 declaration 0x2bf6bc0
    unsigned int GetID() const;
};

} // namespace GameCore::Rules::Yields

namespace GameCore::Rules::Economic {

struct Instance final : Simulation::Components::Rule {
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    [[nodiscard]] Simulation::Components::Id GetGoldPerPlayerForEmergency(const GameCore::Game::Eras&, Simulation::Components::Id gold_per_member_per_era) const;

public:
    // XP2 declaration 0x2be2de0
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2e00
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2e10
    static void Construct();
    // XP2 declaration 0x2be2e30
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be2e40
    void Write(Serialization::OStream & stream);
    [[nodiscard]] int GetHappinessInEra(GameCore::ResourceTypes resource, GameCore::EraTypes era);
    bool IsPopulationDistrict(GameCore::DistrictTypes eDistrict);
    int AdjustForGameSpeedInverted(int iStandardSpeedValue);
    int GetFavorForEmergency();
    int GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer);
    int GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2be5c70
    void Destruct();
    // XP2 declaration 0x2be5c90
    unsigned int GetID() const;
};

} // namespace GameCore::Rules::Economic

namespace Simulation::Components {

using Factory = std::function<std::unique_ptr<Component>()>;
enum class Group { game, rule, map, player, player_ai, service };
using Resolve = std::function<Factory(Group, std::string_view)>;

// The three factory tables copy the identifier and callable, independently of
// the arrays that own the objects produced by those factories.
struct Entry {
    Hash hash;
    std::string name;
    Factory create;

    Entry(Hash hash, std::string name, Factory create)
        : hash(hash), name(std::move(name)), create(std::move(create)) {}
    // Linux XP2 RVA 0x26950f0
    Entry(const Entry&) = default;
    Entry(Entry&&) noexcept = default;
};

struct PlayerComponentEntry : Entry {
    using Entry::Entry;
    // Linux XP2 RVA 0x2b549a0
    PlayerComponentEntry(const PlayerComponentEntry&) = default;
    PlayerComponentEntry(PlayerComponentEntry&&) noexcept = default;
};

struct AIPlayerComponentEntry : Entry {
    using Entry::Entry;
    // Linux XP2 RVA 0x2b54e60
    AIPlayerComponentEntry(const AIPlayerComponentEntry&) = default;
    AIPlayerComponentEntry(AIPlayerComponentEntry&&) noexcept = default;
};

struct RuleEntry : Entry {
    using Entry::Entry;
    std::shared_ptr<RuleSlot> slot;
    [[nodiscard]] Component* GetInstance() const { return slot ? slot->instance.get() : nullptr; }
    // Linux XP2 RVA 0x2becd80
    RuleEntry(const RuleEntry&) = default;
    RuleEntry(RuleEntry&&) noexcept = default;
};

struct LiveEntry {
    Hash hash;
    std::string name;
    Factory create;
    std::unique_ptr<Component> instance{};
};

}

namespace GameCore::Rules {

struct Manager {
    static Manager& Get(Simulation::Components::Game&);
    static void Set(Simulation::Components::Game&, Manager* owned);
    std::vector<Simulation::Components::RuleEntry> entries;
    void Register(const char*, Simulation::Components::Factory);
    [[nodiscard]] Simulation::Components::Component* GetRules(Simulation::Components::Hash) const;
    void CreateRules();
    void InitializeRules();
    void InitializePostLoad();
    void UninitializeRules();
    void Initialize();
    void Uninitialize();

public:
    class Entry;
    // XP2 declaration 0x2bec250
    // XP2 declaration 0x2bec2a0
    void Destruct();
    // XP2 declaration 0x2bec650
    static void Create();
    // XP2 declaration 0x2bec830
    static void Construct();
};

} // namespace GameCore::Rules

namespace Simulation::Components {

template<class Parent>
struct CoreComponent : Component {
    Parent* parent;
    bool active;

    // Linux XP2 RVA 0x2a653a0
    CoreComponent() : parent(nullptr), active(true) {}
    // Linux XP2 RVA 0x2a653c0
    ~CoreComponent() override = default;
};
struct PlayerManager;
using CorePlayerComponent = CoreComponent<GameCore::Player::Instance>;

}

namespace GameCore::Player::Component {

struct IInstance : Simulation::Components::CorePlayerComponent {
    IInstance();
    ~IInstance() override;

public:
    // XP2 declaration 0x2a65390
    void Destruct();
};

} // namespace GameCore::Player::Component

namespace GameCore::Player {

struct IInstance {
    IInstance();
    ~IInstance();
    // XP2 component indices are scoped to a game in the simulator.
    const Simulation::Components::PlayerManager* registry = nullptr;
    IInstance(const IInstance&) = delete;
    IInstance& operator=(const IInstance&) = delete;
    IInstance(IInstance&&) noexcept = default;
    IInstance& operator=(IInstance&&) noexcept;
    void Clear();
    std::vector<std::unique_ptr<Simulation::Components::Component>> regular, ai;
    [[nodiscard]] Simulation::Components::Hash GetComponentCount() const;
    [[nodiscard]] Simulation::Components::Hash GetAIComponentCount() const;
    [[nodiscard]] const Simulation::Components::Component* GetComponentByIndex(Simulation::Components::Hash) const;
    [[nodiscard]] const Simulation::Components::Component* GetAIComponentByIndex(Simulation::Components::Hash) const;
    [[nodiscard]] Simulation::Components::Component* EditComponentByIndex(Simulation::Components::Hash);
    [[nodiscard]] Simulation::Components::Component* EditAIComponentByIndex(Simulation::Components::Hash);
    void AddComponent(std::unique_ptr<Simulation::Components::Component>);
    void AddAIComponent(std::unique_ptr<Simulation::Components::Component>);

public:
    // XP2 declaration 0x2b1c630
    void Destruct();
};

} // namespace GameCore::Player

namespace Simulation::Components {

struct PlayerSlot;
struct PlayerManager {
    PlayerManager();
    ~PlayerManager();
    PlayerSlot* slot = nullptr;
    std::shared_ptr<Initialization::PlayerStorage> storage;
    void Bind(Initialization::Initializer&);
    std::array<GameCore::Player::IInstance,65> roster;
    std::vector<PlayerComponentEntry> entries;
    std::vector<AIPlayerComponentEntry> ai_entries;
    Hash bonuses_index = UINT32_MAX, governors_index = UINT32_MAX, congress_index = UINT32_MAX;
    Hash ai_governors_index = 0; // XP2 registers this as the first player AI component.
    Hash allocated = 0; // Ordinary players only.
    Id RegisterComponent(const char*, Factory);
    Id RegisterAIComponent(const char*, Factory);
    void CreateComponents();
};

// The original singleton belongs to one game here. Installing a different
// manager releases the old one. Passing the current pointer leaves it alive.
struct PlayerSlot {
    ~PlayerSlot();
    PlayerSlot() = default;
    PlayerSlot(const PlayerSlot&) = delete;
    PlayerSlot& operator=(const PlayerSlot&) = delete;
private:
    friend struct PlayerManager;
    PlayerManager* current = nullptr;
public:
    [[nodiscard]] bool HasInstance() const noexcept;
    void SetInstance(PlayerManager* owned);
    [[nodiscard]] PlayerManager* GetInstance() const;
    [[nodiscard]] const PlayerManager* Get() const;
    [[nodiscard]] PlayerManager* EditInstance();
    [[nodiscard]] PlayerManager* Edit();
};

struct Game;
struct Map;
using MapFactory = std::function<std::unique_ptr<Component>(Map&)>;

struct Map {
    struct ComponentEntry {
        Hash hash;
        std::string name;
        MapFactory create;
        std::unique_ptr<Component> instance{};

        ComponentEntry(Hash id, std::string key, MapFactory factory,
                       std::unique_ptr<Component> live = {})
            : hash(id), name(std::move(key)), create(std::move(factory)), instance(std::move(live)) {}
        // The factory table is copied independently of the live components.
        // Linux XP2 RVA 0x2a46850
        ComponentEntry(const ComponentEntry& other)
            : hash(other.hash), name(other.name), create(other.create) {}
        ComponentEntry(ComponentEntry&&) noexcept = default;
        ComponentEntry& operator=(ComponentEntry&&) noexcept = default;
    };

    explicit Map(Game&);
    [[nodiscard]] const GameCore::Map::IInstance& Geometry() const;
    virtual ~Map();
    void RegisterBaseComponents();
    using Reader = std::function<void(Map&, std::istream&)>;
    using Writer = std::function<void(const Map&, std::ostream&)>;
    void ReadComponents(std::istream&, const Reader&);
    void WriteComponents(std::ostream&, const Writer&) const;
    Game& parent;
    Hash route_index = UINT32_MAX;
    std::vector<ComponentEntry> entries;
    Id RegisterComponent(const char*, MapFactory);
    Hash feature_index = UINT32_MAX;
    Hash river_index = UINT32_MAX;
    Hash live_count = 0;
    [[nodiscard]] const Component* GetComponentByIndex(Hash) const;
    [[nodiscard]] Hash GetComponentCount() const;
    [[nodiscard]] Component* EditComponentByIndex(Hash);
    virtual void RegisterComponents();
    void CreateComponents();
};

}

namespace GameCore::XP2::Map {

struct Instance final : Simulation::Components::Map {
    explicit Instance(Simulation::Components::Game&);
    void RegisterComponents() override;

public:
    // XP2 declaration 0x2d7b7c0
    void Destruct();
};

} // namespace GameCore::XP2::Map

namespace Simulation::Components {

struct Context {
    GameCore::Game::Capabilities::Manager capabilities;
    ArchiveSync* sync = nullptr;
    virtual ~Context() = default;
    virtual void RegisterComponents(Hash);
};

}

namespace GameCore::XP2::Context {

struct Instance : Simulation::Components::Context {
    void RegisterComponents(Simulation::Components::Hash) override;

public:
    // XP2 declaration 0x2d769b0
    static void Construct();
    // XP2 declaration 0x2d769d0
    GameCore::Game::Instance * CreateGame();
    // XP2 declaration 0x2d76a50
    GameCore::Cache::Context::Instance * CreateCacheContext();
    // XP2 declaration 0x2d76ad0
    ::Types::GUID GetDLLGUID() const;
    // XP2 declaration 0x2d76ae0
    const char * GetDLLVersion() const;
    // XP2 declaration 0x2d76af0
    void GetSerializationVersion(unsigned int * puiMajor, unsigned int * puiMinor, const char ** ppszExtended) const;
    // XP2 declaration 0x2d76b50
    void Destruct();
};

} // namespace GameCore::XP2::Context

namespace Simulation::Components {

// Map registers factories before their instances exist. Only the live prefix is addressable.
template<class Entry>
struct CoreComponentContainer {
    static Component* At(const std::vector<Entry>& entries, Hash count, Hash index) {
        return index < count ? entries[index].instance.get() : nullptr;
    }
    static const Component* Find(const std::vector<Entry>& entries, const char* name) {
        if (name)
            for (const auto& entry : entries)
                if (std::string_view(entry.name.c_str()) == name) return entry.instance.get();
        return nullptr;
    }
    static void Add(std::vector<Entry>& entries, std::unique_ptr<Component> instance,
                    const char* name, Hash hash) {
        const auto text = std::string_view{name ? name : "Unknown"}.substr(0, 255);
        entries.push_back({hash, std::string(text), {}, std::move(instance)});
    }
    static void Clear(std::vector<Entry>& entries) {
        while (!entries.empty()) entries.pop_back();
    }
};

struct GameComponents {
    GameComponents();
    ~GameComponents();
    std::vector<LiveEntry> live;
    void AddComponent(std::unique_ptr<Component>, const char* name);
    [[nodiscard]] const Component* GetComponentByName(const char* name) const;
};

struct Game : GameComponents {
    // The two-argument form supports registries with externally managed gameplay.
    Game(Context&, Resolve);
    Game(Context&, Resolve, GameCore::Configuration::Game::Instance&, GameCore::Random& map_random, Initialization::Effects&);
    virtual ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Context& parent;
    Resolve resolve;
    std::function<MapFactory(std::string_view)> resolve_map;
    std::unique_ptr<Initialization::GameState> state;
    std::vector<Entry> factories;
    Hash free_cities_index = UINT32_MAX, free_cities_hash = 0;
    Hash stats_index = UINT32_MAX;
    Hash barbarian_index = UINT32_MAX, barbarian_hash = 0;
    Hash pairing_index = UINT32_MAX, unit_upgrade_index = UINT32_MAX;
    Hash unit_commands_index = UINT32_MAX, unit_operations_index = UINT32_MAX;
    Hash unit_manager_index = UINT32_MAX, unit_manager_hash = 0;
    Hash archaeology_index = UINT32_MAX, archaeology_hash = 0;
    Hash great_people_index = UINT32_MAX, great_people_hash = 0;
    Hash climate_index = UINT32_MAX, climate_hash = 0;
    Hash events_index = UINT32_MAX, events_hash = 0;
    Hash culture_index = UINT32_MAX, culture_hash = 0;
    Hash boost_index = UINT32_MAX, boost_hash = 0;
    Hash techs_index = UINT32_MAX, techs_hash = 0;
    Hash relations_index = UINT32_MAX, relations_hash = 0;
    Hash history_index = UINT32_MAX, history_hash = 0;
    Hash city_operations_index = UINT32_MAX, city_operations_hash = 0;
    Hash notifications_index = UINT32_MAX, notifications_hash = 0;
    Hash city_commands_index = UINT32_MAX, city_commands_hash = 0;
    Hash fallout_index = UINT32_MAX, fallout_hash = 0;
    Hash society_index = UINT32_MAX, society_hash = 0;
    Hash trade_index = UINT32_MAX, trade_hash = 0;
    Hash religion_index = UINT32_MAX, religion_hash = 0;
    Hash quests_index = UINT32_MAX, quests_hash = 0;
    Hash eras_index = UINT32_MAX, eras_hash = 0;
    Hash emergency_index = UINT32_MAX, emergency_hash = 0;
    Hash congress_index = UINT32_MAX, congress_hash = 0;
    Hash heroes_index = UINT32_MAX, heroes_hash = 0;
    Hash behavior_tree_factory_index = UINT32_MAX;
    Hash economic_index = UINT32_MAX, economic_hash = 0;
    std::unique_ptr<GameCore::Rules::Manager> rules = std::make_unique<GameCore::Rules::Manager>();
    PlayerSlot players;
    std::unique_ptr<PlayerManager> base_player_manager;
    std::unique_ptr<Map> map;
    std::unique_ptr<Component> parameters, global_ai, victory, analysis, summary;

    Hash name_manager_index = UINT32_MAX, name_manager_hash = 0;

    static bool IsInstanced(const Initialization::Initializer&);
    static const Game& Get(const Initialization::Initializer&);
    static Game& Edit(Initialization::Initializer&);
    [[nodiscard]] Component& EditAnalysisManager();
    [[nodiscard]] Context& EditParent();
    [[nodiscard]] const Context& GetParent() const;
    Id RegisterComponent(const char*, Factory);
    virtual void RegisterComponents();
    virtual PlayerManager& CreatePlayerManager();
    [[nodiscard]] PlayerManager* ActiveManager() const;
    virtual std::unique_ptr<Map> CreateMap();
    void CreateComponents();
    [[nodiscard]] Hash GetComponentCount() const;
    [[nodiscard]] const Component* GetComponentByIndex(Hash) const;
    [[nodiscard]] Component* EditComponentByIndex(Hash);
    void UninitializeComponents();
};

}

namespace GameCore::XP2::Game {

struct Instance final : Simulation::Components::Game {
    Instance(Simulation::Components::Context& parent, Simulation::Components::Resolve resolve) : Simulation::Components::Game(parent, std::move(resolve)) {}
    Instance(Simulation::Components::Context&, Simulation::Components::Resolve, GameCore::Configuration::Game::Instance&, GameCore::Random& map_random, Simulation::Initialization::Effects&);
    Simulation::Components::PlayerManager& CreatePlayerManager() override;
    std::unique_ptr<Simulation::Components::Map> CreateMap() override;
    void RegisterComponents() override;

public:
    // XP2 declaration 0x2d787c0
    void Destruct();
};

} // namespace GameCore::XP2::Game

namespace GameCore::Rules {

class Manager::Entry {
public:
    // XP2 declaration 0x2bec7e0
    Entry();
    // XP2 declaration 0x2bec810
    ~Entry();
    // XP2 declaration 0x2becb40
    Entry(Manager::Entry &&);
private:
    GameCore::Rules::IInstance * m_pkRule;  // 0x0
    unsigned int m_uiID;  // 0x8
    String::BasicA m_szID;  // 0x10
    GameCore::Rules::CreateRuleFunc m_kCreator;  // 0x20
};

} // namespace GameCore::Rules
