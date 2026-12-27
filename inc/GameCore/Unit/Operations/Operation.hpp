#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/SharedParameters/InstanceRef.hpp"
#include "GameCore/UnitOperationDirective.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

struct Operation {
    GameCore::UnitOperationTypes eOperation;
    GameCore::UnitOperationDirective eDirective;
    GameCore::SharedParameters::InstanceRef pkParameters;
    int iFlags;
    // XP2 declaration 0x213d6c0
    Operation();
    // XP2 declaration 0x213d4a0
    Operation(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2da6890
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Operations
