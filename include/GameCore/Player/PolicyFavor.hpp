#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class PolicyFavor {
public:
    // XP2 declaration 0x2a81880
    PolicyFavor();
    // XP2 declaration 0x2a81d00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::PolicyTypes m_ePolicy;  // 0x0
    int m_iFavorPerTurn;  // 0x4
};

} // namespace GameCore::Player
