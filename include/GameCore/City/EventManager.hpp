#pragma once

#include "Simulation/FoundCity/Types.hpp"

#include <functional>

namespace GameCore::Game { struct Signals; }
namespace Simulation { struct WorkerCityID; }

namespace GameCore::City {

// The city owns these views even when a host has not attached the production
// roster or the map rules. Rebinding either is visible to existing readers.
struct Instance;

struct EventManager {
    Instance* parent = nullptr;
    // XP2 declaration 0x28870a0
    EventManager();
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;
    ~EventManager();
    void Initialize(Instance&, GameCore::Game::Signals&);
    void Uninitialize();
    void OnResourceTraded(Simulation::FoundCity::Id, const Simulation::WorkerCityID&, const Simulation::WorkerCityID&);

private:
    std::function<void()> disconnect{};
};

} // namespace GameCore::City
