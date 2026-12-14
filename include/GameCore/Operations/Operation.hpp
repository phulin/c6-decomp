#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Operations {

class Operation {
public:
    // XP2 declaration 0x2a500c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    unsigned int eOperation;  // 0x0
    unsigned int eDirective;  // 0x4
    xp2::Type<"GameCore::Operations::CustomParameters"> kCustomParameters;  // 0x8
    int iFlags;  // 0x24
};

} // namespace GameCore::Operations
