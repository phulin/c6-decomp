#pragma once

#include "Libraries.hpp"

#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/UnitAutomateTypes.hpp"

namespace GameCore::Unit::Operations {

struct PreOperationState {
    GameCore::UnitActivityTypes eActivity;
    GameCore::UnitAutomateTypes eAutomation;
    // XP2 declaration 0x2da3390
    PreOperationState() noexcept;
};

} // namespace GameCore::Unit::Operations
