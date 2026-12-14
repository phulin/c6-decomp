#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class OldPromiseData_Do_Not_Use {
public:
    // XP2 declaration 0x2ab8af0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2abf040
    OldPromiseData_Do_Not_Use();
private:
    int m_TurnMade;  // 0x0
    bool m_bPromiseSkipped;  // 0x4
    bool m_bPromiseBroken;  // 0x5
};

} // namespace xp2::GameCore::Player
