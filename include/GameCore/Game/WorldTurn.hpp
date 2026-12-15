#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Emergency { struct Manager; }

namespace GameCore::Map::Component {

struct IInstance : Simulation::Components::CoreComponent<GameCore::Map::IInstance> {
    explicit IInstance(GameCore::Map::IInstance*);
    ~IInstance() override = 0;
    void DoTurn() override;
    void Update() override;
    // XP2 declaration 0x2a426c0
    bool RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426d0
    bool InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426e0
    bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2a426f0
    bool Write(Serialization::OStream & saveTo) const;
};

} // namespace GameCore::Map::Component

namespace Simulation::Components {

// These adapters borrow the same simulation objects as the player and map
// systems. Their owners supply the definitions, subscriptions and lifetime.
template<class T> struct ManagerBinding : Component {
    T& manager;
    explicit ManagerBinding(T& manager) : manager(manager) {}
};

template<class T>
struct MapManagerBinding final : GameCore::Map::Component::IInstance {
    T& manager;
    MapManagerBinding(GameCore::Map::IInstance* parent, T& manager)
        : IInstance(parent), manager(manager) {}
};

using FeatureComponent = MapManagerBinding<GameCore::Map::Feature::Manager>;
using RiverComponent = MapManagerBinding<GameCore::Map::River::Manager>;

struct TradeComponent final : ManagerBinding<GameCore::Trade::Manager> {
    using ManagerBinding::ManagerBinding;
    static const GameCore::Trade::Manager* Get(const Game&);
    static GameCore::Trade::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct QuestsComponent final : ManagerBinding<GameCore::Quests::Manager> {
    using ManagerBinding::ManagerBinding;
    Game* owner = nullptr;
    void Initialize() override;
    void Uninitialize() override;
    static GameCore::Quests::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct ErasComponent final : ManagerBinding<GameCore::Game::Eras> {
    using ManagerBinding::ManagerBinding;
    void Uninitialize() override;
    static GameCore::Game::Eras* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct EmergencyComponent final : ManagerBinding<GameCore::Emergency::Manager> {
    using ManagerBinding::ManagerBinding;
    static GameCore::Emergency::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct CongressComponent final : ManagerBinding<GameCore::Congress::Manager> {
    using ManagerBinding::ManagerBinding;
    static GameCore::Congress::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct HeroesComponent final : ManagerBinding<GameCore::Game::HeroesManager> {
    using ManagerBinding::ManagerBinding;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    static GameCore::Game::HeroesManager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

} // namespace Simulation::Components
