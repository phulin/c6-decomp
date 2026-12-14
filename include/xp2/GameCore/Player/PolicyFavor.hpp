#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class PolicyFavor {
public:
    // XP2 declaration 0x2a81880
    PolicyFavor();
    // XP2 declaration 0x2a81d00
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::PolicyTypes m_ePolicy;  // 0x0
    int m_iFavorPerTurn;  // 0x4
};

} // namespace xp2::GameCore::Player
