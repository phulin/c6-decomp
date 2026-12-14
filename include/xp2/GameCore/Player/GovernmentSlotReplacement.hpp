#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class GovernmentSlotReplacement {
public:
    // XP2 declaration 0x2a81a00
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::GovernmentSlotTypes m_eReplacedSlotType;  // 0x0
    GameCore::GovernmentSlotTypes m_eAddedSlotType;  // 0x4
    bool m_bReplacesAll;  // 0x8
};

} // namespace xp2::GameCore::Player
