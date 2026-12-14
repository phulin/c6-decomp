#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class TourismIntoFavor {
public:
    // XP2 declaration 0x2a81760
    TourismIntoFavor();
    // XP2 declaration 0x2a81c40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    int m_iTourism;  // 0x0
    int m_iFavor;  // 0x4
};

} // namespace GameCore::Player
