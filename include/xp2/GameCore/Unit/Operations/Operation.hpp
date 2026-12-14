#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Operations {

class Operation {
public:
    // XP2 declaration 0x213cac0
    ~Operation();
    // XP2 declaration 0x213d4a0
    Operation(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x213d650
    GameCore::Unit::Operations::Operation & operator=(const GameCore::Unit::Operations::Operation &);
    // XP2 declaration 0x213d6c0
    Operation();
    // XP2 declaration 0x2140380
    Operation(GameCore::Unit::Operations::Operation &&);
    // XP2 declaration 0x2140420
    Operation(const GameCore::Unit::Operations::Operation &);
    // XP2 declaration 0x21a3f30
    GameCore::Unit::Operations::Operation & operator=(GameCore::Unit::Operations::Operation &&);
    // XP2 declaration 0x2da6890
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::UnitOperationTypes eOperation;  // 0x0
    GameCore::UnitOperationDirective eDirective;  // 0x4
    GameCore::SharedParameters::InstanceRef pkParameters;  // 0x8
    int iFlags;  // 0x18
};

} // namespace xp2::GameCore::Unit::Operations
