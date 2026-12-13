#pragma once

#include "c6/capabilities.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Instance
// Native base: public GameCore::Rules::Units::Shared::Instance
// Native base: public GameCore::Rules::IInstance
// Native 0x8: uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf56c0
    virtual ~UnitRules();  // virtual slot 0
    // XP2 declaration 0x2bf3fe0
    UnitRules();
    // XP2 declaration 0x2bf3fb0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bf3fd0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bf56e0
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bf4040
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bf4050
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bf4010
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bf4020
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
#endif // XP2 scaffold
};

struct DistrictRules final : Component {
    static DistrictRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;

#if 0 // XP2 scaffold
// GameCore::Rules::Districts::Instance
// Native base: public GameCore::Rules::Districts::Shared::Instance
// Native base: public GameCore::Rules::IInstance
// Native 0x8: uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2be2d50
    virtual ~DistrictRules();  // virtual slot 0
    // XP2 declaration 0x2be2c50
    DistrictRules();
    // XP2 declaration 0x2be2c20
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2be2c40
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2be2d70
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2be2cc0
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2be2c80
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2be2c90
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
#endif // XP2 scaffold
};

struct ImprovementRules final : Component {
    static ImprovementRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;

#if 0 // XP2 scaffold
// GameCore::Rules::Improvements::Instance
// Native base: public GameCore::Rules::Improvements::Shared::Instance
// Native base: public GameCore::Rules::IInstance
// Native 0x8: uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bec190
    virtual ~ImprovementRules();  // virtual slot 0
    // XP2 declaration 0x2bea8f0
    ImprovementRules();
    // XP2 declaration 0x2bea8c0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bea8e0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bec1b0
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bea960
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bea920
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bea930
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
#endif // XP2 scaffold
};

struct YieldRules final : Component {
    static YieldRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;

#if 0 // XP2 scaffold
// GameCore::Rules::Yields::Instance
// Native base: public GameCore::Rules::Yields::Shared::Instance
// Native base: public GameCore::Rules::IInstance
// Native 0x8: uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf6ba0
    virtual ~YieldRules();  // virtual slot 0
    // XP2 declaration 0x2bf5a30
    YieldRules();
    // XP2 declaration 0x2bf5a00
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bf5a20
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bf6bc0
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bf5aa0
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bf5a60
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bf5a70
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
    // XP2 declaration 0x2bf6880
    int GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield);
#endif // XP2 scaffold
};

struct EconomicRules final : Component {
    static EconomicRules* Get(const RuleManager&);
    Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] Id GetGoldPerPlayerForEmergency(const eras::GameEras&, Id gold_per_member_per_era) const;

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Instance
// Native base: public GameCore::Rules::Economic::Shared::Instance
// Native base: public GameCore::Rules::IInstance
// Native 0x8: uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2be5c70
    virtual ~EconomicRules();  // virtual slot 0
    // XP2 declaration 0x2be2e10
    EconomicRules();
    // XP2 declaration 0x2be2de0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2be2e00
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2be5c90
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2be2e70
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2be2e30
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2be2e40
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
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
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Rules::Manager
public:
    // XP2 declaration 0x2bec830
    RuleManager();
    // XP2 declaration 0x2bec250
    // XP2 declaration 0x2bec2a0
    virtual ~RuleManager();  // virtual slot 0
    // XP2 declaration 0x2bec650
    static void Create();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Player::Component::IInstance
public:
    // XP2 declaration 0x2a65390
    virtual ~PlayerComponent();  // virtual slot 0
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Player::IInstance
public:
    // XP2 declaration 0x2b1c630
    virtual ~PlayerComponents();  // virtual slot 0
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::XP2::Map::Instance
public:
    // XP2 declaration 0x2d7b7c0
    virtual ~XP2Map();  // virtual slot 0
#endif // XP2 scaffold
};

struct Context {
    capabilities::Manager capabilities;
    ArchiveSync* sync = nullptr;
    virtual ~Context() = default;
    virtual void RegisterComponents(Hash);
};

struct XP2Context : Context {
    void RegisterComponents(Hash) override;

#if 0 // XP2 scaffold
// GameCore::XP2::Context::Instance
public:
    // XP2 declaration 0x2d76b50
    virtual ~XP2Context();  // virtual slot 0
    // XP2 declaration 0x2d769b0
    XP2Context();
    // XP2 declaration 0x2d76ad0
    virtual Types::GUID GetDLLGUID() const;  // virtual slot 17
    // XP2 declaration 0x2d76ae0
    virtual const char * GetDLLVersion() const;  // virtual slot 18
    // XP2 declaration 0x2d76af0
    virtual void GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const;  // virtual slot 19
protected:
    // XP2 declaration 0x2d769d0
    virtual GameCore::Game::Instance * CreateGame();  // virtual slot 20
    // XP2 declaration 0x2d76a50
    virtual GameCore::Cache::Context::Instance * CreateCacheContext();  // virtual slot 24
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::XP2::Game::Instance
public:
    // XP2 declaration 0x2d787c0
    virtual ~XP2Game();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::components

#if 0 // XP2 scaffold
// GameCore::Rules::Manager::Entry
namespace GameCore::Rules {
struct Manager::Entry {
public:
    // XP2 declaration 0x2bec810
    ~Entry();
    // XP2 declaration 0x2becb40
    Entry(GameCore::Rules::Manager::Entry &&);
    GameCore::Rules::IInstance * m_pkRule;  // offset 0x0
    uint m_uiID;  // offset 0x8
    String::BasicA m_szID;  // offset 0x10
    GameCore::Rules::CreateRuleFunc m_kCreator;  // offset 0x20
    // XP2 declaration 0x2bec7e0
    Entry();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Shared::Instance
namespace GameCore::Rules::Economic::Shared {
class Instance {
public:
    // XP2 declaration 0x26ad940
    static uint GetUnitCostGroup(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x26ad9e0
    static uint GetBuildingCostGroup(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x26ada80
    static uint GetDistrictCostGroup(GameCore::DistrictTypes eDistrict);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Shared::Instance
namespace GameCore::Rules::Units::Shared {
class Instance {
public:
    // XP2 declaration 0x26ae910
    Instance();
};
}
#endif // XP2 scaffold
