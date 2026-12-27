#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Player {

struct OldPromiseData_Do_Not_Use {
    int m_TurnMade;
    bool m_bPromiseSkipped;
    bool m_bPromiseBroken;
    // XP2 declaration 0x2ab8af0
    AutoVariableString toString() const;
    // XP2 declaration 0x2abf040
    OldPromiseData_Do_Not_Use();
};

} // namespace GameCore::Player
