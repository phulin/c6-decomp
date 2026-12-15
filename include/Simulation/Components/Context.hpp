#pragma once

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "Simulation/Component.hpp"

#include <memory>

namespace Simulation { struct ArchiveSync; }

namespace Simulation::Components {

ArchiveSync* CurrentArchiveSync();

struct Context {
    std::unique_ptr<GameCore::Game::Capabilities::Manager> m_pkCapabilities =
        std::make_unique<GameCore::Game::Capabilities::Manager>();
    ArchiveSync* sync = nullptr;
    virtual ~Context() = default;
    virtual void RegisterComponents(Hash);
};

} // namespace Simulation::Components
