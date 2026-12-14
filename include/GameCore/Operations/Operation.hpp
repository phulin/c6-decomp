#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/Operations/CustomParameters.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Operations {

class Operation {
public:
    // XP2 declaration 0x2a500c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    unsigned int eOperation;  // 0x0
    unsigned int eDirective;  // 0x4
    CustomParameters kCustomParameters;  // 0x8
    int iFlags;  // 0x24
};

} // namespace GameCore::Operations
