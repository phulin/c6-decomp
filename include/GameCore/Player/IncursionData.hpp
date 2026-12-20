#pragma once

#include "Simulation/Diplomacy/Types.hpp"

class AutoVariableString;

namespace GameCore::Player {

struct IncursionData {
    Simulation::Diplomacy::Int turn;
    IncursionData();

public:
    // XP2 declaration 0x2ab8ba0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
