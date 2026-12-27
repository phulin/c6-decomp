#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

struct Request : public GameCore::Unit::Operations::Operation {
    bool bAppend;
    bool bFromUser;
    // XP2 declaration 0x213cad0
    Request();
    // XP2 declaration 0x213c5b0
    Request(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2d28d10
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Operations
