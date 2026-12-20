#pragma once

#include "Simulation/Diplomacy/Types.hpp"

class AutoVariableString;

namespace GameCore::Player {

struct PromiseData {
    Simulation::Diplomacy::Int turn;
    bool refused, broken, reported, repeated;
    Simulation::Diplomacy::Int broken_turn;
    PromiseData();

public:
    // XP2 declaration 0x2ab8b40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
