#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class TouristCount {
public:
    // XP2 declaration 0x2a81ac0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::PlayerTypes m_ePlayerTouristsFrom;  // 0x0
    int m_iTouristCount;  // 0x4
};

} // namespace GameCore::Player
