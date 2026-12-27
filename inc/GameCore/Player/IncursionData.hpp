#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Player {

struct IncursionData {
    int m_TurnMade;
    // XP2 declaration 0x2ab8ba0
    AutoVariableString toString() const;
    // XP2 declaration 0x2ab80d0
    IncursionData();
};

} // namespace GameCore::Player
