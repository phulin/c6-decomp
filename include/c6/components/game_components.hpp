#pragma once

#include "xp2/types.hpp"

#include "c6/capabilities/capabilities.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace c6::eras { struct GameEras; }
namespace c6 { struct ArchiveSync; class Random; struct Map; }
namespace c6::initialization { struct Initializer; struct PlayerStorage; struct Player; struct Configuration; struct Effects; struct GameState; }

namespace c6::components {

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

struct Game;
struct RuleManager;

struct UnitRules final : Component {
    static UnitRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;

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
    using c6::components::Component::InitializePostLoad;
    // XP2 declaration 0x2bf4040
    void InitializePostLoad(::xp2::NativeCall);
    using c6::components::Component::Uninitialize;
    // XP2 declaration 0x2bf4050
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2bf56c0
    void Destruct();
    // XP2 declaration 0x2bf56e0
    unsigned int GetID() const;
};

struct DistrictRules final : Component {
    static DistrictRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;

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
    using c6::components::Component::Uninitialize;
    // XP2 declaration 0x2be2cc0
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2be2d50
    void Destruct();
    // XP2 declaration 0x2be2d70
    unsigned int GetID() const;
};

struct ImprovementRules final : Component {
    static ImprovementRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;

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
    using c6::components::Component::Uninitialize;
    // XP2 declaration 0x2bea960
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2bec190
    void Destruct();
    // XP2 declaration 0x2bec1b0
    unsigned int GetID() const;
};

struct YieldRules final : Component {
    static YieldRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;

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
    using c6::components::Component::Uninitialize;
    // XP2 declaration 0x2bf5aa0
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2bf6880
    int GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2bf6ba0
    void Destruct();
    // XP2 declaration 0x2bf6bc0
    unsigned int GetID() const;
};

struct EconomicRules final : Component {
    static EconomicRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] Id GetGoldPerPlayerForEmergency(const eras::GameEras&, Id gold_per_member_per_era) const;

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
    using c6::components::Component::Uninitialize;
    // XP2 declaration 0x2be2e70
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2be36f0
    bool IsPopulationDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be3930
    int AdjustForGameSpeedInverted(int iStandardSpeedValue);
    // XP2 declaration 0x2be52f0
    int GetFavorForEmergency();
    // XP2 declaration 0x2be5300
    int GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2be5350
    int GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2be5c70
    void Destruct();
    // XP2 declaration 0x2be5c90
    unsigned int GetID() const;
};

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
    std::shared_ptr<Component> instance{};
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

struct RuleManager {
    static RuleManager& Get(Game&);
    static void Set(Game&, RuleManager* owned);
    std::vector<RuleEntry> entries;
    void Register(const char*, Factory);
    [[nodiscard]] Component* GetRules(Hash) const;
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

template<class Parent>
struct CoreComponent : Component {
    Parent* parent;
    bool active;

    // Linux XP2 RVA 0x2a653a0
    CoreComponent() : parent(nullptr), active(true) {}
    // Linux XP2 RVA 0x2a653c0
    ~CoreComponent() override = default;
};
using CorePlayerComponent = CoreComponent<initialization::Player>;

struct PlayerComponent : CorePlayerComponent {
    PlayerComponent();
    ~PlayerComponent() override;

public:
    // XP2 declaration 0x2a65390
    void Destruct();
};

struct PlayerComponents {
    PlayerComponents();
    ~PlayerComponents();
    PlayerComponents(const PlayerComponents&) = delete;
    PlayerComponents& operator=(const PlayerComponents&) = delete;
    PlayerComponents(PlayerComponents&&) noexcept = default;
    PlayerComponents& operator=(PlayerComponents&&) noexcept;
    void Clear();
    std::vector<std::unique_ptr<Component>> regular, ai;
    [[nodiscard]] Hash GetComponentCount() const;
    [[nodiscard]] Hash GetAIComponentCount() const;
    [[nodiscard]] const Component* GetComponentByIndex(Hash) const;
    [[nodiscard]] const Component* GetAIComponentByIndex(Hash) const;
    [[nodiscard]] Component* EditComponentByIndex(Hash);
    [[nodiscard]] Component* EditAIComponentByIndex(Hash);
    void AddComponent(std::unique_ptr<Component>);
    void AddAIComponent(std::unique_ptr<Component>);

public:
    // XP2 declaration 0x2b1c630
    void Destruct();
};

struct PlayerSlot;
struct PlayerManager {
    PlayerManager();
    ~PlayerManager();
    PlayerSlot* slot = nullptr;
    std::shared_ptr<initialization::PlayerStorage> storage;
    void Bind(initialization::Initializer&);
    std::array<PlayerComponents,65> roster;
    std::vector<PlayerComponentEntry> entries;
    std::vector<AIPlayerComponentEntry> ai_entries;
    Hash bonuses_index = UINT32_MAX, governors_index = UINT32_MAX, congress_index = UINT32_MAX;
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
    [[nodiscard]] const c6::Map& Geometry() const;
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

struct XP2Map final : Map {
    explicit XP2Map(Game&);
    void RegisterComponents() override;

public:
    // XP2 declaration 0x2d7b7c0
    void Destruct();
};

struct Context {
    capabilities::Manager capabilities;
    ArchiveSync* sync = nullptr;
    virtual ~Context() = default;
    virtual void RegisterComponents(Hash);
};

struct XP2Context : Context {
    void RegisterComponents(Hash) override;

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
    Game(Context&, Resolve, initialization::Configuration&, Random& map_random, initialization::Effects&);
    virtual ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Context& parent;
    Resolve resolve;
    std::function<MapFactory(std::string_view)> resolve_map;
    std::unique_ptr<initialization::GameState> state;
    std::vector<Entry> factories;
    Hash free_cities_index = UINT32_MAX, stats_index = UINT32_MAX;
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
    Hash economic_index = UINT32_MAX, economic_hash = 0;
    std::unique_ptr<RuleManager> rules = std::make_unique<RuleManager>();
    PlayerSlot players;
    std::unique_ptr<PlayerManager> base_player_manager;
    std::unique_ptr<Map> map;
    std::unique_ptr<Component> parameters, global_ai, victory, analysis, summary;

    static bool IsInstanced(const initialization::Initializer&);
    static const Game& Get(const initialization::Initializer&);
    static Game& Edit(initialization::Initializer&);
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

struct XP2Game final : Game {
    XP2Game(Context& parent, Resolve resolve) : Game(parent, std::move(resolve)) {}
    XP2Game(Context&, Resolve, initialization::Configuration&, Random& map_random, initialization::Effects&);
    PlayerManager& CreatePlayerManager() override;
    std::unique_ptr<Map> CreateMap() override;
    void RegisterComponents() override;

public:
    // XP2 declaration 0x2d787c0
    void Destruct();
};

} // namespace c6::components

namespace c6::components {

class RuleManager::Entry {
public:
    // XP2 declaration 0x2bec7e0
    Entry();
    // XP2 declaration 0x2bec810
    ~Entry();
    // XP2 declaration 0x2becb40
    Entry(RuleManager::Entry &&);
private:
    GameCore::Rules::IInstance * m_pkRule;  // 0x0
    unsigned int m_uiID;  // 0x8
    String::BasicA m_szID;  // 0x10
    GameCore::Rules::CreateRuleFunc m_kCreator;  // 0x20
};

} // namespace c6::components
