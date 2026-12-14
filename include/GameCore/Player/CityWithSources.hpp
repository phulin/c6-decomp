#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class CityWithSources {
public:
    // XP2 declaration 0x2af4de0
    CityWithSources();
    // XP2 declaration 0x2af5400
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_uiID;  // 0x4
    int m_iExpireTurn;  // 0x8
};

} // namespace GameCore::Player
