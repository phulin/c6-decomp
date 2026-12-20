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

} // namespace Simulation::Components
