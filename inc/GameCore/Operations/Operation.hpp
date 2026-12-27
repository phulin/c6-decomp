#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Operations/CustomParameters.hpp"
#include "uint.hpp"

namespace GameCore::Operations {

struct Operation {
    uint eOperation;
    uint eDirective;
    GameCore::Operations::CustomParameters kCustomParameters;
    int iFlags;
    Operation();
    Operation(uint);
    // XP2 declaration 0x2a500c0
    AutoVariableString toString() const;
};

} // namespace GameCore::Operations
