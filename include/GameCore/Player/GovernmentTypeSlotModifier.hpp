#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
