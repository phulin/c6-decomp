#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Districts/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/Rules/Improvements/Shared/Instance.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Rules/Yields/Shared/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Simulation::Builder { struct Planting; }
namespace Simulation::DistrictConstruction { struct World; }
namespace Simulation::SkipTurn { struct Effects; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::Map::Improvement { struct Yields; }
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

struct Game;

// Supply the live worlds before registering built-in rules. They outlive the manager.
struct RuleWorld {
    const Builder::Planting* planting = nullptr;
    const DistrictConstruction::World* sites = nullptr;
    GameCore::Unit::Manager* units = nullptr;
    SkipTurn::Effects* reports = nullptr;
    const GameCore::Map::Improvement::Yields* plots = nullptr;
};
}

namespace GameCore::Rules::Units {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf4010
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf4020
    void Write(Serialization::OStream & stream);
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Units

namespace GameCore::Rules::Districts {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2c80
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be2c90
    void Write(Serialization::OStream & stream);
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Districts

namespace GameCore::Rules::Improvements {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bea920
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bea930
    void Write(Serialization::OStream & stream);
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules::Yields {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf5a60
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf5a70
    void Write(Serialization::OStream & stream);
    [[nodiscard]] Simulation::Components::Id GetAdjacencyYield(const GameCore::Map::Instance&, Simulation::PlotYield::PlotInput,
        Simulation::Components::Id player, Simulation::Components::Hash city, Simulation::Components::Id district, Simulation::Components::Id yield);
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Yields

namespace GameCore::Rules::Economic {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    [[nodiscard]] Simulation::Components::Id GetGoldPerPlayerForEmergency(const GameCore::Game::Eras&, Simulation::Components::Id gold_per_member_per_era) const;

    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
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
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Economic

namespace Simulation::Components {

using Factory = std::function<std::unique_ptr<Component>()>;
enum class Group { game, rule, player, player_ai, service };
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

}

namespace GameCore::Rules {

struct Manager {
    using Creator = std::function<Simulation::Components::Component*(
        const std::shared_ptr<Simulation::Components::RuleSlot>&)>;

    struct Entry {
        std::shared_ptr<Simulation::Components::RuleSlot> slot;
        Simulation::Components::Hash hash = 0;
        std::string name;
        Creator create;

        // Linux XP2 RVA 0x2bec7e0
        Entry() = default;
        // Linux XP2 RVA 0x2bec810
        ~Entry() = default;
        // Linux XP2 RVA 0x2becd80
        Entry(const Entry&) = default;
        // Linux XP2 RVA 0x2becb40
        Entry(Entry&&) noexcept = default;

        [[nodiscard]] Simulation::Components::Component* GetInstance() const {
            return slot ? slot->instance.get() : nullptr;
        }
    };

    // Linux XP2 RVA 0x2bec830
    Manager() = default;
    virtual ~Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    static void Create(Simulation::Components::Game&);
    static Manager& Get(Simulation::Components::Game&);
    static void Set(Simulation::Components::Game&, Manager* owned);
    Simulation::Components::RuleWorld world;
    std::vector<Entry> entries;
    void Register(const char*, Simulation::Components::Factory);
    [[nodiscard]] Simulation::Components::Component* GetRules(Simulation::Components::Hash) const;
    void CreateRules();
    void InitializeRules();
    void InitializePostLoad();
    void UninitializeRules();
    void Initialize();
    void Uninitialize();
};

} // namespace GameCore::Rules

namespace Simulation::Components {

template<class Parent>
struct CoreComponent : Component {
    Parent* parent;
    bool active;

    // Linux XP2 RVA 0x2a653a0
    // Linux XP2 RVA 0x2a42700
    explicit CoreComponent(Parent* owner = nullptr) : parent(owner), active(true) {}
    // Linux XP2 RVA 0x2a653c0, 0x2a42720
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
using MapFactory = GameCore::Map::IInstance::ComponentEntry::Factory;

struct Map : GameCore::Map::IInstance, CoreComponentContainer<GameCore::Map::Component::IInstance> {
    using GameCore::Map::IInstance::ComponentEntry;

    explicit Map(Game&);
    [[nodiscard]] const GameCore::Map::IInstance& Geometry() const;
    ~Map() override;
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
    virtual void RegisterComponents();
    void CreateComponents();
};

}

namespace GameCore::XP2::Map {

struct Instance final : Simulation::Components::Map {
    explicit Instance(Simulation::Components::Game&);
    void RegisterComponents() override;

    // Linux XP2 RVA 0x2d7b7c0
    ~Instance() override = default;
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

struct Game : GameCore::Game::IInstance {
    // The two-argument form supports registries with externally managed gameplay.
    Game(Context&, Resolve);
    Game(Context&, Resolve, GameCore::Configuration::Game::Instance&, GameCore::Random& map_random, Initialization::Effects&);
    ~Game() override;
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
    Hash pairing_index = UINT32_MAX, pairing_hash = 0;
    Hash unit_commands_index = UINT32_MAX, unit_commands_hash = 0;
    Hash unit_operations_index = UINT32_MAX, unit_operations_hash = 0;
    Hash unit_upgrade_index = UINT32_MAX, unit_upgrade_hash = 0;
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
    std::unique_ptr<GameCore::Rules::Manager> rules;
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
