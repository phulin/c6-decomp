#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Game::Climate {

class CarbonSequestered {
public:
    // XP2 declaration 0x2975050
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    int m_iAmount;  // 0x4
};

} // namespace GameCore::Game::Climate
