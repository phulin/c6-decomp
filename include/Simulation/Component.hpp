#pragma once

#include <cstdint>

namespace Simulation::Components {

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

} // namespace Simulation::Components
