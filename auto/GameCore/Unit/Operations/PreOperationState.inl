#pragma once
#include "GameCore/Unit/Operations/PreOperationState.hpp"
namespace GameCore::Unit::Operations {
inline PreOperationState::PreOperationState() noexcept
    : eActivity(UnitActivityTypes(-1)), eAutomation(UnitAutomateTypes(-1)) {}
}
