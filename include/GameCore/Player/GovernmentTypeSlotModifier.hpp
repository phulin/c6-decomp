#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class GovernmentTypeSlotModifier {
public:
    // XP2 declaration 0x2a81a60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::GovernmentTypes m_eGovernmentType;  // 0x0
    GameCore::GovernmentSlotTypes m_eSlotType;  // 0x4
    int m_iDelta;  // 0x8
};

} // namespace GameCore::Player
