#pragma once

#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace Simulation {

namespace UnitPillage { struct World; }

struct BribedTerritory {
    std::int32_t player;
    bool operator()(const Simulation::Movement::Plot*, const Simulation::Movement::Unit*, const Simulation::Movement::UnitDefinition*) const;
};

// Bind once to the shared camp world. The listener and managers must outlive
// signal dispatch. Supply live unit operation managers for formation expulsion.
struct TribeLifecycle {
    ClanOperations& rules;
    GameCore::Unit::Manager& lifetime;
    std::function<GameCore::Unit::Operations::Manager&(GameCore::Unit::Instance&)> operations{};

    void Bind(UnitPillage::World* pillage = nullptr);
};

} // namespace Simulation
