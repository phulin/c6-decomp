#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class OldPromiseData_Do_Not_Use {
public:
    // XP2 declaration 0x2ab8af0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2abf040
    OldPromiseData_Do_Not_Use();
private:
    int m_TurnMade;  // 0x0
    bool m_bPromiseSkipped;  // 0x4
    bool m_bPromiseBroken;  // 0x5
};

} // namespace GameCore::Player
