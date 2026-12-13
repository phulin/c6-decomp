#pragma once

#include "c6/game_components.hpp"
#include "c6/turn.hpp"

namespace c6::emergency { struct Manager; }

namespace c6::components {

struct MapComponent : Component {
    virtual void DoTurn();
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
    static trade::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct QuestsComponent final : ManagerBinding<quests::Manager> {
    using ManagerBinding::ManagerBinding;
    static quests::Manager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
};

struct ErasComponent final : ManagerBinding<eras::GameEras> {
    using ManagerBinding::ManagerBinding;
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
