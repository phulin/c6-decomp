#pragma once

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
namespace c6 { class Random; }
namespace c6::initialization { struct Player; struct Configuration; struct Effects; struct GameState; }

namespace c6::components {

using Id = std::int32_t;
using Hash = std::uint32_t;

// A binding owns the state it needs or delegates to a longer-lived manager.
struct Component {
    virtual ~Component() = default;
    virtual void Initialize() {}
    virtual void InitializePlayer(Id) { Initialize(); }
    virtual void ResetPlayer() {}
    virtual void InitializeNewGame() {}
    virtual void InitializePostLoad() {}
    virtual void Uninitialize() {}
};

struct UnitRules final : Component {
    Hash last_read_version = 0;
    void Initialize() override;
};

struct DistrictRules final : Component {
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
};

struct ImprovementRules final : Component {
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
};

struct YieldRules final : Component {
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
};

struct EconomicRules final : Component {
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] Id GetGoldPerPlayerForEmergency(const eras::GameEras&, Id gold_per_member_per_era) const;
};

using Factory = std::function<std::unique_ptr<Component>()>;
enum class Group { game, rule, map, player, player_ai, service };
using Resolve = std::function<Factory(Group, std::string_view)>;

struct Entry {
    Hash hash;
    std::string name;
    Factory create;
    std::unique_ptr<Component> instance{};
};

struct RuleManager {
    std::vector<Entry> entries;
    void Register(const char*, Factory);
    [[nodiscard]] Component* GetRules(Hash) const;
    void CreateRules();
    void InitializeRules();
    void InitializePostLoad();
    void UninitializeRules();
    void Initialize();
    void Uninitialize();
};

struct CorePlayerComponent : Component {
    CorePlayerComponent();
    ~CorePlayerComponent() override;
    initialization::Player* parent;
    bool active;
};

struct PlayerComponent : CorePlayerComponent {
    PlayerComponent();
    ~PlayerComponent() override;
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
};

struct PlayerManager {
    PlayerManager();
    ~PlayerManager();
    std::array<PlayerComponents,65> roster;
    std::vector<Entry> entries, ai_entries;
    Hash bonuses_index = UINT32_MAX;
    Hash allocated = 0; // Ordinary players only.
    Id RegisterComponent(const char*, Factory);
    Id RegisterAIComponent(const char*, Factory);
    void CreateComponents();
};

// The original singleton belongs to one game here. Installing a different
// manager releases the old one. Passing the current pointer leaves it alive.
struct PlayerSlot {
    std::unique_ptr<PlayerManager> current;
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
    explicit Map(Game&);
    virtual ~Map();
    void RegisterBaseComponents();
    using Reader = std::function<void(Map&, std::istream&)>;
    using Writer = std::function<void(const Map&, std::ostream&)>;
    void ReadComponents(std::istream&, const Reader&);
    void WriteComponents(std::ostream&, const Writer&) const;
    Game& parent;
    std::vector<Entry> entries;
    Id RegisterComponent(const char*, MapFactory);
    Hash live_count = 0;
    [[nodiscard]] Hash GetComponentCount() const;
    [[nodiscard]] Component* EditComponentByIndex(Hash);
    virtual void RegisterComponents();
    void CreateComponents();
};

struct XP2Map final : Map {
    explicit XP2Map(Game&);
    void RegisterComponents() override;
};

struct Context {
    virtual ~Context() = default;
    virtual void RegisterComponents(Hash);
};

struct XP2Context : Context {
    void RegisterComponents(Hash) override;
};

struct GameComponents {
    GameComponents();
    ~GameComponents();
    std::vector<Entry> live;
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
    Hash barbarian_index = UINT32_MAX, barbarian_hash = 0;
    Hash unit_manager_index = UINT32_MAX, unit_manager_hash = 0;
    Hash great_people_index = UINT32_MAX, great_people_hash = 0;
    Hash climate_index = UINT32_MAX, climate_hash = 0;
    Hash events_index = UINT32_MAX, events_hash = 0;
    Hash techs_index = UINT32_MAX, techs_hash = 0;
    Hash relations_index = UINT32_MAX, relations_hash = 0;
    Hash history_index = UINT32_MAX, history_hash = 0;
    Hash society_index = UINT32_MAX, society_hash = 0;
    Hash trade_index = UINT32_MAX, trade_hash = 0;
    Hash religion_index = UINT32_MAX, religion_hash = 0;
    Hash quests_index = UINT32_MAX, quests_hash = 0;
    Hash eras_index = UINT32_MAX, eras_hash = 0;
    Hash emergency_index = UINT32_MAX, emergency_hash = 0;
    Hash congress_index = UINT32_MAX, congress_hash = 0;
    Hash heroes_index = UINT32_MAX, heroes_hash = 0;
    Hash economic_index = UINT32_MAX, economic_hash = 0;
    RuleManager rules;
    PlayerSlot players;
    std::unique_ptr<PlayerManager> base_player_manager;
    std::unique_ptr<Map> map;
    std::unique_ptr<Component> parameters, global_ai, victory, analysis, summary;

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
};

} // namespace c6::components
