#pragma once

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "Simulation/Component.hpp"

namespace Simulation { struct ArchiveSync; }

namespace Simulation::Components {

ArchiveSync* CurrentArchiveSync();

struct Context {
    GameCore::Game::Capabilities::Manager capabilities;
    ArchiveSync* sync = nullptr;
    virtual ~Context() = default;
    virtual void RegisterComponents(Hash);
};

} // namespace Simulation::Components
