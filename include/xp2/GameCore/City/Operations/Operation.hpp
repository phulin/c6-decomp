#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City::Operations {

class Operation {
public:
    // XP2 declaration 0x1fe4b60
    ~Operation();
    // XP2 declaration 0x2824260
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::CityOperationTypes eOperation;  // 0x0
    unsigned int eDirective;  // 0x4
    GameCore::SharedParameters::InstanceRef pkParameters;  // 0x8
    int iFlags;  // 0x18
};

} // namespace xp2::GameCore::City::Operations
