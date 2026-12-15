#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class CityWithSources {
public:
    CityWithSources();
    // XP2 declaration 0x2af5400
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_uiID;  // 0x4
    int m_iExpireTurn;  // 0x8
};

} // namespace GameCore::Player
