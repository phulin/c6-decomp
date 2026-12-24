#include "GameCore/Unit/Operations/PreOperationState.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da3390
PreOperationState::PreOperationState() noexcept
    : eActivity(UnitActivityTypes(-1)), eAutomation(UnitAutomateTypes(-1)) {}

} // namespace GameCore::Unit::Operations
