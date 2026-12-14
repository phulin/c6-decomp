#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class GovernmentTypeSlotModifier {
public:
    // XP2 declaration 0x2a81a60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::GovernmentTypes m_eGovernmentType;  // 0x0
    GameCore::GovernmentSlotTypes m_eSlotType;  // 0x4
    int m_iDelta;  // 0x8
};

} // namespace xp2::GameCore::Player
