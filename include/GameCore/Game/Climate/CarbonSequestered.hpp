#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
