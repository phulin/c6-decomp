#pragma once

#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"

namespace c6::disaster_damage {

// Borrow the same map, turn, roster, and gameplay stream as random event damage.
struct Operations {
    Manager& damage;
    map_turn::VolcanoManager& features;
    std::span<const GameCore::Definition::Unit_XP2> units;
    std::span<const GameCore::Definition::UnitOperation_XP2> operations;

    StartingUnit* Actor(const skip_turn::Manager&) const;
    bool ForeignTerritory(Id owner, Id plot) const;
    void ProduceCarbon(Id owner, Hash operation) const;
};

} // namespace c6::disaster_damage
