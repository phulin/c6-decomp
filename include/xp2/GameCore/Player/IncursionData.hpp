#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class IncursionData {
public:
    // XP2 declaration 0x2ab8ba0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_TurnMade;  // 0x0
};

} // namespace xp2::GameCore::Player
