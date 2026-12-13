#pragma once

#include "c6/game_components.hpp"
#include "c6/turn.hpp"

namespace c6::emergency { struct Manager; }

namespace c6::components {

struct MapComponent : Component {
    void DoTurn() override;
    void Update() override;

#if 0 // XP2 scaffold
// GameCore::Map::Component::IInstance
public:
    // XP2 declaration 0x2a42660
    MapComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a42680
    // XP2 declaration 0x2a42690
    virtual ~MapComponent();  // virtual slot 0
    // XP2 declaration 0x2a426c0
    virtual bool RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence);  // virtual slot 7
    // XP2 declaration 0x2a426d0
    virtual bool InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence);  // virtual slot 8
    // XP2 declaration 0x2a426e0
    virtual bool Read(Serialization::IStream & loadFrom, uint uiBlockSize);  // virtual slot 9
    // XP2 declaration 0x2a426f0
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 10
#endif // XP2 scaffold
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
    static heroes::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

} // namespace c6::components
