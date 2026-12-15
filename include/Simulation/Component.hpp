#pragma once

#include <cstdint>
#include <functional>
#include <memory>

namespace GameCore::Player { struct Instance; }

namespace Simulation::Components {

using Id = std::int32_t;
using Hash = std::uint32_t;

// A binding owns the state it needs or delegates to a longer-lived manager.
struct Component {
    virtual ~Component() = default;
    virtual void DoTurn();
    virtual void Update();
    virtual void Initialize();
    virtual void InitializePlayer(Id);
    virtual void ResetPlayer();
    virtual void InitializeNewGame();
    virtual void InitializePostLoad();
    virtual void Uninitialize();
};

struct Game;
struct PlayerManager;
using Factory = std::function<std::unique_ptr<Component>()>;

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

using CorePlayerComponent = CoreComponent<GameCore::Player::Instance>;

} // namespace Simulation::Components
