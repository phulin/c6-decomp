#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Operations {

class PreOperationState {
public:
    // XP2 declaration 0x2da3390
    PreOperationState();
private:
    GameCore::UnitActivityTypes eActivity;  // 0x0
    GameCore::UnitAutomateTypes eAutomation;  // 0x4
};

} // namespace xp2::GameCore::Unit::Operations
