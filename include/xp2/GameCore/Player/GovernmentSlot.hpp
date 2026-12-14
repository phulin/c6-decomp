#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class GovernmentSlot {
public:
    // XP2 declaration 0x2a819a0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::GovernmentSlotTypes m_eSlotType;  // 0x0
    GameCore::PolicyTypes m_ePolicyType;  // 0x4
};

} // namespace xp2::GameCore::Player
