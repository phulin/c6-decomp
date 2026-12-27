#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/PreOperationState.hpp"

namespace GameCore::Unit::Operations {

struct Node : public GameCore::Unit::Operations::Operation {
    int iPushTurn;
    GameCore::Unit::Operations::PreOperationState kPreOperationState;
    // XP2 declaration 0x2da30b0
    Node();
    // XP2 declaration 0x2da6a40
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Operations
