#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/Player/Processor.hpp"

namespace c6::emergency { struct Manager; }

namespace c6::components {

struct MapComponent : Component {
    void DoTurn() override;
    void Update() override;

public:
    // XP2 declaration 0x2a42660
    static void Construct(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a42680
    // XP2 declaration 0x2a42690
    void Destruct();
    // XP2 declaration 0x2a426c0
    bool RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426d0
    bool InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426e0
    bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2a426f0
    bool Write(Serialization::OStream & saveTo) const;
};

// These adapters borrow the same simulation objects as the player and map
// systems. Their owners supply the definitions, subscriptions and lifetime.
template<class T> struct ManagerBinding : Component {
    T& manager;
    explicit ManagerBinding(T& manager) : manager(manager) {}
};

using FeatureComponent = ManagerBinding<map_turn::FeatureManager>;
using RiverComponent = ManagerBinding<map_turn::RiverManager>;

struct TradeComponent final : ManagerBinding<trade::Manager> {
    using ManagerBinding::ManagerBinding;
    static const trade::Manager* Get(const Game&);
    static trade::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct QuestsComponent final : ManagerBinding<quests::Manager> {
    using ManagerBinding::ManagerBinding;
    Game* owner = nullptr;
    void Initialize() override;
    void Uninitialize() override;
    static quests::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct ErasComponent final : ManagerBinding<eras::GameEras> {
    using ManagerBinding::ManagerBinding;
    void Uninitialize() override;
    static eras::GameEras* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct EmergencyComponent final : ManagerBinding<emergency::Manager> {
    using ManagerBinding::ManagerBinding;
    static emergency::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct CongressComponent final : ManagerBinding<congress::Manager> {
    using ManagerBinding::ManagerBinding;
    static congress::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct HeroesComponent final : ManagerBinding<heroes::Manager> {
    using ManagerBinding::ManagerBinding;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    static heroes::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

} // namespace c6::components
