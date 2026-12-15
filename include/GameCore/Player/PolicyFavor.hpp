#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class PolicyFavor {
public:
    PolicyFavor();
    // XP2 declaration 0x2a81d00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    bool operator==(const PolicyFavor&) const = default;

    GameCore::PolicyTypes m_ePolicy;  // 0x0
    int m_iFavorPerTurn;  // 0x4
};

} // namespace GameCore::Player
