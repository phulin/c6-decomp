#pragma once

#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"

namespace Simulation::MapTurn { struct VolcanoManager; }

namespace Simulation::DisasterDamage {

// Borrow the same map, turn, roster, and gameplay stream as random event damage.
struct Operations {
    GameCore::Game::RandomEvents& damage;
    MapTurn::VolcanoManager& features;
    std::span<const GameCore::Definition::Unit_XP2> units;
    std::span<const GameCore::Definition::UnitOperation_XP2> operations;

    GameCore::Unit::Instance* Actor(const GameCore::Unit::Operations::Manager&) const;
    bool ForeignTerritory(Id owner, Id plot) const;
    void ProduceCarbon(Id owner, Hash operation) const;
};

} // namespace Simulation::DisasterDamage
