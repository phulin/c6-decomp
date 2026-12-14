#pragma once

#include "c6/disaster_damage/disaster_damage.hpp"
#include "c6/map_turn/volcano.hpp"
#include "GameCore/Definition/unit_xp2.hpp"
#include "GameCore/Definition/unit_operation_xp2.hpp"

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
