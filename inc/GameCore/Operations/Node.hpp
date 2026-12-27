#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Operations/Operation.hpp"

namespace GameCore::Operations {

struct Node : public GameCore::Operations::Operation {
    int iPushTurn;
    Node();
    // XP2 declaration 0x2a50030
    AutoVariableString toString() const;
};

} // namespace GameCore::Operations
