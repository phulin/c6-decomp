#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/CityOperationTypes.hpp"
#include "GameCore/SharedParameters/InstanceRef.hpp"
#include "uint.hpp"

namespace GameCore::City::Operations {

struct Operation {
    GameCore::CityOperationTypes eOperation;
    uint eDirective;
    GameCore::SharedParameters::InstanceRef pkParameters;
    int iFlags;
    // XP2 declaration 0x1fe6f30
    Operation();
    Operation(GameCore::CityOperationTypes);
    // XP2 declaration 0x2824260
    AutoVariableString toString() const;
};

} // namespace GameCore::City::Operations
