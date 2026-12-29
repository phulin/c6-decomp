#pragma once
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
namespace GameCore::Unit::Operations {
inline PreOperationState::PreOperationState() noexcept
    : eActivity(UnitActivityTypes(-1)), eAutomation(UnitAutomateTypes(-1)) {}
}
